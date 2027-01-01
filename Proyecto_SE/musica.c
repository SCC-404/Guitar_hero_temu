#include <msp430.h>
#include "musica.h"

#define CORTE 3                 // ticks de silencio entre notas

const Cancion *actual;
volatile unsigned char activa;
unsigned int i_nota;
unsigned int semis;             // semicorcheas programadas
unsigned int ticks;             // tiempo desde el inicio (10 ms)
unsigned int t_sig;             // tick en que empieza la siguiente nota

void sonar(unsigned int periodo)
{
    if (periodo == 0) {
        TA0CCTL1 = OUTMOD_0;    // salida a 0: silencio
        return;
    }
    TA0CCR0 = periodo - 1;
    TA0CCR1 = periodo / 2;
    TA0CCTL1 = OUTMOD_7;
    TA0CTL = TASSEL_2 | ID_3 | MC_1 | TACLR;
}

void musica_init(void)
{
    P2DIR |= BIT6;
    P2SEL |= BIT6;
    P2SEL &= ~BIT7;             // P2.7 es el reset de la pantalla
    P2SEL2 &= ~(BIT6 | BIT7);
    sonar(0);
}

void musica_toca(const Cancion *c)
{
    activa = 0;
    sonar(0);
    actual = c;
    i_nota = 0;
    semis = 0;
    ticks = 0;
    t_sig = 0;
    activa = 1;
}

void musica_para(void)
{
    activa = 0;
    sonar(0);
}

unsigned char musica_sonando(void)
{
    return activa;
}

void musica_tick(void)
{
    if (!activa) return;

    if (ticks >= t_sig) {
        if (i_nota >= actual->n_notas) {
            musica_para();
            return;
        }
        sonar(actual->notas[i_nota].periodo);
        semis += actual->notas[i_nota].figura;
        // 1 semicorchea = 1500 / bpm ticks. Se acumula para no derivar
        t_sig = semis * 1500UL / actual->bpm;
        i_nota++;
    } else if (ticks + CORTE >= t_sig) {
        sonar(0);
    }
    ticks++;
}
