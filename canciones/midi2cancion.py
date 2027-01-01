"""Convierte la melodia de un MIDI en un .h para musica.c
   Instalar:  pip install mido
   Ver pistas:  python midi2cancion.py cancion.mid
   Convertir:   python midi2cancion.py cancion.mid 1
"""
import os
import re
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

# El nombre del .h y de la cancion sale del nombre del .mid
base = os.path.splitext(os.path.basename(sys.argv[1]))[0]
ident = re.sub(r"[^a-z0-9]+", "_", base.lower()).strip("_")
if not ident or ident[0].isdigit():
    ident = "c_" + ident
if ident in ("musica", "main"):
    ident += "_cancion"

with open(ident + ".h", "w") as out:
    g = "CANCION_" + ident.upper() + "_H"
    out.write('#ifndef %s\n#define %s\n\n#include "musica.h"\n\n' % (g, g))
    out.write("static const Nota notas_%s[] = {\n" % ident)
    for i in range(0, len(filas), 4):
        out.write("    " + " ".join("{%s,%d}," % (nombre(n), d) for n, d in filas[i:i+4]) + "\n")
    out.write("};\n\nstatic const Cancion %s = {\n" % ident)
    out.write("    notas_%s,\n    sizeof(notas_%s) / sizeof(notas_%s[0]),\n" % (ident, ident, ident))
    out.write("    %d                          // BPM\n};\n\n#endif\n" % bpm)

seg = sum(d for _, d in filas) * 15 / bpm
print("%s.h: %d filas, %d BPM, %.0f s, unos %d bytes" % (ident, len(filas), bpm, seg, 4 * len(filas)))
if not 1 <= bpm <= 255:
    print("Aviso: el BPM debe estar entre 1 y 255")
