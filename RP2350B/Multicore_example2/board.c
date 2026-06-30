/**
******************************************************************************
* @file           : board.c
* @author         : Andrej Zadnik
* @brief          : Source file for board initialisation
******************************************************************************
* @attention
*
* Copyright (c) 2026 Andrej Zadnik.
* All rights reserved.
*
* This software is licensed under terms that can be found in the LICENSE file
* in the root directory of this software component.
* If no LICENSE file comes with this software, it is provided AS-IS.
*
******************************************************************************
* @RevisionHistory
*
*
*
*
******************************************************************************
*/

/* Private includes --------------------------------------------------------*/

#include <board.h>

/* Private define ----------------------------------------------------------*/

/* Private typedef ---------------------------------------------------------*/

/* Private variables -------------------------------------------------------*/

/* Private function prototypes ---------------------------------------------*/

/* Private function definition ---------------------------------------------*/

/**
 *****************************************************************************
 * board_init
 * @brief Initialize board peripherals
 * @param  None
 * @retval None
 *****************************************************************************
 */
void board_init(void)
{
    /* --- Set GPIO pins --- */

    /* LED_PIN (CORE0) */
    gpio_init(LED);
    gpio_set_dir(LED,GPIO_OUT); //configured as OUTPUT (GPIO output is set via gpio_put(LED_PIN,<value>); function)
    gpio_put(LED,0); //initial state is OFF

    /* BTN_PIN (CORE1) */
    gpio_init(BTN);
    gpio_set_dir(BTN,GPIO_IN); //configured as INPUT (GPIO input can be checked by using gpio_get(BTN_PIN) function)
    //gpio_pull_down(BTN_PIN); //enable pull down resistor on BTN_PIN
    gpio_pull_up(BTN); //enable pull up resistor on BTN_PIN

}