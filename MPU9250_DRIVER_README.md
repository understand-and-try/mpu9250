# MPU9250 驱动程序封装说明

## 概述

基于原始的STM32 MPU9250测试代码，我们创建了一个封装良好的MPU9250驱动程序，提供清晰的API接口和完整的数据结构定义。该驱动程序专为ESP32平台设计，使用ESP-IDF的I2C主设备驱动。

## 主要修改

### 1. 创建了模块化的驱动程序结构

- **mpu9250.h**: 头文件，包含所有公共API、数据结构和枚举定义
- **mpu9250.c**: 实现文件，包含所有驱动函数的实现
- **i2c_basic_example_main.c**: 更新了主程序，使用新的MPU9250驱动程序

### 2. 清晰的API接口

驱动程序提供了以下主要函数：

```c
/* 初始化函数 */
esp_err_t mpu9250_init(i2c_master_bus_handle_t bus_handle, 
                       const mpu9250_config_t *config, 
                       mpu9250_handle_t *handle);

/* 数据读取函数 */
esp_err_t mpu9250_read_all(mpu9250_handle_t *handle, mpu9250_data_t *data);
esp_err_t mpu9250_read_accelerometer(mpu9250_handle_t *handle, sensor_data_t *accel);
esp_err_t mpu9250_read_gyroscope(mpu9250_handle_t *handle, sensor_data_t *gyro);
esp_err_t mpu9250_read_magnetometer(mpu9250_handle_t *handle, sensor_data_t *mag);
esp_err_t mpu9250_read_temperature(mpu9250_handle_t *handle, float *temperature);

/* 工具函数 */
esp_err_t mpu9250_read_who_am_i(mpu9250_handle_t *handle, uint8_t *who_am_i);
mpu9250_config_t mpu9250_get_default_config(void);
void mpu9250_print_data(const mpu9250_data_t *data);
```

### 3. 完整的数据结构

```c
/* 传感器数据 */
typedef struct {
    float x, y, z;
} sensor_data_t;

/* MPU9250完整数据 */
typedef struct {
    sensor_data_t accel;  /* 加速度 (g) */
    sensor_data_t gyro;   /* 陀螺仪 (deg/s) */
    sensor_data_t mag;    /* 磁力计 (uT) */
    float temperature;    /* 温度 (°C) */
} mpu9250_data_t;

/* 设备配置 */
typedef struct {
    uint8_t sample_rate_div;     /* 采样率分频器 */
    uint8_t dlpf_config;         /* 数字低通滤波器配置 */
    uint8_t gyro_full_scale;     /* 陀螺仪满量程范围 */
    uint8_t accel_full_scale;    /* 加速度计满量程范围 */
} mpu9250_config_t;

/* 设备句柄 */
typedef struct {
    i2c_master_dev_handle_t gyro_accel_handle;
    i2c_master_dev_handle_t mag_handle;
    mpu9250_config_t config;
} mpu9250_handle_t;
```

### 4. 基于原始STM32代码的算法

驱动程序保留了原始STM32代码的核心算法：

- **加速度计转换**: `原始值 / 164.0` (2g范围)
- **陀螺仪转换**: `原始值 / 16.4` (2000dps范围)
- **温度转换**: `35.0 + (原始值 + 13200) / 280.0`
- **磁力计转换**: `原始值 * 0.15` (uT/LSB，需要校准)

### 5. 寄存器地址定义

驱动程序包含了完整的MPU9250寄存器地址定义，与原始代码保持一致：

```c
MPU9250_REG_SMPLRT_DIV      = 0x19  /* 陀螺仪采样率 */
MPU9250_REG_CONFIG          = 0x1A  /* 低通滤波频率 */
MPU9250_REG_GYRO_CONFIG     = 0x1B  /* 陀螺仪自检及测量范围 */
MPU9250_REG_ACCEL_CONFIG    = 0x1C  /* 加速度计自检、测量范围 */
MPU9250_REG_PWR_MGMT_1      = 0x6B  /* 电源管理 */
MPU9250_REG_WHO_AM_I        = 0x75  /* 设备ID寄存器 */
/* ... 以及其他数据寄存器 */
```

## 使用示例

### 基本使用

```c
#include "mpu9250.h"

void example_task(void *arg)
{
    mpu9250_handle_t mpu9250;
    mpu9250_data_t sensor_data;
    
    /* 初始化MPU9250（使用默认配置） */
    esp_err_t ret = mpu9250_init(bus_handle, NULL, &mpu9250);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "初始化失败");
        return;
    }
    
    /* 读取所有传感器数据 */
    ret = mpu9250_read_all(&mpu9250, &sensor_data);
    if (ret == ESP_OK) {
        /* 打印数据 */
        mpu9250_print_data(&sensor_data);
    }
    
    /* 清理资源 */
    mpu9250_deinit(&mpu9250);
}
```

### 自定义配置

```c
/* 获取默认配置 */
mpu9250_config_t config = mpu9250_get_default_config();

/* 修改配置 */
config.sample_rate_div = 0x04;  /* 更高的采样率 */
config.dlpf_config = 0x01;      /* 不同的低通滤波器设置 */

/* 使用自定义配置初始化 */
mpu9250_init(bus_handle, &config, &mpu9250);
```

## 与原始STM32代码的对比

### 改进之处

1. **模块化设计**: 将MPU9250功能封装为独立的驱动程序
2. **清晰的API**: 函数名明确表示其功能，参数和返回值类型清晰
3. **错误处理**: 使用ESP-IDF的错误处理机制
4. **资源管理**: 自动管理I2C设备句柄和内存
5. **类型安全**: 使用枚举和结构体代替宏定义
6. **文档完善**: 每个函数都有详细的文档注释

### 保留的原始功能

1. **寄存器配置**: 使用与原始代码相同的寄存器值
2. **数据转换算法**: 保持相同的缩放因子和转换公式
3. **初始化序列**: 相同的设备初始化步骤
4. **旁路模式**: 相同的磁力计访问方法

## 文件列表

- `main/mpu9250.h` - MPU9250驱动程序头文件
- `main/mpu9250.c` - MPU9250驱动程序实现
- `main/i2c_basic_example_main.c` - 更新后的示例程序
- `main/CMakeLists.txt` - 已更新包含mpu9250.c
- `test_mpu9250.c` - 驱动程序逻辑测试程序（可选）

## 编译说明

项目已配置为自动编译MPU9250驱动程序。确保`main/CMakeLists.txt`包含以下内容：

```cmake
idf_component_register(SRCS "mpu9250.c" "i2c_basic_example_main.c"
                       INCLUDE_DIRS ".")
```

## 注意事项

1. **磁力计校准**: 磁力计的灵敏度系数(0.15 uT/LSB)可能需要根据实际设备进行校准
2. **I2C配置**: 确保I2C总线的GPIO引脚和频率配置正确
3. **电源管理**: 驱动程序会自动唤醒MPU9250并配置为正常工作模式
4. **实时性**: 对于高采样率应用，可能需要调整FreeRTOS任务优先级

## 扩展建议

1. **添加校准功能**: 实现自动或手动的传感器校准
2. **支持更多配置**: 添加更多MPU9250配置选项
3. **数据滤波**: 添加软件滤波算法
4. **FIFO支持**: 利用MPU9250的FIFO功能提高数据读取效率
5. **中断支持**: 添加基于中断的数据读取模式

这个封装良好的驱动程序使得MPU9250的使用更加简单和可靠，同时保持了与原始STM32代码的兼容性。