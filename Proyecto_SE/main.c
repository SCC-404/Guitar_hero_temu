#include <msp430.h> 
#include <Crystalfontz128x128_ST7735.h>
#include <grlib.h>
#include <HAL_MSP430G2_Crystalfontz128x128_ST7735.h>

typedef enum {
    CARRIL_REPOSO = 0,
    CARRIL_PULSADO,
    CARRIL_LIMPIA
} EstadoBoton;

typedef struct {
    int16_t x;
    int16_t y;
    int16_t radio;
} Diana;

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


/**
 * main.c
 */

Graphics_Context g_sContext;

// 4 rectangulos (los carriles) equispaciados
const Graphics_Rectangle rectangulos[4] = {
    {   4, 34,  28, 122 },
    {  36, 34,  60, 122 },
    {  68, 34,  92, 122 },
    { 100, 34, 124, 122 }
};
const Diana dianas[4] = {
    {  16, 110, 12 },
    {  48, 110, 12 },
    {  80, 110, 12 },
    { 112, 110, 12 }
};

void interfaz_base(void) {
    unsigned char i;
    // Cabecera: cancion a la izquierda, puntuacion a la derecha
        Graphics_setFont(&g_sContext, &g_sFontFixed6x8);
        Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
        Graphics_setBackgroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);

        Graphics_drawString(&g_sContext, (int8_t *)"lore ipsum", AUTO_STRING_LENGTH, 4, 8, OPAQUE_TEXT);
        Graphics_drawString(&g_sContext, (int8_t *)"0000", AUTO_STRING_LENGTH, 98, 8, OPAQUE_TEXT);

        // Linea separadora bajo la cabecera
        Graphics_drawLine(&g_sContext, 0, 24, 127, 24);

        // 4 rectangulos iguales
        for (i=0; i<4; i++) {
            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
            Graphics_fillRectangle(&g_sContext, &rectangulos[i]);
            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);
            Graphics_drawCircle(&g_sContext, dianas[i].x, dianas[i].y, dianas[i].radio);
        }
}

void lee_botones(unsigned char carril[4]) {  // Ahora mismo usamos dos botones a falta de la pcb, los carriles intermedios estan desconectados
    carril[0] = (!(P1IN&BIT1)) ? 1 : 0;
    carril[3] = (!(P1IN&BIT2)) ? 1 : 0;
}

void carril_activado(unsigned char carril) {
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_RED);
    Graphics_fillCircle(&g_sContext, dianas[carril].x, dianas[carril].y, dianas[carril].radio);
}

void repinta(unsigned char carril) {
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
    Graphics_fillCircle(&g_sContext, dianas[carril].x, dianas[carril].y, dianas[carril].radio);

    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_drawCircle(&g_sContext, dianas[carril].x, dianas[carril].y, dianas[carril].radio);
}

int main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer
	Set_Clk(8);
	
	// Timer e interrupciones
	TA1CTL = TASSEL_2 | ID_3 | MC_1;    // SMCLK, DIV=8 (2MHz), UP
	TA1CCR0 = 9999;                    // periodo = 10000: 10 ms
	TA1CCTL0 = CCIE;

    // Pantalla
    Crystalfontz128x128_Init();
    Crystalfontz128x128_SetOrientation(LCD_ORIENTATION_UP);
    Graphics_initContext(&g_sContext, &g_sCrystalfontz128x128);

    Graphics_setBackgroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);
    Graphics_clearDisplay(&g_sContext);
    interfaz_base();

    P1DIR &= ~(BIT1+BIT2);      // botones B1 (P1.1) y B2 (P1.2)
    P1REN |= (BIT1+BIT2);
    P1OUT |= (BIT1+BIT2);

    unsigned char i;
    unsigned char carril[4] = {0};
    EstadoBoton estado[4] = {CARRIL_REPOSO, CARRIL_REPOSO, CARRIL_REPOSO, CARRIL_REPOSO};

    __enable_interrupt();
    while(1) {
        LPM0;
        lee_botones(carril);

        for (i=0; i<4; i++) {
            switch(estado[i]) {
            case CARRIL_REPOSO:
                if(carril[i]) {
                    carril_activado(i);
                    estado[i] = CARRIL_PULSADO;
                }
                break;

            case CARRIL_PULSADO:
                if(!carril[i]) {
                    estado[i] = CARRIL_LIMPIA;
                }
                break;

            case CARRIL_LIMPIA:
                repinta(i);
                estado[i] = CARRIL_REPOSO;
                break;
            }
        }
    }
	return 0;
}

#pragma vector = TIMER1_A0_VECTOR
__interrupt void Interrupcion_T1(void)
{
    LPM0_EXIT;                          // despertar al main
}
