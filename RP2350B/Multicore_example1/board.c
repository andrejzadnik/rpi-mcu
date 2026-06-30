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

    /* CORE0_PIN */
    gpio_init(CORE0_PIN);
    gpio_set_dir(CORE0_PIN,GPIO_OUT); //configured as OUTPUT (GPIO output is set via gpio_put(CORE0_PIN,<value>); function)
    gpio_put(CORE0_PIN,0); //initial state is OFF

    /* CORE1_PIN */
    gpio_init(CORE1_PIN);
    gpio_set_dir(CORE1_PIN,GPIO_OUT); //configured as OUTPUT (GPIO output is set via gpio_put(CORE1_PIN,<value>); function)
    gpio_put(CORE1_PIN,0); //initial state is OFF
}