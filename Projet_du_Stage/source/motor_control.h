#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <stdint.h>

void pwm_start_moteur(int moteur_id);
void pwm_stop_moteur(int moteur_id);

#endif // MOTOR_CONTROL_H
