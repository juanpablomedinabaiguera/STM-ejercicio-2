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
#include "riego.h"
#include "stm32f103xb.h"

int temp_high = 0;
int luz_low = 0;

void temp(agricultura_t* s){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;

    s->temperatura -> CRL &=~ (0xF<<(s->sensor_t)*4);
    s->temperatura -> CRL |=  (0x4<<(s->sensor_t)*4);
    AFIO -> EXTICR[0] |= (0x0<<((s->sensor_t)%4)*4);
    EXTI -> IMR  |=  (1<<(s->sensor_t));
    EXTI -> FTSR &=~ (1<<(s->sensor_t));
    EXTI -> RTSR |=  (1<<(s->sensor_t));

    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_SetPriority(EXTI0_IRQn,0);
}
void EXTI0_IRQHandler(){
    if(EXTI -> PR&(1<<ST)){
        EXTI -> PR |= (1<<ST);
        temp_high=1;
    }
}

void luz (agricultura_t* s){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;

    s->luz -> CRL &=~ (0xF<<(s->sensor_l)*4);
    s->luz -> CRL |=  (0x4<<(s->sensor_l)*4);
    AFIO -> EXTICR[1] |= (1<<(s->sensor_l));
    EXTI -> IMR |= (1<<(s->sensor_l));
    EXTI -> FTSR &=~ (1<<(s->sensor_l));
    EXTI -> RTSR |=  (1<<(s->sensor_l));

    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_SetPriority(EXTI1_IRQn,1);
}
void EXTI1_IRQHandler(){
    if(EXTI -> PR&(1<<SL)){
        EXTI -> PR |= (1<<SL);
        luz_low = 1;

    }
}

void logica (agricultura_t* s){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPBEN;
    
    s->ventilador -> CRL &=~ (0xF<<(s->pin_vent)*4);
    s->ventilador -> CRL |=  (0x1<<(s->pin_vent)*4);

    s->led -> CRL &=~ (0xF<<(s->pin_led)*4);
    s->led -> CRL &=~ (0x1<<(s->pin_led)*4);

    if(temp_high) s->ventilador -> BSRR |= (1<<(s->pin_vent));
    if(luz_low) s->led -> BSRR |= (1<<(s->pin_led));
}