/**
 * @file Bsp.h
 * @brief Interface do Board Support Package para STM32.
 * Lida com o hardware (ADC, Timer, UART).
 */

#ifndef BSP_H
#define BSP_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Estrutura que agrupa as variáveis globais do BSP.
 */
typedef struct {
    volatile bool timerFlag;
} Bsp_t;

extern Bsp_t bsp;

/**
 * @brief Inicializa o BSP e as flags.
 */
void Bsp_Init(void);

/**
 * @brief Inicia a interrupção base do temporizador (TIM6).
 */
void Bsp_StartTimerInterrupt(void);

/**
 * @brief Limpa a flag do temporizador.
 */
void Bsp_ClearTimerFlag(void);

/**
 * @brief Lê o valor do ADC utilizando o método de polling.
 * @return Valor bruto (0 a 4095) lido do ADC.
 */
uint16_t Bsp_ReadAdcPolling(void);

#endif /* BSP_H */
