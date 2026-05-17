#include "mpu6050.h"

#include <hardware/i2c.h>
#include <hardware/gpio.h>
#include <pico/stdlib.h>
#include <math.h>
#include <string.h>

static Mpu6050Data g_data;

static GameSpeed g_speed  = GAME_SPEED_NORMAL;
static bool      g_armed  = true; 

//trimite 2 biti adresa + valoare
static void i2c_write_reg(uint8_t reg, uint8_t val) {
    uint8_t buf[2] = { reg, val };
    i2c_write_blocking(MPU6050_I2C_PORT, MPU6050_ADDR, buf, 2, false);
}

// citeste mai multe registre consecutiv
static void i2c_read_regs(uint8_t reg, uint8_t *dst, size_t len) {
    i2c_write_blocking(MPU6050_I2C_PORT, MPU6050_ADDR, &reg, 1, true);
    i2c_read_blocking(MPU6050_I2C_PORT, MPU6050_ADDR, dst, len, false);
}


static MpuMotionState classify(int16_t ax, int16_t ay, int16_t az) {
    float mag = sqrtf((float)ax * ax + (float)ay * ay + (float)az * az);

    if (mag > (float)MPU_IMPACT_THRESHOLD) {
        return MPU_STATE_IMPACT;
    }

    float deviation = fabsf(mag - 16384.0f);
    if (deviation < (float)MPU_FLAT_THRESHOLD) {
        return MPU_STATE_FLAT;
    }
    return MPU_STATE_TILTED;
}

static void update_speed(int16_t ay) {
    bool forward  = (ay >  (int16_t)MPU_TILT_THRESHOLD);
    bool backward = (ay < -(int16_t)MPU_TILT_THRESHOLD);
    bool in_zone  = (ay > -(int16_t)MPU_TILT_DEADZONE && ay < (int16_t)MPU_TILT_DEADZONE);

    if (in_zone) {
        g_armed = true;
    }

    if (!g_armed) {
        return;
    }

    if (forward) {
        if (g_speed == GAME_SPEED_NORMAL) {
            g_speed = GAME_SPEED_FAST;
        } else {
            g_speed = GAME_SPEED_NORMAL;
        }
        g_armed = false; 
    } else if (backward) {
        if (g_speed == GAME_SPEED_NORMAL) {
            g_speed = GAME_SPEED_SLOW;
        } else {
            g_speed = GAME_SPEED_NORMAL;
        }
        g_armed = false;
    }
}

//ISR pentru intrerupere 
static void mpu6050_isr(uint gpio, uint32_t events) {
    if (gpio == MPU6050_INT_PIN) {
        mpu6050_read_sample();
    }
}

bool mpu6050_init(void) {
    i2c_init(MPU6050_I2C_PORT, MPU6050_I2C_BAUD);
    gpio_set_function(MPU6050_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(MPU6050_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(MPU6050_SDA_PIN);
    gpio_pull_up(MPU6050_SCL_PIN);

    sleep_ms(100);

    i2c_write_reg(REG_PWR_MGMT_1, 0x00);
    sleep_ms(100);

    uint8_t who = 0;
    i2c_read_regs(REG_WHO_AM_I, &who, 1);
    if (who != MPU6050_WHOAMI_VAL) {
        return false;
    }

    i2c_write_reg(REG_SMPLRT_DIV,    0x07); //125hz
    i2c_write_reg(REG_CONFIG,        0x03); //44hz
    i2c_write_reg(REG_GYRO_CONFIG,   0x00);
    i2c_write_reg(REG_ACCEL_CONFIG,  0x00);
    i2c_write_reg(REG_INT_ENABLE,    0x01);

    g_data.data_ready = false;
    g_speed           = GAME_SPEED_NORMAL;
    g_armed           = true;

    gpio_init(MPU6050_INT_PIN);
    gpio_set_dir(MPU6050_INT_PIN, GPIO_IN);
    gpio_pull_down(MPU6050_INT_PIN);
    gpio_set_irq_enabled_with_callback(
        MPU6050_INT_PIN,
        GPIO_IRQ_EDGE_RISE,
        true,
        &mpu6050_isr
    );

    return true;
}

//citeste datele senzorului si actualizeaza starea
void mpu6050_read_sample(void) {
    uint8_t raw[14];
    i2c_read_regs(REG_ACCEL_XOUT_H, raw, 14);

    g_data.accel_x  = (int16_t)((raw[0]  << 8) | raw[1]);
    g_data.accel_y  = (int16_t)((raw[2]  << 8) | raw[3]);
    g_data.accel_z  = (int16_t)((raw[4]  << 8) | raw[5]);
    g_data.temp_raw = (int16_t)((raw[6]  << 8) | raw[7]);
    g_data.gyro_x   = (int16_t)((raw[8]  << 8) | raw[9]);
    g_data.gyro_y   = (int16_t)((raw[10] << 8) | raw[11]);
    g_data.gyro_z   = (int16_t)((raw[12] << 8) | raw[13]);

    g_data.state      = classify(g_data.accel_x, g_data.accel_y, g_data.accel_z);
    g_data.data_ready = true;

    update_speed(g_data.accel_y);
}

bool mpu6050_get_data(Mpu6050Data *out) {
    if (!g_data.data_ready) {
        return false;
    }
    uint32_t save = save_and_disable_interrupts();
    memcpy(out, (const void *)&g_data, sizeof(Mpu6050Data));
    g_data.data_ready = false;
    restore_interrupts(save);
    return true;
}

MpuMotionState mpu6050_get_state(void) {
    return g_data.state;
}

//accelx -> accely -> accelz -> temp -> gyrox -> gyroy -> gyroz
//bus de 14 biti, temperatura pusa pentru a avea toti cei 14 biti consecutivi
//temperatura pusa pentru a avea toti cei 14 biti consecutivi
//nefolosita
float mpu6050_temp_celsius(int16_t raw) {
    return (float)raw / 340.0f + 36.53f;
}

GameSpeed mpu6050_get_speed(void) {
    return g_speed;
}
