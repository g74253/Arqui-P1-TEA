# README para compilacion de TEA

---

## 1. Estructura del proyecto / Diagrama

```
.
├── Dockerfile
├── run.sh
├── TEA/     
│   ├── main.c
│   ├── tea.s
|   ├── startup.s
│   ├── linker.ld
│   ├── build.sh
│   └── run-qemu.sh
└── README.md
```

- `TEA/` contiene el programa TEA(asm) y interfaz(C++)
- `Dockerfile` define la imagen que incluye el emulador QEMU y el toolchain RISC-V
- `run.sh` automatiza la construcción de la imagen y la ejecución del contenedor

---

## 2. Inicio rápido

### Paso 1: Construir el contenedor
```bash
chmod +x run.sh
./run.sh
```

### Paso 2: Compilar TEA
```bash
# Para el ejemplo de ensamblador puro
cd /home/rvqemu-dev/workspace/TEA
./build.sh
```

### Paso 3: Ejecutar con QEMU y depurar
```bash
# En una terminal: iniciar QEMU con servidor GDB
./run-qemu.sh

# En otra terminal: conectar GDB
docker exec -it rvqemu /bin/bash
cd /home/rvqemu-dev/workspace/TEA
gdb-multiarch tea.elf
```

---

## 3. Decisiones de diseño

Para la construcción del proyecto había dos enfoques: 
- Bare metal
- Con librerías externas

Se decidió el bare metal, esto se debe a que los ejemplos en el repositorio estaban basados en este tipo de construcción y para no alejarse tanto de los ejemplos se decidió usar este tipo de construcción.

Para la creación del código de TEA se podía usar o no usar el loop unrolling, ya que uno de los enfoques del proyecto es la eficiencia. Se usó para aumentar esta, porque disminuye la cantidad de jumps y comparaciones, disminuyendo la cantidad de ciclos que se necesita para compilar el código.

---
## 4. Resultados

En este proyecto la validación de funcionamiento se hace con dos pruebas:
- Bloque único: se envía una palabra de 64 bits y se tiene que encriptar y desencriptar y el resultado tiene que ser la misma palabra.
- Múltiples bloques con padding: Una palabra que tiene 26 bytes, tiene que ser encriptada y desencriptada y el resultado tiene que ser el mismo. Como la cantidad de bytes no es múltiplo de ocho, es necesario usar padding para rellenar los campos faltantes.


<img width="516" height="626" alt="Screenshot from 2025-09-11 18-37-06" src="https://github.com/user-attachments/assets/067a6811-b440-4d65-90a2-aec8e4c969b6" />


---
## 5. Analisis de Rendimiento

El código actual ya está optimizado para RISC-V base, ya que se usan las siguientes estrategias:
- Uso exclusivo de registros.
- Sin spills en la pila.
- Instrucciones simples de 1 ciclo.
  
Rendimiento estimado:
- ~1120 ciclos por bloque.
- ~5–6 MB/s a 100 MHz en un RV32IM simple.





# README Original
# Entorno de desarrollo RISC-V con QEMU y GDB

Este proyecto proporciona un entorno completo para desarrollo y depuración de programas bare-metal en arquitectura RISC-V de 32 bits, utilizando QEMU y GDB dentro de un contenedor Docker.

---

## 1. Estructura del proyecto

```
.
├── Dockerfile
├── run.sh
├── examples/           # Ejemplos de código
│   ├── asm-only/      # Ejemplo de ensamblador puro
│   │   ├── test.s
│   │   ├── linker.ld
│   │   ├── build.sh
│   │   └── run-qemu.sh
│   └── c-asm/         # Ejemplo de C + ensamblador
│       ├── example.c
│       ├── math_asm.s
│       ├── linker.ld
│       ├── build.sh
│       └── run-qemu.sh
└── README.md
```

- `examples/` contiene diferentes ejemplos de programas RISC-V
- `Dockerfile` define la imagen que incluye el emulador QEMU y el toolchain RISC-V
- `run.sh` automatiza la construcción de la imagen y la ejecución del contenedor

## Ejemplos disponibles

### Ensamblador puro (`examples/asm-only/`)
Programa simple escrito completamente en ensamblador que calcula la suma del 1 al 10.

### C + Ensamblador (`examples/c-asm/`)
Programa en C que llama funciones escritas en ensamblador, demostrando la integración entre ambos lenguajes. Este ejemplo incluye un archivo de inicio (startup.s) que inicializa la pila y llama a la función main de C, ya que los programas C necesitan un entorno de ejecución básico antes de ejecutar el código principal.

---

## 2. Inicio rápido

### Paso 1: Construir el contenedor
```bash
chmod +x run.sh
./run.sh
```

### Paso 2: Elegir y compilar un ejemplo
```bash
# Para el ejemplo de ensamblador puro
cd /home/rvqemu-dev/workspace/examples/asm-only
./build.sh

# Para el ejemplo de C + ensamblador
cd /home/rvqemu-dev/workspace/examples/c-asm
./build.sh
```

### Paso 3: Ejecutar con QEMU y depurar
```bash
# En una terminal: iniciar QEMU con servidor GDB
./run-qemu.sh

# En otra terminal: conectar GDB
docker exec -it rvqemu /bin/bash
cd /home/rvqemu-dev/workspace/examples/[ejemplo-elegido]
gdb-multiarch [archivo-elf]
```

---

## 3. Uso detallado

### Construcción del contenedor
El script `run.sh` construye la imagen `rvqemu` y crea un contenedor interactivo que monta el directorio del proyecto en `/home/rvqemu-dev/workspace`.

### Compilación
Cada ejemplo incluye un script `build.sh` que maneja la compilación automáticamente.

**Opciones de compilación utilizadas**:
- `-march=rv32im`: arquitectura RISC-V 32 bits con extensiones I y M
- `-mabi=ilp32`: ABI ILP32
- `-nostdlib -ffreestanding`: entorno bare-metal
- `-g`: información de depuración para GDB

### Ejecución y depuración
1. **QEMU**: `run-qemu.sh` inicia QEMU con servidor GDB en puerto 1234
2. **GDB**: Conectar desde otra terminal para depuración interactiva

**Comandos útiles de GDB**:
```gdb
target remote :1234    # Conectar al servidor GDB
break _start           # Punto de ruptura al inicio
continue               # Continuar ejecución
layout asm             # Vista de ensamblador
layout regs            # Vista de registros
step                   # Ejecutar siguiente instrucción
info registers         # Mostrar registros
monitor quit           # Finalizar sesión
```

---

## 4. Detalles de los ejemplos

Para información específica sobre cada ejemplo, consultar:
- [`examples/asm-only/README.md`](examples/asm-only/README.md) - Ensamblador puro
- [`examples/c-asm/README.md`](examples/c-asm/README.md) - C + Ensamblador
- [`examples/README.md`](examples/README.md) - Información general

