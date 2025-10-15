/* ================================================ */
/*  EGA ENGENHARIA E AUTOMACAO LTDA                 */
/*  EGA_Timer : cria timer com 2.5mSec              */
/* ================================================ */

#include "driver/gpio.h"
#include "esp_timer.h"
//#include    "rtc.h"

#include "Config.h"
#include "E_Timer.h"

#ifndef E_Timerc
#define E_Timerc

/* ---------------------------- */
/*  rotina timer de 0.025 sec   */
/* ---------------------------- */
void e_tmr1_cb(void * arg)
{

    le_entr();                                                  /* le entradas com 2.5mS    */

    if(++ctt<4) return;                                         /* contador de centesimos*/
    ctt=0;

//    if(tmr_beep)    {                                           /* tempo beep ligado    */
//        --tmr_beep;                                             /* conta tempo beep     */
//    }

    if(++ct_dec>=10) {                                          /* contagem de Decimos  */
        ct_dec=0;                                               /* zera contador decimos*/
        switch(plc_st)  {
            case    0:  /* não habilitado   */
                if(++ck_dec>7)  {
                    ck_dec=0;
                    led_st=!led_st;
                    gpio_set_level(OUT_LED2,led_st);            /* aciona led 2 red      */
                    gpio_set_level(OUT_LED1,false);             /* desliga led 2 grenn   */
                }
                break;
            case    1:  /* habilitado sem prog   */
                if(++ck_dec>7)  {
                    ck_dec=0;
                    led_st=!led_st;
                    gpio_set_level(OUT_LED2,false);             /* desliga led 2 red     */
                    gpio_set_level(OUT_LED1,led_st);            /* pisca led 2 grenn     */
                }
                break;
            case    2:  /* habilitado com prog   */
//                if(++ck_dec>1)  {
                    ck_dec=0;
                    led_st=!led_st;
                    gpio_set_level(OUT_LED2,false);             /* desliga led 2 red     */
                    gpio_set_level(OUT_LED1,led_st);            /* pisca led 2 grenn     */
//                }
                break;
            default:
                if(++ck_dec>=10)  {
                    ck_dec=0;
                    led_st=!led_st;
                    gpio_set_level(OUT_LED2,led_st);            /* aciona led 2 red      */
                    gpio_set_level(OUT_LED1,false);             /* desliga led 2 grenn   */
                }
                break;
        }
    }

    if(++ct_sec>=100) {                                         /* contagem Segundos    */
        ct_sec=0;                                               /* zera contador seg.   */
        (*pclock)++;                                            /* incr. relogio pclock */
    }

    if(tmr32_0>0)   --tmr32_0;                                  /* timer generico 0     */
    if(tmr32_1>0)   --tmr32_1;                                  /* timer generico 1     */
//    if(ct_pool>0)   --ct_pool;                                  /* tempo varredura prg  */
//    if(time_clk>0)  --time_clk;                                 /* tempo le Relogio     */
    if(time_pisca>0)  --time_pisca;                             /* conta tempo fpisca   */
    else{
        time_pisca=50;                                          /* carrega Tmr .5 Seg   */
        fpisca=!fpisca;                                         /* troca estado fpisca  */
    }

}

/* ---------------------------- */
/*  configura timer de 0.01 sec */
/* ---------------------------- */
//esp_err_t e_tmr1_config( void )
void e_tmr1_config( void )
{
    const esp_timer_create_args_t e_timer_args = {
            .callback = &e_tmr1_cb,
            /* name is optional, but may help identify the timer when debugging */
            .name = "e_tmr1"
    };

    esp_timer_handle_t e_timer;
    esp_timer_create(&e_timer_args, &e_timer);          /* create timer 0.01 seg    */

    /* Start the timers */
    esp_timer_start_periodic(e_timer, 2500);              /* start timer 0.0025 seg   */

}

void le_entr( void )
{
    uint8_t rin=0;

    if(gpio_get_level(INP_DIG_E1))  rin|=0x01;
    if(gpio_get_level(INP_DIG_E2))  rin|=0x02;
    if(gpio_get_level(INP_DIG_E3))  rin|=0x04;
    if(gpio_get_level(INP_DIG_E4))  rin|=0x08;
    if(gpio_get_level(INP_DIG_E5))  rin|=0x10;
    if(gpio_get_level(INP_DIG_E6))  rin|=0x20;
    if(!gpio_get_level(INP_TEC_S))  rin|=0x40;
    if(!gpio_get_level(INP_TEC_U))  rin|=0x80;
    entradas= rin;
}

#endif  /*  #ifndef EGA_Timerc  */
