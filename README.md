# gpio_dev : driver GPIO bare-metal pour STM32L152RE

Petit driver en C pour piloter les GPIO d'un STM32L152RE en accédant directement aux registres (CMSIS), sans la HAL de ST.

## Fonctionnalités

- Activation et désactivation de l'horloge des ports
- Configuration d'une broche en entrée, sortie, fonction alternative ou analogique
- Type de sortie (push-pull ou open-drain), résistances internes et vitesse
- Lecture, mise à 1, mise à 0 et inversion d'une broche
- Verrouillage de la configuration d'une broche (voir [Limites connues](#limites-connues))

## Prérequis

- Une carte à base de STM32L152RE (les exemples utilisent la Nucleo-L152RE)
- STM32CubeIDE ou une chaîne de compilation ARM, par exemple `arm-none-eabi-gcc`
- Les en-têtes CMSIS Core et STM32L1 inclus dans `Drivers/CMSIS`
- Un fichier de démarrage et un script de liaison adaptés à la carte

## Installation

1. Copier `gpio_dev.h` dans le dossier des en-têtes du projet (`Inc/`) et `gpio_dev.c` dans celui des sources (`Src/`).
2. Ajouter `Drivers/CMSIS/Core/Include` et `Drivers/CMSIS/Device/ST/STM32L1xx/Include` aux chemins d'inclusion.
3. Inclure le driver avec `#include "gpio_dev.h"`.

## Exemple : allumer la LED avec le bouton

