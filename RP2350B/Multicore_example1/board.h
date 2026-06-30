/**
******************************************************************************
* @file           : board.h
* @author         : Andrej Zadnik
* @brief          : Header file for board initialisation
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

#ifndef BOARD_H
#define BOARD_H

/* Private includes --------------------------------------------------------*/

#include "pico/stdio.h"
#include "hardware/gpio.h"
#include "pico/time.h" 

/* Private define ----------------------------------------------------------*/

/* IO */
#define CORE0_PIN    6 // Define used pins on Pico2
#define CORE1_PIN    7 // Define used pins on Pico2

/* Private typedef ---------------------------------------------------------*/

/* Private variables -------------------------------------------------------*/

/* Private function prototypes ---------------------------------------------*/

void board_init(void);

#endif // BOARD_H