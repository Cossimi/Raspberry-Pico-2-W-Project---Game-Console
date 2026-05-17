#ifndef TUFFDODGE_MPU6050_H
#define TUFFDODGE_MPU6050_H

#include <stdint.h>
#include <stdbool.h>


#define REG_SMPLRT_DIV   0x19
#define REG_CONFIG       0x1A
#define REG_GYRO_CONFIG  0x1B
#define REG_ACCEL_CONFIG 0x1C
#define REG_INT_ENABLE   0x38
#define REG_INT_STATUS   0x3A
#define REG_ACCEL_XOUT_H 0x3B   
#define REG_PWR_MGMT_1   0x6B
#define REG_WHO_AM_I     0x75

#define MPU6050_WHOAMI_VAL 0x68

#define MPU6050_SDA_PIN     4
#define MPU6050_SCL_PIN     5
#define MPU6050_INT_PIN     6
#define MPU6050_I2C_PORT    i2c0
#define MPU6050_I2C_BAUD    400000  /* 400khz */
#define MPU6050_ADDR        0x68

typedef enum {
    MPU_STATE_FLAT   = 0,
    MPU_STATE_TILTED = 1,
    MPU_STATE_IMPACT = 2
} MpuMotionState;

#define MPU_FLAT_THRESHOLD    2048
#define MPU_IMPACT_THRESHOLD  24576

typedef enum {
    GAME_SPEED_SLOW   = -1,
    GAME_SPEED_NORMAL =  0,
    GAME_SPEED_FAST   =  1
} GameSpeed;

#define MPU_TILT_THRESHOLD  5600   /* arm */
#define MPU_TILT_DEADZONE   2280   /* rearm */

typedef struct {
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
    int16_t temp_raw;

    MpuMotionState state;

    volatile bool data_ready;
} Mpu6050Data;

bool mpu6050_init(void);

void mpu6050_read_sample(void);

bool mpu6050_get_data(Mpu6050Data *out);

MpuMotionState mpu6050_get_state(void);

float mpu6050_temp_celsius(int16_t raw);

GameSpeed mpu6050_get_speed(void);

#endif
