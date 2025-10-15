/* ================================================ */
/*  EGA ENGENHARIA E AUTOMACAO LTDA                 */
/*  EGA_Timer : cria timer com 2.5mSec              */
/* ================================================ */

#include <stdio.h>
#include  "stddef.h"
#include "driver/gpio.h"
#include "esp_timer.h"

#ifndef E_Timer
#define E_Timer

/* variaveis de timer */
static uint8_t      ctt,
                    ct_dec,
                    ck_dec,
                    ct_sec,
//                    ct_pool,
                    entradas,           /* imagem das entradas digitais */
                    error_st,           /* estado de erro               */           
//                    saidas,             /* imagem das saidas digitais   */
//                    time_clk,           /* tempo de leitura do Relogio  */
                    time_pisca,         /* Tempo pisca status           */
//                    time_typ,
//                    tmr_beep,           /* timer do beep                */
                    wdgc;
uint32_t    tmr32_0,
            tmr32_1;

bool    fpisca;

/* ---------------------------- */
/*  rotina timer de 0.01 sec    */
/* ---------------------------- */
void e_tmr1_cb(void * arg);

/* ---------------------------- */
/*  configura timer de 0.01 sec */
/* ---------------------------- */
//esp_err_t e_tmr1_config( void );
void e_tmr1_config( void );

/* ---------------------------- */
/*  le entradas digitais        */
/* ---------------------------- */
void le_entr( void );

#endif  /*  #ifndef EGA_Timer  */
