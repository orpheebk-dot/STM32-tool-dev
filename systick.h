/*
 * systick.h
 *
 * Créé le : 18 déc. 2026
 * Auteur  : Gafar
 *
 * Registres utilisés par le pilote :
 * SysTick->CTRL : bit 0 ENABLE démarre ou arrête le compteur ; bit 1 TICKINT
 *                 autorise une demande d'interruption quand le compteur
 *                 atteint zéro ; bit 2 CLKSOURCE choisit l'horloge
 *                 (1 : HCLK, 0 : HCLK/8). Les bits 3 à 15 sont réservés.
 *                 Le bit 16 COUNTFLAG passe à 1 quand le compteur atteint
 *                 zéro et s'efface à la lecture du registre ; les bits 17
 *                 à 31 sont réservés.
 * SysTick->LOAD : contient la valeur de rechargement sur 24 bits.
 * SysTick->VAL  : contient le décompte courant. Une écriture le remet à zéro
 *                 et efface COUNTFLAG.
 * SCB->SHPR3    : contient la priorité SysTick, réglée par NVIC_SetPriority().
 */

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include "stm32l152xe.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 1 : fréquence HCLK fixe, 0 : lecture dynamique de HCLK depuis RCC/CMSIS. */
#ifndef configSYSTICK_USE_FORCED_HCLK
#define configSYSTICK_USE_FORCED_HCLK	0
#endif

/* Fréquence fixe utilisée uniquement si configSYSTICK_USE_FORCED_HCLK vaut 1. */
#ifndef SYSTICK_HCLK_FREQ_HZ
#define SYSTICK_HCLK_FREQ_HZ			( ( uint32_t ) 32000000 )
#endif

/* Valeur maximale du registre de rechargement sur 24 bits. */
#define sysTickMAX_RELOAD				( ( uint32_t ) 0x00FFFFFF )

typedef enum
{
	SysTickClockAHBDiv8 = 0,
	SysTickClockAHB     = 1
} SysTickClockSource;

typedef enum
{
	SysTickError = 0,
	SysTickOK    = 1
} SysTickStatus;

/* Configure une interruption après 1 à 2^24 cycles de l'horloge choisie. */
SysTickStatus SysTick_ConfigTicks( uint32_t ticks, SysTickClockSource clockSource );

/* Configure une période d'environ 1 ms ; la précision dépend de l'horloge. */
SysTickStatus SysTick_Init1ms( SysTickClockSource clockSource );

/* Arrête SysTick sans remettre à zéro le compteur logiciel. */
void     SysTick_DeInit( void );
/* Retourne le nombre d'interruptions écoulées. */
uint32_t SysTick_GetTick( void );

/* À appeler depuis un gestionnaire SysTick personnalisé pour compter les ticks. */
void SysTick_IncrementTick( void );

/* Attente bloquante ; nécessite une période SysTick de 1 ms. */
void SysTick_DelayMs( uint32_t milliseconds );

#ifdef __cplusplus
}
#endif

#endif /* SYSTICK_H_ */
