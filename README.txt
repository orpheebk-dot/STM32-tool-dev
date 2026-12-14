================================================================
  gpio_dev : driver GPIO bare-metal pour STM32L152RE
================================================================

Petit driver en C pour piloter les GPIO d'un STM32L152RE en
accédant directement aux registres (CMSIS), sans la HAL de ST.


FONCTIONNALITÉS
---------------

- Activation et désactivation de l'horloge des ports
- Configuration d'une broche en entrée, sortie, fonction
  alternative ou analogique
- Type de sortie (push-pull ou open-drain), résistances internes
  et vitesse
- Lecture, mise à 1, mise à 0 et inversion d'une broche
- Verrouillage de la configuration d'une broche
  (voir LIMITES CONNUES)


PRÉREQUIS
---------

- Une carte à base de STM32L152RE (les exemples utilisent la
  Nucleo-L152RE)
- STM32CubeIDE ou la chaîne arm-none-eabi-gcc
- Les en-têtes CMSIS de la famille STM32L1 (stm32l152xe.h et ses
  dépendances), fournis avec STM32CubeL1 :
  https://github.com/STMicroelectronics/STM32CubeL1


INSTALLATION
------------

1. Copier gpio_dev.h dans le dossier des en-têtes du projet
   (Inc/) et gpio_dev.c dans celui des sources (Src/).
2. Ajouter les dossiers CMSIS aux chemins d'inclusion.
3. Inclure le driver avec : #include "gpio_dev.h"


EXEMPLE : ALLUMER LA LED AVEC LE BOUTON
---------------------------------------

Sur la Nucleo-L152RE, la LED LD2 est reliée à PA5 et le bouton B1
à PC13 (actif à l'état bas).

    #include "gpio_dev.h"

    int main(void)
    {
        /* Toujours activer les horloges avant de configurer */
        gpio_setPortClock(GPIOA, GPIO_clock_ENABLE);
        gpio_setPortClock(GPIOC, GPIO_clock_ENABLE);

        /* LD2 en sortie push-pull */
        gpio_outputConfig(GPIOA, GPIO_PIN_5,
                          GPIO_PushPull, GPIO_NoPull);

        /* B1 en entrée (résistance de tirage sur la carte) */
        gpio_inputConfig(GPIOC, GPIO_PIN_13, GPIO_NoPull);

        while (1)
        {
            if (gpio_readPin(GPIOC, GPIO_PIN_13) == GPIO_PinReset)
                gpio_setPin(GPIOA, GPIO_PIN_5);    /* appuyé */
            else
                gpio_resetPin(GPIOA, GPIO_PIN_5);  /* relâché */
        }
    }


EXEMPLE : FONCTION ALTERNATIVE (USART2_TX SUR PA2)
--------------------------------------------------

    gpio_setPortClock(GPIOA, GPIO_clock_ENABLE);

    /* 1. Choisir la fonction reliée à la broche */
    gpio_setAlternatefunction(GPIOA, GPIO_PIN_2, GPIO_AF7);

    /* 2. Passer la broche en mode fonction alternative */
    gpio_altFunction(GPIOA, GPIO_PIN_2,
                     GPIO_PushPull, GPIO_NoPull);

Ce code configure uniquement la broche. Le périphérique USART2
reste à configurer séparément.


API : CONFIGURATION
-------------------

gpio_setPortClock(port, etat)
    Active ou désactive l'horloge d'un port (A à E, et H).

gpio_inputConfig(port, pin, pull)
    Met la broche en entrée.

gpio_outputConfig(port, pin, type, pull)
    Met la broche en sortie.

gpio_altFunction(port, pin, type, pull)
    Met la broche en mode fonction alternative.

gpio_setAlternatefunction(port, pin, af)
    Choisit la fonction (AF0 à AF15) reliée à la broche.

gpio_analogConfig(port, pin)
    Met la broche en analogique, sans résistance interne.

gpio_speedConfig(port, pin, vitesse)
    Règle la vitesse de sortie.

gpio_lockConfig(port, pin)
    Verrouille la configuration jusqu'au prochain reset.


API : LECTURE ET ÉCRITURE
-------------------------

gpio_readPin(port, pin)
    Renvoie GPIO_PinSet ou GPIO_PinReset.

gpio_setPin(port, pin)
    Met la broche à 1.

gpio_resetPin(port, pin)
    Met la broche à 0.

gpio_togglePin(port, pin)
    Inverse l'état de la sortie.

gpio_resetPort(port)
    Met toutes les sorties du port à 0 (la configuration est
    conservée).


VALEURS DES PARAMÈTRES
----------------------

port    : GPIOA, GPIOB, GPIOC, GPIOD, GPIOE, GPIOH
pin     : GPIO_PIN_0 à GPIO_PIN_15
etat    : GPIO_clock_ENABLE, GPIO_clock_DISABLE
pull    : GPIO_NoPull, GPIO_PullUp, GPIO_PullDown
type    : GPIO_PushPull, GPIO_OpenDrain
af      : GPIO_AF0 à GPIO_AF15
vitesse : GPIO_SPEED_LOW, GPIO_SPEED_MEDIUM, GPIO_SPEED_HIGH,
          GPIO_SPEED_VERY_HIGH

Les ports et les broches réellement disponibles dépendent du
boîtier du microcontrôleur.


À SAVOIR AVANT D'UTILISER LE DRIVER
-----------------------------------

- Activez l'horloge d'un port avant d'appeler les autres
  fonctions sur ce port.
- PA13 et PA14 servent au débogage (SWD). Les reconfigurer peut
  couper la liaison avec le débogueur.
- Le driver ne doit pas être mélangé avec la HAL dans un même
  fichier : des noms comme GPIO_PIN_0 ou GPIO_PinState entrent en
  conflit.


LIMITES CONNUES (gestion d'erreurs à améliorer)
---------------

- Le matériel n'accepte qu'une séquence de verrouillage par port
  jusqu'au prochain reset. Avec cette fonction, on ne peut donc
  verrouiller qu'une seule broche par port.
- La validation des paramètres est partielle. Lorsqu'une valeur
  invalide est détectée, la fonction ne fait rien et ne signale
  pas d'erreur.
- Les fonctions de configuration et gpio_togglePin modifient les
  registres par lecture-modification-écriture. Une interruption
  qui touche le même port au même moment peut provoquer une perte
  de modification. gpio_setPin et gpio_resetPin sont atomiques.


AUTEUR
------

Orphée
