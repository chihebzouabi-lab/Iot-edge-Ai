#include "current_voltage_task.h"
#include "alerte_mqtt.h"
#include "mqtt_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "cy_mqtt_api.h"
#include "cyhal.h"
#include <stdio.h>
#include <string.h>
#include <publisher_task.h>
#define SEUIL_COURANT 5000.0f // Seuil courant en mA
#define SEUIL_TENSION 250.0f    // Seuil tension en V

TaskHandle_t current_voltage_task_handle;

QueueHandle_t current_voltage_task_q;

typedef struct {
    float courant; // Courant en mA
    float tension; // Tension en V
} measurement_t;

static measurement_t last_measurement = {0.0f, 0.0f};

void current_voltage_callback(cy_mqtt_publish_info_t *received_msg) {
    char payload[32];
    strncpy(payload, received_msg->payload, received_msg->payload_len);
    payload[received_msg->payload_len] = '\0';
    float value = atof(payload);

    if (strncmp(received_msg->topic, "/Courant1", received_msg->topic_len) == 0) {
        last_measurement.courant = value;
        printf("[CURRENT_VOLTAGE] Courant reçu : %.2f mA\n", value);
    } else if (strncmp(received_msg->topic, "/Tension1", received_msg->topic_len) == 0) {
        last_measurement.tension = value;
        printf("[CURRENT_VOLTAGE] Tension reçue : %.2f V\n", value);
    }

    // Analyse des seuils
    if (last_measurement.courant > SEUIL_COURANT || last_measurement.tension > SEUIL_TENSION) {
        char alert_msg[256];
        snprintf(alert_msg, sizeof(alert_msg),
                 "{\"courant\": %.2f, \"tension\": %.2f, \"alerte\": \"Depassement seuil\"}",
                 last_measurement.courant, last_measurement.tension);

        printf("[⚠️ ALERTE] Courant = %.2f mA | Tension = %.2f V | Raison : Depassement seuil\n",
               last_measurement.courant, last_measurement.tension);
        printf("[DEBUG] Envoi dans la queue publisher_task_q : %s\n", alert_msg);

        // Création du message à envoyer dans la queue
        publisher_data_t pub_data;
        pub_data.cmd = PUBLISH_MQTT_MSG;
        strncpy(pub_data.data, alert_msg, sizeof(pub_data.data));
        pub_data.data[sizeof(pub_data.data) - 1] = '\0'; // Sécurité null-terminator

        // Envoi du message à la task publisher_task
        if (xQueueSend(publisher_task_q, &pub_data, portMAX_DELAY) != pdTRUE) {
            printf("[ERREUR] Impossible d'envoyer le message à publisher_task_q\n");
        }
    }

        /*cy_mqtt_publish_info_t pub_msg = {
            .topic = "/Alerte",
            .topic_len = strlen("/Alerte"),
            .payload = alert_msg,
            .payload_len = strlen(alert_msg),
            .qos = 0
        };
        cy_rslt_t result = cy_mqtt_publish(mqtt_connection, &pub_msg);
        if (result == CY_RSLT_SUCCESS) {
            printf("[ALERTE] Dépassement détecté ! Publié : %s\n", alert_msg);
        } else {
            printf("[ERREUR] Échec publication alerte : 0x%lx\n", result);
        }*/

}

void current_voltage_task(void *pvParameters) {
    current_voltage_data_t data;

    current_voltage_task_q = xQueueCreate(5, sizeof(current_voltage_data_t));

    while (1) {
        if (xQueueReceive(current_voltage_task_q, &data, portMAX_DELAY)) {
            if (data.cmd == SUBSCRIBE_TO_CURRENT_VOLTAGE) {
                cy_mqtt_subscribe_info_t sub_list[] = {
                    {.topic = "/Courant1", .topic_len = strlen("/Courant1"), .qos = 0},
                    {.topic = "/Tension1", .topic_len = strlen("/Tension1"), .qos = 0}
                };
                cy_rslt_t result = cy_mqtt_subscribe(mqtt_connection, sub_list, 2);
                if (result == CY_RSLT_SUCCESS) {
                    printf("[CURRENT_VOLTAGE] Abonné à /Courant1 et /Tension1\n");
                } else {
                    printf("[ERREUR] Échec abonnement : 0x%lx\n", result);
                }
            }
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
