/*Para un proyecto de agricultura urbana en los balcones de Haedo, se necesita diseñar un sistema de control ambiental automatizado
para pequeños invernaderos. El sistema debe mantener las condiciones óptimas para el cultivo de plantas aromáticas.
Se utilizará un sensor de temperatura digital (modelado como un pin de entrada, PA0) que se pondrá en estado alto si la temperatura
supera los 28°C.
Un fotorresistor conectado a un comparador (conectado a PA1) se pondrá en estado alto cuando la luz ambiental sea insuficiente,
sino es un estado alto.
Un ventilador (controlado por PB0) deberá activarse cuando el sensor de temperatura indique calor excesivo. Para evitar ciclos
rápidos de encendido/apagado, una vez que el ventilador arranca, debe funcionar por un mínimo de 1 minuto, incluso si la
temperatura baja.
Un led (PB1) deberá encenderse cuando el sensor de luz indique oscuridad.
Se deberá crear una librería para el manejo del sistema con las siguientes funciones:
temp(): Función que devolverá si la temperatura es baja.
luz(): Función que devolverá algo si la luz es alta
Determine el tipo de estructura de datos que ingresará por las funciones. UNO SOLO PARA TODO EL SISTEMA.
En síntesis deberán sensar los estados de la luz o de la temperatura sólo cuando se los detecte para luego accionar tanto el led en
el primer caso o la temperatura correspondientemente.
*/
#ifndef RIEGO_H
#define RIEGO_H
#include "stm32f103xb.h"

#define ST 0
#define SL 1

typedef struct{

    //sensores
    GPIO_TypeDef* temperatura = GPIOA;
    int sensor_t = 0;
    GPIO_TypeDef* luz = GPIOA;
    int sensor_l = 1;

    //ventilador
    GPIO_TypeDef* ventilador = GPIOB;
    int pin_vent = 0;
    //led
    GPIO_TypeDef* led = GPIOB;
    int pin_led = 1;

}agricultura_t;

void temp(agricultura_t*);
void luz(agricultura_t*);
void logica(agricultura_t*);


#endif