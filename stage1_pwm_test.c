/*
 * Этап 1: один PWM на NUCLEO-G474RE, BOOSTXL отключена.
 * Файл для переноса в Core/Src/main.c CubeIDE-проекта,
 * созданного для NUCLEO-G474RE. CubeMX должен сгенерировать HRTIM1.
 */
#include "main.h"
#include "hrtim.h"
#include "gpio.h"

#define PWM_DUTY_PERMILLE 500u  /* 50% */

static void PWM_Test_Error_Handler(void)
{
    __disable_irq();
    while (1) { }
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    MX_GPIO_Init();
    MX_HRTIM1_Init();

    /* Таймер A: 10 кГц, один выход TA1, 50% duty.
     * PERxR должен быть настроен CubeMX на период 10 кГц.
     * CMP1 должен быть включён и выбран событием Reset для TA1;
     * TA1 Set — от Period event. Для противоположной полярности
     * проверьте настройки Set/Reset в CubeMX.
     */
    uint32_t period = HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].PERxR;
    if (period == 0u)
    {
        PWM_Test_Error_Handler();
    }

    uint32_t compare = (uint32_t)(((uint64_t)period * PWM_DUTY_PERMILLE) / 1000u);
    HRTIM1->sTimerxRegs[HRTIM_TIMERINDEX_TIMER_A].CMP1xR = compare;

    /* Только TA1: никакие сигналы BOOSTXL/силовые разрешения не формируются.
     * BOOSTXL-3PHGANINV физически оставить отключённой.
     */
    if (HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TA1) != HAL_OK)
    {
        PWM_Test_Error_Handler();
    }

    if (HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_TIMER_A) != HAL_OK)
    {
        PWM_Test_Error_Handler();
    }

    while (1)
    {
        HAL_Delay(1000);
    }
}

/* CubeMX-generated functions required in this project:
 *   SystemClock_Config()
 *   MX_GPIO_Init()
 *   MX_HRTIM1_Init()
 * They are normally declared by main.h / gpio.h / hrtim.h.
 */
