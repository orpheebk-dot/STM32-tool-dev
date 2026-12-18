/*
 * RCC.c
 *
 *  Created on: Dec 4, 2026
 *      Author: rvanl
 */
#include "RCC.h"

/*------RCC_SYSCLOCK_SELECT------*/

/* Cette fonction permet de selectionner la source d'horloge qui alimentera la SYSCLOCK mais
 * attention, cette selection devra se faire uniquement lorsque la source considérée sera
 * activée et paramétrer.
 */
void RCC_SYSCLOCK_SELECT(sysclock_source clock){
	switch(clock){
		case MSI :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_MSI;// MSI selectionnée pour SYSCLOCK
			while((RCC_CFGR & RCC_CFGR_SWS)!= RCC_CFGR_SWS_MSI);
			break;
		case HSI :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_HSI;// HSI selectionnée pour SYSCLOCK
			while((RCC_CFGR & RCC_CFGR_SWS)!= RCC_CFGR_SWS_HSI);
			break;
		case HSE :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_HSE;// HSE selectionnée pour SYSCLOCK
			while((RCC_CFGR & RCC_CFGR_SWS)!= RCC_CFGR_SWS_HSE);
			break;
		case PLL :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL;// PLE selectionnée pour SYSCLCOK
			while((RCC_CFGR & RCC_CFGR_SWS)!= RCC_CFGR_SWS_PLL);
			break;
		default :
			return;
	}
}

/*------RCC_ACTIVATE_CLOCK------*/

/*
 * Cette fonction permet d'activer l'une des différentes sources
 * d'horloge disponibles sur le STM32L152RE.
 *
 * Attention : la PLL nécessite une configuration préalable.
 * Sa source d'entrée (HSI ou HSE, selon la configuration choisie)
 * doit être activée et prête avant l'activation de la PLL.
 */

void RCC_ACTIVATE_CLOCK(sysclock_source clock){
	switch(clock){
		case MSI :
			RCC_CR|=RCC_CR_MSION;
			while(!(RCC_CR&RCC_CR_MSIRDY_Msk));
		break;
		case HSI :
			RCC_CR|=RCC_CR_HSION;
			while(!(RCC_CR&RCC_CR_HSIRDY_Msk));
		break;
		case PLL :
			RCC_CR|=RCC_CR_PLLON;
			while(!(RCC_CR&RCC_CR_PLLRDY_Msk));
		break;
		case HSE :
			RCC_CR|=RCC_CR_HSEON;
			while(!(RCC_CR&RCC_CR_HSERDY_Msk));
		break;

		default :
			return;
	}
}

/*------RCC_RANGE_MSI------*/

/*
 * Cette fonction permet de selectionner la fréquence que fournira la MSI.Pour ce qui
 * de la valeur du paramètre en entrée elle va de 0 à 6 en fonction de la fréquence voulue.
 */

void RCC_RANGE_MSI(uint8_t range){
	switch(range){
		case 0 :
			RCC_ICSCR = (RCC_ICSCR & ~RCC_ICSCR_MSIRANGE)| RCC_ICSCR_MSIRANGE_0;//Selection de la fréquence 65.536 kHz
			break;
		case 1 :
			RCC_ICSCR = (RCC_ICSCR & ~RCC_ICSCR_MSIRANGE)| RCC_ICSCR_MSIRANGE_1;//Selection de la fréquence 131.072 kHz
			break;
		case 2 :
			RCC_ICSCR = (RCC_ICSCR & ~RCC_ICSCR_MSIRANGE)| RCC_ICSCR_MSIRANGE_2;//Selection de la fréquence 262.144 kHz
			break;
		case 3 :
			RCC_ICSCR = (RCC_ICSCR & ~RCC_ICSCR_MSIRANGE)| RCC_ICSCR_MSIRANGE_3;//Selection de la fréquence 524.288 kHz
			break;
		case 4 :
			RCC_ICSCR = (RCC_ICSCR & ~RCC_ICSCR_MSIRANGE)| RCC_ICSCR_MSIRANGE_4;//Selection de la fréquence 1.048 MHz
			break;
		case 5 :
			RCC_ICSCR = (RCC_ICSCR & ~RCC_ICSCR_MSIRANGE)| RCC_ICSCR_MSIRANGE_5;//Selection de la fréquence 2.097 MHz (reset value)
			break;
		case 6 :
			RCC_ICSCR = (RCC_ICSCR & ~RCC_ICSCR_MSIRANGE)| RCC_ICSCR_MSIRANGE_6;//Selection de la fréquence  4.194 MHz
			break;
		default :
			return;
	}
}

