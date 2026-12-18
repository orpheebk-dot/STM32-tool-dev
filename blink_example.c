/*
 * blink_example.c
 *
 * Auteur : Gafar
 *
 * Exemples RCC, GPIO et SysTick pour la Nucleo-L152RE.
 * LED LD2 : PA5. Bouton utilisateur B1 : PC13, actif à l'état bas.
 * Modifier blinkExample dans main() pour choisir un exemple de 1 à 5.
 */

#include "RCC.h"
#include "gpio_dev.h"
#include "systick.h"
#include "system_stm32l1xx.h"

/* Choisir l'exemple à exécuter : valeurs disponibles de 1 à 5. */
#define BLINK_EXAMPLE 4

#define LED_PORT GPIOA
#define LED_PIN  GPIO_PIN_5
#define BUTTON_PORT GPIOC
#define BUTTON_PIN  GPIO_PIN_13

/*
 * Détecte un nouvel appui après 20 ms de stabilité, sans bloquer la boucle.
 * Sur la carte, le bouton est au repos à 1 et passe à 0 lorsqu'il est appuyé.
 */
static uint8_t ButtonPressedEvent(void)
{
	static GPIO_PinState lastReading = GPIO_PinSet;
	static GPIO_PinState stableReading = GPIO_PinSet;
	static uint32_t lastChangeTick = 0;
	GPIO_PinState reading = gpio_readPin( BUTTON_PORT, BUTTON_PIN );
	uint32_t now = SysTick_GetTick();

	if( reading != lastReading )
	{
		lastReading = reading;
		lastChangeTick = now;
	}

	if( ( reading != stableReading ) &&
		( ( uint32_t )( now - lastChangeTick ) >= 20 ) )
	{
		stableReading = reading;
		return ( stableReading == GPIO_PinReset ) ? 1 : 0;
	}

	return 0;
}

/*
 * Gestionnaire fort pour cet exemple : il remplace la version faible du pilote
 * et incrémente le compteur logiciel utilisé par SysTick_GetTick().
 */
void SysTick_Handler(void)
{
	SysTick_IncrementTick();
}

