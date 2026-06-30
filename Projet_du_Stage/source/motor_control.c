#include "motor_control.h"
#include <stdio.h>
#include "cyhal.h"
#include "cybsp.h"

// === PWM instance pour chaque moteur ===
static cyhal_pwm_t pwm_motor1;
static cyhal_pwm_t pwm_motor2;
static cyhal_pwm_t pwm_motor3;

// === Statut d'initialisation ===
static bool pwm_motor1_initialized = false;
static bool pwm_motor2_initialized = false;
static bool pwm_motor3_initialized = false;

// === Paramètres PWM communs ===
#define PWM_FREQUENCY_HZ 1000    // 1 kHz
#define PWM_DUTY_CYCLE   50.0f   // 50%

void pwm_start_moteur(int moteur_id)
{
    cy_rslt_t result;
    cyhal_pwm_t* pwm = NULL;
    cyhal_gpio_t pin;

    switch (moteur_id)
    {
        case 1:
            pwm = &pwm_motor1;
            pin = P5_0;
            if (!pwm_motor1_initialized)
            {
                result = cyhal_pwm_init(pwm, pin, NULL);
                if (result != CY_RSLT_SUCCESS)
                {
                    printf("[ERREUR] Init PWM moteur 1 échouée\n");
                    return;
                }
                pwm_motor1_initialized = true;
            }
            break;

        case 2:
            pwm = &pwm_motor2;
            pin = P5_1;
            if (!pwm_motor2_initialized)
            {
                result = cyhal_pwm_init(pwm, pin, NULL);
                if (result != CY_RSLT_SUCCESS)
                {
                    printf("[ERREUR] Init PWM moteur 2 échouée\n");
                    return;
                }
                pwm_motor2_initialized = true;
            }
            break;

        case 3:
            pwm = &pwm_motor3;
            pin = P9_2;
            if (!pwm_motor3_initialized)
            {
                result = cyhal_pwm_init(pwm, pin, NULL);
                if (result != CY_RSLT_SUCCESS)
                {
                    printf("[ERREUR] Init PWM moteur 3 échouée\n");
                    return;
                }
                pwm_motor3_initialized = true;
            }
            break;

        default:
            printf("[ERREUR] ID moteur invalide : %d\n", moteur_id);
            return;
    }

    // Configure et démarre le PWM
    cyhal_pwm_set_duty_cycle(pwm, PWM_DUTY_CYCLE, PWM_FREQUENCY_HZ);
    cyhal_pwm_start(pwm);

    printf("[MOTEUR %d] PWM démarré sur P%d_%d (%d Hz, %.0f%%)\n",
           moteur_id, pin >> 3, pin & 0x7, PWM_FREQUENCY_HZ, PWM_DUTY_CYCLE);
}

void pwm_stop_moteur(int moteur_id)
{
    cyhal_pwm_t* pwm = NULL;

    switch (moteur_id)
    {
        case 1:
            if (!pwm_motor1_initialized) return;
            pwm = &pwm_motor1;
            break;
        case 2:
            if (!pwm_motor2_initialized) return;
            pwm = &pwm_motor2;
            break;
        case 3:
            if (!pwm_motor3_initialized) return;
            pwm = &pwm_motor3;
            break;
        default:
            printf("[ERREUR] ID moteur invalide : %d\n", moteur_id);
            return;
    }

    cyhal_pwm_stop(pwm);
    printf("[MOTEUR %d] PWM arrêté\n", moteur_id);
}
