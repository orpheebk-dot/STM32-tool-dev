/*
 * RCC.h
 *
 *  Created on: Dec 4, 2026
 *      Author: rvanl
 */

#ifndef MY_LIBRARIES_RCC_RCC_H_
#define MY_LIBRARIES_RCC_RCC_H_

#include "stm32l1xx.h"

#define RCC_CFGR 	(*(volatile uint32_t *)(RCC_BASE + 0x08U))
#define RCC_CR 		(*(volatile uint32_t *)(RCC_BASE + 0x00U))
#define RCC_ICSCR	(*(volatile uint32_t *)(RCC_BASE + 0x04U))

typedef enum{
	MSI,
	HSI,
	HSE,
	PLL
}sysclock_source;

typedef enum{
	AHB,
	APB1,
	APB2
}BusPrescal;

void RCC_ACTIVATE_CLOCK(sysclock_source);// Fonction permettant d'activer une des différentes sources d'horloge
void RCC_SYSCLOCK_SELECT(sysclock_source); // Fonction permettant de selectionner la source de la SYSCLOCK
void RCC_RANGE_MSI(uint8_t);// Cette fonction permet de selectionner la fréquence qui sera en sortie de la MSI
void RCC_PLL_SELECT_SOURCE(sysclock_source);//Fonctione permettant de selectioner la source d'horloge de la PLLCLK
void RCC_PLL_SELECT_MUL(uint8_t);//Permet de choisir le multiplicateur de l'horloge PLL
void RCC_PLL_SELECT_DIV(uint8_t);//Permet de choisir le diviseur de l'horloge PLL
void RCC_PRESCALER_BUS(BusPrescal , uint16_t);//Fonction permettant de choisir la valeur des diviseurs de AHB,APB1 et APB2
#endif /* MY_LIBRARIES_RCC_RCC_H_ */
