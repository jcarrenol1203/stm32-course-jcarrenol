/*
 * TallerV2GPIO.c
 *
 *  Created on: May 22, 2026
 *      Author: jacl
 */

#include "stdint.h"
#include "stm32f4xx.h"
#include "stdio.h"

//Definicion variables
uint8_t variable = 0;
uint8_t num1 = 6; //num1 debe ser mayor a num2
uint8_t num2 = 1;
char op = '*'; // '' si es una palabra y "" si son más de una
uint8_t resultado = 0;

uint8_t led0 = 0;
uint8_t led1 = 0;
uint8_t led2 = 0;
uint8_t led3 = 0;
uint8_t led4 = 0;
uint8_t led5 = 0;
uint8_t led6 = 0;
uint8_t led7 = 0;

//Cabecera funciones
void init_RCC(void);
void init_PORTA(void);
void init_PORTB(void);
void init_PORTC(void);
int calcular (uint8_t num1, uint8_t num2, char op);
void mostrar(void);



int main(void){
	init_RCC();
	init_PORTA();
	init_PORTB();
	init_PORTC();

	resultado = calcular(num1, num2, op);
	while(1){
		mostrar();
	}

	return 0;
}

//Definición funciones
void init_RCC(void){
	RCC->AHB1ENR |= (0b1 << 0); //Encender la señal de reloj del GPIOA
	RCC->AHB1ENR |= (0b1 << 1); //Encender la señal de reloj para GPIOB
	RCC->AHB1ENR |= (0b1 << 2); //GPIOC

}
void init_PORTA(void){
	/*
	 * Para el PA5
	 */
	GPIOA->MODER &= ~(0b11 << 5*2); //Limpiar registros de MODER5
	GPIOA->MODER |= (0b1 << 5*2); //Poner [0,1] en

	GPIOA->OTYPER &= ~(0b1 << 5);

	GPIOA->OSPEEDR &= ~(0b11 << 5*2);
	GPIOA->OSPEEDR |= (0b10 << 5*2);

	GPIOA->PUPDR &= ~(0b11 << 5*2);

	GPIOA->ODR |= (0b1 <<5);

	/*
	 * Para el PA6
	 */

	GPIOA->MODER &= ~(0b11 << 6*2); //Limpiar registros de MODER5
	GPIOA->MODER |= (0b1 << 6*2); //Poner [0,1] en

	GPIOA->OTYPER &= ~(0b1 << 6);

	GPIOA->OSPEEDR &= ~(0b11 << 6*2);
	GPIOA->OSPEEDR |= (0b10 << 6*2);

	GPIOA->PUPDR &= ~(0b11 << 6*2);

	GPIOA->ODR |= (0b1 << 6);

	/*
	 * Para el PA7
	 */
	GPIOA->MODER &= ~(0b11 << 7*2); //Limpiar registros de MODER5
	GPIOA->MODER |= (0b1 << 7*2); //Poner [0,1] en

	GPIOA->OTYPER &= ~(0b1 << 7);

	GPIOA->OSPEEDR &= ~(0b11 << 7*2);
	GPIOA->OSPEEDR |= (0b10 << 7*2);

	GPIOA->PUPDR &= ~(0b11 << 7*2);

	GPIOA->ODR |= (0b1 << 7);

	/*
	 * Para el PA8
	 */

	GPIOA->MODER &= ~(0b11 << 8*2); //Limpiar registros de MODER5
	GPIOA->MODER |= (0b1 << 8*2); //Poner [0,1] en

	GPIOA->OTYPER &= ~(0b1 << 8);

	GPIOA->OSPEEDR &= ~(0b11 << 8*2);
	GPIOA->OSPEEDR |= (0b10 << 8*2);

	GPIOA->PUPDR &= ~(0b11 << 8*2);

	GPIOA->ODR |= (0b1 << 8);

	/*
	 * Para el PA9
	 */
	GPIOA->MODER &= ~(0b11 << 9*2); //Limpiar registros de MODER5
	GPIOA->MODER |= (0b1 << 9*2); //Poner [0,1] en

	GPIOA->OTYPER &= ~(0b1 << 9);

	GPIOA->OSPEEDR &= ~(0b11 << 9*2);
	GPIOA->OSPEEDR |= (0b10 << 9*2);

	GPIOA->PUPDR &= ~(0b11 << 9*2);

	GPIOA->ODR |= (0b1 << 9);


}

