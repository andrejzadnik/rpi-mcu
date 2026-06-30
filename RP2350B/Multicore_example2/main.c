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

/* Commands for inter-core communication via hardware FIFO (to enable/disable CORE1) */
#define CMD_STOP_CORE1  0
#define CMD_START_CORE1 1

/* Private typedef ---------------------------------------------------------*/

/* Private variables -------------------------------------------------------*/

/* Private function prototypes ---------------------------------------------*/
void core1_loop(void);

/* Private function definition ---------------------------------------------*/

/**
 *****************************************************************************
 * core1_loop
 * @brief  Code running on CORE1 (Continuously monitor BTN_PIN and update the shared variable when button is pressed)
 * @param  None
 * @retval None
 *****************************************************************************
 */
void core1_loop() 
{
    uint32_t msg;
    uint8_t blinking_is_active = 0;

    while (1) 
    {
        if(blinking_is_active == 0)
        {
            //Retreave 32bit inter-core communication message from hardware FIFO queue
            // If no message freeze the CPU core until a message arrive (pointor to the global variable/structure can be pased by converting it into a 32bit value)
            msg = multicore_fifo_pop_blocking(); 
            if(msg == CMD_START_CORE1){
                blinking_is_active = 1;
            }
        }

        else if(blinking_is_active == 1)
        {
            //Check if CORE0 send a new message to the hardware FIFO queue
            if (multicore_fifo_rvalid()){
                //Retreave 32bit inter-core communication message from hardware FIFO queue
                msg = multicore_fifo_pop_blocking();
                if(msg == CMD_STOP_CORE1){
                    blinking_is_active = 0;
                    gpio_put(LED, 0); //LED is OFF
                    continue; //skip rest of the code (LED toggle) and jump to the beginning of while loop
                }
            }

            //LED blinking every 500 ms
            gpio_put(LED, !gpio_get(LED));
            sleep_ms(500); 
        }      
    }
}

/* Private user code -------------------------------------------------------*/
int main(void)
{
    board_init(); // Initialize Pico2 board

    /* CORE1 code */
    multicore_launch_core1(core1_loop); // Lanch CORE1 loop

    uint8_t update_core1_state = 0;
    uint8_t led_is_blinking = 0;

    /* CORE0 code */
    while(1) 
    {  
        // Is button pressed
        if(gpio_get(BTN) == 0) 
        {
            // LED is blinking
            if(led_is_blinking == 0){
                multicore_fifo_push_blocking((uint32_t)CMD_START_CORE1); // Push the command to CORE1
                led_is_blinking = 1;
            }
        } 
        else
        {
            // LED is off
            led_is_blinking = 0;
            multicore_fifo_push_blocking((uint32_t)CMD_STOP_CORE1); // Push the command to CORE1
        }
        
        sleep_ms(20); //USER_BTN debounce
    }
    return 0;
}
