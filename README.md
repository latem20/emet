# Emet --- Offline-First IoT Sensor Network & Edge Analytics

# Emet --- Red IoT de Sensores y Analítica de Borde Offline-First

> **English:** Emet is a modular, offline-first IoT platform for
> environmental and agronomic monitoring. It combines distributed sensor
> nodes with a locally governed edge server to collect, store, process,
> and synchronize field data---even when internet connectivity is
> unavailable. The project focuses on the sensing, data acquisition,
> edge-computing, and data-governance layer of an IoT architecture. It
> is designed to operate independently of critical automation and
> actuator systems, while allowing integration with suitable third-party
> technologies through defined interfaces.
>
> **Español:** Emet es una plataforma IoT modular y offline-first para
> el monitoreo ambiental y agronómico. Combina nodos de sensores
> distribuidos con un servidor de borde de gestión local para recopilar,
> almacenar, procesar y sincronizar datos de campo, incluso cuando no
> hay conexión a internet. El proyecto se concentra en la capa de
> sensado, adquisición de datos, computación de borde y gobernabilidad
> de la información dentro de una arquitectura IoT. Está diseñado para
> operar independientemente de los sistemas críticos de automatización y
> actuación, y permite integrarse con tecnologías de terceros mediante
> interfaces adecuadas.

