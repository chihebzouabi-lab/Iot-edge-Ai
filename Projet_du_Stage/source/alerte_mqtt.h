#ifndef ALERTE_MQTT_H
#define ALERTE_MQTT_H

#include <stdio.h>

/**
 * @brief Envoie une alerte à la tâche publisher_task via la queue MQTT.
 *
 * @param message Message JSON à publier (ex. : alerte de dépassement de seuil).
 */
void publier_alerte_mqtt(const char* message);

#endif // ALERTE_MQTT_H
