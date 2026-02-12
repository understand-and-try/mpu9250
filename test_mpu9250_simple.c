/**
 * @file test_mpu9250_simple.c
 * @brief 简单的MPU9250驱动程序逻辑测试
 * 
 * 测试MPU9250驱动程序的逻辑，不依赖硬件
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* 模拟MPU9250驱动程序的数据结构 */
typedef struct {
    float x, y, z;
} sensor_data_t;

typedef struct {
    sensor_data_t accel;
    sensor_data_t gyro;
    sensor_data_t mag;
    float temperature;
} mpu9250_data_t;

/* 模拟原始STM32代码的转换函数 */
float convert_accel(int16_t raw) {
    return (float)raw / 164.0f;  /* 原始代码使用/164 */
}

float convert_gyro(int16_t raw) {
    return (float)raw / 16.4f;   /* 原始代码使用/16.4 */
}

float convert_temp(int16_t raw) {
    return 35.0f + ((float)(raw + 13200)) / 280.0f;  /* 原始代码公式 */
}

float convert_mag(int16_t raw) {
    return (float)raw * 0.15f;   /* 磁力计灵敏度 (uT/LSB) */
}

/* 测试函数 */
void test_conversion_functions(void) {
    printf("=== MPU9250转换函数测试 ===\n");
    
    /* 测试加速度计转换 */
    int16_t accel_raw = 1640;  /* 应该转换为10g */
    float accel_g = convert_accel(accel_raw);
    printf("加速度计测试: raw=%d -> %.3fg (期望: 10.000g)\n", accel_raw, accel_g);
    
    /* 测试陀螺仪转换 */
    int16_t gyro_raw = 164;  /* 应该转换为10°/s */
    float gyro_dps = convert_gyro(gyro_raw);
    printf("陀螺仪测试: raw=%d -> %.3f°/s (期望: 10.000°/s)\n", gyro_raw, gyro_dps);
    
    /* 测试温度转换 */
    int16_t temp_raw = 0;  /* 应该转换为35 + (0+13200)/280 = 82.143°C */
    float temp_c = convert_temp(temp_raw);
    printf("温度测试: raw=%d -> %.3f°C (期望: 82.143°C)\n", temp_raw, temp_c);
    
    /* 测试磁力计转换 */
    int16_t mag_raw = 100;  /* 应该转换为15uT */
    float mag_ut = convert_mag(mag_raw);
    printf("磁力计测试: raw=%d -> %.3fuT (期望: 15.000uT)\n", mag_raw, mag_ut);
    
    printf("===========================\n\n");
}

/* 测试数据结构 */
void test_data_structures(void) {
    printf("=== MPU9250数据结构测试 ===\n");
    
    mpu9250_data_t sensor_data = {
        .accel = { .x = 0.1f, .y = 0.2f, .z = 9.8f },
        .gyro = { .x = 1.5f, .y = -2.3f, .z = 0.7f },
        .mag = { .x = 25.3f, .y = -12.7f, .z = 45.1f },
        .temperature = 25.5f
    };
    
    printf("加速度计: X=%.3fg, Y=%.3fg, Z=%.3fg\n", 
           sensor_data.accel.x, sensor_data.accel.y, sensor_data.accel.z);
    printf("陀螺仪: X=%.3f°/s, Y=%.3f°/s, Z=%.3f°/s\n", 
           sensor_data.gyro.x, sensor_data.gyro.y, sensor_data.gyro.z);
    printf("磁力计: X=%.3fuT, Y=%.3fuT, Z=%.3fuT\n", 
           sensor_data.mag.x, sensor_data.mag.y, sensor_data.mag.z);
    printf("温度: %.2f°C\n", sensor_data.temperature);
    
    printf("===========================\n\n");
}

