#ifndef CURRENT_VOLTAGE_TASK_H
#define CURRENT_VOLTAGE_TASK_H

#include "FreeRTOS.h"
#include "queue.h"
#include "cy_mqtt_api.h"
#include "mqtt_task.h"
#define CURRENT_VOLTAGE_TASK_STACK_SIZE (1024 * 1)
#define CURRENT_VOLTAGE_TASK_PRIORITY (2)

typedef enum {
    SUBSCRIBE_TO_CURRENT_VOLTAGE
} current_voltage_cmd_t;

typedef struct {
    current_voltage_cmd_t cmd;
} current_voltage_data_t;

extern cy_mqtt_t mqtt_connection;
extern QueueHandle_t current_voltage_task_q;

void current_voltage_task(void *pvParameters);
void current_voltage_callback(cy_mqtt_publish_info_t *received_msg);

#endif // CURRENT_VOLTAGE_TASK_H
