

#ifndef ADAS_H
#define ADAS_H

#include <stdint.h>
#include "common.h"
#include "ev_control.h"

/* Alarm levels */
typedef enum
{
    ALARM_NONE     = 0U,
    ALARM_ADVISORY = 1U,  /* Blind spot / overspeed */
    ALARM_WARNING  = 2U,  /* Collision warning */
    ALARM_CRITICAL = 3U   /* Critical collision warning */

} AlarmLevel_t;

/* ADAS thresholds */

/* Forward Collision Warning */
#define ADAS_FCW_WARN_CM       50.0f
#define ADAS_FCW_CRIT_CM       20.0f

/* Time To Collision */
#define ADAS_TTC_WARN_S         3.0f
#define ADAS_TTC_CRIT_S         1.5f

/* Blind Spot Detection */
#define ADAS_BSD_DIST_CM       30.0f
#define ADAS_BSD_SPEED_KMH     20.0f

/* Parking Assist */
#define ADAS_PARK_SPEED_KMH    10.0f

/* Overspeed Detection */
#define ADAS_OVERSPEED_KMH    120.0f

/* Hysteresis: number of update cycles before clearing an alarm */
#define ADAS_HYSTERESIS_CNT     3U

/* ADAS data structure */
typedef struct
{
    /* Ultrasonic sensor distances */
    float front_cm;
    float left_cm;
    float right_cm;

    /* Time To Collision */
    float ttc_sec;

    /* Warning status */
    uint8_t collision_warn;  /* 0 = None, 1 = Warning, 2 = Critical */
    uint8_t blindspot_left;
    uint8_t blindspot_right;
    uint8_t overspeed;

    /* Parking assist data */
    uint8_t parking_active;
    uint8_t parking_score;   /* 0-100 proximity score */

    /* Overall alarm priority */
    AlarmLevel_t alarm_priority;

    /* Hysteresis counters */
    uint8_t hyst_fcw_crit;
    uint8_t hyst_fcw_warn;

    uint8_t hyst_bsd_l;
    uint8_t hyst_bsd_r;

    uint8_t hyst_over;

} ADAS_HandleTypeDef;

/* ADAS function declarations */
void ADAS_Init(ADAS_HandleTypeDef *adas);

void ADAS_Update(ADAS_HandleTypeDef *adas,
                 EV_HandleTypeDef *ev);

#endif /* ADAS_H */
