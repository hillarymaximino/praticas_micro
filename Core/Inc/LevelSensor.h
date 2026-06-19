/**
 * @file
 * @brief Regras de negócio e cálculos para o indicador de nível.
 */

#ifndef LEVEL_SENSOR_H
#define LEVEL_SENSOR_H

#include <stdint.h>
#include <stdbool.h>

/* Defines públicos conforme a norma exigida */
#define dLEVEL_SENSOR_NUMBER 20
#define dLEVEL_SENSOR_ADC_MAX 4095

/**
 * @brief Reinicia as variáveis do acumulador do sensor.
 */
void LevelSensor_Init(void);

/**
 * @brief Acumula uma nova amostra.
 * @param rawValue Valor bruto lido do ADC.
 */
void LevelSensor_NewSample(uint16_t rawValue);

/**
 * @brief Verifica se já se obteve o número de amostras definido.
 * @return true se o ciclo estiver completo, false caso contrário.
 */
bool LevelSensor_IsReady(void);

/**
 * @brief Calcula a tensão física com base na média.
 * @return Tensão medida (em Volts).
 */
float LevelSensor_GetVoltage(void);

/**
 * @brief Calcula a percentagem do nível do tanque.
 * @return Nível do tanque (0 a 100%).
 */
float LevelSensor_GetPercentage(void);

#endif /* LEVEL_SENSOR_H */