void init_PORTB(void){
	/*
	 * Para el PB6
	 */

	GPIOB->MODER &= ~(0b11 << 6*2); //Limpiar registros de MODER5
	GPIOB->MODER |= (0b1 << 6*2); //Poner [0,1] en

	GPIOB->OTYPER &= ~(0b1 << 6);

	GPIOB->OSPEEDR &= ~(0b11 << 6*2);
	GPIOB->OSPEEDR |= (0b10 << 6*2);

	GPIOB->PUPDR &= ~(0b11 << 6*2);

	GPIOB->ODR |= (0b1 << 6);

	/*
	 * Para el PB8
	 */

	GPIOB->MODER &= ~(0b11 << 8*2); //Limpiar registros de MODER5
	GPIOB->MODER |= (0b1 << 8*2); //Poner [0,1] en

	GPIOB->OTYPER &= ~(0b1 << 8);

	GPIOB->OSPEEDR &= ~(0b11 << 8*2);
	GPIOB->OSPEEDR |= (0b10 << 8*2);

	GPIOB->PUPDR &= ~(0b11 << 8*2);

	GPIOB->ODR |= (0b1 << 8);

	/*
	 *Para el PB9
	 */
	GPIOB->MODER &= ~(0b11 << 9*2); //Limpiar registros de MODER5
	GPIOB->MODER |= (0b1 << 9*2); //Poner [0,1] en

	GPIOB->OTYPER &= ~(0b1 << 9);

	GPIOB->OSPEEDR &= ~(0b11 << 9*2);
	GPIOB->OSPEEDR |= (0b10 << 9*2);

	GPIOB->PUPDR &= ~(0b11 << 9*2);

	GPIOB->ODR |= (0b1 << 9);

}

void init_PORTC(void){

	/*
	 * Para el PC7
	 */

	GPIOC->MODER &= ~(0b11 << 7*2); //Limpiar registros de MODER5
	GPIOC->MODER |= (0b1 << 7*2); //Poner [0,1] en

	GPIOC->OTYPER &= ~(0b1 << 7);

	GPIOC->OSPEEDR &= ~(0b11 << 7*2);
	GPIOC->OSPEEDR |= (0b10 << 7*2);

	GPIOC->PUPDR &= ~(0b11 << 7*2);

	GPIOC->ODR |= (0b1 << 7);


}

int calcular (uint8_t num1, uint8_t num2, char op){
	if (op == '+'){
		return num1 + num2;
	}

	else if (op == '-'){
		return num1 - num2;
	}

	else if (op == '*'){
		return num1 * num2;
	}

	else if (op == '/'){
		return num1 / num2;
	}

	else{
		return 0;
	}
}

void mostrar(void){

	led0 = (resultado >> 0) & (0b1); //PB8
	led1 = (resultado >> 1) & (0b1); //PB9
	led2 = (resultado >> 2) & (0b1); //PA6
	led3 = (resultado >> 3) & (0b1); //PA7
	led4 = (resultado >> 4) & (0b1); //PB6
	led5 = (resultado >> 5) & (0b1); //PC7
	led6 = (resultado >> 6) & (0b1); //PA9
	led7 = (resultado >> 7) & (0b1); //PA8

	if(led0){
		GPIOB->ODR |= (0b1 << 8);

	}
	else{
		GPIOB->ODR &= ~(0b1 << 8);

	}
	if(led1){
		GPIOB->ODR |= (0b1 << 9);

	}
	else{
		GPIOB->ODR &= ~(0b1 << 9);

	}
	if(led2){
		GPIOA->ODR |= (0b1 << 6);

	}
	else{
		GPIOA->ODR &= ~(0b1 << 6);

	}
	if(led3){
		GPIOA->ODR |= (0b1 << 7);

	}
	else{
		GPIOA->ODR &= ~(0b1 << 7);

	}
	if(led4){
		GPIOB->ODR |= (0b1 << 6);

	}
	else{
		GPIOB->ODR &= ~(0b1 << 6);

	}
	if(led5){
		GPIOC->ODR |= (0b1 << 7);

	}
	else{
		GPIOC->ODR &= ~(0b1 << 7);

	}	led0 = (resultado >> 0) & (0b1); //PB8
	led1 = (resultado >> 1) & (0b1); //PB9
	led2 = (resultado >> 2) & (0b1); //PA6
	led3 = (resultado >> 3) & (0b1); //PA7
	led4 = (resultado >> 4) & (0b1); //PB6
	led5 = (resultado >> 5) & (0b1); //PC7
	led6 = (resultado >> 6) & (0b1); //PA9
	led7 = (resultado >> 7) & (0b1); //PA8

	if(led6){
		GPIOA->ODR |= (0b1 << 9);

	}
	else{
		GPIOA->ODR &= ~(0b1 << 9);

	}
	if(led7){
		GPIOA->ODR |= (0b1 << 8);

	}
	else{
		GPIOA->ODR &= ~(0b1 << 8);

	}


}
