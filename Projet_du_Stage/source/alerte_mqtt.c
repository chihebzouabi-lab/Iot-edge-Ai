#include "cy_mqtt_api.h"
#include <stdio.h>
#include <string.h>
#include "mqtt_task.h" // pour utiliser mqtt_connection

void publier_alerte_mqtt(const char *alerte_json)
{
    if (mqtt_connection == NULL)
    {
        printf("[ERREUR] MQTT non connecté. Impossible de publier l'alerte.\n");
        return;
    }

    cy_mqtt_publish_info_t pub_msg = {
        .topic = "commande_moteur",
        .topic_len = strlen("commande_moteur"),
        .payload = alerte_json,
        .payload_len = strlen(alerte_json),
        .qos = 0
    };

    printf("[DEBUG] Tentative de publication sur le topic /Alerte : %s\n", alerte_json);

    cy_rslt_t result = cy_mqtt_publish(mqtt_connection, &pub_msg);
    if (result == CY_RSLT_SUCCESS)
    {
        printf("[SUCCÈS] Alerte publiée sur le topic /Alerte\n");
    }
    else
    {
        printf("[ÉCHEC] Échec publication alerte : 0x%lx\n", result);
    }
}

