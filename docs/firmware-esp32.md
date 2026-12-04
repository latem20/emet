# ESP32 Sensor Node Firmware — Hybrid Offline-First & Cloud Telemetry

> **English:** Documentation for configuring ESP32 field telemetry nodes, mapping sensor variables between local edge ingestion (`servidor-sensores/app/routes.py`) and cloud synchronization (Supabase), and operating configuration vs. telemetry modes.

[English](#english)

---

<a name="english"></a>
## English

### 1. Operating Modes (`firmware/nodos_esp32/src/main.cpp`)

`main.cpp` allows switching between two operating modes:

1. **Configuration Mode:** Configure the node identifier (`sensor_id`), network credentials, and server `API_KEY`.
2. **Telemetry / Working Mode:** Reads configured sensors and transmits payloads to the edge server (`servidor-sensores`) for local persistence and eventual cloud sync.

### 2. Hardware Setup & Best Practices

- **Sensor Count Recommendation:** Keep **no more than 3 sensors per node** when possible to minimize background/electrical noise in readings.
- **Control & Sensor Pins:** Example pin definitions (`PIN_RESET` on GPIO 18 to reset stored node ID, network, and API key credentials; analog/output pins such as `MQ7_PIN`, `MQ135_PIN`, and `LED_PIN`) must be initialized with `pinMode(...)` inside `setup()`.
- **Serial Baud Rate:** Set `Serial.begin(115200)` (adjust if porting to a microcontroller other than ESP32).
- **Note on `setup()` vs. Periodic Sampling:** `setup()` should initialize serial communication, pin modes, and mode selection, while recurring sensor reads and `JsonDocument` payload construction/transmission belong in the main periodic loop/task.

### 3. Payload Mapping: Edge Server (`routes.py`) & Cloud (Supabase)

Variables sent by the node should match what the local offline-first server (`servidor-sensores/app/routes.py`) expects and what is pre-declared on the online cloud target (Supabase):

```cpp
// Example payload structure built on the ESP32 node
JsonDocument doc;
doc["sensor_id"] = userConfig.sensorId;
doc["t_int"] = t_int;     // Internal MCU temperature [°C]
doc["pres"] = pres;       // Barometric pressure [hPa]
doc["t_bmp"] = t_bmp;     // Ambient temperature from BMP180 [°C]
doc["alt"] = alt;         // Approximate altitude [masl / msnm]
doc["co"] = co;           // CO gas sensor reading
doc["co2"] = co2;         // CO2 gas sensor Reading


payload_nube_example = {
    "sensor_id": lectura.sensor_id,               # Node identifier
    "temp_internal": lectura.payload.get("t_int"), # Internal MCU temperature [°C]
    "temp_ds18b20": lectura.payload.get("t_ds18"), # DS18B20 temperature [°C] (ambient / pot substrate)
    "temp_MAX31855": lectura.payload.get("t_mxtj"),# MAX31855 Type-J thermocouple [°C] (industrial)
    "temp_dht11": lectura.payload.get("t_dht"),    # Relative ambient temperature [°C]
    "hum_dht11": lectura.payload.get("h_dht"),     # Relative ambient humidity [%RH]
    "light_lvl": lectura.payload.get("light"),     # Light sensors: BH1750 [lx], XZ-DS01-LUA [lx], AS7341 [PPFD]
    "ppmco_mq9": lectura.payload.get("co"),        # CO gas [ppm]
    "ppmco2_mq135": lectura.payload.get("co2"),    # CO2 gas [ppm]
    "hpa_bmp180": lectura.payload.get("pres"),     # BMP180 barometric pressure [hPa]
    "temp_bmp180": lectura.payload.get("t_bmp"),   # BMP180 ambient temperature [°C]
    "alt_bmp180": lectura.payload.get("alt"),      # BMP180 approximate altitude [masl]
    "hum_gnd": lectura.payload.get("h_gnd"),       # Capacitive soil moisture [%RH]
}
```

### 4. Supported Gas Sensing Categories (Reference)

Gas sensor modules can target different gas families depending on application needs:

- **Combustibles & Hydrocarbons:** CH4, C3H8, C4H10, H2, C2H6, C2H4, C2H2, C2H5OH, CH3OH, C6H6.
- **Common Toxic Gases:** CO, H2S, NH3, Cl2, ClO2, SO2, NO, NO2, HCN, PH3.
- **Atmospheric & Air Quality Gases:** O2, CO2, O3.
- **Specialty & Refrigerant Gases:** HFC, HCFC, HFO, C2H4O, Rn.

---

> **Español:** Documentación para configurar nodos de telemetría ESP32, mapear variables de sensores entre la ingesta local en el servidor de borde (`servidor-sensores/app/routes.py`) y la sincronización en la nube (Supabase), y operar los modos de configuración y trabajo.

[Español](#spanish)

---

<a name="spanish"></a>
## Spanish

### 1. Modos de Operación (`firmware/nodos_esp32/src/main.cpp`)

`main.cpp` permite que el microcontrolador opere en dos modos principales:

1. **Modo de configuración:** Permite definir el identificador del nodo (`sensor_id`), los datos de red y la `API_KEY` del servidor.
2. **Modo de trabajo (telemetría):** Realiza la lectura de los sensores configurados y envía los datos al servidor de borde (`servidor-sensores`) para su registro local y posterior sincronización con la nube.

### 2. Configuración de Hardware y Buenas Prácticas

- **Cantidad de sensores por nodo:** Se recomienda no exceder de 3 sensores por nodo para reducir el ruido de fondo en las lecturas.
- **Pines de control y sensores:** Por ejemplo, `PIN_RESET` en el pin 18 (para borrar credenciales guardadas de ID, red y API Key) y pines de sensores/indicadores (como `MQ7_PIN`, `MQ135_PIN` y `LED_PIN`) deben declararse con `pinMode(...)` en la configuración inicial.
- **Velocidad serial:** Configura `Serial.begin(115200)` (ajústala si utilizas un microcontrolador distinto al ESP32).
- **Nota sobre `setup()` y muestreo periódico:** En `setup()` conviene inicializar el puerto serial, los modos de pin y la selección de modo, mientras que la lectura recurrente de sensores y la construcción/envío del `JsonDocument` se ejecutan de forma periódica en el ciclo principal.

### 3. Definición de Variables: Servidor Híbrido Local (`routes.py`) y Nube (Supabase)

Se recomienda precargar y alinear las variables enviadas por los nodos en `servidor-sensores/app/routes.py` y tener el mismo esquema predeclarado en el servidor en la nube (Supabase):

```cpp
// Ejemplo de cadena JSON armada en el nodo ESP32
JsonDocument doc;
doc["sensor_id"] = userConfig.sensorId;
doc["t_int"] = t_int;     // Temperatura interna del microcontrolador [°C]
doc["pres"] = pres;       // Presión barométrica [hPa]
doc["t_bmp"] = t_bmp;     // Temperatura relativa ambiente del BMP180 [°C]
doc["alt"] = alt;         // Altitud aproximada del dispositivo [msnm]
doc["co"] = co;           // Lectura de gas CO
doc["co2"] = co2;         // Lectura de gas CO2
```

Ejemplo de mapeo en servidor-sensores/app/routes.py para el envío hacia la nube:

```python
payload_nube_example = {
    "sensor_id": lectura.sensor_id,                # Nombre / identificador del nodo
    "temp_internal": lectura.payload.get("t_int"), # Temperatura interna del microcontrolador [°C]
    "temp_ds18b20": lectura.payload.get("t_ds18"), # Sensor DS18B20 [°C] (ambiente o enterrado en maceta)
    "temp_MAX31855": lectura.payload.get("t_mxtj"),# Módulo termocupla tipo J MAX31855 [°C] (grado industrial)
    "temp_dht11": lectura.payload.get("t_dht"),    # Temperatura relativa del ambiente [°C]
    "hum_dht11": lectura.payload.get("h_dht"),     # Humedad relativa del ambiente [%hum]
    "light_lvl": lectura.payload.get("light"),     # Sensores: BH1750 [lx], XZ-DS01-LUA [lx], AS7341 [PPFD]
    "ppmco_mq9": lectura.payload.get("co"),        # Sensor de gas CO [ppm]
    "ppmco2_mq135": lectura.payload.get("co2"),    # Sensor de gas CO2 [ppm]
    "hpa_bmp180": lectura.payload.get("pres"),     # Sensor barométrico BMP180 - presión atmosférica [hPa]
    "temp_bmp180": lectura.payload.get("t_bmp"),   # Sensor barométrico BMP180 - temperatura ambiente [°C]
    "alt_bmp180": lectura.payload.get("alt"),      # Sensor barométrico BMP180 - altitud aproximada [msnm]
    "hum_gnd": lectura.payload.get("h_gnd"),       # Sensor capacitivo de humedad [%hum]
}
```

### 4. Familias de Gases Estudiables (Referencia)

En sensores de gases se pueden abordar distintas familias según el caso de uso:

- **Combustibles e hidrocarburos:** CH4, C3H8, C4H10, H2, C2H6, C2H4, C2H2, C2H5OH, CH3OH, C6H6.
- **Gases tóxicos comunes:** CO, H2S, NH3, Cl2, ClO2, SO2, NO, NO2, HCN, PH3.
- **Gases atmosféricos y de calidad del aire:** O2, CO2, O3.
- **Gases especiales y refrigerantes:** HFC, HCFC, HFO, C2H4O, Rn.