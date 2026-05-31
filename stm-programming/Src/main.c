#include "stm32f4xx.h"
#include "stdio.h"
#include "stdint.h"

//Variables
uint8_t cambiacolor = 0;
uint8_t numeroled = 0;
uint8_t titilar = 0;

//Funciones cabeceras
void init_hardware(void);
void cambiarcolor(void);

int main(void){
	init_hardware();


	while(1){

		if (cambiacolor){
			cambiarcolor();
			cambiacolor = 0;
		}

	}

	return 0;
}

//Funciones

void init_hardware(void){

	/*
	 * RCC
	 */
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;  //GPIOA
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN; //GPIOB

	/*
	 * GPIOA (PA6)
	 */

	GPIOA->MODER &= ~GPIO_MODER_MODE6;
	GPIOA->MODER |= GPIO_MODER_MODE6_0;

	GPIOA->OTYPER &= ~GPIO_OTYPER_OT6;

	GPIOA->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR6;
	GPIOA->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR6_1;

	GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD6;

	GPIOA->ODR |= GPIO_ODR_OD6;



	/*
	 * GPIOB
	 */

	//PB8


	GPIOB->MODER &= ~GPIO_MODER_MODE8;
	GPIOB->MODER |= GPIO_MODER_MODE8_0;

	GPIOB->OTYPER &= ~GPIO_OTYPER_OT8;

	GPIOB->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR8;
	GPIOB->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR8_1;

	GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD8;

	GPIOB->ODR |= GPIO_ODR_OD8;


	/*
	 * PB9
	 */

	GPIOB->MODER &= ~GPIO_MODER_MODE9;
	GPIOB->MODER |= GPIO_MODER_MODE9_0;

	GPIOB->OTYPER &= ~GPIO_OTYPER_OT9;

	GPIOB->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR9;
	GPIOB->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR9_1;

	GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD9;

	GPIOB->ODR |= GPIO_ODR_OD9;


	/*
	 * TIM2
	 */
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	TIM2->PSC = 16000-1; //1000Hz (0.001s) 1ms
	TIM2->ARR = 5000-1; //5s
	TIM2->DIER |= TIM_DIER_UIE;

	NVIC_EnableIRQ(TIM2_IRQn);//DOnde buscar este nombre
	TIM2->CR1 |= TIM_CR1_CEN;

}

void TIM2_IRQHandler(void){
	if ((TIM2->SR & TIM_SR_UIF)){

		TIM2->SR &= ~ TIM_SR_UIF;

		cambiacolor = 1;

	}

}

void cambiarcolor(void){

	switch(numeroled){
	case(0): //Verde (A6)
							GPIOB->ODR &= ~GPIO_ODR_OD8;
	GPIOB->ODR &= ~GPIO_ODR_OD9;
	GPIOA->ODR |= GPIO_ODR_OD6;
	numeroled ++;
	TIM2->ARR -= 4000;
	break;

	case(1): //Titilar
	GPIOA->ODR ^= GPIO_ODR_OD6;
	titilar++;
	if (titilar == 4){
		numeroled++;

		titilar = 0;
	}
	break;


	case(2):
		TIM2->ARR += 4000;
		            		GPIOB->ODR &= ~GPIO_ODR_OD8;
	GPIOB->ODR |= GPIO_ODR_OD9;
	GPIOA->ODR &= ~GPIO_ODR_OD6;
	numeroled ++;
	break;

	case(3):
			            		GPIOB->ODR |= GPIO_ODR_OD8;
	GPIOB->ODR &= ~GPIO_ODR_OD9;
	GPIOA->ODR &= ~GPIO_ODR_OD6;
	numeroled = 0;
	break;
	default:
		numeroled = 0;
		break;





	}

}
