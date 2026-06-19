/**
 * @file LevelSensor.c
 * @brief Implementação da lógica de aquisição e cálculo de nível.
 */

#include "LevelSensor.h"

/**
 * @brief Struct estática privada ao módulo.
 */
typedef struct {
    uint32_t accumulator;
    uint8_t sampleCount;
} LevelSensor_t;

static LevelSensor_t levelSensor;

void LevelSensor_Init(void) {
    levelSensor.accumulator = 0;
    levelSensor.sampleCount = 0;
}

void LevelSensor_NewSample(uint16_t rawValue) {
    levelSensor.accumulator += rawValue;
    levelSensor.sampleCount++;
}

bool LevelSensor_IsReady(void) {
    return (levelSensor.sampleCount >= dLEVEL_SENSOR_NUMBER);
}

/**
 * @brief Função estática interna para calcular a média bruta.
 * @return Média dos valores acumulados.
 */
static float LevelSensor_GetAverageRaw(void) {
    if (levelSensor.sampleCount == 0) {
        return 0.0f;
    }
    return (float)levelSensor.accumulator / levelSensor.sampleCount;
}

float LevelSensor_GetVoltage(void) {
    float mediaRaw = LevelSensor_GetAverageRaw();
    return (3.3f * mediaRaw) / dLEVEL_SENSOR_ADC_MAX;
}

float LevelSensor_GetPercentage(void) {
    float mediaRaw = LevelSensor_GetAverageRaw();
    return (mediaRaw * 100.0f) / dLEVEL_SENSOR_ADC_MAX;
}
