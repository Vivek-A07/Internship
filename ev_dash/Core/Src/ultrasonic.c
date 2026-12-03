
#include "ultrasonic.h"

/* HC-SR04 sensor configuration */
typedef struct
{
    GPIO_TypeDef *trig_port;
    uint16_t trig_pin;
    GPIO_TypeDef *echo_port;
    uint16_t echo_pin;

} HCSR04_Sensor_t;

/* Sensor pin mapping */
static const HCSR04_Sensor_t SENSORS[HCSR04_COUNT] =
{
    [HCSR04_FRONT] =
    {
        FRONT_TRIG_PORT, FRONT_TRIG_PIN,
        FRONT_ECHO_PORT, FRONT_ECHO_PIN
    },

    [HCSR04_LEFT] =
    {
        LEFT_TRIG_PORT, LEFT_TRIG_PIN,
        LEFT_ECHO_PORT, LEFT_ECHO_PIN
    },

    [HCSR04_RIGHT] =
    {
        RIGHT_TRIG_PORT, RIGHT_TRIG_PIN,
        RIGHT_ECHO_PORT, RIGHT_ECHO_PIN
    }
};

/* Store latest measurements */
static HCSR04_Result_t results[HCSR04_COUNT];

/* Get TIM2 counter in microseconds */
static inline uint16_t TIM2_GetUS(void)
{
    return (uint16_t)__HAL_TIM_GET_COUNTER(&htim2);
}

/* Microsecond delay using TIM2 */
static void Delay_US(uint16_t us)
{
    uint16_t start = TIM2_GetUS();

    while ((uint16_t)(TIM2_GetUS() - start) < us)
    {
        /* Wait */
    }
}

/* Validate sensor ID */
static uint8_t HCSR04_IsValidID(HCSR04_ID id)
{
    return ((int)id >= 0 &&
            (unsigned int)id < (unsigned int)HCSR04_COUNT);
}

/* Initialize ultrasonic sensors */
void HCSR04_Init(void)
{
    for (uint8_t i = 0; i < HCSR04_COUNT; i++)
    {
        results[i].distance_cm = HCSR04_MAX_CM;
        results[i].valid = 0U;

        HAL_GPIO_WritePin(
            SENSORS[i].trig_port,
            SENSORS[i].trig_pin,
            GPIO_PIN_RESET
        );
    }
}

/* Read one ultrasonic sensor */
HCSR04_Result_t HCSR04_Read(HCSR04_ID id)
{
    HCSR04_Result_t res =
    {
        HCSR04_MAX_CM,
        0U
    };

    /* Prevent invalid array access */
    if (!HCSR04_IsValidID(id))
    {
        return res;
    }

    const HCSR04_Sensor_t *s = &SENSORS[id];

    /* Step 1: Generate trigger pulse */
    HAL_GPIO_WritePin(
        s->trig_port,
        s->trig_pin,
        GPIO_PIN_RESET
    );

    Delay_US(2U);

    HAL_GPIO_WritePin(
        s->trig_port,
        s->trig_pin,
        GPIO_PIN_SET
    );

    Delay_US(HCSR04_TRIG_PULSE_US);

    HAL_GPIO_WritePin(
        s->trig_port,
        s->trig_pin,
        GPIO_PIN_RESET
    );

    /* Step 2: Wait for ECHO to become HIGH */
    uint16_t t_start = TIM2_GetUS();

    while (HAL_GPIO_ReadPin(s->echo_port, s->echo_pin)
           == GPIO_PIN_RESET)
    {
        if ((uint16_t)(TIM2_GetUS() - t_start)
            >= HCSR04_ECHO_TIMEOUT_US)
        {
            results[id] = res;
            return res;
        }
    }

    /* Capture rising edge */
    uint16_t echo_rise = TIM2_GetUS();

    /* Step 3: Wait for ECHO to become LOW */
    while (HAL_GPIO_ReadPin(s->echo_port, s->echo_pin)
           == GPIO_PIN_SET)
    {
        if ((uint16_t)(TIM2_GetUS() - echo_rise)
            >= HCSR04_ECHO_TIMEOUT_US)
        {
            results[id] = res;
            return res;
        }
    }

    /* Capture falling edge */
    uint16_t echo_fall = TIM2_GetUS();

    /* Step 4: Calculate pulse duration */
    uint16_t pulse_us =
        (uint16_t)(echo_fall - echo_rise);

    /* Step 5: Convert pulse duration to distance */
    float distance_cm =
        ((float)pulse_us * SOUND_SPEED_CM_PER_US) / 2.0f;

    /* Reject measurements outside sensor range */
    if ((distance_cm < HCSR04_MIN_CM) ||
        (distance_cm > HCSR04_MAX_CM))
    {
        results[id] = res;
        return res;
    }

    res.distance_cm = distance_cm;
    res.valid = 1U;

    results[id] = res;

    return res;
}

/* Read all three sensors sequentially */
void HCSR04_ReadAll(void)
{
    for (uint8_t i = 0; i < HCSR04_COUNT; i++)
    {
        HCSR04_Read((HCSR04_ID)i);

        /* Delay only between sensors */
        if (i < (HCSR04_COUNT - 1U))
        {
            HAL_Delay(HCSR04_INTER_SENSOR_US / 1000U);
        }
    }
}

/* Get latest distance */
float HCSR04_GetDistance(HCSR04_ID id)
{
    if (!HCSR04_IsValidID(id))
    {
        return HCSR04_MAX_CM;
    }

    return results[id].distance_cm;
}

/* Check whether latest measurement is valid */
uint8_t HCSR04_IsValid(HCSR04_ID id)
{
    if (!HCSR04_IsValidID(id))
    {
        return 0U;
    }

    return results[id].valid;
}

