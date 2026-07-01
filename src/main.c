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
#include "delay.h"

agricultura_t sistema;

int main (){
    RCC -> APB2ENR |= RCC_APB2ENR_IOPBEN;

    GPIOB -> CRL &=~ (0xF<<(0)*4);
    GPIOB -> CRL |=  (0x1<<(0)*4);

    GPIOB -> CRL &=~ (0xF<<(1)*4);
    GPIOB -> CRL |=  (0x1<<(1)*4);

    while (1){
        if(temp(&sistema)){
             GPIOB -> BSRR |= (1<<0);
             delay(10000);
             GPIOB -> BSRR |= (1<<(0+16));
        if(luz(&sistema))  GPIOB -> BSRR |= (1<<1);
        }
    }
}