Sur la Nucleo-L152RE, la LED LD2 est reliée à PA5 et le bouton B1 à PC13 (actif à l'état bas).

```c
#include "gpio_dev.h"

int main(void)
{
    /* Toujours activer les horloges avant de configurer les broches */
    gpio_setPortClock(GPIOA, GPIO_clock_ENABLE);
    gpio_setPortClock(GPIOC, GPIO_clock_ENABLE);

    /* LD2 en sortie push-pull */
    gpio_outputConfig(GPIOA, GPIO_PIN_5, GPIO_PushPull, GPIO_NoPull);

    /* B1 en entrée (la carte fournit déjà la résistance de tirage) */
    gpio_inputConfig(GPIOC, GPIO_PIN_13, GPIO_NoPull);

    while (1)
    {
        if (gpio_readPin(GPIOC, GPIO_PIN_13) == GPIO_PinReset)
            gpio_setPin(GPIOA, GPIO_PIN_5);     /* bouton appuyé */
        else
            gpio_resetPin(GPIOA, GPIO_PIN_5);   /* bouton relâché */
    }
}
```

## Exemple : fonction alternative (USART2_TX sur PA2)

```c
gpio_setPortClock(GPIOA, GPIO_clock_ENABLE);

/* 1. Choisir la fonction reliée à la broche */
gpio_setAlternatefunction(GPIOA, GPIO_PIN_2, GPIO_AF7);

/* 2. Passer la broche en mode fonction alternative */
gpio_altFunction(GPIOA, GPIO_PIN_2, GPIO_PushPull, GPIO_NoPull);
```

Ce code configure uniquement la broche. Le périphérique USART2 reste à configurer séparément.

## Exemples RCC, GPIO et SysTick

`blink_example.c` contient cinq programmes de démonstration pour la Nucleo-L152RE. La LED LD2 utilise **PA5**. Le bouton utilisateur B1 utilise **PC13** : il est au niveau haut au repos et passe au niveau bas lorsqu'on l'appuie. La carte fournit sa résistance externe, donc le code configure PC13 sans pull interne.

### Choisir et compiler un exemple

En haut de `blink_example.c`, modifier `BLINK_EXAMPLE` avec une valeur de `1` à `5`. La valeur par défaut est `4`. Modifier aussi `intervalBetweenFlashesMs` dans `main()` pour changer la durée des phases allumée/éteinte de l'exemple 5 (100 ms par défaut).

Ajouter les fichiers `RCC.c`, `gpio_dev.c`, `systick.c`, `blink_example.c` et `Drivers/CMSIS/Device/ST/STM32L1xx/Source/Templates/system_stm32l1xx.c` au projet. Utiliser les chemins d'inclusion CMSIS indiqués dans la section Installation, ainsi qu'un fichier de démarrage et un script de liaison pour la carte. Le fichier `blink_example.c` définit son propre `main()` et son gestionnaire fort `SysTick_Handler()` : ne pas le compiler en même temps qu'un autre `main()` ou un autre gestionnaire SysTick fort.

### Comportement des exemples

| Valeur | Horloge et méthode d'attente | Fonctionnement de la LED |
|---|---|---|
| `1` | MSI à 2,097 MHz ; `SysTick_DelayMs()` | Attente bloquante de 250 ms, puis inversion de PA5. LD2 alterne environ 250 ms allumée et 250 ms éteinte. |
| `2` | HSI à 16 MHz ; compteur de `SysTick_GetTick()` | Attente non bloquante de 1 000 ms entre chaque inversion. |
| `3` | HSI avec AHB divisé par 2 ; SysTick alimenté par HCLK/8 | `SysTick_ConfigTicks()` produit un tick de 10 ms ; 25 ticks séparent les inversions (250 ms). |
| `4` | MSI à 4,194 MHz ; compteur SysTick de 1 ms | LD2 clignote toutes les 500 ms. Chaque nouvel appui, après un anti-rebond non bloquant de 20 ms, inverse immédiatement l'état de la LED. Le calendrier du clignotement périodique continue indépendamment. |
| `5` | HSI à 16 MHz ; compteur SysTick de 1 ms | LD2 reste allumée au repos. Chaque appui démarre trois clignotements non bloquants, puis la LED revient à l'état allumé. Un nouvel appui pendant la séquence la relance. |

Les deux `switch` de `main()` ont des rôles distincts : le premier règle l'horloge RCC et SysTick ; après vérification de la configuration, le second exécute le comportement choisi. L'exemple 5 utilise `intervalBetweenFlashesMs` comme durée de chaque phase allumée ou éteinte : par défaut, les trois clignotements durent environ 500 ms, puis LD2 reste allumée.

Ces démonstrations couvrent les attentes bloquantes et non bloquantes de SysTick, `SysTick_Init1ms()`, `SysTick_ConfigTicks()`, le compteur logiciel, les sources MSI/HSI et les préscalers RCC. Elles utilisent également les fonctions GPIO pertinentes pour LED et bouton : activation d'horloge, modes entrée/sortie, vitesse, lecture, mise à 1/0 et inversion. Le PLL, les fonctions alternatives et le verrouillage GPIO ne sont pas nécessaires à ces exemples.

La fréquence HCLK est actualisée avec `SystemCoreClockUpdate()` de CMSIS après la configuration RCC ; compiler la source système CMSIS mentionnée ci-dessus. Les licences CMSIS sont conservées dans `Drivers/CMSIS/Core/LICENSE.txt` et `Drivers/CMSIS/Device/ST/STM32L1xx/LICENSE.md`.

## API

### RCC

| Fonction | Rôle |
|---|---|
| `RCC_ACTIVATE_CLOCK(source)` | Active MSI, HSI, HSE ou PLL et attend que la source soit prête |
| `RCC_SYSCLOCK_SELECT(source)` | Sélectionne MSI, HSI, HSE ou PLL comme horloge système |
| `RCC_RANGE_MSI(range)` | Règle la MSI sur une plage de `0` à `6` |
| `RCC_PLL_SELECT_SOURCE(source)` | Choisit HSI ou HSE comme source d'entrée de la PLL |
| `RCC_PLL_SELECT_MUL(multiplicateur)` | Applique un multiplicateur PLL de `3`, `4`, `6`, `8`, `12`, `16`, `24`, `32` ou `48` |
| `RCC_PLL_SELECT_DIV(diviseur)` | Applique un diviseur PLL de `2`, `3` ou `4` |
| `RCC_PRESCALER_BUS(bus, diviseur)` | Configure les diviseurs AHB, APB1 ou APB2 |

| Paramètre RCC | Valeurs |
|---|---|
| `source` | `MSI`, `HSI`, `HSE`, `PLL` |
| `range` MSI | `0` : 65,536 kHz ; `1` : 131,072 kHz ; `2` : 262,144 kHz ; `3` : 524,288 kHz ; `4` : 1,048 MHz ; `5` : 2,097 MHz ; `6` : 4,194 MHz |
| `bus` | `AHB`, `APB1`, `APB2` |
| Diviseur AHB | `1`, `2`, `4`, `8`, `16`, `64`, `128`, `256`, `512` |
| Diviseur APB1/APB2 | `1`, `2`, `4`, `8`, `16` |

### GPIO

#### Configuration GPIO

| Fonction | Rôle |
|---|---|
| `gpio_setPortClock(port, etat)` | Active ou désactive l'horloge d'un port (A à E, et H) |
| `gpio_inputConfig(port, pin, pull)` | Met la broche en entrée |
| `gpio_outputConfig(port, pin, type, pull)` | Met la broche en sortie |
| `gpio_altFunction(port, pin, type, pull)` | Met la broche en mode fonction alternative |
| `gpio_setAlternatefunction(port, pin, af)` | Choisit la fonction (AF0 à AF15) reliée à la broche |
| `gpio_analogConfig(port, pin)` | Met la broche en analogique, sans résistance interne |
| `gpio_speedConfig(port, pin, vitesse)` | Règle la vitesse de sortie |
| `gpio_lockConfig(port, pin)` | Verrouille la configuration jusqu'au prochain reset |

#### Lecture et écriture GPIO

| Fonction | Rôle |
|---|---|
| `gpio_readPin(port, pin)` | Renvoie `GPIO_PinSet` ou `GPIO_PinReset` |
| `gpio_setPin(port, pin)` | Met la broche à 1 |
| `gpio_resetPin(port, pin)` | Met la broche à 0 |
| `gpio_togglePin(port, pin)` | Inverse l'état de la sortie |
| `gpio_resetPort(port)` | Met toutes les sorties du port à 0 (la configuration est conservée) |

#### Valeurs des paramètres GPIO

| Paramètre | Valeurs |
|---|---|
| `port` | `GPIOA`, `GPIOB`, `GPIOC`, `GPIOD`, `GPIOE`, `GPIOH` |
| `pin` | `GPIO_PIN_0` à `GPIO_PIN_15` |
| `etat` | `GPIO_clock_ENABLE`, `GPIO_clock_DISABLE` |
| `pull` | `GPIO_NoPull`, `GPIO_PullUp`, `GPIO_PullDown` |
| `type` | `GPIO_PushPull`, `GPIO_OpenDrain` |
| `af` | `GPIO_AF0` à `GPIO_AF15` |
| `vitesse` | `GPIO_SPEED_LOW`, `GPIO_SPEED_MEDIUM`, `GPIO_SPEED_HIGH`, `GPIO_SPEED_VERY_HIGH` |

Les ports et les broches réellement disponibles dépendent du boîtier du microcontrôleur.

### SysTick

| Fonction | Rôle |
|---|---|
| `SysTick_ConfigTicks(ticks, source)` | Configure une interruption après `1` à `2^24` cycles |
| `SysTick_Init1ms(source)` | Configure une période d'environ 1 ms |
| `SysTick_DeInit()` | Arrête SysTick sans réinitialiser le compteur logiciel |
| `SysTick_GetTick()` | Retourne le nombre d'interruptions écoulées |
| `SysTick_IncrementTick()` | Incrémente le compteur depuis un gestionnaire SysTick personnalisé |
| `SysTick_DelayMs(ms)` | Attend un nombre de millisecondes de façon bloquante |
| `SysTick_Handler()` | Gestionnaire faible fourni par défaut ; incrémente automatiquement le compteur |

| Paramètre SysTick | Valeurs |
|---|---|
| `source` | `SysTickClockAHB`, `SysTickClockAHBDiv8` |
| Retour d'état | `SysTickOK`, `SysTickError` |

## À savoir avant d'utiliser le driver

- Activez l'horloge d'un port avant d'appeler les autres fonctions sur ce port.
- PA13 et PA14 servent au débogage (SWD). Les reconfigurer peut couper la liaison avec le débogueur.
- Le driver ne doit pas être mélangé avec la HAL dans un même fichier : des noms comme `GPIO_PIN_0` ou `GPIO_PinState` entrent en conflit.

## Limites connues

- Le matériel n'accepte qu'une séquence de verrouillage par port jusqu'au prochain reset. Avec cette fonction, on ne peut donc verrouiller qu'une seule broche par port.
- La validation des paramètres est partielle. Lorsqu'une valeur invalide est détectée, la fonction ne fait rien et ne signale pas d'erreur.
- Les fonctions de configuration et `gpio_togglePin` modifient les registres par lecture-modification-écriture. Une interruption qui touche le même port au même moment peut provoquer une perte de modification. `gpio_setPin` et `gpio_resetPin` sont atomiques.

## Auteur

Orphée
