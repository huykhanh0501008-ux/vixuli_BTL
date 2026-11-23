#include "dht20.h"

#define DHT20_TIMEOUT_MS  20
#define DHT20_MAX_ERR     3

static I2C_HandleTypeDef *dht_i2c = NULL;
static float   temperature = 0.0f;
static float   humidity    = 0.0f;
static uint8_t state       = 0;
static uint8_t valid       = 0;
static uint8_t err_cnt     = 0;


static uint8_t dht20_crc8(const uint8_t *d, uint8_t len) {
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= d[i];
        for (uint8_t b = 0; b < 8; b++)
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
    }
    return crc;
}

static void dht20_error(void) {
    if (err_cnt < DHT20_MAX_ERR) err_cnt++;
    if (err_cnt >= DHT20_MAX_ERR) valid = 0;
}

static uint8_t dht20_read_status(void) {
    uint8_t cmd = 0x71, st = 0xFF;
    HAL_I2C_Master_Transmit(dht_i2c, DHT20_I2C_ADDR, &cmd, 1, DHT20_TIMEOUT_MS);
    HAL_I2C_Master_Receive (dht_i2c, DHT20_I2C_ADDR, &st,  1, DHT20_TIMEOUT_MS);
    return st;
}


static void dht20_reset_register(uint8_t reg) {
    uint8_t buf[3] = { reg, 0x00, 0x00 };
    HAL_I2C_Master_Transmit(dht_i2c, DHT20_I2C_ADDR, buf, 3, DHT20_TIMEOUT_MS);
    HAL_Delay(5);
    HAL_I2C_Master_Receive(dht_i2c, DHT20_I2C_ADDR, buf, 3, DHT20_TIMEOUT_MS);
    HAL_Delay(10);
    uint8_t w[3] = { (uint8_t)(0xB0 | reg), buf[1], buf[2] };
    HAL_I2C_Master_Transmit(dht_i2c, DHT20_I2C_ADDR, w, 3, DHT20_TIMEOUT_MS);
}

void dht20_init(I2C_HandleTypeDef *hi2c) {
    dht_i2c = hi2c;
    state   = 0;
    valid   = 0;
    err_cnt = 0;

    HAL_Delay(100);
    if ((dht20_read_status() & 0x18) != 0x18) {
        dht20_reset_register(0x1B);
        dht20_reset_register(0x1C);
        dht20_reset_register(0x1E);
        HAL_Delay(10);
    }
}

void dht20_task_update(void) {
    if (dht_i2c == NULL) return;

    if (state == 0) {
        uint8_t cmd[3] = {0xAC, 0x33, 0x00};
        if (HAL_I2C_Master_Transmit(dht_i2c, DHT20_I2C_ADDR, cmd, 3, DHT20_TIMEOUT_MS) == HAL_OK) {
            state = 1;
        } else {
            dht20_error();
        }
    } else {
        uint8_t raw[7] = {0};
        state = 0;

        if (HAL_I2C_Master_Receive(dht_i2c, DHT20_I2C_ADDR, raw, 7, DHT20_TIMEOUT_MS) != HAL_OK) {
            dht20_error();
            return;
        }
        if ((raw[0] & 0x80) != 0) {
            dht20_error();
            return;
        }
        if (dht20_crc8(raw, 6) != raw[6]) {
            dht20_error();
            return;
        }

        uint32_t raw_humi = ((uint32_t)raw[1] << 12) |
                            ((uint32_t)raw[2] << 4)  |
                            ((uint32_t)raw[3] >> 4);
        uint32_t raw_temp = (((uint32_t)raw[3] & 0x0F) << 16) |
                            ((uint32_t)raw[4] << 8)           |
                            ((uint32_t)raw[5]);

        humidity    = ((float)raw_humi / 1048576.0f) * 100.0f;
        temperature = ((float)raw_temp / 1048576.0f) * 200.0f - 50.0f;
        valid   = 1;
        err_cnt = 0;
    }
}

float   dht20_get_temp(void) { return temperature; }
float   dht20_get_humi(void) { return humidity; }
uint8_t dht20_is_valid(void) { return valid; }
