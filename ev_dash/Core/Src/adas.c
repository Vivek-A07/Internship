
#include "adas.h"
#include "ultrasonic.h"
#include <string.h>

/* Hysteresis helper
 * Keeps an alarm active for a configured number of cycles
 * after the triggering condition becomes false.
 */
static uint8_t hyst_check(uint8_t *cnt, uint8_t condition)
{
    if (cnt == NULL)
    {
        return 0U;
    }

    if (condition)
    {
        *cnt = ADAS_HYSTERESIS_CNT;
        return 1U;
    }

    if (*cnt > 0U)
    {
        (*cnt)--;
        return 1U;
    }

    return 0U;
}

/* Initialize ADAS */
void ADAS_Init(ADAS_HandleTypeDef *adas)
{
    if (adas == NULL)
    {
        return;
    }

    memset(adas, 0, sizeof(*adas));

    /* Initialize sensor distances */
    adas->front_cm = HCSR04_MAX_CM;
    adas->left_cm  = HCSR04_MAX_CM;
    adas->right_cm = HCSR04_MAX_CM;

    /* Initialize TTC */
    adas->ttc_sec = 99.9f;

    /* Initialize alarm priority */
    adas->alarm_priority = ALARM_NONE;
}

/* ADAS update
 * Call after HCSR04_ReadAll().
 */
void ADAS_Update(ADAS_HandleTypeDef *adas, EV_HandleTypeDef *ev)
{
    if ((adas == NULL) || (ev == NULL))
    {
        return;
    }

    /* Step 1: Check ultrasonic sensor validity */

    uint8_t front_valid = HCSR04_IsValid(HCSR04_FRONT);
    uint8_t left_valid  = HCSR04_IsValid(HCSR04_LEFT);
    uint8_t right_valid = HCSR04_IsValid(HCSR04_RIGHT);

    /* Step 2: Read valid sensor distances */

    adas->front_cm = front_valid ?
                     HCSR04_GetDistance(HCSR04_FRONT) :
                     HCSR04_MAX_CM;

    adas->left_cm = left_valid ?
                    HCSR04_GetDistance(HCSR04_LEFT) :
                    HCSR04_MAX_CM;

    adas->right_cm = right_valid ?
                     HCSR04_GetDistance(HCSR04_RIGHT) :
                     HCSR04_MAX_CM;

    /* Step 3: Calculate Time To Collision (TTC)
     * Assumes the obstacle is stationary.
     */

    float speed_ms = ev->speed_kmh / 3.6f;
    float front_m  = adas->front_cm / 100.0f;

    if (front_valid && (speed_ms > 0.5f))
    {
        adas->ttc_sec = front_m / speed_ms;

        if (adas->ttc_sec > 99.9f)
        {
            adas->ttc_sec = 99.9f;
        }
    }
    else
    {
        adas->ttc_sec = 99.9f;
    }

    /* Step 4: Forward Collision Warning (FCW) */

    uint8_t fcw_crit = 0U;
    uint8_t fcw_warn = 0U;

    if (front_valid)
    {
        fcw_crit =
            (adas->front_cm < ADAS_FCW_CRIT_CM) ||
            (adas->ttc_sec < ADAS_TTC_CRIT_S);

        fcw_warn =
            (adas->front_cm < ADAS_FCW_WARN_CM) ||
            (adas->ttc_sec < ADAS_TTC_WARN_S);
    }

    if (!front_valid)
    {
        /* Do not retain stale collision warnings */
        adas->hyst_fcw_crit = 0U;
        adas->hyst_fcw_warn = 0U;
        adas->collision_warn = 0U;
    }
    else if (hyst_check(&adas->hyst_fcw_crit, fcw_crit))
    {
        /* Critical warning has highest priority */
        adas->hyst_fcw_warn = 0U;
        adas->collision_warn = 2U;
    }
    else if (hyst_check(&adas->hyst_fcw_warn, fcw_warn))
    {
        adas->collision_warn = 1U;
    }
    else
    {
        adas->collision_warn = 0U;
    }

    /* Step 5: Blind Spot Detection (BSD) */

    uint8_t bsd_l =
        left_valid &&
        (adas->left_cm < ADAS_BSD_DIST_CM) &&
        (ev->speed_kmh > ADAS_BSD_SPEED_KMH);

    uint8_t bsd_r =
        right_valid &&
        (adas->right_cm < ADAS_BSD_DIST_CM) &&
        (ev->speed_kmh > ADAS_BSD_SPEED_KMH);

    if (!left_valid)
    {
        adas->hyst_bsd_l = 0U;
        adas->blindspot_left = 0U;
    }
    else
    {
        adas->blindspot_left =
            hyst_check(&adas->hyst_bsd_l, bsd_l);
    }

    if (!right_valid)
    {
        adas->hyst_bsd_r = 0U;
        adas->blindspot_right = 0U;
    }
    else
    {
        adas->blindspot_right =
            hyst_check(&adas->hyst_bsd_r, bsd_r);
    }

    /* Step 6: Overspeed Detection */

    adas->overspeed =
        hyst_check(&adas->hyst_over,
                   (ev->speed_kmh > ADAS_OVERSPEED_KMH));

    /* Step 7: Determine overall alarm priority */

    if (adas->collision_warn == 2U)
    {
        adas->alarm_priority = ALARM_CRITICAL;
    }
    else if (adas->collision_warn == 1U)
    {
        adas->alarm_priority = ALARM_WARNING;
    }
    else if ((adas->blindspot_left != 0U) ||
             (adas->blindspot_right != 0U) ||
             (adas->overspeed != 0U))
    {
        adas->alarm_priority = ALARM_ADVISORY;
    }
    else
    {
        adas->alarm_priority = ALARM_NONE;
    }

    /* Step 8: Control warning LEDs */

    /* Collision warning LED - PB8 */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,
        (adas->collision_warn > 0U) ?
        GPIO_PIN_SET : GPIO_PIN_RESET);

    /* Left blind spot LED - PB9 */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9,
        (adas->blindspot_left != 0U) ?
        GPIO_PIN_SET : GPIO_PIN_RESET);

    /* Right blind spot LED - PB10 */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10,
        (adas->blindspot_right != 0U) ?
        GPIO_PIN_SET : GPIO_PIN_RESET);
}


