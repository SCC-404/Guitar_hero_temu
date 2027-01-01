"""Simula como sonara una cancion en el zumbador.
   Uso:  python escuchar.py uvata.h
"""
import os
import re
import sys
import wave

FS = 44100
if len(sys.argv) < 2:
    sys.exit("Uso: python escuchar.py cancion.h")
fichero = sys.argv[1]
texto = open(fichero, encoding="utf-8", errors="ignore").read()
texto = re.sub(r"//[^\n]*|/\*.*?\*/", "", texto, flags=re.S)      # sin comentarios

bpm_def = re.search(r"static\s+const\s+Cancion\s+\w+\s*=\s*\{.*?,\s*(\d+)\s*\}", texto, re.S)
if not bpm_def:
    sys.exit("No encuentro el BPM en " + fichero)
bpm = int(bpm_def.group(1))

NOMBRES = ["DO", "DOs", "RE", "REs", "MI", "FA", "FAs", "SOL", "SOLs", "LA", "LAs", "SI"]
frec = {"SIL": 0.0}
for m in range(60, 84):
    frec[NOMBRES[m % 12] + str(m // 12 - 1)] = 440 * 2 ** ((m - 69) / 12)

filas = re.findall(r"\{\s*(\w+)\s*,\s*(\d+)\s*\}", texto)
if not filas:
    sys.exit("No encuentro notas en " + fichero)

audio = bytearray()
t = 0.0                                   # fin de la nota actual, en segundos
for nota, figura in filas:
    ini = len(audio)
    t += int(figura) * 15 / bpm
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
