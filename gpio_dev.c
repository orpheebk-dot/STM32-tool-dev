/*
 * gpio_dev.c
 *
 *  Created on: 12 déc. 2026
 *      Author: Orphée
 */

#include "gpio_dev.h"
#include <stddef.h>

static void function_configRes(GPIO_TypeDef*,GPIO_Pin,GPIO_ConfigResistance);

typedef enum{
	bad,
	good
}Resultat;


void gpio_setPortClock(GPIO_TypeDef *port,GPIO_clock_state etat){

	// le registre pour le réglage des ports est AHBENR

    uint32_t bit;

    if(port == GPIOA)
        bit = 0;
    else if(port == GPIOB)
        bit = 1;
    else if(port == GPIOC)
        bit = 2;
    else if(port == GPIOD)
        bit = 3;
    else if(port == GPIOE)
        bit = 4;
    else if(port == GPIOH)
        bit = 5;
    else
        return;

    if(etat == GPIO_clock_ENABLE)
        RCC->AHBENR |= (1U << bit);
    else
        RCC->AHBENR &= ~(1U << bit);
}



void gpio_inputConfig(GPIO_TypeDef *port,GPIO_Pin numPin,GPIO_ConfigResistance cResis){

	// 3U pour indiqué qu'il s'agit de 3 typé unsigned int

	uint32_t decalage = (uint32_t)numPin*2U; //(numPin*2) correspond au nombre de décalage
								 	 	 	// pour atteindre le  registre concerné

	/// gestion erreur
	if (numPin > GPIO_PIN_15 || cResis > GPIO_NoPull)
	    return;


	/// configuration en entrée
	port->MODER &= ~(3U << decalage);

	///configuration résistance interne
	function_configRes(port,numPin,cResis);
}



void gpio_outputConfig(GPIO_TypeDef *port,GPIO_Pin numPin,GPIO_outputType outTyp,GPIO_ConfigResistance cResis){

	// 3U pour indiqué qu'il s'agit de 3 typé unsigned int

		uint32_t decalage = (uint32_t)numPin*2U; //(numPin*2) correspond au nombre de décalage
									 // pour atteindre le  registre concerné

		/// gestion erreur
		if (numPin > GPIO_PIN_15 || cResis > GPIO_NoPull)
		    return;


		/// configuration en sortie
		port->MODER &= ~(3U << decalage); //nettoie le registre moder de la broche
		port->MODER |= (1U << decalage);


		/// choix du type de la sortie
		if(outTyp == GPIO_PushPull)
			port->OTYPER &= ~(1U << numPin); // correspond à push pull
		else
			port->OTYPER |= (1U << numPin); // correspond à open drain


		///configuration résistance interne
		function_configRes(port,numPin,cResis);
}




void gpio_altFunction(GPIO_TypeDef *port,GPIO_Pin numPin,GPIO_outputType outTyp,GPIO_ConfigResistance cResis){
	// 3U pour indiqué qu'il s'agit de 3 typé unsigned int

		uint32_t decalage = (uint32_t)numPin*2U; //(numPin*2) correspond au nombre de décalage
									 // pour atteindre le  registre concerné

		/// gestion erreur
		if ((uint32_t)numPin > GPIO_PIN_15 || (uint32_t)cResis > GPIO_NoPull)
		    return;


		/// configuration en sortie
		port->MODER &= ~(3U << decalage); //nettoie le registre moder de la broche
		port->MODER |= (2U << decalage);


		/// choix du type de la sortie
		if(outTyp == GPIO_PushPull)
			port->OTYPER &= ~(1U << (uint32_t)numPin); // correspond à push pull
		else
			port->OTYPER |= (1U << (uint32_t)numPin); // correspond à open drain


		///configuration résistance interne
		function_configRes(port,numPin,cResis);
}




