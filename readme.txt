# Sistema de Alineación con ESP32 y Sensor de Efecto Hall (41F)

**Autor / Propietario:** Luis Daniel Brambila Ramos  
**Repositorio:** [Sensor-de-Efecto-Hall](https://github.com/danielbrambila/Sensor-de-Efecto-Hall)

Proyecto desarrollado en **VS Code con PlatformIO** para detectar la alineación magnética utilizando una placa **ESP32 (DevKit V1)** y un sensor de efecto Hall digital **OH41F / 41F** (tipo *latch* / biestable).

---

## Materiales

* **ESP32 DevKit V1** (modelo `esp32dev`)
* **Sensor de efecto Hall 41F** (encapsulado TO-92)
* **Fuente de alimentación externa de 5V**
* **LED indicador** (se puede usar el LED azul integrado en `GPIO 2` o un LED externo con resistencia de **220 Ω**)
* **Imán permanente**
* Protoboard y cables jumper

---

## Conexión y Pinout

Mirando la **cara plana del sensor 41F** (donde están las letras impresas) hacia ti y las patas hacia abajo:

| Pin del sensor 41F | Función | Conexión |
| :--- | :--- | :--- |
| **Pin 1 (Izquierdo)** | `VCC` | **+5V** de la fuente externa |
| **Pin 2 (Central)** | `GND` | **Negativo (–)** de la fuente externa **unido al `GND` de la ESP32** |
| **Pin 3 (Derecho)** | `OUT` | **`GPIO 27` (`D27`)** de la ESP32 (directo, sin resistencia externa) |

### Indicador LED
* **LED integrado:** Ya viene conectado en la placa al **`GPIO 2` (`D2`)** con su propia resistencia protectora.
* **LED externo (opcional):** Pata larga (**ánodo, +**) → resistencia de **220 Ω** → pin elegido (por ejemplo `D4`, `D26`, etc.) y pata corta (**cátodo, –**) → **`GND`**.

---

## Uso de Fuente Externa (5V) y Tierra Común

* El sensor **41F** requiere al menos **4.5V** para operar de forma confiable, por lo que se alimenta con la salida de **5V** de la fuente externa.
* **Tierra común obligatoria:** El negativo (**–**) de la fuente de 5V **debe estar unido** al pin **`GND`** de la ESP32 para que ambas partes compartan la misma referencia de voltaje.
* **Protección de pines (3.3V):** Los pines de señal de la ESP32 solo toleran **3.3V**. **No conectes resistencias pull-up externas hacia los 5V** en el pin `OUT`. El código activa `INPUT_PULLUP` de forma interna para mantener la señal segura en `3.3V`.

---

## Polaridad del Sensor 41F (Comportamiento *Latch*)

El **41F** es un sensor digital **biestable (*latch*)**, lo que significa que tiene "memoria" del último polo magnético que detectó:

* **Al acercar un polo (ej. Sur):** La salida pasa a **`LOW`** y el LED **se enciende** (se mantiene así aunque alejes el imán).
* **Al acercar el polo opuesto (ej. Norte):** La salida pasa a **`HIGH`** y el LED **se apaga** (se mantiene así hasta volver a detectar el primer polo).

### Truco de montaje: Ángulo de 5° para detectar ambos polos en una sola pasada
Si colocas el imán con **los polos orientados hacia el centro** (de frente a la trayectoria) y le das una **inclinación de al menos 5°**, al desplazarse frente al sensor **primero entrará en contacto con un polo** (activando el sensor en `LOW`) y, conforme continúe su avance, **pasará el polo opuesto** (desactivando el sensor en `HIGH`). Esto permite generar el ciclo completo de encendido y apagado con un solo imán en cada pasada.

---

## Configuración en PlatformIO

### `platformio.ini`
```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200