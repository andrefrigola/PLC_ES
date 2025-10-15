/* Blink Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip.h"
#include "sdkconfig.h"
#include "Config.h"
#include "E_Timer.h"

static const char *TAG = "PLC";

/* Use project configuration menu (idf.py menuconfig) to choose the GPIO to blink,
   or you can edit the following line and set a number here.
*/
#define BLINK_GPIO CONFIG_BLINK_GPIO

static led_strip_handle_t led_strip;

static uint8_t ledb1;
static uint8_t ct_status = 0;

void    Config_IO( void )
{
    gpio_config_t   io_cfg;

    io_cfg.pin_bit_mask =   PMASK_LED1  | PMASK_LED2 | PMASK_SD1 | PMASK_SD2 | PMASK_SD3 | PMASK_SD4 | PMASK_WDG;
    io_cfg.mode         =   GPIO_MODE_OUTPUT;
    io_cfg.pull_up_en   =   GPIO_PULLUP_DISABLE;
    io_cfg.pull_down_en =   GPIO_PULLDOWN_DISABLE;
    io_cfg.intr_type    =   GPIO_INTR_DISABLE;
    gpio_config(&io_cfg);
    gpio_set_level(io_cfg.pin_bit_mask,0);  // zera todas as saidas

    io_cfg.pin_bit_mask =   PMASK_ENAB  | PMASK_INP1  | PMASK_INP2 | PMASK_INP3 | PMASK_INP4 | PMASK_INP5 | PMASK_INP6;
    io_cfg.mode         =   GPIO_MODE_INPUT;
    io_cfg.pull_up_en   =   GPIO_PULLUP_DISABLE;
    io_cfg.pull_down_en =   GPIO_PULLDOWN_ENABLE;
    io_cfg.intr_type    =   GPIO_INTR_DISABLE;
    gpio_config(&io_cfg);

    io_cfg.pin_bit_mask =   PMASK_TECU | PMASK_TECS;
    io_cfg.mode         =   GPIO_MODE_INPUT;
    io_cfg.pull_up_en   =   GPIO_PULLUP_ENABLE;
    io_cfg.pull_down_en =   GPIO_PULLDOWN_DISABLE;
    io_cfg.intr_type    =   GPIO_INTR_DISABLE;
    gpio_config(&io_cfg);
 
    led_strip_config_t strip_config = {
        .strip_gpio_num = BLINK_GPIO,
        .max_leds = 1, // at least one LED on board
    };

    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000, // 10MHz
        .flags.with_dma = false,
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));

    /* Set all LED off to clear all pixels */
    led_strip_clear(led_strip);
}

static void blink_led(void)
{
    /* If the addressable LED is enabled */
    if (ledb1>0) {     // acende 1=Red, 2=Green, 3=Blue, 4=ciano, 5=Yellow, 6=Violet, 7=White
        /* Set the LED pixel using RGB from 0 (0%) to 255 (100%) for each color */
        led_strip_set_pixel(led_strip, 0, def_cred[ledb1], def_cgrn[ledb1], def_cblu[ledb1]);
        /* Refresh the strip to send data */
        led_strip_refresh(led_strip);
    } else {
        /* Set all LED off to clear all pixels */
        led_strip_clear(led_strip);
    }
}

void app_main(void)
{

    ESP_LOGI(TAG, "configuring IOs");
    /* Configure the peripheral according to the LED type */
    Config_IO();
    ledb1 = 0;

    ESP_LOGI(TAG, "configuring timer");
    e_tmr1_config();

// INICIANDO A PLACA
    tmr32_0 = 150;                          /*  espera 1.50 segundos    */

    while(ct_status<6)    {
        switch(ct_status)   {
            case    1:  gpio_set_level(OUT_SD1,1);
                        ledb1 = dRed;
                        break;
            case    2:  gpio_set_level(OUT_SD1,0);
                        gpio_set_level(OUT_SD2,1);
                        ledb1 = dBlu;
                        break;
            case    3:  gpio_set_level(OUT_SD2,0);
                        gpio_set_level(OUT_SD3,1);
                        ledb1 = dGre;
                        break;
            case    4:  gpio_set_level(OUT_SD3,0);
                        gpio_set_level(OUT_SD4,1);
                        ledb1 = dYel;
                        break;
            case    5:  gpio_set_level(OUT_SD3,0);
                        gpio_set_level(OUT_SD4,0);
                        ledb1 = dWhi;
                        break;
        }
        blink_led();
        if(!tmr32_0)    {
            tmr32_0=10;
            ++ct_status;
        }
    }

    ledb1 = 0;
    blink_led();
    ct_status = entradas;
    while (1) {
        /* verifica enable  */
        if(gpio_get_level(INP_DIG_EN)==0)   enabled=false;
        else                                enabled=true;
        /* Toggle the LED state */
        if(!tmr32_1)    {
            tmr32_1=100;            // 1.0 segundo
        }
        if(ct_status != entradas)   {
            ct_status = entradas;
            ESP_LOGI(TAG, "Digital Inputs 0x%x", entradas);
            if(entradas==0xc0)  {
                if(++plc_st>3)  plc_st=0;
            }
        }
    }
}

// COLOCO OS INCLUDES AQUI PARA PODER COMPARTILHAR AS VARIAVEIS EM TODOS OS ARQUIVOS .C
#include "E_Timer.c"