void gpio_setAlternatefunction(GPIO_TypeDef *port,GPIO_Pin numPin,GPIO_AltFuncNumber altNum){

	uint32_t decalage = (uint32_t)(numPin % 8)*4U;

	if((uint32_t)numPin <= GPIO_AF7){
		port->AFR[0] &= ~( 15U << decalage ); //nettoie le registre AFR correspondant à la broche
		port->AFR[0] |= ( (uint32_t)altNum << decalage);
	}
	else{
		port->AFR[1] &= ~( 15U << decalage);
		port->AFR[1] |= ( (uint32_t)altNum << decalage);
	}
}



void gpio_analogConfig(GPIO_TypeDef *port,GPIO_Pin numPin){

	uint32_t decalage = (uint32_t)numPin * 2U;

	/// configuration en analog
	port->MODER &= ~(3U << decalage); //nettoie le registre moder de la broche
	port->MODER |= (3U << decalage);

	///désactivation résistance interne
	function_configRes(port,numPin,GPIO_NoPull);
}



void gpio_speedConfig(GPIO_TypeDef *port,GPIO_Pin numPin,GPIO_Speed vitesse){ //configure la vitesse gpio qui est à Low par défaut

	uint32_t decalage = (uint32_t)numPin * 2U;

	/// gestion erreur
	if (numPin > GPIO_PIN_15 || vitesse > GPIO_SPEED_VERY_HIGH)
	    return;

	/// réglage vitesse
	port->OSPEEDR &= ~(3U << decalage); //nettoie le registre ospeedr de la broche
	port->OSPEEDR |= ((uint32_t)vitesse << decalage);
}




GPIO_PinState gpio_readPin(GPIO_TypeDef *port,GPIO_Pin numPin){

	if( port->IDR & (1U << (uint32_t)numPin) )
		return GPIO_PinSet;
	else
		return GPIO_PinReset;
}



void gpio_setPin(GPIO_TypeDef *port,GPIO_Pin numPin){

    if((uint32_t)numPin > GPIO_PIN_15)
    	return;

    port->BSRR = (1U << (uint32_t)numPin); // ici, écrire 0 dans le registre n'a aucune action sur les pins
}



void gpio_resetPin(GPIO_TypeDef *port,GPIO_Pin numPin){ //mise à zéro de la broche

	if((uint32_t)numPin > GPIO_PIN_15)
	    	return;

	port->BRR = (1U << (uint32_t)numPin); // ici, écrire 0 dans le registre n'a aucune action sur les pins
}



void gpio_togglePin(GPIO_TypeDef *port,GPIO_Pin numPin){

	if((uint32_t)numPin > GPIO_PIN_15)
	    	return;

	port->ODR ^= (1U << (uint32_t)numPin);
}




void gpio_resetPort(GPIO_TypeDef *port){
	if(port == NULL)
	    return;
	port->BRR = 0xFFFF;  // reset du port
}



uint32_t gpio_lockConfig(GPIO_TypeDef *port,GPIO_Pin numPin){

	uint32_t checker,lastbit;
	lastbit = 16;

	port->LCKR = (1U << lastbit) | (1U << numPin);
	port->LCKR = (1U << numPin);
	port->LCKR = (1U << lastbit) | (1U << numPin);

	(void)port->LCKR;

	checker = port->LCKR & (1U << lastbit);

	if(checker)
		return (uint32_t)good;
	else
		return (uint32_t)bad;
}




static void function_configRes(GPIO_TypeDef *port,GPIO_Pin numPin,GPIO_ConfigResistance f_cResis){ // fonction dédiée à la configuration résistance interne
																								   // pour éviter les répétitions
	///configuration résistance interne
	port->PUPDR &= ~(3U << (uint32_t)numPin*2U); // on nettoie le registre d'abord (correspond aussi au mode flottant)

	switch((uint32_t)f_cResis){
		case GPIO_PullUp:
			port->PUPDR |= (1U << (uint32_t)numPin*2U);
			break;

		case GPIO_PullDown:
			port->PUPDR |= (2U << (uint32_t)numPin*2U);
			break;

		case GPIO_NoPull: // mode flottant !!!
			break;

		default:
			break;
	}
}
