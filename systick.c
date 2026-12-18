/*
 * systick.c
 *
 * Créé le : 18 déc. 2026
 * Auteur  : Gafar
 *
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

#include "systick.h"
#include "system_stm32l1xx.h"

/*
 * Compteur de ticks SysTick. Il est modifié dans l'interruption et lu par
 * le programme ; volatile signale ces accès asynchrones au compilateur.
 */
static volatile uint32_t tickCount = 0;

/*
 * Retourne la fréquence HCLK (horloge du bus AHB, utilisée par le cœur) en Hz :
 * valeur fixe (32 000 000 Hz par défaut) ou valeur mise à jour par CMSIS depuis RCC.
 */
static uint32_t prvGetHclk( void )
{
#if ( configSYSTICK_USE_FORCED_HCLK == 1 )
	return SYSTICK_HCLK_FREQ_HZ;
#else
	SystemCoreClockUpdate();
	return SystemCoreClock;
#endif
}


/*
 * Configure une interruption après le nombre de cycles demandé sur
 * l'horloge choisie.
 * Les clockSource:
 * SysTickClockAHB utilise HCLK et SysTickClockAHBDiv8 utilise HCLK/8.
 */
SysTickStatus SysTick_ConfigTicks( uint32_t ticks, SysTickClockSource clockSource )
{
	uint32_t control;

	if( ( clockSource != SysTickClockAHB ) && ( clockSource != SysTickClockAHBDiv8 ) )
		return SysTickError;

	if( ( ticks == 0 ) || ( ( ticks - 1 ) > sysTickMAX_RELOAD ) )
		return SysTickError;

	/* Arrête le compteur avant de modifier ses registres. */
	SysTick->CTRL = 0;
	SysTick->LOAD = ticks - 1;
	SysTick->VAL = 0;

	/*
	 * ENABLE_Msk met le bit ENABLE à 1 pour démarrer SysTick.
	 * TICKINT_Msk met le bit TICKINT à 1 pour déclencher une interruption
	 * lorsque le compteur atteint zéro. Le OU bit à bit réunit ces deux bits.
	 */
	control = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_TICKINT_Msk;
	if( clockSource == SysTickClockAHB )
		control |= SysTick_CTRL_CLKSOURCE_Msk;

	/* Règle la priorité avant d'activer l'interruption SysTick. */
	NVIC_SetPriority( SysTick_IRQn, ( 1 << __NVIC_PRIO_BITS ) - 2 );
	SysTick->CTRL = control;

	return SysTickOK;
}


/*
 * Configure un tick d'environ 1 ms. La période est exacte si la fréquence
 * choisie est divisible par 1000 ; sinon, le nombre de cycles est arrondi.
 */
SysTickStatus SysTick_Init1ms( SysTickClockSource clockSource )
{
	uint32_t hclk, frequency, ticks;

	if( ( clockSource != SysTickClockAHB ) && ( clockSource != SysTickClockAHBDiv8 ) )
		return SysTickError;

	hclk = prvGetHclk();
	frequency = ( clockSource == SysTickClockAHB ) ? hclk : ( hclk >> 3 );

	/* Choisit le nombre de cycles le plus proche d'une milliseconde. */
	ticks = frequency / 1000;
	if( ( frequency % 1000 ) >= 500 )
		ticks++;

	if( ticks == 0 )
		return SysTickError;

	return SysTick_ConfigTicks( ticks, clockSource );
}


/*
 * Arrête le compteur matériel et efface ses registres. Le compteur logiciel
 * des ticks est conservé.
 */
void SysTick_DeInit( void )
{
	SysTick->CTRL = 0;
	SysTick->LOAD = 0;
	SysTick->VAL = 0;
}


/* Retourne le nombre de ticks écoulés depuis le démarrage du compteur. */
uint32_t SysTick_GetTick( void )
{
	return tickCount;
}


/*
 * Ajoute un tick au compteur logiciel. À appeler depuis le gestionnaire
 * d'interruption SysTick.
 */
void SysTick_IncrementTick( void )
{
	tickCount++;
}


/*
 * Attente bloquante en millisecondes. COUNTFLAG permet d'attendre sans
 * dépendre du gestionnaire d'interruption ; la période doit être de 1 ms.
 */
void SysTick_DelayMs( uint32_t millisecondsToWait )
{
	uint32_t tick;

	if( millisecondsToWait == 0 )
		return;

	/* Efface l'indicateur de débordement (COUNTFLAG) avant l'attente. */
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	(void)SysTick->CTRL;

	for( tick = 0; tick < millisecondsToWait; tick++ )
	{
		while( ( SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk ) == 0 )
		{
			/* Attend le prochain débordement du compteur. */
		}
	}
}


/*
 * Gestionnaire faible, remplaçable par l'application. Un gestionnaire
 * personnalisé doit appeler SysTick_IncrementTick().
 */
__WEAK void SysTick_Handler( void )
{
	SysTick_IncrementTick();
}
