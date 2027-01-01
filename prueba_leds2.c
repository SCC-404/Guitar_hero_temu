#include <msp430.h> 


/**
 * main.c
 */

char score=0;
char poder=0;


void leer_botones(void)
{
    static unsigned char anterior = BIT1 | BIT2;   // sin pulsar = 1 (pull-up)
    unsigned char actual = P1IN & (BIT1 | BIT2);
    unsigned char pulsados = anterior & ~actual;   // paso de 1 a 0

    if (pulsados & BIT2) score++;
    if (pulsados & BIT1) poder = 1;

    anterior = actual;
}


void Set_Clk(char VEL){
    BCSCTL2 = SELM_0 | DIVM_0 | DIVS_0;
    switch(VEL){
    case 1:
        if (CALBC1_1MHZ != 0xFF) {
            DCOCTL = 0x00;
            BCSCTL1 = CALBC1_1MHZ;      /* Set DCO to 1MHz */
            DCOCTL = CALDCO_1MHZ;
        }
        break;
    case 8:

        if (CALBC1_8MHZ != 0xFF) {
            __delay_cycles(100000);
            DCOCTL = 0x00;
            BCSCTL1 = CALBC1_8MHZ;      /* Set DCO to 8MHz */
            DCOCTL = CALDCO_8MHZ;
        }
        break;
    case 12:
        if (CALBC1_12MHZ != 0xFF) {
            __delay_cycles(100000);
            DCOCTL = 0x00;
            BCSCTL1 = CALBC1_12MHZ;     /* Set DCO to 12MHz */
            DCOCTL = CALDCO_12MHZ;
        }
        break;
    case 16:
        if (CALBC1_16MHZ != 0xFF) {
            __delay_cycles(100000);
            DCOCTL = 0x00;
            BCSCTL1 = CALBC1_16MHZ;     /* Set DCO to 16MHz */
            DCOCTL = CALDCO_16MHZ;
        }
        break;
    default:
        if (CALBC1_1MHZ != 0xFF) {
            DCOCTL = 0x00;
            BCSCTL1 = CALBC1_1MHZ;      /* Set DCO to 1MHz */
            DCOCTL = CALDCO_1MHZ;
        }
        break;
    }
    BCSCTL1 |= XT2OFF | DIVA_0;
    BCSCTL3 = XT2S_0 | LFXT1S_2 | XCAP_1;
}


int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

    char estados=0;
    char t_esp=0;
    char T=0;;


    //Configuracion de perifericos

    //Configurar puerto I/O


    P1DIR |= BIT6;
    P2DIR |= BIT2|BIT4|BIT5;

    P2OUT &= ~BIT2; // Amarillo
    P2OUT &= ~BIT4; // Verde
    P2OUT &= ~BIT5; // Azul
    P1OUT &= ~BIT6; // Rojo

    P1REN |=BIT1; //Resistencia pull-up
    P1OUT |=BIT1;

    P1REN |=BIT2; //Resistencia pull-up
    P1OUT |=BIT2;


    //Configurar timer
    Set_Clk(16); //SMCLK a 16MHz
    TA1CTL=TASSEL_2|ID_3| MC_1;         //SMCLK, DIV=8 (2MHz), UP
    TA1CCTL0=CCIE;      //CCIE=1
    TA1CCR0=19999;       //periodo=50000: 1ms aprox 10 ms.

    __bis_SR_register(GIE);

    while(1)
    {

        LPM0;
        leer_botones();



        switch(estados)
        {
        case 0:
            if(score == 5)
            {
                P1OUT |= BIT6; // Rojo
                estados++;
            }
            break;

        case 1:
            if((score == 10))
            {
                P2OUT |= BIT2; // Amarillo
                estados++;
            }
            break;

        case 2:

            if(score == 15)
            {
                estados++;
                P2OUT |= BIT4; // Verde
            }
            break;

        case 3:
            if(score == 20)
            {
                P2OUT |= BIT5; // Azul
                estados++;
                poder = 0;
            }
            break;

        case 4:
            if(poder == 1)
            {
                if(T <= 20)
                {
                    t_esp++;
                    if(t_esp >= 50)
                    {
                        T++;
                        t_esp = 0;
                    }
                    else if(t_esp >= 25)
                    {
                        P2OUT |= BIT2; // Amarillo
                        P2OUT |= BIT4; // Verde
                        P2OUT |= BIT5; // Azul
                        P1OUT |= BIT6; // Rojo
                    }
                    else
                    {
                        P2OUT &= ~BIT2; // Amarillo
                        P2OUT &= ~BIT4; // Verde
                        P2OUT &= ~BIT5; // Azul
                        P1OUT &= ~BIT6; // Rojo

                    }
                }
                else
                {
                    estados = 0;
                    T = 0;
                    poder = 0;
                    score = 0;
                    P2OUT &= ~BIT2; // Amarillo
                    P2OUT &= ~BIT4; // Verde
                    P2OUT &= ~BIT5; // Azul
                    P1OUT &= ~BIT6; // Rojo

                }
            }
            break;



        }



    }


}

char t1 = 0;

#pragma vector=TIMER1_A0_VECTOR
__interrupt void Interrupcion_T1(void)
{

    LPM0_EXIT;
}
