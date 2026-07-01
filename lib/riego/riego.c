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

volatile int temp_high = 0;
volatile int luz_low = 0;

int temp(agricultura_t* s){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;

    s->temperatura -> CRL &=~ (0xF<<(s->sensor_t)*4);
    s->temperatura -> CRL |=  (0x4<<(s->sensor_t)*4);
    AFIO -> EXTICR[0] |= (0x0<<((s->sensor_t)%4)*4);
    EXTI -> IMR  |=  (1<<(s->sensor_t));
    EXTI -> FTSR &=~ (1<<(s->sensor_t));
    EXTI -> RTSR |=  (1<<(s->sensor_t));

    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_SetPriority(EXTI0_IRQn,0);

    return temp_high;
}
void EXTI0_IRQHandler(){
    if(EXTI -> PR&(1<<ST)){
        EXTI -> PR |= (1<<ST);
        temp_high=1;
    }
}

int luz (agricultura_t* s){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;

    s->luz -> CRL &=~ (0xF<<(s->sensor_l)*4);
    s->luz -> CRL |=  (0x4<<(s->sensor_l)*4);
    AFIO -> EXTICR[1] |= (1<<(s->sensor_l));
    EXTI -> IMR |= (1<<(s->sensor_l));
    EXTI -> FTSR &=~ (1<<(s->sensor_l));
    EXTI -> RTSR |=  (1<<(s->sensor_l));

    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_SetPriority(EXTI1_IRQn,1);

    return luz_low;
}
void EXTI1_IRQHandler(){
    if(EXTI -> PR&(1<<SL)){
        EXTI -> PR |= (1<<SL);
        luz_low = 1;

    }
}