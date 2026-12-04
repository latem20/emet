# Emet — Offline-First IoT Sensor Network & Edge Analytics

## Emet — Red IoT de Sensores y Analítica de Borde Offline-First

[English](#english) | [Español](#español)

---

<a name="english"></a>

## English

### 1. Project Overview

Emet is a modular, offline-first IoT platform designed for environmental and agronomic monitoring in locations where internet connectivity may be intermittent, restricted, or unavailable.

The project combines distributed sensor nodes with a locally managed edge server to collect, store, process, and synchronize field data. Its architecture prioritizes local operation and data availability, reducing dependence on permanent cloud connectivity.

Emet focuses on the sensing, telemetry, edge-computing, and data-management layers of an IoT system. It is designed to operate independently of critical industrial automation and physical actuation systems, while allowing integration with third-party technologies through suitable interfaces.

### 2. Architecture and Project Scope

The platform follows a modular architecture organized around two distinct domains:

#### 2.1 Sensor Network and Edge Computing — This Repository

This repository implements the monitoring and data-management infrastructure:

- **Distributed sensor nodes:** ESP32-based nodes acquire environmental and agronomic measurements.
- **Sensor data acquisition:** Field nodes collect readings and transmit structured data to the local server.
- **Offline-first operation:** The architecture prioritizes local data collection and storage during connectivity interruptions, according to the capabilities implemented in each module.
- **Edge server:** A local server built with Python and Flask receives and manages sensor data.
- **Local persistence:** SQLite provides local database storage.
- **Cloud synchronization:** Supabase is used as a synchronization target.
- **Data management:** The platform provides a foundation for local data custody, traceability, backup, and controlled synchronization.

#### 2.2 Industrial Automation and Physical Actuation — Integration Domain

Physical actuation and critical process-control systems are outside the implementation scope of this repository.

This domain may include irrigation equipment, pumps, HVAC systems, lighting controllers, ventilation equipment, industrial PLCs, and other commercial automation technologies.

Emet does not replace these systems. Its monitoring infrastructure can be integrated with suitable third-party technologies when the required interfaces and deployment conditions are available.

### 3. Repository Structure

The project is organized into the following main modules:

```text
emet/
├── servidor-sensores/
│   ├── app/                       # Flask application, models, API routes and web resources
│   ├── scripts/                   # Database backup scripts
│   ├── .env.example               # Environment configuration template
│   ├── .gitignore
│   ├── check_health.ps1           # Server diagnostics
│   ├── config.py                  # Server configuration
│   ├── docker-compose.yml         # Container orchestration
│   ├── Dockerfile                 # Server container image
│   ├── README.md                  # Server module documentation
│   ├── requirements.txt           # Python dependencies
│   ├── run.py                     # Application entry point
│   └── sync_task.py               # Cloud synchronization task
│
├── firmware-esp32/
│   └── nodos_esp32/
│       ├── include/               # Header files
│       ├── lib/                   # Project-specific libraries
│       ├── src/                   # Firmware source code
│       ├── test/                  # Tests
│       ├── platformio.ini         # PlatformIO configuration
│       └── README.md              # Firmware documentation
│
└── docs/
    └── DEPLOYMENT_AND_TROUBLESHOOTING.md
```

### 4. Quick Start — Edge Server

The following steps start the local server using Docker Compose.

##### Step 1. Configure environment variables

From the repository root, enter the server directory and create your local `.env` file:

```bash
cd servidor-sensores
cp .env.example .env
```

Edit `.env` and configure the required environment variables. Do not add spaces around the `=` sign.

Example:

```env
SENSOR_API_KEY=your_local_api_key
```

Use a private value for your deployment. Never commit real credentials or `.env` files to the repository.

##### Step 2. Start the containers

From the `servidor-sensores/` directory, run:

```bash
docker-compose up -d
```

This command starts the services defined in `docker-compose.yml` in detached mode.

##### Step 3. Check server health

On Windows, run the diagnostic script from the same directory using PowerShell:

```powershell
.\check_health.ps1
```

If a problem occurs, inspect the container status and logs before proceeding.

### 5. Security and Deployment Considerations

The following areas should be considered when configuring and reviewing a deployment:

- **API authentication:** Review the `X-API-KEY` authentication mechanism used by the sensor data API. Ensure that the firmware and server use matching credentials.
- **Secrets management:** Keep API keys, passwords, and deployment-specific environment variables out of version control.
- **Persistent storage:** Verify the database and backup paths, Docker volume mappings, file permissions, and data persistence.
- **Database reliability:** Review SQLite concurrency behavior, backup procedures, and recovery processes.
- **Network exposure:** Restrict access to the server and its services according to the requirements of the local network.
- **Firewall configuration:** Allow only the network traffic required for communication between sensor nodes and the edge server.
- **Cloud synchronization:** Review synchronization behavior, error handling, and the consistency of local and remote data.

These items describe areas for security and operational review; they do not constitute a certification or guarantee of security.

### 6. Documentation

For detailed configuration, implementation, and troubleshooting information, consult the documentation in each module:

| Document | Description |
|---|---|
| `servidor-sensores/README.md` | Edge server installation, configuration, and operation. |
| `firmware-esp32/nodos_esp32/README.md` | ESP32 firmware, PlatformIO configuration, and sensor payload mapping. |
| `docs/DEPLOYMENT_AND_TROUBLESHOOTING.md` | Deployment instructions, common problems, troubleshooting procedures, and operational commands. |

For deployment issues involving Docker, WSL2, SQLite, persistent storage, environment variables, or ESP32 connectivity, start with the deployment and troubleshooting guide.

### 7. Project Scope

Emet provides the monitoring and data-management foundation of an IoT architecture. It does not implement industrial control logic, physical actuators, safety interlocks, or automatic regulatory certification.

Its modular design allows the platform to grow with additional sensor nodes, monitoring variables, and compatible integrations.

---

<a name="español"></a>

## Español

### 1. Descripción del Proyecto

Emet es una plataforma IoT modular y *offline-first*, diseñada para el monitoreo ambiental y agronómico en lugares donde la conexión a internet puede ser intermitente, limitada o inexistente.

El proyecto integra nodos de sensores distribuidos con un servidor de borde de gestión local para recopilar, almacenar, procesar y sincronizar datos de campo. Su arquitectura prioriza la operación local y la disponibilidad de la información, reduciendo la dependencia de una conexión permanente con la nube.

Emet se concentra en las capas de sensado, telemetría, computación de borde y gestión de datos de una arquitectura IoT. Está diseñado para funcionar independientemente de los sistemas críticos de automatización industrial y actuación física, permitiendo su integración con tecnologías de terceros mediante interfaces adecuadas.

### 2. Arquitectura y Alcance del Proyecto

La plataforma utiliza una arquitectura modular organizada en dos dominios diferenciados:

#### 2.1 Red de Sensores y Computación de Borde — Este Repositorio

Este repositorio implementa la infraestructura de monitoreo y gestión de datos:

- **Nodos de sensores distribuidos:** Nodos basados en ESP32 que adquieren mediciones ambientales y agronómicas.
- **Adquisición de datos:** Los nodos de campo recopilan lecturas y transmiten datos estructurados al servidor local.
- **Operación offline-first:** La arquitectura prioriza la recopilación y el almacenamiento local de datos durante las interrupciones de conectividad, de acuerdo con las capacidades implementadas en cada módulo.
- **Servidor de borde:** Un servidor local desarrollado con Python y Flask recibe y gestiona los datos de los sensores.
- **Persistencia local:** SQLite proporciona almacenamiento local para la base de datos.
- **Sincronización en la nube:** Supabase se utiliza como destino de sincronización.
- **Gestión de datos:** La plataforma proporciona una base para la custodia local de información, trazabilidad, respaldos y sincronización controlada.

#### 2.2 Automatización Industrial y Actuación Física — Dominio de Integración

La actuación física y los sistemas críticos de control de procesos están fuera del alcance de implementación de este repositorio.

Este dominio puede incluir equipos de riego, bombas, sistemas HVAC, controladores de iluminación, ventilación, PLC industriales y otras tecnologías comerciales de automatización.

Emet no reemplaza estos sistemas. Su infraestructura de monitoreo puede integrarse con tecnologías de terceros cuando existan interfaces compatibles y se cumplan las condiciones necesarias para cada instalación.

### 3. Estructura del Repositorio

El proyecto está organizado en los siguientes módulos principales:

```text
emet/
├── servidor-sensores/
│   ├── app/                       # Aplicación Flask, modelos, rutas API y recursos web
│   ├── scripts/                   # Scripts de respaldo de la base de datos
│   ├── .env.example               # Plantilla de configuración del entorno
│   ├── .gitignore
│   ├── check_health.ps1           # Diagnóstico del servidor
│   ├── config.py                  # Configuración del servidor
│   ├── docker-compose.yml         # Orquestación de contenedores
│   ├── Dockerfile                 # Imagen del contenedor del servidor
│   ├── README.md                  # Documentación del módulo servidor
│   ├── requirements.txt           # Dependencias de Python
│   ├── run.py                     # Punto de entrada de la aplicación
│   └── sync_task.py               # Tarea de sincronización en la nube
│
├── firmware-esp32/
│   └── nodos_esp32/
│       ├── include/               # Archivos de cabecera
│       ├── lib/                   # Bibliotecas específicas del proyecto
│       ├── src/                   # Código fuente del firmware
│       ├── test/                  # Pruebas
│       ├── platformio.ini         # Configuración de PlatformIO
│       └── README.md              # Documentación del firmware
│
└── docs/
    └── DEPLOYMENT_AND_TROUBLESHOOTING.md
```

### 4. Inicio Rápido — Servidor de Borde

Los siguientes pasos permiten iniciar el servidor local utilizando Docker Compose.

##### Paso 1. Configurar las variables de entorno

Desde la raíz del repositorio, ingresa al directorio del servidor y crea tu archivo `.env` local:

```bash
cd servidor-sensores
cp .env.example .env
```

Edita el archivo `.env` y configura las variables de entorno requeridas. No agregues espacios alrededor del signo `=`.

Ejemplo:

```env
SENSOR_API_KEY=tu_clave_api_local
```

Utiliza un valor privado para tu instalación. Nunca subas credenciales reales ni archivos `.env` al repositorio.

##### Paso 2. Iniciar los contenedores

Desde el directorio `servidor-sensores/`, ejecuta:

```bash
docker-compose up -d
```

Este comando inicia en segundo plano los servicios definidos en `docker-compose.yml`.

##### Paso 3. Verificar el estado del servidor

En Windows, ejecuta el script de diagnóstico desde el mismo directorio utilizando PowerShell:

```powershell
.\check_health.ps1
```

Si se presenta algún problema, revisa el estado de los contenedores y sus registros antes de continuar.

### 5. Consideraciones de Seguridad y Despliegue

Durante la configuración y revisión de una instalación deben considerarse los siguientes aspectos:

- **Autenticación de API:** Revisa el mecanismo de autenticación `X-API-KEY` utilizado por la API de recepción de datos de sensores. Comprueba que el firmware y el servidor utilicen credenciales coincidentes.
- **Gestión de secretos:** Mantén las API keys, contraseñas y variables privadas de cada instalación fuera del control de versiones.
- **Almacenamiento persistente:** Verifica las rutas de la base de datos y los respaldos, los mapeos de volúmenes de Docker, los permisos y la persistencia de la información.
- **Confiabilidad de la base de datos:** Revisa la concurrencia de SQLite, los procedimientos de respaldo y los procesos de recuperación.
- **Exposición de red:** Restringe el acceso al servidor y sus servicios según los requisitos de la red local.
- **Configuración del firewall:** Permite únicamente el tráfico de red necesario para la comunicación entre los nodos de sensores y el servidor de borde.
- **Sincronización en la nube:** Revisa el comportamiento de la sincronización, el manejo de errores y la consistencia entre los datos locales y remotos.

Estos puntos identifican áreas que deben revisarse desde el punto de vista operativo y de seguridad; no constituyen una certificación ni una garantía de seguridad.

### 6. Documentación

Para consultar información detallada sobre configuración, implementación y solución de problemas, revisa la documentación de cada módulo:

| Documento | Descripción |
|---|---|
| `servidor-sensores/README.md` | Instalación, configuración y operación del servidor de borde. |
| `firmware-esp32/nodos_esp32/README.md` | Firmware ESP32, configuración de PlatformIO y correspondencia de los datos de sensores. |
| `docs/DEPLOYMENT_AND_TROUBLESHOOTING.md` | Instrucciones de despliegue, problemas frecuentes, procedimientos de solución y comandos operativos. |

Para problemas relacionados con Docker, WSL2, SQLite, almacenamiento persistente, variables de entorno o conectividad del ESP32, consulta primero la guía de despliegue y solución de problemas.

### 7. Alcance del Proyecto

Emet proporciona la infraestructura de monitoreo y gestión de datos de una arquitectura IoT. No implementa la lógica de control industrial, los actuadores físicos, los sistemas de seguridad de procesos ni una certificación regulatoria automática.

Su diseño modular permite ampliar la plataforma mediante nuevos nodos de sensores, variables de monitoreo e integraciones compatibles.
