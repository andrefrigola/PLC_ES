/************************************************/
/* define ios da placa PLC01					*/
/************************************************/

#pragma once

#include <stdio.h>

#ifndef PCPIHMESP
#define PCPIHMESP

#define OUT_LED1      13
#define OUT_LED2      14

#define OUT_WDCL      48

#define OUT_SD1       35
#define OUT_SD2       36
#define OUT_SD3       37
#define OUT_SD4       38

#define	OUT_LEDSTR		48

#define PMASK_LED1  (1ULL<<OUT_LED1)
#define PMASK_LED2  (1ULL<<OUT_LED2)
#define PMASK_SD1   (1ULL<<OUT_SD1)
#define PMASK_SD2   (1ULL<<OUT_SD2)
#define PMASK_SD3   (1ULL<<OUT_SD3)
#define PMASK_SD4   (1ULL<<OUT_SD4)
#define PMASK_WDG   (1ULL<<OUT_WDCL)

#define INP_DIG_EN     2
#define INP_DIG_E1     5
#define INP_DIG_E2     6
#define INP_DIG_E3     7
#define INP_DIG_E4     8
#define INP_DIG_E5     9
#define INP_DIG_E6    10
#define INP_TEC_S     20
#define INP_TEC_U     21

#define PMASK_ENAB  (1ULL<<INP_DIG_EN)
#define PMASK_INP1  (1ULL<<INP_DIG_E1)
#define PMASK_INP2  (1ULL<<INP_DIG_E2)
#define PMASK_INP3  (1ULL<<INP_DIG_E3)
#define PMASK_INP4  (1ULL<<INP_DIG_E4)
#define PMASK_INP5  (1ULL<<INP_DIG_E5)
#define PMASK_INP6  (1ULL<<INP_DIG_E6)
#define PMASK_TECS  (1ULL<<INP_TEC_S)
#define PMASK_TECU  (1ULL<<INP_TEC_U)

unsigned long  *pclock = (unsigned long *)0x50001000;

				//     blk red gre blu cia yel vio white
uint8_t	def_cred[8] = {  0, 16,  0,  0,  0, 16, 16, 16  };
uint8_t	def_cgrn[8] = {  0,  0, 16,  0, 16, 16,  0, 16  };
uint8_t	def_cblu[8] = {  0,  0,  0, 16, 16,  0, 16, 16  };

#define	dBla	0
#define	dRed	1
#define	dGre	2
#define	dBlu	3
#define	dCia	4
#define	dYel	5
#define	dVio	6
#define	dWhi	7

char	st_led[8][5]= { " off", " RED", "GREE", "BLUE", "CIAN", "YELL", "VIOL", "WHIT" };
bool	enabled;

uint8_t	plc_st;
bool	led_st;

#endif  /*  #ifndef PCPIHMESP   */