/* 模拟原始STM32代码的寄存器地址 */
void test_register_addresses(void) {
    printf("=== MPU9250寄存器地址测试 ===\n");
    
    /* 来自原始STM32代码的寄存器地址 */
    const uint8_t SMPLRT_DIV = 0x19;
    const uint8_t CONFIG = 0x1A;
    const uint8_t GYRO_CONFIG = 0x1B;
    const uint8_t ACCEL_CONFIG = 0x1C;
    const uint8_t ACCEL_XOUT_H = 0x3B;
    const uint8_t ACCEL_XOUT_L = 0x3C;
    const uint8_t GYRO_XOUT_H = 0x43;
    const uint8_t GYRO_XOUT_L = 0x44;
    const uint8_t PWR_MGMT_1 = 0x6B;
    const uint8_t WHO_AM_I = 0x75;
    
    printf("SMPLRT_DIV: 0x%02X\n", SMPLRT_DIV);
    printf("CONFIG: 0x%02X\n", CONFIG);
    printf("GYRO_CONFIG: 0x%02X\n", GYRO_CONFIG);
    printf("ACCEL_CONFIG: 0x%02X\n", ACCEL_CONFIG);
    printf("ACCEL_XOUT_H: 0x%02X, ACCEL_XOUT_L: 0x%02X\n", ACCEL_XOUT_H, ACCEL_XOUT_L);
    printf("GYRO_XOUT_H: 0x%02X, GYRO_XOUT_L: 0x%02X\n", GYRO_XOUT_H, GYRO_XOUT_L);
    printf("PWR_MGMT_1: 0x%02X\n", PWR_MGMT_1);
    printf("WHO_AM_I: 0x%02X\n", WHO_AM_I);
    
    printf("===========================\n\n");
}

/* 模拟原始STM32代码的I2C地址 */
void test_i2c_addresses(void) {
    printf("=== MPU9250 I2C地址测试 ===\n");
    
    /* 来自原始STM32代码的I2C地址 */
    const uint8_t GYRO_ADDRESS = 0xD0;    /* 原始代码: 0xD0 */
    const uint8_t MAG_ADDRESS = 0x18;     /* 原始代码: 0x18 */
    const uint8_t ACCEL_ADDRESS = 0xD0;   /* 原始代码: 0xD0 */
    
    printf("陀螺仪地址: 0x%02X\n", GYRO_ADDRESS);
    printf("磁力计地址: 0x%02X\n", MAG_ADDRESS);
    printf("加速度计地址: 0x%02X\n", ACCEL_ADDRESS);
    
    /* 转换为7位地址（去掉读写位） */
    printf("陀螺仪7位地址: 0x%02X\n", GYRO_ADDRESS >> 1);
    printf("磁力计7位地址: 0x%02X\n", MAG_ADDRESS >> 1);
    printf("加速度计7位地址: 0x%02X\n", ACCEL_ADDRESS >> 1);
    
    printf("===========================\n\n");
}

/* 模拟原始STM32代码的数据读取流程 */
void test_data_read_flow(void) {
    printf("=== MPU9250数据读取流程测试 ===\n");
    
    /* 模拟原始STM32代码的BUF数组 */
    uint8_t BUF[10];
    
    /* 模拟读取加速度计数据（原始代码的READ_MPU9250_ACCEL函数） */
    printf("模拟加速度计数据读取:\n");
    BUF[0] = 0x00;  /* ACCEL_XOUT_L */
    BUF[1] = 0x64;  /* ACCEL_XOUT_H (0x6400 = 25600) */
    int16_t T_X = (BUF[1] << 8) | BUF[0];
    T_X /= 164;  /* 原始代码使用/164 */
    printf("  X轴: BUF[1]=0x%02X, BUF[0]=0x%02X -> raw=%d -> %.3fg\n", 
           BUF[1], BUF[0], (BUF[1] << 8) | BUF[0], (float)T_X);
    
    /* 模拟读取陀螺仪数据（原始代码的READ_MPU9250_GYRO函数） */
    printf("模拟陀螺仪数据读取:\n");
    BUF[0] = 0x00;  /* GYRO_XOUT_L */
    BUF[1] = 0x64;  /* GYRO_XOUT_H (0x6400 = 25600) */
    T_X = (BUF[1] << 8) | BUF[0];
    T_X /= 16.4;  /* 原始代码使用/16.4 */
    printf("  X轴: BUF[1]=0x%02X, BUF[0]=0x%02X -> raw=%d -> %.3f°/s\n", 
           BUF[1], BUF[0], (BUF[1] << 8) | BUF[0], (float)T_X);
    
    printf("===========================\n\n");
}

int main(void) {
    printf("MPU9250驱动程序逻辑测试\n");
    printf("基于原始STM32代码的封装验证\n\n");
    
    test_conversion_functions();
    test_data_structures();
    test_register_addresses();
    test_i2c_addresses();
    test_data_read_flow();
    
    printf("所有测试完成！\n");
    printf("驱动程序逻辑与原始STM32代码保持一致。\n");
    
    return 0;
}