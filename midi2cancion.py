"""Convierte la melodia de un MIDI en cancion.h
   Instalar:  pip install mido
   Ver pistas:  python midi2cancion.py cancion.mid
   Convertir:   python midi2cancion.py cancion.mid 1
"""
import sys
import mido

MAX_NOTAS = 1000                       # margen para que quepa en flash
NOMBRES = ["DO", "DOs", "RE", "REs", "MI", "FA",
           "FAs", "SOL", "SOLs", "LA", "LAs", "SI"]

if len(sys.argv) < 2:
    sys.exit(__doc__)
mid = mido.MidiFile(sys.argv[1])

if len(sys.argv) < 3:                  # solo listar las pistas
    for i, pista in enumerate(mid.tracks):
        n = sum(1 for m in pista if m.type == "note_on" and m.velocity > 0)
        print(i, pista.name or "(sin nombre)", "-", n, "notas")
    sys.exit()

tempo = next((m.tempo for p in mid.tracks for m in p if m.type == "set_tempo"), 500000)
bpm = round(mido.tempo2bpm(tempo))
semi = mid.ticks_per_beat / 4          # ticks MIDI por semicorchea

# 1. Intervalos de cada nota, en semicorcheas
t, abiertas, notas = 0, {}, []
for m in mido.merge_tracks([mid.tracks[int(sys.argv[2])]]):
    t += m.time
    if m.type == "note_on" and m.velocity > 0 and m.channel != 9:
        abiertas[m.note] = t
    elif m.type in ("note_on", "note_off") and m.note in abiertas:
        ini = abiertas.pop(m.note)
        notas.append((round(ini / semi), round(t / semi), m.note))
if not notas:
    sys.exit("Esa pista no tiene notas")

# 2. Una sola voz: en cada semicorchea, la nota mas aguda (None = silencio)
voz = [None] * max(f for _, f, _ in notas)
ataque = set()
for ini, fin, n in notas:
    for s in range(ini, fin):
        if voz[s] is None or n > voz[s]:
            voz[s] = n
    ataque.add(ini)
while voz and voz[0] is None:          # quita el silencio inicial
    voz.pop(0)
    ataque = {a - 1 for a in ataque}

# 3. Agrupa en filas (nota, duracion)
filas = []
for s, n in enumerate(voz):
    nueva = not filas or filas[-1][0] != n or (n is not None and s in ataque)
    if nueva or filas[-1][1] == 255:   # la figura cabe en un byte
        filas.append([n, 1])
    else:
        filas[-1][1] += 1
if len(filas) > MAX_NOTAS:
    print("Aviso: se recorta a", MAX_NOTAS, "filas")
    filas = filas[:MAX_NOTAS]

def nombre(n):
    if n is None:
        return "SIL"
    while n < 60:                      # lleva la nota a DO4..SI5
        n += 12
    while n > 83:
        n -= 12
    return NOMBRES[n % 12] + str(n // 12 - 1)

with open("cancion.h", "w") as out:
    out.write('#ifndef CANCION_H\n#define CANCION_H\n#include <stdint.h>\n#include "config.h"\n\n')
    out.write("#define BPM %d\n\n" % bpm)
    out.write("typedef struct { uint16_t periodo; uint8_t figura; } Nota;\n\n")
    out.write("#define NOTA(f) ((uint16_t)(TIMER_HZ / (f)))\n#define SIL 0\n")
    for n in range(60, 84):
        out.write("#define %s NOTA(%.2f)\n" % (nombre(n), 440 * 2 ** ((n - 69) / 12)))
    out.write("\nstatic const Nota cancion[] = {\n")
    for i in range(0, len(filas), 4):
        out.write("    " + " ".join("{%s,%d}," % (nombre(n), d) for n, d in filas[i:i+4]) + "\n")
    out.write("};\n\n#define N_NOTAS (sizeof(cancion) / sizeof(cancion[0]))\n#endif\n")

seg = sum(d for _, d in filas) * 15 / bpm
print("cancion.h: %d filas, %d BPM, %.0f s, unos %d bytes" % (len(filas), bpm, seg, 4 * len(filas)))
if seg > 600:
    print("Aviso: pasa de 10 min, el contador de 16 bits se desborda")
