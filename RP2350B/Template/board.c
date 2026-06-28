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

    /* USER_LED */
    gpio_init(USER_LED_PIN);
    gpio_set_dir(USER_LED_PIN,GPIO_OUT); //configured as OUTPUT
    gpio_put(USER_LED_PIN,0); //initial state is OFF
}