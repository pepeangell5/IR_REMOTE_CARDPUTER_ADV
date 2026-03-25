# 🛰️ IR_REMOTE 2.0 - M5Cardputer Edition

**IR_REMOTE** es una suite avanzada de auditoría e ingeniería inversa para señales infrarrojas, desarrollada específicamente para el **M5Cardputer**. Permite capturar, analizar, almacenar y ejecutar ataques de saturación o fuerza bruta sobre una amplia gama de dispositivos (TV, AC, LEDs).

---

## 🚀 Características Principales (v2.0)
- 📡 **Clonador Inteligente:** Captura y replica protocolos IR (Samsung, NEC, Sony, Gree, etc.).
- 💾 **Gestión de SD:** Guarda, etiqueta y borra tus mandos con persistencia real.
- ⚡ **Ataques de Fuerza Bruta (AC/TV):** Ráfagas de apagado universal para las principales marcas (incluyendo Mirage X3).
- 🌀 **IR Jammer (Inhibidor):** Modo de saturación por barrido de frecuencias (36kHz - 56kHz) para bloquear mandos originales.
- 📊 **Interfaz Dinámica:** Barras de progreso en ataques y animación de "Radar" en el modo Jammer.

---

## 🛠️ Hardware Requerido
- **Unidad Principal:** M5Cardputer (ESP32-S3).
- **Módulo IR:** - **Receptor:** Conectado al **Pin G1**.
  - **Transmisor:** Conectado al **Pin G2**.
  - *(Uso de puerto Grove estándar)*.

---

## 🎮 Guía de Controles (Firmware)

| Tecla | Acción |
| :--- | :--- |
| **1** | **Modo Clonador:** Escucha y replica señales en tiempo real. |
| **2** | **Mis Mandos:** Navega por la lista de mandos guardados en la SD. |
| **3** | **Marcas TV:** Acceso rápido a códigos fijos (Samsung, LG, Sony). |
| **4** | **Herramientas (Tools):** Acceso al menú de ataques (Jammer/Brute Force). |
| **R** | **Record:** Inicia el escáner (Apunta el mando al sensor G1). |
| **S** | **Send:** Reenvía el código que está en la RAM actualmente. |
| **M** | **Memory:** Guarda la captura actual con un nombre personalizado en SD. |
| **ENTER** | Confirma nombres / Dispara código seleccionado en la SD. |
| **X** | **Exterminate:** Abre el menú de confirmación para borrar un mando. |
| **BACKSPACE** | Volver al menú anterior / Borrar caracteres al escribir. |
| **.** (Punto) | Navegar hacia **Abajo** en la lista de la SD. |
| **;** (Punto y coma) | Navegar hacia **Arriba** en la lista de la SD. |

---

## 📖 Tutorial de Funcionamiento

### 1. Clonar un mando por primera vez
1. En el menú principal, presiona **1**.
2. Presiona **R** (Verás el texto "ESCUCHANDO...").
3. Apunta el mando original al sensor del Cardputer y presiona el botón.
4. Si la captura es exitosa, verás el protocolo y el código HEX.
5. Presiona **S** para probar el disparo.

### 2. Guardar en Memoria
1. Una vez capturado el código, presiona **M**.
2. Escribe el nombre (ej: `SAMSUNG_PWR`).
3. Presiona **ENTER**. El código se guardará en `/ir_codes.txt` en tu SD.

### 3. Uso del IR Jammer (Inhibidor)
1. Ve al menú **4 (Tools)** y presiona **J**.
2. Verás una animación de ondas rojas (Radar). El dispositivo está saturando el ambiente con ruido IR.
3. **Nota:** Para máxima efectividad, el Cardputer debe estar más cerca del objetivo que el mando original.

### 4. Apagado Masivo (Brute Force)
1. Ve a **Tools (4)**.
2. Presiona **A** para ráfaga de Aires Acondicionados o **B** para TVs. 
3. El dispositivo recorrerá los códigos de apagado más efectivos mientras muestra el progreso en una barra verde/cian.

---

## 📸 Galería del Proyecto

<p align="center">
  <img src="assets/1.jpg" width="30%" alt="Puertos">
  <img src="assets/2.jpg" width="30%" alt="Modulo ir T/R">
  <img src="assets/3.jpg" width="30%" alt="Cardputer adv + ir">
</p>

---

## ⚖️ Descargo de Responsabilidad
Esta herramienta ha sido creada con fines educativos y de auditoría personal. El uso de este dispositivo para interferir con equipos ajenos sin autorización puede ser inadecuado. El autor no se hace responsable del mal uso de este software.

### 🛠️ Créditos
Desarrollado con ❤️ por **PepeAngell**. 
*Powered by IRremoteESP8266 Library.*