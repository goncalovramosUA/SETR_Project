#include <errno.h>
#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>
#include "devices.h"

LOG_MODULE_REGISTER(devices, LOG_LEVEL_DBG);

static const struct gpio_dt_spec ped_green  = GPIO_DT_SPEC_GET(LED0_NODE, gpios);
static const struct gpio_dt_spec ped_red    = GPIO_DT_SPEC_GET(LED1_NODE, gpios);
static const struct gpio_dt_spec car_green  = GPIO_DT_SPEC_GET(CAR_GREEN_NODE, gpios);
static const struct gpio_dt_spec car_yellow = GPIO_DT_SPEC_GET(CAR_YELLOW_NODE, gpios);
static const struct gpio_dt_spec car_red    = GPIO_DT_SPEC_GET(CAR_RED_NODE, gpios);

static int setup_singleLed(const struct gpio_dt_spec *led, const char *name){
    if (!gpio_is_ready_dt(led)) {
        LOG_ERR("LED %s nao esta pronto", name);
        return -ENODEV;
    }

    int ret = gpio_pin_configure_dt(led, GPIO_OUTPUT_INACTIVE);
    if (ret != 0) {
        LOG_ERR("Falha ao configurar %s (erro %d)", name, ret);
        return ret;
    }
    return 0;
}

int setup_leds(void){
    int ret;

    ret = setup_singleLed(&ped_green, "ped_green");
    if (ret != 0) return ret;
    
    ret = setup_singleLed(&ped_red, "ped_red");
    if (ret != 0) return ret;

    ret = setup_singleLed(&car_green, "car_green");
    if (ret != 0) return ret;

    ret = setup_singleLed(&car_yellow, "car_yellow");
    if (ret != 0) return ret;

    ret = setup_singleLed(&car_red, "car_red");
    if (ret != 0) return ret;

    LOG_DBG("Traffic Lights' LEDs are ready.");
    return 0;
}

int set_carLeds(int g_value, int y_value, int r_value){
    int ret;

    // Check if input values are correct
    if(g_value < 0 || g_value > 1){
        LOG_ERR("Car green LED value (%d) is invalid", g_value);
        return -EINVAL;
    }

    if(y_value < 0 || y_value > 1){
        LOG_ERR("Car yellow LED value (%d) is invalid", y_value);
        return -EINVAL;
    }
    
    if(r_value < 0 || r_value > 1){
        LOG_ERR("Car red LED value (%d) is invalid", r_value);
        return -EINVAL;
    }

    // Set Car LEDs to value 
    ret = gpio_pin_set_dt(&car_green, g_value);
    if(ret != 0){
        LOG_ERR("Failed to set Car green LED (err %d)", ret);
        return ret;
    }
    ret = gpio_pin_set_dt(&car_yellow, y_value);
    if(ret != 0){
        LOG_ERR("Failed to set Car yellow LED (err %d)", ret);
        return ret;
    }
    ret = gpio_pin_set_dt(&car_red, r_value);
    if(ret != 0){
        LOG_ERR("Failed to set Car red LED (err %d)", ret);
        return ret;
    }

    return 0;
}

int set_pedetrianLeds(int g_value, int r_value){
    int ret;

    // Check if input values are correct
    if(g_value < 0 || g_value > 1){
        LOG_ERR("Car green LED value (%d) is invalid", g_value);
        return -EINVAL;
    }
    
    if(r_value < 0 || r_value > 1){
        LOG_ERR("Car red LED value (%d) is invalid", r_value);
        return -EINVAL;
    }

    // Set Pedestrian LEDs to value 
    ret = gpio_pin_set_dt(&ped_green, g_value);
    if(ret != 0){
        LOG_ERR("Failed to set Pedestrian green LED (err %d)", ret);
        return ret;
    }
    ret = gpio_pin_set_dt(&ped_red, r_value);
    if(ret != 0){
        LOG_ERR("Failed to set Pedestrian red LED (err %d)", ret);
        return ret;
    }

    return 0;
}