# Deployment, Troubleshooting & Operations Guide

# Guía de despliegue, solución de problemas y operación

[English](#english) \| [Español](#español)

This document describes the sensor-network server infrastructure, its
main components, common failures, troubleshooting procedures, and
operational commands. It is intended as a practical reference for
deployment and maintenance.

Este documento describe la infraestructura del servidor de la red de
sensores, sus componentes principales, los fallos frecuentes, los
procedimientos de diagnóstico y los comandos de operación. Su objetivo
es servir como referencia práctica para el despliegue y mantenimiento.

------------------------------------------------------------------------

`<a name="english">`{=html}`</a>`{=html} \## English

## 1. Infrastructure overview

### 1.1 Docker and WSL2

On Windows, Docker Desktop can run using the WSL2 (Windows Subsystem for
Linux) engine. The Compose configuration is located at
`servidor-sensores/docker-compose.yml`.

Docker Compose creates isolated containers and can map persistent data
to host directories. The actual port mappings and volume paths must be
confirmed in the Compose file for the current deployment.

### 1.2 Main services

The root README identifies Docker / Docker Compose as the deployment
technology and Flask as the backend. It does not specify the Compose
service names, container names, exposed ports or scheduling frequency.
Check `servidor-sensores/docker-compose.yml` and
`servidor-sensores/README.md` for those deployment-specific values.

### 1.3 Database and persistent storage

The root README identifies SQLite as the local persistence technology.
It does not specify the active database filename, its directory, backup
destination, log directory or Docker volume mappings. Confirm these
locations in `servidor-sensores/README.md`, the server configuration and
`servidor-sensores/docker-compose.yml` before moving, deleting or backing
up data.

## 2. Project structure and key files

The repository root is `emet/`. The deployment and server-related files
belong to `servidor-sensores/`; this guide belongs to `docs/`.

```text
emet/
├── servidor-sensores/             # Edge server: Flask API, SQLite, synchronization and backups
│   ├── app/                       # Application initialization, models, X-API-KEY routes, db_tools, static and templates
│   ├── scripts/
│   │   └── backup_db.sh           # Database backup script
│   ├── .env.example               # Environment-variable template; example values only
│   ├── .gitignore                 # Git ignore rules
│   ├── check_health.ps1           # Server health and connectivity diagnostics
│   ├── config.py                  # Server configuration
│   ├── docker-compose.yml         # Multi-container orchestration
│   ├── Dockerfile                 # Container image definition
│   ├── README.md                  # Server-module documentation
│   ├── requirements.txt           # Python dependencies
│   ├── run.py                     # Application entry point
│   └── sync_task.py               # Cloud synchronization task
├── firmware-esp32/
│   └── nodos_esp32/               # PlatformIO firmware project for ESP32 nodes
│       ├── include/               # Header files
│       ├── lib/                   # Project-specific libraries
│       ├── src/                   # Firmware source code
│       ├── test/                  # Unit and integration tests
│       ├── .gitignore
│       ├── platformio.ini         # Board and build configuration
│       └── README.md              # Firmware and payload-mapping guide (ES/EN)
└── docs/
    └── DEPLOYMENT_AND_TROUBLESHOOTING.md
```

The tree above follows the repository overview in the root `README.md`.
The README identifies `app/` as containing application initialization,
models, API routes, database tools, static assets and templates, but does
not enumerate every filename inside that directory. The listed backup
script is `servidor-sensores/scripts/backup_db.sh`.

### 2.1 Server-module files

- **`servidor-sensores/app/`:** Application code, including initialization,
  models, routes protected by `X-API-KEY`, database tools, static assets
  and templates. Consult `servidor-sensores/README.md` for the exact
  implemented filenames and behavior.
- **`servidor-sensores/scripts/backup_db.sh`:** Backup script listed in
  the repository overview.
- **`servidor-sensores/.env.example`:** Template for deployment
  environment variables. Create the actual `servidor-sensores/.env` locally inside
  `servidor-sensores/`; never commit real credentials.
- **`servidor-sensores/docker-compose.yml`:** Defines container
  orchestration. Confirm actual service names, ports and volume mappings
  in this file before using commands in this guide.
- **`servidor-sensores/check_health.ps1`:** Health and connectivity
  diagnostic script.
- **`servidor-sensores/config.py`:** Server configuration.
- **`servidor-sensores/Dockerfile`:** Container image definition.
- **`servidor-sensores/requirements.txt`:** Python dependencies.
- **`servidor-sensores/run.py`:** Server application entry point.
- **`servidor-sensores/sync_task.py`:** Cloud synchronization task.

The root README does not list `stress_test.ps1` or a separate backup
scheduler service. Treat references to those names in older deployment
notes as unverified unless they are present in the current server
configuration.

### 2.2 API endpoints

The endpoints below are retained from the previous version of this
operations guide; confirm them against the current server routes before
relying on them.

  -------------------------------------------------------------------------
  Method and endpoint       Purpose                 Authentication /
                                                    response
  ------------------------- ----------------------- -----------------------
  `POST /api/sensor-data`   Receives sensor data    Requires the
                            from the ESP32.         `X-API-KEY` header.
                                                    Returns
                                                    `401 Unauthorized` if
                                                    the key is invalid.

  `GET /api/readings`       Returns the latest 10   JSON response.
                            readings as JSON for    
                            the dashboard.          

  `GET /`                   Loads the initial       HTML dashboard.
                            dashboard page.         
  -------------------------------------------------------------------------

### 2.3 Dashboard update behavior

The dashboard behavior below is inherited from the previous guide and
should be checked against the current server implementation.

The dashboard uses asynchronous JavaScript `fetch()` requests. It
updates the table body (`<tbody>`) instead of reloading the entire page,
reducing unnecessary data transfer and keeping the interface responsive.

## 3. Common problems and solutions

### 3.1 Docker Desktop is not running

**Symptom:** Docker commands do not respond or report that the Docker
daemon is unavailable.

**Cause:** Docker Desktop has not started.

**Solution:** 1. Open Docker Desktop in Windows. 2. Wait until the
Docker engine has finished starting. 3. Retry the Docker or Docker
Compose command.

### 3.2 Port 8000 is already in use

**Symptom:** Docker cannot start the server and reports an error such
as:

``` text
Bind for 0.0.0.0:8000 failed: port is already allocated
```

**Cause:** Another application, development server or Docker project is
already listening on port `8000`.

**Solution:**

First, identify the process using the port:

``` powershell
netstat -ano | findstr :8000
```

Use the PID shown at the end of the matching line to inspect the
process:

``` powershell
Get-Process -Id <PID>
```

If you confirm that the process can be stopped, terminate it:

``` powershell
Stop-Process -Id <PID> -Force
```

You can also list the processes associated with TCP port `8000`:

``` powershell
Get-NetTCPConnection -LocalPort 8000 |
    Select-Object LocalAddress, LocalPort, State, OwningProcess
```

Do not terminate a process until you have identified it and confirmed
that stopping it will not affect another required service.

### 3.3 High memory usage in WSL2

**Symptom:** Windows becomes slow and Docker/WSL2 appears to consume
excessive RAM.

**Cause:** WSL2 or Docker may be using more memory than expected.

**Solution:**

Shut down WSL2 to release its allocated resources:

``` powershell
wsl --shutdown
```

If the issue persists, create or edit the `.wslconfig` file in the
Windows user directory (for example, `C:\Users\<username>\.wslconfig`).
Adjust the values according to the computer's available hardware:

``` ini
[wsl2]
# Maximum memory available to WSL2
memory=4GB

# Number of CPU cores assigned to WSL2
processors=2

# Swap space
swap=2GB

# Gradually reclaim unused memory
autoMemoryReclaim=gradual
```

After changing WSL2 configuration, shut down WSL2 and start Docker
Desktop again.

### 3.4 WSL2 clock drift after Windows sleep

**Symptom:** Sensor timestamps may be incorrect after the computer has
been suspended.

**Cause:** The WSL2 clock may become desynchronized after sleep.

**Solution:** Restart Docker Desktop to restart the environment and
resynchronize its clock.

### 3.5 Permission errors when writing to persistent folders

**Symptom:** The application reports `Permission Denied` or may return
`500 Internal Server Error` when writing to `instance/` or `backups/`.

**Cause:** The Linux container may not have permission to write to the
Windows host directory mapped as a volume.

**Solution:** 1. Verify that the host directories exist. 2. Check the
volume mappings in `servidor-sensores/docker-compose.yml`. 3. Review the Windows folder
permissions for `instance/` and `backups/`. 4. If the folder is marked
read-only, review its Properties and remove the read-only setting where
appropriate. 5. Restart the affected service and inspect its logs.

### 3.6 SQLite database is locked

**Symptom:** The application reports `Database is locked`, especially
during concurrent ingestion and backup activity or stress testing.

**Cause:** SQLite allows only one write operation at a time. A conflict
may occur if the Flask server writes while the backup process attempts
to access or move the database file.

**Solution:** - Configure SQLite Write-Ahead Logging (WAL) mode so
readers can operate while a writer is active. - Review the backup
procedure to avoid moving or copying the active database in a way that
conflicts with writes. - Verify that the application and backup worker
use the intended database path. - Review the server and backup-worker
logs after testing.

### 3.7 Database path mismatch

**Symptom:** The application starts with an empty database or the
expected readings do not appear in the Windows `instance/` directory.

**Cause:** The SQLite path configured in Python does not match the path
mapped by Docker. The application may create a new database inside the
container instead of using the persistent host directory.

**Solution:** 1. Check the SQLite connection string (for example,
`sqlite:///instance/sensors.db`). 2. Check the corresponding volume
mapping in `servidor-sensores/docker-compose.yml`. 3. Confirm that both paths refer to the
same intended database location. 4. Restart the service and verify that
readings persist.

### 3.8 Backups are not being created

**Symptom:** The configured backup destination does not contain the
expected backup files.

**Possible causes:** The script `servidor-sensores/scripts/backup_db.sh`
may have failed, or the backup destination and permissions may be
incorrect.

**Solution:**

1. Run the diagnostic checks from `emet/servidor-sensores/`.
2. Review the output and logs for the server and backup process using
   the actual container names defined in `docker-compose.yml`.
3. Confirm the backup destination and volume mappings in
   `servidor-sensores/docker-compose.yml`.
4. Inspect `servidor-sensores/scripts/backup_db.sh` and verify that it
   completes successfully.

The root README confirms the backup script's path but does not specify
its schedule, retention period or destination directory. Do not assume
a seven-day rotation policy or a particular backup-worker service
without verifying the current implementation.

### 3.9 Changes to `servidor-sensores/.env` do not take effect

**Symptom:** The API key remains invalid after editing `servidor-sensores/.env`, or the
application continues using the previous configuration.

**Cause:** Restarting an existing container does not reload environment
variables captured when the container was created. Spaces around `=` can
also cause variable-name or value mismatches.

**Solution:** 1. Check the variable format. Do not add spaces around
`=`:

``` env
SENSOR_API_KEY=your_key_value
```

2.  Recreate the containers so Docker loads the updated environment:

``` powershell
docker-compose down
docker-compose up -d
```

Do not rely on `docker-compose restart` to apply changes to `servidor-sensores/.env`.

### 3.10 ESP32 cannot connect to the server

**Symptoms:** - The ESP32 cannot reach the server. - The request returns
an empty response. - The connection fails from another device on the
local network.

**Possible causes:** - The firmware is using an incorrect server IP
address. - Windows Firewall is blocking inbound TCP traffic on port
`8000`. - The API key in the firmware does not match `SENSOR_API_KEY` in
`servidor-sensores/.env`. - The server container is not running or the port is not
exposed.

**Solution:** 1. Configure the ESP32 to use the edge server's reachable
LAN address, not `localhost`. 2. Confirm the actual host address and
port in `servidor-sensores/docker-compose.yml` and the firmware
configuration. The following URL is only an example:

``` text
http://192.168.1.X:8000/
```

3.  Create or verify an inbound Windows Firewall rule allowing TCP port
    `8000`.
4.  Confirm that the Flask service defined in
    `servidor-sensores/docker-compose.yml` is running and that its
    configured port mapping is correct.
5.  Verify that the `X-API-KEY` value sent by the firmware exactly
    matches `SENSOR_API_KEY` in `servidor-sensores/.env`.

### 3.11 API authentication errors

  -------------------------------------------------------------------------------
  Error                         Possible cause          Solution
  ----------------------------- ----------------------- -------------------------
  `401 Unauthorized`            The server started with Correct `servidor-sensores/.env`, verify
                                an old or incorrect     the firmware header, and
                                `servidor-sensores/.env` value, the key   recreate the containers
                                contains spaces, or the with
                                firmware key does not   `docker-compose down`
                                match.                  followed by
                                                        `docker-compose up -d`.

  `Empty Response`              Windows Firewall is     Allow inbound TCP port
                                blocking requests from  `8000` and verify the
                                the local network, or   server and host IP.
                                the server is not       
                                reachable.              

  `-1` (connection result)      Network or firewall     Check network
                                problem.                reachability and
                                                        create/verify the inbound
                                                        TCP `8000` firewall rule.

  `500 Internal Server Error`   The application may not Check folder permissions
                                have permission to      and inspect the server
                                write to `instance/`,   logs.
                                or another server-side  
                                error occurred.         
  -------------------------------------------------------------------------------

## 4. Operational commands

Run these commands in PowerShell from `emet/servidor-sensores/` unless
otherwise indicated. This is the directory containing `docker-compose.yml`.

### 4.1 Start, update and stop the services

  --------------------------------------------------------------------------
  Task                    Command                    Notes
  ----------------------- -------------------------- -----------------------
  Start or recreate       `docker-compose up -d`     Use after changing
  services                                           `servidor-sensores/docker-compose.yml` or
                                                     `servidor-sensores/.env`.

  Stop and remove         `docker-compose down`      Persistent data remains
  containers                                         in correctly mapped
                                                     host volumes.

  Restart existing        `docker-compose restart`   Restarts processes but
  services                                           does not reload changed
                                                     `servidor-sensores/.env` values.
  --------------------------------------------------------------------------

### 4.2 Logs and status checks

  ---------------------------------------------------------------------------------------------
  Task                                Command
  ----------------------------------- ---------------------------------------------------------
  Follow server logs                  `docker logs -f <nombre-contenedor-servidor>`

  Check backup-worker logs            `docker logs <nombre-contenedor-respaldos>`

  List running containers             `docker ps`

  Run the health check                `.\check_health.ps1`

  Test local port 8000                `Test-NetConnection -ComputerName localhost -Port 8000`

  Find the computer's network         `ipconfig`
  addresses                           

  Inspect the local ARP table         `arp -a`
  ---------------------------------------------------------------------------------------------

### 4.3 API key test

Use `Invoke-RestMethod` with the `X-API-KEY` header to test an API
request. Use the actual server address and configured key for the
deployment. Do not place real credentials in documentation or commit
them to the repository.

## 5. Diagnostic scripts

- **`servidor-sensores/check_health.ps1`:** Listed in the root README as
  the server health and connectivity diagnostic script.
- **`servidor-sensores/scripts/backup_db.sh`:** Listed in the root README
  as the database backup script.
- **`stress_test.ps1`:** Not listed in the root README. Use it only if it
  exists in the current checkout and is documented by the server module.

## 6. ESP32 connectivity checklist

Before troubleshooting the firmware, verify all three requirements:

1.  **Server URL:** The firmware must use the Windows host's static LAN
    IP address and port `8000`, for example
    `http://192.168.1.X:8000/...`.
2.  **Firewall:** Windows Firewall must allow inbound TCP traffic on
    port `8000`.
3.  **API key:** The key configured in the ESP32 firmware must exactly
    match `SENSOR_API_KEY` in the server's `servidor-sensores/.env` file.

------------------------------------------------------------------------

`<a name="español">`{=html}`</a>`{=html} \## Español

## 1. Descripción de la infraestructura

### 1.1 Docker y WSL2

En Windows, Docker Desktop puede funcionar utilizando el motor WSL2
(Windows Subsystem for Linux). La configuración de Compose se encuentra
en `servidor-sensores/docker-compose.yml`.

Docker Compose crea contenedores aislados y puede mapear datos
persistentes a directorios del equipo anfitrión. Los puertos y las rutas
reales de los volúmenes deben confirmarse en el archivo Compose del
despliegue actual.

### 1.2 Servicios principales

El README principal identifica Docker / Docker Compose como tecnología
de despliegue y Flask como backend. No especifica los nombres de los
servicios de Compose, los nombres de contenedores, los puertos expuestos
ni la frecuencia de ejecución de tareas programadas. Consulta
`servidor-sensores/docker-compose.yml` y `servidor-sensores/README.md`
para confirmar esos valores en cada despliegue.

### 1.3 Base de datos y almacenamiento persistente

El README principal identifica SQLite como tecnología de persistencia
local. No especifica el nombre del archivo de base de datos, su
directorio, la ubicación de los respaldos, el directorio de registros ni
los mapeos de volúmenes de Docker. Confirma estas ubicaciones en
`servidor-sensores/README.md`, en la configuración del servidor y en
`servidor-sensores/docker-compose.yml` antes de mover, eliminar o
respaldar datos.

## 2. Estructura del proyecto y archivos principales

La raíz del repositorio es `emet/`. Los archivos del servidor y del
despliegue se encuentran dentro de `servidor-sensores/`; esta guía
pertenece al directorio `docs/`.

```text
emet/
├── servidor-sensores/             # Servidor de borde: API Flask, SQLite, sincronización y respaldos
│   ├── app/                       # Inicialización, modelos, rutas X-API-KEY, herramientas de BD, static y templates
│   ├── scripts/
│   │   └── backup_db.sh           # Script de respaldo de la base de datos
│   ├── .env.example               # Plantilla de variables de entorno; solo valores de ejemplo
│   ├── .gitignore                 # Reglas de exclusión de Git
│   ├── check_health.ps1           # Diagnóstico de salud y conectividad del servidor
│   ├── config.py                  # Configuración del servidor
│   ├── docker-compose.yml         # Orquestación de contenedores
│   ├── Dockerfile                 # Definición de la imagen del contenedor
│   ├── README.md                  # Documentación del módulo del servidor
│   ├── requirements.txt           # Dependencias de Python
│   ├── run.py                     # Punto de entrada de la aplicación
│   └── sync_task.py               # Tarea de sincronización en la nube
├── firmware-esp32/
│   └── nodos_esp32/               # Proyecto PlatformIO para nodos ESP32
│       ├── include/               # Archivos de cabecera
│       ├── lib/                   # Librerías específicas del proyecto
│       ├── src/                   # Código fuente del firmware
│       ├── test/                  # Pruebas unitarias y de integración
│       ├── .gitignore
│       ├── platformio.ini         # Configuración de placa y compilación
│       └── README.md              # Guía de firmware y mapeo de payload (ES/EN)
└── docs/
    └── DEPLOYMENT_AND_TROUBLESHOOTING.md
```

El árbol anterior sigue la estructura descrita en el `README.md` de la
raíz. El README indica que `app/` contiene la inicialización de la
aplicación, modelos, rutas API, herramientas de base de datos, recursos
estáticos y plantillas, pero no enumera todos los nombres de archivo de
esa carpeta. No asumas que nombres antiguos como `servidor-sensores/app/__init__.py`,
`servidor-sensores/app/models.py`, `servidor-sensores/app/routes.py` o `scripts/backup_db.sh` siguen siendo rutas
vigentes sin confirmarlos en el módulo del servidor.

### 2.1 Archivos del módulo del servidor

- **`servidor-sensores/app/`:** Código de la aplicación, incluida la
  inicialización, los modelos, las rutas protegidas mediante `X-API-KEY`,
  las herramientas de base de datos, los recursos estáticos y las
  plantillas. Consulta `servidor-sensores/README.md` para conocer los
  nombres de archivo y el comportamiento implementado.
- **`servidor-sensores/scripts/backup_db.sh`:** Script de respaldo
  indicado en el resumen del repositorio.
- **`servidor-sensores/.env.example`:** Plantilla de variables de entorno
  para el despliegue. Crea el archivo `servidor-sensores/.env` real localmente dentro de
  `servidor-sensores/`; nunca subas credenciales reales.
- **`servidor-sensores/docker-compose.yml`:** Define la orquestación de
  contenedores. Confirma aquí los nombres reales de servicios, puertos y
  mapeos de volúmenes antes de utilizar los comandos de esta guía.
- **`servidor-sensores/check_health.ps1`:** Script de diagnóstico de
  salud y conectividad.
- **`servidor-sensores/config.py`:** Configuración del servidor.
- **`servidor-sensores/Dockerfile`:** Definición de la imagen del
  contenedor.
- **`servidor-sensores/requirements.txt`:** Dependencias de Python.
- **`servidor-sensores/run.py`:** Punto de entrada de la aplicación.
- **`servidor-sensores/sync_task.py`:** Tarea de sincronización en la nube.

El README principal no enumera `stress_test.ps1` ni un servicio
independiente de programación de respaldos. Considera esas referencias
de versiones anteriores como no verificadas, salvo que aparezcan en la
configuración actual del servidor.

### 2.2 Endpoints de la API

Los endpoints siguientes se conservan de la versión anterior de esta
guía operativa; confírmalos en las rutas actuales del servidor antes de
utilizarlos como referencia.

  -------------------------------------------------------------------------
  Método y endpoint         Propósito               Autenticación /
                                                    respuesta
  ------------------------- ----------------------- -----------------------
  `POST /api/sensor-data`   Recibe datos de los     Exige la cabecera
                            sensores ESP32.         `X-API-KEY`. Devuelve
                                                    `401 Unauthorized` si
                                                    la clave no es válida.

  `GET /api/readings`       Devuelve las últimas 10 Respuesta JSON.
                            lecturas en formato     
                            JSON para el dashboard. 

  `GET /`                   Carga la página inicial Interfaz HTML.
                            del dashboard.          
  -------------------------------------------------------------------------

### 2.3 Actualización del dashboard

El comportamiento del dashboard descrito a continuación proviene de la
guía anterior y debe comprobarse en la implementación actual del servidor.

El dashboard utiliza solicitudes asíncronas de JavaScript mediante
`fetch()`. Actualiza el cuerpo de la tabla (`<tbody>`) en lugar de
recargar toda la página, lo que reduce la transferencia innecesaria de
datos y mantiene la interfaz fluida.

## 3. Problemas frecuentes y soluciones

### 3.1 Docker Desktop no está iniciado

**Síntoma:** Los comandos de Docker no responden o indican que el
servicio Docker no está disponible.

**Causa:** Docker Desktop no se ha iniciado.

**Solución:** 1. Abre Docker Desktop en Windows. 2. Espera hasta que el
motor de Docker termine de iniciar. 3. Ejecuta nuevamente el comando de
Docker o Docker Compose.

### 3.2 El puerto 8000 está ocupado

**Síntoma:** Docker no puede iniciar el servidor y muestra un error
como:

``` text
Bind for 0.0.0.0:8000 failed: port is already allocated
```

**Causa:** Otra aplicación, servidor de desarrollo u otro proyecto
Docker ya está utilizando el puerto `8000`.

**Solución:**

Primero, identifica el proceso que utiliza el puerto:

``` powershell
netstat -ano | findstr :8000
```

Utiliza el PID que aparece al final de la línea para inspeccionar el
proceso:

``` powershell
Get-Process -Id <PID>
```

Si confirmas que puedes detenerlo, finaliza el proceso:

``` powershell
Stop-Process -Id <PID> -Force
```

También puedes listar los procesos asociados al puerto TCP `8000`:

``` powershell
Get-NetTCPConnection -LocalPort 8000 |
    Select-Object LocalAddress, LocalPort, State, OwningProcess
```

No finalices un proceso sin identificarlo y confirmar que detenerlo no
afectará otro servicio necesario.

### 3.3 Alto consumo de memoria en WSL2

**Síntoma:** Windows se vuelve lento y Docker/WSL2 parece consumir
demasiada memoria RAM.

**Causa:** WSL2 o Docker pueden estar utilizando más memoria de la
esperada.

**Solución:**

Apaga WSL2 para liberar los recursos asignados:

``` powershell
wsl --shutdown
```

Si el problema continúa, crea o edita el archivo `.wslconfig` en el
directorio del usuario de Windows (por ejemplo,
`C:\Users\<usuario>\.wslconfig`). Ajusta los valores según el hardware
disponible:

``` ini
[wsl2]
# Límite máximo de memoria disponible para WSL2
memory=4GB

# Cantidad de núcleos de CPU asignados a WSL2
processors=2

# Espacio de intercambio
swap=2GB

# Liberación gradual de memoria sin uso
autoMemoryReclaim=gradual
```

Después de modificar la configuración de WSL2, apágalo y vuelve a
iniciar Docker Desktop.

### 3.4 Desfase del reloj de WSL2 después de suspender Windows

**Síntoma:** Las marcas de tiempo de los sensores pueden ser incorrectas
después de suspender el equipo.

**Causa:** El reloj de WSL2 puede desincronizarse después de la
suspensión.

**Solución:** Reinicia Docker Desktop para reiniciar el entorno y
sincronizar nuevamente el reloj.

### 3.5 Errores de permisos al escribir en directorios persistentes

**Síntoma:** La aplicación muestra `Permission Denied` o puede devolver
`500 Internal Server Error` al escribir en `instance/` o `backups/`.

**Causa:** El contenedor Linux puede no tener permisos de escritura
sobre el directorio de Windows asignado como volumen.

**Solución:** 1. Verifica que los directorios locales existan. 2.
Comprueba los mapeos de volúmenes en `servidor-sensores/docker-compose.yml`. 3. Revisa los
permisos de Windows para las carpetas `instance/` y `backups/`. 4. Si la
carpeta está marcada como solo lectura, revisa sus Propiedades y retira
esa condición cuando corresponda. 5. Reinicia el servicio afectado y
revisa sus registros.

### 3.6 La base de datos SQLite está bloqueada

**Síntoma:** La aplicación muestra `Database is locked`, especialmente
durante la recepción simultánea de datos y la actividad de respaldos o
las pruebas de estrés.

**Causa:** SQLite permite una sola operación de escritura a la vez.
Puede producirse un conflicto si el servidor Flask escribe mientras el
proceso de respaldo intenta acceder o mover el archivo de la base de
datos.

**Solución:** - Configura el modo Write-Ahead Logging (WAL) de SQLite
para permitir que los lectores operen mientras hay una escritura
activa. - Revisa el procedimiento de respaldo para evitar mover o copiar
la base de datos activa de una manera que entre en conflicto con las
escrituras. - Verifica que la aplicación y el trabajador de respaldos
utilicen la ruta de base de datos prevista. - Revisa los registros del
servidor y del trabajador después de las pruebas.

### 3.7 La ruta de la base de datos no coincide

**Síntoma:** La aplicación inicia con una base de datos vacía o las
lecturas esperadas no aparecen en el directorio `instance/` de Windows.

**Causa:** La ruta SQLite configurada en Python no coincide con la ruta
mapeada por Docker. La aplicación puede crear una base de datos nueva
dentro del contenedor en lugar de utilizar el directorio persistente del
equipo anfitrión.

**Solución:** 1. Revisa la cadena de conexión SQLite (por ejemplo,
`sqlite:///instance/sensors.db`). 2. Comprueba el mapeo de volúmenes
correspondiente en `servidor-sensores/docker-compose.yml`. 3. Confirma que ambas rutas
apunten a la misma ubicación prevista. 4. Reinicia el servicio y
verifica que las lecturas se conserven.

### 3.8 No se generan respaldos

**Síntoma:** El destino configurado para los respaldos no contiene los
archivos esperados.

**Posibles causas:** El script
`servidor-sensores/scripts/backup_db.sh` puede haber fallado, o el
destino de los respaldos y sus permisos pueden ser incorrectos.

**Solución:**

1. Ejecuta las comprobaciones de diagnóstico desde
   `emet/servidor-sensores/`.
2. Revisa la salida y los registros del servidor y del proceso de
   respaldo utilizando los nombres reales de contenedor definidos en
   `docker-compose.yml`.
3. Confirma el destino de los respaldos y los mapeos de volúmenes en
   `servidor-sensores/docker-compose.yml`.
4. Inspecciona `servidor-sensores/scripts/backup_db.sh` y verifica que
   termine correctamente.

El README principal confirma la ruta del script de respaldo, pero no
especifica su programación, período de retención ni directorio de
destino. No asumas una rotación de siete días ni un servicio de respaldo
específico sin verificar la implementación actual.

### 3.9 Los cambios en `servidor-sensores/.env` no se aplican

**Síntoma:** La API key continúa siendo rechazada después de editar
`servidor-sensores/.env` o la aplicación sigue utilizando la configuración anterior.

**Causa:** Reiniciar un contenedor existente no vuelve a cargar las
variables de entorno capturadas cuando se creó. Los espacios alrededor
de `=` también pueden provocar discrepancias en el nombre o valor de la
variable.

**Solución:** 1. Comprueba el formato de la variable. No agregues
espacios alrededor de `=`:

``` env
SENSOR_API_KEY=tu_valor_de_clave
```

2.  Recrea los contenedores para que Docker cargue el entorno
    actualizado:

``` powershell
docker-compose down
docker-compose up -d
```

No utilices `docker-compose restart` como método para aplicar cambios en
`servidor-sensores/.env`.

### 3.10 El ESP32 no puede conectarse al servidor

**Síntomas:** - El ESP32 no logra alcanzar el servidor. - La solicitud
devuelve una respuesta vacía. - La conexión falla desde otro dispositivo
de la red local.

**Posibles causas:** - El firmware utiliza una dirección IP
incorrecta. - El Firewall de Windows bloquea el tráfico TCP entrante por
el puerto `8000`. - La API key del firmware no coincide con
`SENSOR_API_KEY` en `servidor-sensores/.env`. - El contenedor del servidor no está activo
o el puerto no está expuesto.

**Solución:** 1. Configura el ESP32 para utilizar una dirección LAN
accesible del servidor de borde, no `localhost`. 2. Confirma la dirección
y el puerto reales en `servidor-sensores/docker-compose.yml` y en la
configuración del firmware. La siguiente URL es solo un ejemplo:

``` text
http://192.168.1.X:8000/
```

3.  Crea o verifica una regla de entrada en el Firewall de Windows que
    permita el puerto TCP `8000`.
4.  Confirma que el servicio Flask definido en
    `servidor-sensores/docker-compose.yml` esté activo y que el mapeo de
    puertos configurado sea correcto.
5.  Verifica que el valor de `X-API-KEY` enviado por el firmware
    coincida exactamente con `SENSOR_API_KEY` en `servidor-sensores/.env`.

### 3.11 Errores de autenticación y conexión de la API

  -------------------------------------------------------------------------------
  Error                         Causa posible           Solución
  ----------------------------- ----------------------- -------------------------
  `401 Unauthorized`            El servidor inició con  Corrige `servidor-sensores/.env`, verifica
                                un valor antiguo o      la cabecera del firmware
                                incorrecto de `servidor-sensores/.env`,   y recrea los contenedores
                                la clave contiene       con `docker-compose down`
                                espacios o la clave del seguido de
                                firmware no coincide.   `docker-compose up -d`.

  `Empty Response`              El Firewall de Windows  Permite el puerto TCP
                                bloquea solicitudes     `8000` y verifica el
                                desde la red local o el servidor y la IP del
                                servidor no es          equipo.
                                accesible.              

  `-1` (resultado de conexión)  Problema de red o       Comprueba la conectividad
                                firewall.               de red y crea/verifica la
                                                        regla de entrada TCP para
                                                        el puerto `8000`.

  `500 Internal Server Error`   La aplicación puede no  Revisa los permisos de
                                tener permisos para     las carpetas y consulta
                                escribir en `instance/` los registros del
                                o se produjo otro error servidor.
                                del servidor.           
  -------------------------------------------------------------------------------

## 4. Comandos de operación

Ejecuta estos comandos en PowerShell desde `emet/servidor-sensores/`,
salvo que se indique lo contrario. Allí se encuentra `docker-compose.yml`.

### 4.1 Iniciar, actualizar y detener los servicios

  --------------------------------------------------------------------------
  Tarea                   Comando                    Observaciones
  ----------------------- -------------------------- -----------------------
  Iniciar o recrear       `docker-compose up -d`     Utilízalo después de
  servicios                                          modificar
                                                     `servidor-sensores/docker-compose.yml` o
                                                     `servidor-sensores/.env`.

  Detener y eliminar      `docker-compose down`      Los datos persistentes
  contenedores                                       se conservan en los
                                                     volúmenes locales
                                                     correctamente mapeados.

  Reiniciar servicios     `docker-compose restart`   Reinicia los procesos,
  existentes                                         pero no vuelve a cargar
                                                     los cambios de `servidor-sensores/.env`.
  --------------------------------------------------------------------------

### 4.2 Registros y comprobaciones de estado

  ---------------------------------------------------------------------------------------------
  Tarea                               Comando
  ----------------------------------- ---------------------------------------------------------
  Seguir los registros del servidor   `docker logs -f <nombre-contenedor-servidor>`

  Revisar los registros del           `docker logs <nombre-contenedor-respaldos>`
  trabajador de respaldos             

  Listar contenedores activos         `docker ps`

  Ejecutar el diagnóstico de salud    `.\check_health.ps1`

  Probar el puerto local 8000         `Test-NetConnection -ComputerName localhost -Port 8000`

  Consultar las direcciones de red    `ipconfig`
  del equipo                          

  Consultar la tabla ARP local        `arp -a`
  ---------------------------------------------------------------------------------------------

### 4.3 Prueba de API key

Utiliza `Invoke-RestMethod` con la cabecera `X-API-KEY` para probar una
solicitud a la API. Usa la dirección real del servidor y la clave
configurada para el despliegue. No incluyas credenciales reales en la
documentación ni las subas al repositorio.

## 5. Scripts de diagnóstico

- **`servidor-sensores/check_health.ps1`:** Figura en el README principal
  como script de diagnóstico de salud y conectividad del servidor.
- **`servidor-sensores/scripts/backup_db.sh`:** Figura en el README
  principal como script de respaldo de la base de datos.
- **`stress_test.ps1`:** No aparece en el README principal. Utilízalo
  únicamente si existe en la versión actual del repositorio y está
  documentado por el módulo del servidor.

## 6. Lista de verificación de conectividad del ESP32

Antes de diagnosticar el firmware, verifica estos tres requisitos:

1.  **URL del servidor:** El firmware debe utilizar la IP LAN estática
    del equipo Windows y el puerto `8000`, por ejemplo
    `http://192.168.1.X:8000/...`.
2.  **Firewall:** El Firewall de Windows debe permitir el tráfico TCP
    entrante por el puerto `8000`.
3.  **API key:** La clave configurada en el firmware del ESP32 debe
    coincidir exactamente con `SENSOR_API_KEY` del archivo `servidor-sensores/.env` del
    servidor.

------------------------------------------------------------------------

## Notes / Notas

-   Replace `192.168.1.X`, `<PID>`, `<username>` and example API key
    values with the actual deployment values. Do not publish private
    credentials.
-   The repository tree follows the root README. Runtime details such as
    service names, ports, API routes, database paths and volume mappings
    must be verified in `servidor-sensores/README.md` and
    `servidor-sensores/docker-compose.yml` before deployment.
-   Sustituye `192.168.1.X`, `<PID>`, `<usuario>` y los valores de
    ejemplo de la API key por los datos reales del despliegue. No
    publiques credenciales privadas.
-   El árbol del repositorio sigue el README principal. Los detalles de
    ejecución, como nombres de servicios, puertos, rutas API, rutas de base
    de datos y volúmenes, deben verificarse en `servidor-sensores/README.md`
    y `servidor-sensores/docker-compose.yml` antes del despliegue.
