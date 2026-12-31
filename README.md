# Guitar Hero (MSP430G2553)

Proyecto para la asignatura de **Sistemas Electrónicos** de 3º de **GIERM**.

## Cómo usar

1. Descarga o clona este repositorio.
2. Abre el proyecto `Proyecto_SE/` en **Code Composer Studio**.
3. Compila y sube el programa a una placa **MSP430G2553**.

### Hardware necesario
* **MSP430G2553** (LaunchPad).
* **Educational BoosterPack MK II** (para la pantalla ST7735).
* **PCB con 4 botones** conectada al BoosterPack para controlar los 4 carriles del juego *(modo con PCB todavía no implementado)*.

---

## Releases

### V0.1

* Interfaz base en pantalla con 4 carriles y prueba funcional con 2 botones del BoosterPack.
* **`midi2cancion.py`**: script en Python que lee un archivo `.midi` y lo convierte a un archivo de cabecera (`.h`) para poder usarlo en el proyecto más adelante.
* **`escuchar.py`**: script en Python que simula cómo sonaría la canción en la placa a través del buzzer.