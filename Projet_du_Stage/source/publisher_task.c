#include "cyhal.h"
#include "cybsp.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "publisher_task.h"
#include "mqtt_task.h"
#include "mqtt_client_config.h"
#include "cy_mqtt_api.h"
#include "cy_retarget_io.h"

#define PUBLISHER_TASK_QUEUE_LENGTH     (3u)

TaskHandle_t publisher_task_handle;
QueueHandle_t publisher_task_q;

cy_mqtt_publish_info_t publish_info = {
    .qos        = (cy_mqtt_qos_t) MQTT_MESSAGES_QOS,
    .topic      = "Alerte",             // Par défaut, à remplacer si besoin
    .topic_len  = (sizeof("Alerte") - 1),
    .retain     = false,
    .dup        = false
};

void publisher_task(void *pvParameters)
{
    cy_rslt_t result;
    publisher_data_t publisher_q_data;
    mqtt_task_cmd_t mqtt_task_cmd;

    (void) pvParameters;

    /* Création de la queue */
    publisher_task_q = xQueueCreate(PUBLISHER_TASK_QUEUE_LENGTH, sizeof(publisher_data_t));

    printf("[PUBLISHER_TASK] Prêt à publier via la queue...\n");

    while (true)
    {
        if (pdTRUE == xQueueReceive(publisher_task_q, &publisher_q_data, portMAX_DELAY))
        {
            if (publisher_q_data.cmd == PUBLISH_MQTT_MSG)
            {
                publish_info.payload     = publisher_q_data.data;
                publish_info.payload_len = strlen(publisher_q_data.data);

                printf("[PUBLISHER_TASK] Publication sur topic '%s' : %s\n",
                        publish_info.topic, (char *)publish_info.payload);

                result = cy_mqtt_publish(mqtt_connection, &publish_info);

                if (result != CY_RSLT_SUCCESS)
                {
                    printf("[ERREUR] Publication échouée : 0x%08lX\n", result);
                    mqtt_task_cmd = HANDLE_MQTT_PUBLISH_FAILURE;
                    xQueueSend(mqtt_task_q, &mqtt_task_cmd, portMAX_DELAY);
                }
            }
        }
    }
}
