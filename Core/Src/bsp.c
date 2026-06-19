/**
 * @file Bsp.c
 * @brief Implementação do Board Support Package.
 */

#include "Bsp.h"
#include "main.h" // Inclui os handles do HAL gerados pelo CubeMX
#include <stdio.h>

/* Importa os handles declarados pelo CubeMX no main.c */
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim6;
extern UART_HandleTypeDef huart3;

Bsp_t bsp = { .timerFlag = false };

void Bsp_Init(void) {
    bsp.timerFlag = false;
}

void Bsp_StartTimerInterrupt(void) {
    /* Inicia o Timer 6 em modo de interrupção */
    HAL_TIM_Base_Start_IT(&htim6);
}

void Bsp_ClearTimerFlag(void) {
    bsp.timerFlag = false;
}

uint16_t Bsp_ReadAdcPolling(void) {
    uint16_t adcValue = 0;

    /* 1. Inicia a conversão */
    HAL_ADC_Start(&hadc1);

    /* 2. Espera pelo fim da conversão (Polling) */
    if (HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK) {
        /* 3. Lê o valor */
        adcValue = HAL_ADC_GetValue(&hadc1);
    }

    /* 4. Para o ADC */
    HAL_ADC_Stop(&hadc1);

    return adcValue;
}

/**
 * @brief Callback da HAL invocada sempre que um temporizador estoura.
 * @param htim Ponteiro para a estrutura do temporizador.
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        /* Apenas levanta a flag. Sem tarefas pesadas na ISR! */
        bsp.timerFlag = true;
    }
}

/**
 * @brief Redireciona o printf para a porta série (USART3).
 */
int _write(int file, char *ptr, int len) {
    HAL_UART_Transmit(&huart3, (uint8_t*)ptr, len, HAL_MAX_DELAY);
    return len;
}
