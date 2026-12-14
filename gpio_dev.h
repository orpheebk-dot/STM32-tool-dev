/*
 * gpio_dev.h
 *
 *  Created on: 12 déc. 2026
 *      Author: Orphée
 */

#ifndef GPIO_DEV_H_
#define GPIO_DEV_H_


#include "stm32l152xe.h"


typedef enum{
	GPIO_clock_ENABLE = 1,
	GPIO_clock_DISABLE = 0
}GPIO_clock_state;

typedef enum
{
    GPIO_PIN_0  = 0,
    GPIO_PIN_1  = 1,
    GPIO_PIN_2  = 2,
    GPIO_PIN_3  = 3,
    GPIO_PIN_4  = 4,
    GPIO_PIN_5  = 5,
    GPIO_PIN_6  = 6,
    GPIO_PIN_7  = 7,
    GPIO_PIN_8  = 8,
    GPIO_PIN_9  = 9,
    GPIO_PIN_10 = 10,
    GPIO_PIN_11 = 11,
    GPIO_PIN_12 = 12,
    GPIO_PIN_13 = 13,
    GPIO_PIN_14 = 14,
    GPIO_PIN_15 = 15
} GPIO_Pin;

typedef enum{
	GPIO_PullUp =0,
	GPIO_PullDown=1,
	GPIO_NoPull=2
}GPIO_ConfigResistance;

typedef enum{
	GPIO_PushPull= 0,
	GPIO_OpenDrain = 1
}GPIO_outputType;

// Numero fonction alternative
typedef enum
{
    GPIO_AF0 = 0,
    GPIO_AF1,
    GPIO_AF2,
    GPIO_AF3,
    GPIO_AF4,
    GPIO_AF5,
    GPIO_AF6,
    GPIO_AF7,
    GPIO_AF8,
    GPIO_AF9,
    GPIO_AF10,
    GPIO_AF11,
    GPIO_AF12,
    GPIO_AF13,
    GPIO_AF14,
    GPIO_AF15
} GPIO_AltFuncNumber;

// Réglage vitesse GPIO
typedef enum
{
    GPIO_SPEED_LOW = 0,
    GPIO_SPEED_MEDIUM,
    GPIO_SPEED_HIGH,
    GPIO_SPEED_VERY_HIGH
} GPIO_Speed;

typedef enum{
	GPIO_PinSet = 1,
	GPIO_PinReset = 0
}GPIO_PinState;


void gpio_setPortClock(GPIO_TypeDef *,GPIO_clock_state); // active ou désactive l'horloge d'un port : doit être appelé au début du code
void gpio_inputConfig(GPIO_TypeDef *,GPIO_Pin,GPIO_ConfigResistance); // configure la broche en input
void gpio_outputConfig(GPIO_TypeDef *,GPIO_Pin,GPIO_outputType,GPIO_ConfigResistance); // configure la broche en output
void gpio_altFunction(GPIO_TypeDef *,GPIO_Pin,GPIO_outputType,GPIO_ConfigResistance); // configure la broche en Alternate Function et ses caractéristiques
void gpio_setAlternatefunction(GPIO_TypeDef *,GPIO_Pin,GPIO_AltFuncNumber); // sélectionne le périphérique associé correspondant à la broche
// faire attention à la partie haute et basse du registre alternate function

void gpio_analogConfig(GPIO_TypeDef *,GPIO_Pin); // configure la broche en analogique
void gpio_speedConfig(GPIO_TypeDef *,GPIO_Pin,GPIO_Speed); //configure la vitesse gpio qui est à Low par défaut
GPIO_PinState gpio_readPin(GPIO_TypeDef *,GPIO_Pin); // lecture et retourne l'état de la pin
void gpio_setPin(GPIO_TypeDef *,GPIO_Pin); // met la pin 1
void gpio_resetPin(GPIO_TypeDef *,GPIO_Pin); // met la pin 0
void gpio_togglePin(GPIO_TypeDef *,GPIO_Pin); // permet de complémenter l'état de la broche
void gpio_resetPort(GPIO_TypeDef *);// réinitialise le port
uint32_t gpio_lockConfig(GPIO_TypeDef *,GPIO_Pin); //verrouillage configuration broche

#endif /* GPIO_DEV_H_ */
