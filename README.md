<<<<<<< HEAD
# Simulacion RS485 a ThingsBoard

Firmware ESP-IDF para un ESP32-C6 que simula la solicitud periodica de datos por RS485 y publica la respuesta como telemetria en ThingsBoard.

## Flujo principal

1. El dispositivo inicializa NVS, GPIO, WiFi, UART/RS485 y MQTT.
2. Cada 3 segundos envia la peticion `GET_DATA\n` por RS485.
3. Espera una respuesta JSON por UART con este formato:

```json
{"temp":25.4,"hum":60.2}
```

4. Valida y parsea `temp` y `hum`.
5. Publica la telemetria en ThingsBoard por MQTT en `v1/devices/me/telemetry`.

## Estructura

- `main/main.c`: arranque de la aplicacion y coordinacion general.
- `main/include/app_config.h`: WiFi, MQTT, pines y parametros RS485.
- `main/wifi_manager.c`: conexion WiFi en modo STA.
- `main/thingsboard.c`: cliente MQTT y publicacion de telemetria.
- `main/rs485_simulator.c`: inicializacion UART, peticion RS485 y lectura de respuestas.
- `main/telemetry_pipeline.c`: colas FreeRTOS, parseo JSON y envio a ThingsBoard.
- `main/board_io.c`: GPIO de actividad y control DE/RE del transceptor RS485.

## Configuracion actual

- WiFi SSID: `Seb`
- WiFi password: `12345678`
- Broker MQTT: `mqtt://10.76.91.156:1883`
- UART: `UART_NUM_1`, 9600 baudios, 8N1
- TX: GPIO 22
- RX: GPIO 23
- DE/RE: GPIO 2
- Actividad: GPIO 15

Los valores estan centralizados en `main/include/app_config.h`.

## Compilacion

Desde una terminal con ESP-IDF cargado:

```powershell
idf.py build
```

Si el proyecto se movio de carpeta, elimina o regenera `build/` antes de compilar para evitar rutas antiguas en `CMakeCache.txt`.
=======
Based in: https://github.com/BRAYANPISSO02/Wi-Fi-HaLow-IoT-Telemetry-Gateway-for-DLMS-COSEM-Smart-Meters?tab=readme-ov-file#-estructura-del-repositorio
>>>>>>> 2007757561f42100fb8707809f1a6776a149b17d
