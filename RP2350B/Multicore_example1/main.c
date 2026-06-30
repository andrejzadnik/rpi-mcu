/**
******************************************************************************
* @file           : main.c
* @author         : 
* @brief          : Main program body
******************************************************************************
* @attention
*
* Copyright (c) 2026 .
* All rights reserved.
*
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

#include <main.h>

/* Private define ----------------------------------------------------------*/

/* Private typedef ---------------------------------------------------------*/

/* Private variables -------------------------------------------------------*/

/* Private function prototypes ---------------------------------------------*/
void core1_loop(void);

/* Private function definition ---------------------------------------------*/

/**
 *****************************************************************************
 * core1_loop
 * @brief  Code running on CORE1
 * @param  None
 * @retval None
 *****************************************************************************
 */
void core1_loop() {
    while (1) {
        gpio_put(CORE1_PIN, 1);
        sleep_us(1000);
        gpio_put(CORE1_PIN, 0);
        sleep_us(1000);
    }
}

/* Private user code -------------------------------------------------------*/
int main(void)
{
    board_init(); // Initialize Pico2 board

    /* CORE1 code */
    multicore_launch_core1(core1_loop); // Lanch CORE1 loop

    /* CORE0 code */
    while(1) 
    {  
        gpio_put(CORE0_PIN, 1);
        sleep_us(500);
        gpio_put(CORE0_PIN, 0);
        sleep_us(500);
    }
    return 0;
}
