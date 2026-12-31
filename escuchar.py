"""Simula como sonara cancion.h en el zumbador.
   Uso:  python escuchar.py            (lee cancion.h)
         python escuchar.py otra.h
"""
import os
import re
import sys
import wave

FS = 44100
fichero = sys.argv[1] if len(sys.argv) > 1 else "cancion.h"
texto = open(fichero, encoding="utf-8", errors="ignore").read()
texto = re.sub(r"//[^\n]*|/\*.*?\*/", "", texto, flags=re.S)      # sin comentarios

bpm_def = re.search(r"#define\s+BPM\s+(\d+)", texto)
bpm = int(bpm_def.group(1)) if bpm_def else 120

frec = {"SIL": 0.0}
for nombre, f in re.findall(r"#define\s+(\w+)\s+NOTA\(([\d.]+)\)", texto):
    frec[nombre] = float(f)

figuras = {"SEMICORCHEA": 1, "CORCHEA": 2, "CORCHEA_P": 3, "NEGRA": 4,
           "NEGRA_P": 6, "BLANCA": 8, "BLANCA_P": 12, "REDONDA": 16}

filas = re.findall(r"\{\s*(\w+)\s*,\s*(\w+)\s*\}", texto.split("cancion[]")[-1])
if not filas:
    sys.exit("No encuentro notas en " + fichero)

audio = bytearray()
t = 0.0                                   # fin de la nota actual, en segundos
for nota, figura in filas:
    ini = len(audio)
    t += figuras.get(figura, int(figura) if figura.isdigit() else 4) * 15 / bpm
    n = int(t * FS) - ini
    sonando = n - int(0.03 * FS)          # 30 ms de separacion, como en la placa
    f = frec[nota]
    for i in range(n):
        if f and i < sonando:             # onda cuadrada
            audio.append(168 if (i * f / FS) % 1 < 0.5 else 88)
        else:
            audio.append(128)             # silencio

with wave.open("cancion.wav", "wb") as w:
    w.setnchannels(1)
    w.setsampwidth(1)
    w.setframerate(FS)
    w.writeframes(bytes(audio))

print("cancion.wav creado: %d notas, %d BPM, %.1f s" % (len(filas), bpm, t))
if hasattr(os, "startfile"):              # en Windows lo abre solo
    os.startfile("cancion.wav")