/*------RCC_PLL_SELECT_SOURCE------*/

/*
 * Cette fonction permet de selectionner la source d'horloge de la PLLCLK
 */

void RCC_PLL_SELECT_SOURCE(sysclock_source clock){
	switch(clock){
		case HSI :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLSRC) | RCC_CFGR_PLLSRC_HSI;//Clock HSI selectionnée
			break;
		case HSE :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLSRC) | RCC_CFGR_PLLSRC_HSE;//Clock HSE selectionnée
			break;
		default :
			return;
	}
}

/*------RCC_PLL_SELECT_MUL------*/

/*
 * Cette fonction permet de choisir le multiplicateur de la appliqué à la clock PLLCLK.
 * Après selection de la source de la clock de PLLCLK( HSE ou HSI ), l'horloge reçue est multipliée
 * et cette fonction permet de choisir ce multiplicateur ( x2,x4,x6,x8,x12,x16,x24,x32,x48)
 */

void RCC_PLL_SELECT_MUL(uint8_t mul){
	switch(mul){
		case 3 :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL3;
			break;
		case 4 :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL4;
			break;
		case 6 :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL6;
			break;
		case 8 :
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL8;
			break;
		case 12:
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL12;
			break;
		case 16:
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL16;
			break;
		case 24:
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL24;
			break;
		case 32:
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL32;
			break;
		case 48:
			RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLMUL) | RCC_CFGR_PLLMUL48;
			break;
		default:
			break;
	}
}

/*------RCC_PLL_SELECT_DIV------*/

/*
 * Cette fonction permet de choisir le diviseur de la appliqué à la clock PLLCLK.
 * Après selection de la source de la clock de PLLCLK( HSE ou HSI) et après le multiplicateur
 * il y'a un diviseur et cette fonction permet de choisir lune des trois valeurs possibles.
 */

void RCC_PLL_SELECT_DIV(uint8_t div){
	switch(div){
	case 2 :
		RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLDIV) | RCC_CFGR_PLLDIV2;
		break;
	case 3 :
		RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLDIV) | RCC_CFGR_PLLDIV3;
		break;
	case 4 :
		RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PLLDIV) | RCC_CFGR_PLLDIV4;
		break;
	default :
		return;
	}
}

/*------RCC_PRESCALER_BUS------*/

/*
 * Cette fonction permet de choisir la valeur de l'un des diiviseurs des bus AHB,APB1 et APB2.
 * Bien voir qu'en fonction du bus, les valeurs admissibles sont différentes(ex:AHB va jusqu'à 512
 * alors que APB1 et APB2 vont jusqu'à 16).
 */

void RCC_PRESCALER_BUS(BusPrescal bus, uint16_t div){
	switch(bus){
		case AHB :
			switch(div){
				case 1  :
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV1;
					break;
				case 2  :
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV2;
					break;
				case 4  :
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV4;
					break;
				case 8  :
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV8;
					break;
				case 16 :
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV16;
					break;
				case 64 :
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV64;
					break;
				case 128:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV128;
					break;
				case 256:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV256;
					break;
				case 512:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_HPRE) | RCC_CFGR_HPRE_DIV512;
					break;
				default :
					return;
			}
			break;
		case APB1:
			switch(div){
				case 1:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE1) | RCC_CFGR_PPRE1_DIV1;
					break;
				case 2:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE1) | RCC_CFGR_PPRE1_DIV2;
					break;
				case 4:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE1) | RCC_CFGR_PPRE1_DIV4;
					break;
				case 8:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE1) | RCC_CFGR_PPRE1_DIV8;
					break;
				case 16:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE1) | RCC_CFGR_PPRE1_DIV16;
					break;
				default:
					return;
			}
			break;
		case APB2:
			switch(div){
				case 1:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE2) | RCC_CFGR_PPRE2_DIV1;
					break;
				case 2:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE2) | RCC_CFGR_PPRE2_DIV2;
					break;
				case 4:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE2) | RCC_CFGR_PPRE2_DIV4;
					break;
				case 8:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE2) | RCC_CFGR_PPRE2_DIV8;
					break;
				case 16:
					RCC_CFGR = (RCC_CFGR & ~RCC_CFGR_PPRE2) | RCC_CFGR_PPRE2_DIV16;
					break;
				default:
					return;
			}
			break;
		default :
			return;
	}
}