[English](#english) \| [Español](#español)

------------------------------------------------------------------------

`<a name="english">`{=html}`</a>`{=html} \## English

## 1. Executive summary

Emet provides an open, modular infrastructure for collecting and
managing environmental and agronomic data in locations where
connectivity may be intermittent, restricted, or unavailable.

The platform addresses a specific gap in many IoT deployments: access to
reliable, locally available sensor data and control over how that data
is stored, processed, audited, and synchronized. Rather than depending
entirely on a permanent cloud connection, Emet prioritizes local
operation and keeps data acquisition running during network outages.

The repository covers **Layer 2: sensor hardware, field telemetry, edge
software, and data management**. It does not implement the physical
actuation or critical process-control layer. That layer can be provided
by existing industrial automation products, controllers, actuators, and
commercial platforms selected according to the requirements of each
installation.

## 2. Architecture and scope

Emet follows a decoupled, two-layer architecture. The separation is
intended to prevent monitoring, experimentation, and data-processing
workloads from interfering with safety-critical or production control
systems.

### 2.1 Layer 1 --- Industrial automation and actuation (integration domain)

Industrial automation and actuation technologies are already available
from established manufacturers and technology providers. Depending on
the application, this layer may include:

-   Automated irrigation valves, pumps, and dosing equipment.
-   HVAC and environmental climate-control systems.
-   Photoperiod and cultivation lighting controllers.
-   Ventilation and air-handling equipment.
-   Access control and perimeter-security systems.
-   Industrial PLCs, dedicated controllers, and commercial automation
    platforms.

These systems are responsible for executing physical actions and
maintaining their own operational and safety logic. Emet does not
replace them and does not require a specific manufacturer or platform. A
deployment may use existing commercial technologies and, where
appropriate, integrate monitoring data or exchange information through
supported APIs, protocols, gateways, or other interfaces.

**Scope boundary:** Layer 1 equipment, its control logic, and its
physical outputs are not implemented in this repository. Their
selection, configuration, validation, and integration depend on the
requirements and architecture of each deployment.

### 2.2 Layer 2 --- Sensor network, edge computing, and data governance (this repository)

This repository implements the sensing and data-management layer:

-   **Distributed field nodes:** ESP32-based telemetry nodes, with
    RP2040 support considered within the broader hardware architecture,
    acquire readings from environmental sensors and custom capacitive
    soil-moisture probes.
-   **Sensor acquisition:** Nodes collect environmental and agronomic
    variables and transmit structured readings to the local server.
-   **Offline-first operation:** Field data can be buffered locally when
    the network or server is temporarily unavailable, according to the
    firmware's implemented buffering behavior.
-   **Edge server:** A Raspberry Pi 4B-class edge computer hosts the
    server stack using Docker and Flask.
-   **Local persistence:** SQLite provides local data storage, reducing
    dependence on continuous internet access.
-   **Cloud synchronization:** Supabase is used as a cloud
    synchronization target, while the local edge server remains the
    operational data-collection point.
-   **Data governance:** The architecture is intended to support local
    data custody, controlled access, traceability, auditing, and
    deliberate synchronization between local and cloud environments.

The edge server and field nodes form a parallel monitoring network. They
are logically and operationally separated from the critical control
loops of Layer 1.

### 2.3 High-level data flow

``` text
Environmental and agronomic sensors
              |
              v
      Field telemetry nodes
          (ESP32)
              |
       Local network link
              |
              v
       Emet edge server
     (Raspberry Pi / Docker)
              |
       Flask API + SQLite
              |
       Local data management
              |
       Optional synchronization
              |
              v
           Supabase

Layer 1 automation and actuators:
Independent commercial systems.
Integration is deployment-specific and is not implemented by this repository.
```

## 3. Project objectives

-   **Reliable field data acquisition:** Collect environmental and
    agronomic readings through distributed sensor nodes.
-   **Offline-first operation:** Keep local data acquisition and storage
    available during internet interruptions, within the capabilities of
    the deployed nodes and server.
-   **Local data governance:** Keep a locally managed copy of
    operational data and define how access, retention, backup, and
    synchronization are handled.
-   **Traceability and auditability:** Maintain structured records that
    can support historical analysis, operational review, and
    traceability workflows.
-   **Edge analytics readiness:** Provide a local software foundation
    for processing and analyzing data close to where it is generated.
-   **Interoperability:** Keep the monitoring layer decoupled from
    specific actuator brands or automation vendors, allowing integration
    where interfaces and deployment requirements permit.
-   **Modularity and scalability:** Support expansion to additional
    sensor types, field nodes, and monitoring scenarios.

## 4. Intended applications

The initial application context is controlled-environment agriculture,
where environmental and agronomic variables need to be monitored
consistently.

The modular architecture can also be adapted to other monitoring
scenarios, such as:

-   Environmental monitoring in agricultural and production facilities.
-   Soil-moisture and microclimate monitoring.
-   Residential and building-comfort monitoring.
-   Infrastructure and community telemetry.
-   Perimeter or facility status monitoring, when suitable sensors and
    interfaces are provided.

The specific sensors, data models, retention policies, and integrations
must be selected and validated for each use case.

## 5. Traceability and regulated environments

Emet is designed to support data collection, historical records, local
data custody, and audit-oriented workflows that may be useful in
regulated agricultural or pharmaceutical production environments.

The platform can contribute to traceability processes associated with
frameworks such as **EU GACP and GMP**. However, using Emet does not by
itself certify regulatory compliance. Compliance depends on the complete
installation, validated procedures, calibrated equipment, access
controls, data-integrity measures, documentation, and applicable
quality-management systems.

Emet's role is to provide a configurable monitoring and data-management
infrastructure without taking over the critical control functions of the
production environment.

## 6. Technology stack

  -----------------------------------------------------------------------
  Component               Technology / platform   Role
  ----------------------- ----------------------- -----------------------
  Field microcontrollers  ESP32; RP2040 within    Sensor-node processing
                          the broader             and telemetry
                          architecture            

  Firmware development    PlatformIO / C++        Embedded firmware
                                                  project

  Edge hardware           Raspberry Pi 4B         Local server and
                                                  data-management host

  Containerization        Docker / Docker Compose Service deployment and
                                                  isolation

  Backend                 Python / Flask          Local API and
                                                  application services

  Database                SQLite                  Local data persistence

  Cloud synchronization   Supabase                Remote data
                                                  synchronization target

  Real-time clock         DS3231                  Timekeeping support for
                                                  deployments requiring
                                                  an independent RTC

  Sensor interfaces       Depends on the selected Environmental and
                          sensor and node         agronomic data
                          hardware                acquisition
  -----------------------------------------------------------------------

The exact hardware and software configuration may vary between
deployments. Consult the module-level documentation and configuration
files for the implemented details.

## 7. Repository structure

The following tree represents the project structure described by this
repository's documentation:

``` text
emet/
├── servidor-sensores/         # Edge server: Flask API, SQLite, synchronization and backups
│   ├── app/                   # App initialization, models, X-API-KEY routes, db_tools, static and templates
│   ├── scripts/               # Backup scripts (backup_db.sh)
│   ├── .env.example           # Environment-variable template (placeholder values only)
│   ├── .gitignore             # Git ignore rules
│   ├── check_health.ps1       # Server health and connectivity diagnostic script
│   ├── config.py              # Server configuration
│   ├── docker-compose.yml     # Multi-container orchestration
│   ├── Dockerfile             # Container image definition
│   ├── README.md              # Server module documentation
│   ├── requirements.txt       # Python dependencies
│   ├── run.py                 # Application entry point
│   └── sync_task.py           # Cloud synchronization task
├── firmware-esp32/
│   └── nodos_esp32/           # PlatformIO firmware project for ESP32 nodes
│       ├── include/           # Header files
│       ├── lib/               # Project-specific libraries
│       ├── src/               # Firmware source (main.cpp, main_backup.txt)
│       ├── test/              # Unit and integration tests
│       ├── .gitignore         # Git ignore rules
│       ├── platformio.ini     # PlatformIO board and build configuration
│       └── README.md          # Firmware and payload mapping guide (ES/EN)
└── docs/                      # Infrastructure setup and troubleshooting guides
```

### 7.1 Main repository modules

-   **`servidor-sensores/`:** Local edge-server implementation,
    including the API, database persistence, backup routines, and cloud
    synchronization task.
-   **`firmware-esp32/nodos_esp32/`:** Embedded firmware project for
    ESP32 field nodes, managed with PlatformIO.
-   **`docs/`:** Technical documentation for infrastructure
    configuration, deployment, and troubleshooting.

## 8. Documentation

Consult the module documentation for implementation and operating
details:

  ------------------------------------------------------------------------------
  Document                                   Description
  ------------------------------------------ -----------------------------------
  `servidor-sensores/README.md`              Edge server setup, configuration,
                                             and operation.

  `firmware-esp32/nodos_esp32/README.md`     ESP32 firmware, configuration, and
                                             sensor-payload mapping.

  `docs/DEPLOYMENT_AND_TROUBLESHOOTING.md`   Deployment architecture, common
                                             problems, solutions, and
                                             operational commands.
  ------------------------------------------------------------------------------

## 9. Security and deployment notes

-   Do not commit real `.env` files, API keys, passwords, or other
    secrets.
-   Use `.env.example` as a template and create a deployment-specific
    `.env` locally.
-   Restrict access to the server API and network services according to
    the deployment's security requirements.
-   Configure backups and verify that they can be restored; the
    existence of backup files alone does not establish recoverability.
-   Validate sensor calibration, timestamps, network behavior, and data
    integrity before using readings for operational or regulated
    decisions.
-   Treat cloud synchronization as a managed data flow. Define which
    data is synchronized, when synchronization occurs, and how failures
    or conflicts are handled.

## 10. Scope summary

  -----------------------------------------------------------------------
  Included in this repository         Outside this repository
  ----------------------------------- -----------------------------------
  Sensor-node firmware and telemetry  Physical actuators and their output
                                      circuits

  Environmental and agronomic data    Industrial control logic and safety
  acquisition                         interlocks

  Local edge server and API           Vendor-specific automation
                                      platforms

  SQLite persistence and backup       Installation and commissioning of
  tooling                             commercial control equipment

  Cloud synchronization task          Guaranteed integration with every
                                      third-party product

  Monitoring data management and      Regulatory certification or
  governance foundations              automatic GACP/GMP compliance
  -----------------------------------------------------------------------

------------------------------------------------------------------------

`<a name="español">`{=html}`</a>`{=html} \## Español

## 1. Resumen ejecutivo

Emet proporciona una infraestructura abierta y modular para recopilar y
gestionar datos ambientales y agronómicos en lugares donde la
conectividad puede ser intermitente, limitada o inexistente.

La plataforma aborda una necesidad específica de muchos despliegues IoT:
disponer de datos confiables provenientes de sensores, accesibles
localmente, y mantener el control sobre cómo se almacenan, procesan,
auditan y sincronizan. En lugar de depender completamente de una
conexión permanente a la nube, Emet prioriza la operación local y
mantiene la adquisición de datos durante las interrupciones de red.

Este repositorio comprende la **Capa 2: hardware de sensores, telemetría
de campo, software de borde y gestión de datos**. No implementa la
actuación física ni la capa de control crítico de procesos. Esta última
puede ser proporcionada por productos de automatización industrial,
controladores, actuadores y plataformas comerciales existentes,
seleccionados según los requisitos de cada instalación.

## 2. Arquitectura y alcance

Emet utiliza una arquitectura desacoplada de dos capas. Esta separación
busca evitar que las tareas de monitoreo, experimentación y
procesamiento de datos interfieran con los sistemas de control críticos
o de producción.

### 2.1 Capa 1 --- Automatización industrial y actuación (dominio de integración)

Actualmente existen tecnologías comerciales consolidadas para
automatización industrial y actuación física, ofrecidas por fabricantes
y proveedores especializados. Según la aplicación, esta capa puede
incluir:

-   Válvulas, bombas y equipos de dosificación para riego automatizado.
-   Sistemas HVAC y equipos de climatización ambiental.
-   Controladores de iluminación y fotoperiodo.
-   Sistemas de ventilación y tratamiento de aire.
-   Sistemas de control de acceso y seguridad perimetral.
-   PLC industriales, controladores dedicados y plataformas comerciales
    de automatización.

Estos sistemas son responsables de ejecutar las acciones físicas y
mantener su propia lógica operativa y de seguridad. Emet no los
reemplaza ni exige utilizar un fabricante o plataforma determinados.
Cada instalación puede utilizar tecnologías comerciales existentes y,
cuando corresponda, integrar datos de monitoreo o intercambiar
información mediante API, protocolos, gateways u otras interfaces
compatibles.

**Límite del alcance:** Los equipos de la Capa 1, su lógica de control y
sus salidas físicas no están implementados en este repositorio. Su
selección, configuración, validación e integración dependen de los
requisitos y de la arquitectura de cada instalación.

### 2.2 Capa 2 --- Red de sensores, computación de borde y gobernabilidad de datos (este repositorio)

Este repositorio implementa la capa de sensado y gestión de información:

-   **Nodos de campo distribuidos:** Nodos de telemetría basados en
    ESP32, con soporte RP2040 contemplado dentro de la arquitectura
    general de hardware, que adquieren datos de sensores ambientales y
    sondas capacitivas de humedad de suelo diseñadas a medida.
-   **Adquisición de datos:** Los nodos recopilan variables ambientales
    y agronómicas y transmiten lecturas estructuradas al servidor local.
-   **Operación offline-first:** Los datos de campo pueden almacenarse
    temporalmente en los nodos cuando la red o el servidor no están
    disponibles, de acuerdo con las capacidades de almacenamiento
    implementadas en el firmware.
-   **Servidor de borde:** Un equipo de computación de borde de la clase
    Raspberry Pi 4B aloja los servicios del servidor mediante Docker y
    Flask.
-   **Persistencia local:** SQLite proporciona almacenamiento local de
    datos y reduce la dependencia de una conexión permanente a internet.
-   **Sincronización en la nube:** Supabase se utiliza como destino de
    sincronización, mientras el servidor local de borde permanece como
    punto operativo de recepción de datos.
-   **Gobernabilidad de datos:** La arquitectura busca permitir custodia
    local de la información, control de acceso, trazabilidad, auditoría
    y sincronización deliberada entre los entornos local y remoto.

El servidor de borde y los nodos de campo conforman una red paralela de
monitoreo. Esta red se mantiene separada, tanto lógica como
operativamente, de los lazos de control crítico de la Capa 1.

### 2.3 Flujo general de datos

``` text
Sensores ambientales y agronómicos
              |
              v
       Nodos de telemetría
           (ESP32)
              |
       Enlace de red local
              |
              v
       Servidor de borde Emet
     (Raspberry Pi / Docker)
              |
       API Flask + SQLite
              |
       Gestión local de datos
              |
       Sincronización opcional
              |
              v
           Supabase

Automatización y actuadores de Capa 1:
Sistemas comerciales independientes.
La integración depende de cada instalación y no está implementada en este repositorio.
```

## 3. Objetivos del proyecto

-   **Adquisición confiable de datos de campo:** Recopilar lecturas
    ambientales y agronómicas mediante nodos de sensores distribuidos.
-   **Operación offline-first:** Mantener la adquisición y el
    almacenamiento local durante interrupciones de internet, dentro de
    las capacidades de los nodos y del servidor desplegados.
-   **Gobernabilidad local de datos:** Conservar una copia de los datos
    bajo gestión local y definir cómo se administran el acceso, la
    retención, los respaldos y la sincronización.
-   **Trazabilidad y auditabilidad:** Mantener registros estructurados
    que permitan análisis históricos, revisión operativa y procesos de
    trazabilidad.
-   **Preparación para analítica de borde:** Proporcionar una base de
    software local para procesar y analizar datos cerca del lugar donde
    se generan.
-   **Interoperabilidad:** Mantener la capa de monitoreo desacoplada de
    marcas específicas de actuadores o proveedores de automatización,
    permitiendo integraciones cuando las interfaces y los requisitos de
    instalación lo permitan.
-   **Modularidad y escalabilidad:** Facilitar la incorporación de
    nuevos tipos de sensores, nodos de campo y escenarios de monitoreo.

## 4. Aplicaciones previstas

El contexto inicial de aplicación es la agricultura en entorno
controlado, donde es necesario monitorear de forma consistente variables
ambientales y agronómicas.

La arquitectura modular también puede adaptarse a otros escenarios de
monitoreo, por ejemplo:

-   Monitoreo ambiental en instalaciones agrícolas y productivas.
-   Monitoreo de humedad del suelo y microclima.
-   Monitoreo de confort en viviendas y edificios.
-   Telemetría de infraestructura y servicios comunitarios.
-   Monitoreo del estado de instalaciones o perímetros, cuando se
    disponga de sensores e interfaces adecuados.

Los sensores, modelos de datos, políticas de retención e integraciones
específicas deben seleccionarse y validarse para cada caso de uso.

## 5. Trazabilidad y entornos regulados

Emet está diseñado para facilitar la adquisición de datos, los registros
históricos, la custodia local de información y los flujos de trabajo
orientados a auditoría que pueden ser útiles en entornos de producción
agrícola o farmacéutica regulados.

La plataforma puede contribuir a procesos de trazabilidad asociados con
marcos como **EU GACP y GMP**. Sin embargo, utilizar Emet no constituye
por sí mismo una certificación ni garantiza el cumplimiento normativo.
La conformidad depende de la instalación completa, los procedimientos
validados, los equipos calibrados, los controles de acceso, las medidas
de integridad de datos, la documentación y los sistemas de gestión de
calidad aplicables.

El papel de Emet es proporcionar una infraestructura configurable de
monitoreo y gestión de datos sin asumir las funciones de control crítico
del entorno productivo.

## 6. Tecnologías utilizadas

  -----------------------------------------------------------------------
  Componente              Tecnología / plataforma Función
  ----------------------- ----------------------- -----------------------
  Microcontroladores de   ESP32; RP2040 dentro de Procesamiento y
  campo                   la arquitectura general telemetría de nodos de
                                                  sensores

  Desarrollo de firmware  PlatformIO / C++        Proyecto de firmware
                                                  embebido

  Hardware de borde       Raspberry Pi 4B         Alojamiento del
                                                  servidor y gestión
                                                  local de datos

  Contenedorización       Docker / Docker Compose Despliegue y
                                                  aislamiento de
                                                  servicios

  Backend                 Python / Flask          API local y servicios
                                                  de aplicación

  Base de datos           SQLite                  Persistencia local

  Sincronización en la    Supabase                Destino de
  nube                                            sincronización remota

  Reloj de tiempo real    DS3231                  Soporte de tiempo en
                                                  instalaciones que
                                                  requieren un RTC
                                                  independiente

  Interfaces de sensores  Dependen del sensor y   Adquisición de datos
                          del hardware del nodo   ambientales y
                          seleccionado            agronómicos
  -----------------------------------------------------------------------

La configuración exacta de hardware y software puede variar entre
instalaciones. Para conocer los detalles implementados, consulta la
documentación de cada módulo y sus archivos de configuración.

## 7. Estructura del repositorio

El siguiente árbol representa la estructura del proyecto descrita en la
documentación del repositorio:

``` text
emet/
├── servidor-sensores/         # Servidor de borde: API Flask, SQLite, sincronización y respaldos
│   ├── app/                   # Inicialización, modelos, rutas X-API-KEY, db_tools, static y templates
│   ├── scripts/               # Scripts de respaldo (backup_db.sh)
│   ├── .env.example           # Plantilla de variables de entorno (solo valores de ejemplo)
│   ├── .gitignore             # Reglas de exclusión de Git
│   ├── check_health.ps1       # Script de diagnóstico de salud y conectividad
│   ├── config.py              # Configuración del servidor
│   ├── docker-compose.yml     # Orquestación de múltiples contenedores
│   ├── Dockerfile             # Definición de imagen del contenedor
│   ├── README.md              # Documentación del módulo del servidor
│   ├── requirements.txt       # Dependencias de Python
│   ├── run.py                 # Punto de entrada de la aplicación
│   └── sync_task.py           # Tarea de sincronización en la nube
├── firmware-esp32/
│   └── nodos_esp32/           # Proyecto de firmware PlatformIO para nodos ESP32
│       ├── include/           # Archivos de cabecera
│       ├── lib/               # Librerías específicas del proyecto
│       ├── src/               # Código fuente del firmware (main.cpp, main_backup.txt)
│       ├── test/              # Pruebas unitarias y de integración
│       ├── .gitignore         # Reglas de exclusión de Git
│       ├── platformio.ini     # Configuración de placa y compilación de PlatformIO
│       └── README.md          # Guía de firmware y mapeo de variables (ES/EN)
└── docs/                      # Guías de configuración de infraestructura y solución de problemas
```

### 7.1 Módulos principales del repositorio

-   **`servidor-sensores/`:** Implementación del servidor local de
    borde, que incluye la API, persistencia de base de datos, rutinas de
    respaldo y tarea de sincronización en la nube.
-   **`firmware-esp32/nodos_esp32/`:** Proyecto de firmware embebido
    para nodos de campo ESP32, gestionado con PlatformIO.
-   **`docs/`:** Documentación técnica de configuración de
    infraestructura, despliegue y solución de problemas.

## 8. Documentación

Consulta la documentación de cada módulo para conocer los detalles de
implementación y operación:

  ------------------------------------------------------------------------------
  Documento                                  Descripción
  ------------------------------------------ -----------------------------------
  `servidor-sensores/README.md`              Instalación, configuración y
                                             operación del servidor de borde.

  `firmware-esp32/nodos_esp32/README.md`     Firmware ESP32, configuración y
                                             mapeo de variables del payload de
                                             sensores.

  `docs/DEPLOYMENT_AND_TROUBLESHOOTING.md`   Arquitectura de despliegue,
                                             problemas frecuentes, soluciones y
                                             comandos operativos.
  ------------------------------------------------------------------------------

## 9. Seguridad y consideraciones de despliegue

-   No subas archivos `.env` reales, API keys, contraseñas ni otros
    secretos al repositorio.
-   Utiliza `.env.example` como plantilla y crea localmente un archivo
    `.env` específico para cada instalación.
-   Restringe el acceso a la API y a los servicios de red según los
    requisitos de seguridad del despliegue.
-   Configura los respaldos y verifica que puedan restaurarse; la
    existencia de archivos de respaldo por sí sola no garantiza su
    recuperación.
-   Valida la calibración de los sensores, las marcas de tiempo, el
    comportamiento de red y la integridad de los datos antes de utilizar
    las lecturas para decisiones operativas o reguladas.
-   Trata la sincronización con la nube como un flujo de datos
    gestionado. Define qué información se sincroniza, cuándo ocurre la
    sincronización y cómo se gestionan los fallos o conflictos.

## 10. Resumen del alcance

  -----------------------------------------------------------------------
  Incluido en este repositorio        Fuera del alcance de este
                                      repositorio
  ----------------------------------- -----------------------------------
  Firmware de nodos de sensores y     Actuadores físicos y sus circuitos
  telemetría                          de salida

  Adquisición de datos ambientales y  Lógica de control industrial e
  agronómicos                         interbloqueos de seguridad

  Servidor de borde local y API       Plataformas de automatización
                                      específicas de fabricantes

  Persistencia SQLite y herramientas  Instalación y puesta en marcha de
  de respaldo                         equipos comerciales de control

  Tarea de sincronización en la nube  Integración garantizada con
                                      cualquier producto de terceros

  Fundamentos de gestión y            Certificación normativa o
  gobernabilidad de datos de          cumplimiento GACP/GMP automático
  monitoreo                           
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## Nota de alcance / Scope note

This README describes the intended architecture and the repository
scope. Specific capabilities must be confirmed against the firmware,
server implementation, configuration, and deployment documentation
before being treated as available in a production installation.

Este README describe la arquitectura prevista y el alcance del
repositorio. Las capacidades específicas deben comprobarse en el
firmware, la implementación del servidor, la configuración y la
documentación de despliegue antes de considerarlas disponibles en una
instalación productiva.
