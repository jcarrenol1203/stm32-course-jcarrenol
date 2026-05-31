#include <stdint.h>
#include "stm32f4xx.h"
#include "stdio.h"


//Definición Variables




//Definición funciones

void init_hardware(void);

//Main

int main(void){
	init_hardware();



	while(1){


		GPIOA->ODR |= (0b1 << 5);

		for (uint32_t i = 0; i<5000000; i++);

		GPIOA->ODR &= ~(0b1 << 5);

		for (uint32_t i = 0; i<5000000; i++);


	}

	return 0;
}




//Funciones

void init_hardware(void){

	RCC->AHB1ENR |= (0b1<<0); //Enciende la señal del reloj para GPIOA

	RCC->AHB1ENR |= (0b1<<2); //Enciende la señal del reloj para GPIOC

	/*
	 * Para PA5
	 */

	GPIOA->MODER &= ~ (0b11 << 5*2); //Ponemos en 0 (por precaución) estos registros.
	GPIOA->MODER |= (0b1 << 5*2); //Ponemos el MODER5 en [0,1


	GPIOA->OTYPER &= ~ (0b1 << 5); //Output push/pull

	GPIOA->OSPEEDR &= ~(0b11 << 5*2); // Limpia los bits 10 y 11
	GPIOA->OSPEEDR |= (0b1 << 11); //Fast Speed

	GPIOA->PUPDR &= ~ (0b11 << 5*2); //No PUPDR

	GPIOA->ODR |= (0b1 << 5); //Salida en Alto


	/*
	 * Para PC13
	 */


	GPIOC->MODER &= ~ (0b11 << 13*2); //Ponemos en 0 (por precaución) estos registros. (input)
	GPIOC->PUPDR &= ~ (0b11 << 5*2); //No PUPDR
}