int main(void)
{
	uint32_t blinkExample = BLINK_EXAMPLE;
	uint32_t hclk;
	uint32_t cyclesParDixMs;
	uint32_t intervalBetweenFlashesMs = 100;
	uint32_t lastBlink;
	uint32_t now;
	uint32_t completedBlinks;
	uint32_t lastTransition;
	uint8_t sequenceActive;
	SysTickStatus status = SysTickError;

	/* Configure PA5 en sortie push-pull et règle sa vitesse de sortie. */
	gpio_setPortClock( LED_PORT, GPIO_clock_ENABLE );
	gpio_outputConfig( LED_PORT, LED_PIN, GPIO_PushPull, GPIO_NoPull );
	gpio_speedConfig( LED_PORT, LED_PIN, GPIO_SPEED_LOW );
	gpio_resetPin( LED_PORT, LED_PIN );
	SysTick_DeInit();

	if( ( blinkExample == 4 ) || ( blinkExample == 5 ) )
	{
		/* B1 est actif à l'état bas ; la carte fournit déjà sa résistance. */
		gpio_setPortClock( BUTTON_PORT, GPIO_clock_ENABLE );
		gpio_inputConfig( BUTTON_PORT, BUTTON_PIN, GPIO_NoPull );
	}

	/*
	 * Première étape : configure la source d'horloge RCC et SysTick
	 * nécessaires à l'exemple sélectionné. Les erreurs sont vérifiées
	 * avant de lancer son comportement.
	 */
	switch( blinkExample )
	{
		case 1:
			/* MSI à 2,097 MHz : SysTick_DelayMs fournit une attente bloquante. */
			RCC_RANGE_MSI( 5 );
			RCC_PRESCALER_BUS( AHB, 1 );
			RCC_ACTIVATE_CLOCK( MSI );
			RCC_SYSCLOCK_SELECT( MSI );
			status = SysTick_Init1ms( SysTickClockAHB );
			break;

		case 2:
			/* HSI à 16 MHz : attente non bloquante avec le compteur logiciel. */
			RCC_PRESCALER_BUS( AHB, 1 );
			RCC_ACTIVATE_CLOCK( HSI );
			RCC_SYSCLOCK_SELECT( HSI );
			status = SysTick_Init1ms( SysTickClockAHB );
			break;

		case 3:
			/*
			 * HSI divisé par deux : HCLK vaut 8 MHz. SysTick utilise HCLK/8
			 * et produit un tick toutes les 10 ms pour illustrer un autre pas.
			 */
			RCC_PRESCALER_BUS( AHB, 2 );
			RCC_ACTIVATE_CLOCK( HSI );
			RCC_SYSCLOCK_SELECT( HSI );
			SystemCoreClockUpdate();
			hclk = SystemCoreClock;
			cyclesParDixMs = ( ( hclk >> 3 ) + 50 ) / 100;
			status = SysTick_ConfigTicks( cyclesParDixMs, SysTickClockAHBDiv8 );
			break;

		case 4:
			/* MSI à 4,194 MHz : clignotement périodique avec appui immédiat du bouton. */
			RCC_RANGE_MSI( 6 );
			RCC_PRESCALER_BUS( AHB, 1 );
			RCC_ACTIVATE_CLOCK( MSI );
			RCC_SYSCLOCK_SELECT( MSI );
			status = SysTick_Init1ms( SysTickClockAHB );
			break;

		case 5:
			/* HSI à 16 MHz ; les préscalers APB illustrent aussi le réglage des bus. */
			RCC_PRESCALER_BUS( AHB, 1 );
			RCC_PRESCALER_BUS( APB1, 2 );
			RCC_PRESCALER_BUS( APB2, 4 );
			RCC_ACTIVATE_CLOCK( HSI );
			RCC_SYSCLOCK_SELECT( HSI );
			status = SysTick_Init1ms( SysTickClockAHB );
			break;

		default:
			/* Numéro invalide : signaler l'erreur en allumant LD2. */
			gpio_setPin( LED_PORT, LED_PIN );
			for( ;; )
			{
			}
	}

	if( ( status != SysTickOK ) ||
		( ( blinkExample == 5 ) && ( intervalBetweenFlashesMs == 0 ) ) )
	{
		/* La LED reste allumée si la configuration choisie est invalide. */
		gpio_setPin( LED_PORT, LED_PIN );
		for( ;; )
		{
		}
	}

	__enable_irq();

	/*
	 * Deuxième étape : exécute le comportement LED correspondant.
	 * Les boucles sont infinies ; une fois entré dans un exemple,
	 * le programme ne revient donc pas au switch de configuration.
	 */
	switch( blinkExample )
	{
		case 1:
			/*
			 * Baseline 250 ms : la boucle attend puis inverse la LED.
			 * Cette attente est bloquante et l'intervalle est facile à modifier.
			 */
			for( ;; )
			{
				SysTick_DelayMs( 250 );
				gpio_togglePin( LED_PORT, LED_PIN );
			}

		case 2:
			/*
			 * Baseline 1 000 ms : la boucle reste disponible entre les inversions.
			 * La différence de ticks gère aussi le débordement du compteur.
			 */
			lastBlink = SysTick_GetTick();
			for( ;; )
			{
				now = SysTick_GetTick();
				if( ( uint32_t )( now - lastBlink ) >= 1000 )
				{
					lastBlink += 1000;
					gpio_togglePin( LED_PORT, LED_PIN );
				}
			}

		case 3:
			/*
			 * Base SysTick de 10 ms via HCLK/8 ; 25 ticks donnent 250 ms
			 * entre deux inversions, sans appel à SysTick_DelayMs().
			 */
			lastBlink = SysTick_GetTick();
			for( ;; )
			{
				now = SysTick_GetTick();
				if( ( uint32_t )( now - lastBlink ) >= 25 )
				{
					lastBlink += 25;
					gpio_togglePin( LED_PORT, LED_PIN );
				}
			}

		case 4:
			/*
			 * Clignotement autonome toutes les 500 ms. Chaque nouvel appui
			 * inverse PA5 après l'anti-rebond, sans arrêter l'échéance périodique.
			 */
			lastBlink = SysTick_GetTick();
			for( ;; )
			{
				if( ButtonPressedEvent() )
					gpio_togglePin( LED_PORT, LED_PIN );

				now = SysTick_GetTick();
				if( ( uint32_t )( now - lastBlink ) >= 500 )
				{
					lastBlink += 500;
					gpio_togglePin( LED_PORT, LED_PIN );
				}
			}

		case 5:
			/*
			 * LD2 reste allumée au repos. Chaque appui lance trois clignotements
			 * non bloquants ; intervalBetweenFlashesMs règle la durée de chaque
			 * phase allumée ou éteinte (100 ms par défaut). Un nouvel appui relance
			 * la séquence. À la fin du troisième clignotement, LD2 reste allumée.
			 */
			gpio_setPin( LED_PORT, LED_PIN );
			completedBlinks = 0;
			lastTransition = SysTick_GetTick();
			sequenceActive = 0;

			for( ;; )
			{
				now = SysTick_GetTick();

				if( ButtonPressedEvent() )
				{
					completedBlinks = 0;
					sequenceActive = 1;
					lastTransition = now;
					gpio_resetPin( LED_PORT, LED_PIN );
				}

				if( sequenceActive &&
					( ( uint32_t )( now - lastTransition ) >= intervalBetweenFlashesMs ) )
				{
					lastTransition += intervalBetweenFlashesMs;

					if( gpio_readPin( LED_PORT, LED_PIN ) == GPIO_PinReset )
					{
						gpio_setPin( LED_PORT, LED_PIN );
						completedBlinks++;
						if( completedBlinks == 3 )
							sequenceActive = 0;
					}
					else
					{
						gpio_resetPin( LED_PORT, LED_PIN );
					}
				}
			}

		default:
			/* Le premier switch valide déjà ce choix ; cette branche évite toute chute. */
			for( ;; )
			{
			}
	}
}
