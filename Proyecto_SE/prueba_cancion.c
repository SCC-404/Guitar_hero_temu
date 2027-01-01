#include <msp430.h>
#include "musica.h"
#include "uvata.h"

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;           // parar watchdog

    DCOCTL = 0;                         // reloj a 8 MHz
    BCSCTL1 = CALBC1_8MHZ;
    DCOCTL = CALDCO_8MHZ;

    TA1CCR0 = 9999;                     // 1 MHz / 10000 = cada 10 ms
    TA1CCTL0 = CCIE;
    TA1CTL = TASSEL_2 | ID_3 | MC_1 | TACLR;

    musica_init();
    musica_toca(&uvata);

    __enable_interrupt();
    while (1) {
        LPM0;
    }
}

#pragma vector = TIMER1_A0_VECTOR
__interrupt void Interrupcion_T1(void)
{
    musica_tick();
}
