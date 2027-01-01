#ifndef MUSICA_H
#define MUSICA_H

#define TIMER_HZ 1000000UL      // Timer0: SMCLK 8 MHz / 8

typedef struct {
    unsigned int periodo;       // cuentas del timer (0 = silencio)
    unsigned char figura;       // duracion en semicorcheas
} Nota;

typedef struct {
    const Nota *notas;
    unsigned int n_notas;
    unsigned char bpm;
} Cancion;

#define NOTA(f) ((unsigned int)(TIMER_HZ / (f)))
#define SIL 0
#define DO4 NOTA(261.63)
#define DOs4 NOTA(277.18)
#define RE4 NOTA(293.66)
#define REs4 NOTA(311.13)
#define MI4 NOTA(329.63)
#define FA4 NOTA(349.23)
#define FAs4 NOTA(369.99)
#define SOL4 NOTA(392.00)
#define SOLs4 NOTA(415.30)
#define LA4 NOTA(440.00)
#define LAs4 NOTA(466.16)
#define SI4 NOTA(493.88)
#define DO5 NOTA(523.25)
#define DOs5 NOTA(554.37)
#define RE5 NOTA(587.33)
#define REs5 NOTA(622.25)
#define MI5 NOTA(659.26)
#define FA5 NOTA(698.46)
#define FAs5 NOTA(739.99)
#define SOL5 NOTA(783.99)
#define SOLs5 NOTA(830.61)
#define LA5 NOTA(880.00)
#define LAs5 NOTA(932.33)
#define SI5 NOTA(987.77)

void musica_init(void);                 // configura el zumbador (P2.6)
void musica_toca(const Cancion *c);     // empieza una cancion y vuelve enseguida
void musica_tick(void);                 // llamar cada 10 ms (ISR de Timer1)
void musica_para(void);
unsigned char musica_sonando(void);           // 1 mientras quede cancion

#endif
