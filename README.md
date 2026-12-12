# Uso de clases y objetos en C++

**Nombre:** Willy Yunior De La Rosa Sanchez  
**Matrícula:** 2026-1776  
**Asignatura:** Lógica de Programación  
**Profesor:** Gamalier Reyes del Carmen

## Descripción del caso

Programa en C++ de consola para el laboratorio de informática del Centro Educativo Los Sabios. El laboratorio controla sus computadoras en un cuaderno y a veces asigna equipos que ya están ocupados o dañados. Para resolver eso hice una clase `Computadora` que permite registrar los equipos y controlar su uso.

El programa pide la cantidad de equipos (mínimo 3) y, por cada uno, el código, la marca y la memoria RAM. Todo equipo empieza disponible y sin daños. Después muestra un menú donde se puede asignar un equipo, liberarlo, reportar un daño, repararlo, ver la información de un equipo o ver todos los equipos. El menú se repite hasta que se elige salir.

## Datos de entrada

* Cantidad de equipos a registrar (entero, mínimo 3).
* Código de cada equipo (entero que no se puede repetir).
* Marca de cada equipo (texto).
* Memoria RAM en GB de cada equipo (entero mayor que 0).
* Opción del menú (del 1 al 7).
* Código del equipo con el que se quiere trabajar (en las opciones de la 1 a la 5).

## Proceso

1. Pide la cantidad de equipos. Si es menor que 3, la vuelve a pedir.
2. Por cada equipo pide el código, la marca y la RAM. Si el código ya existe, repite solo el código. Si la RAM no es mayor que 0, repite solo la RAM.
3. Con esos datos crea un objeto `Computadora` y lo agrega al `vector<Computadora>` con `push\\\_back()`.
4. Muestra el menú y pide una opción.
5. En las opciones de la 1 a la 5 pide el código, busca el equipo en el vector y llama al método que corresponde:

   * `asignar()`: solo funciona si el equipo está disponible y sin daños.
   * `liberar()`: solo funciona si el equipo está ocupado.
   * `reportarDano()`: marca el equipo como dañado.
   * `reparar()`: solo funciona si el equipo está dañado.
   * `mostrarInformacion()`: muestra los datos del equipo y su estado.
6. En la opción 6 recorre el vector y muestra todos los equipos.
7. Si una operación no se puede hacer, o el código no existe, muestra un mensaje explicando el motivo.
8. El menú se repite hasta que elijo la opción 7 (salir).

Una decisión que tomé: si se reporta un daño en un equipo que estaba ocupado, el programa lo libera automáticamente, porque un equipo dañado no puede seguir en uso.

## Salida

Cada operación muestra un mensaje de confirmación o de error, por ejemplo:

* `Equipo 101 asignado correctamente.`
* `No se puede asignar: el equipo 101 ya esta ocupado.`
* `No se puede asignar: el equipo 102 esta danado.`

La información de un equipo se muestra así:

```
Codigo: 101 | Marca: Dell | RAM: 8 GB | Estado: Ocupado
```

El estado puede ser Disponible, Ocupado o Danado. La opción 6 muestra una línea como esa por cada equipo registrado.

## Capturas de pantalla

### 1\. Registro de los equipos y menú

!\[Captura 1 - Registro de equipos y menú](capturas/captura1.png)

Aquí registré tres equipos (Dell, HP y Lenovo). Al terminar el registro aparece el menú principal.

### 2\. Operaciones y mensajes de error

!\[Captura 2 - Operaciones y mensajes de error](capturas/captura2.png)

Asigné el equipo 101 y después intenté asignarlo otra vez: el programa avisó que ya estaba ocupado. Luego reporté un daño en el equipo 102 e intenté asignarlo, y el programa avisó que estaba dañado.

### 3\. Lista de todos los equipos

!\[Captura 3 - Lista de equipos](capturas/captura3.png)

Con la opción 6 se ve el estado final de cada equipo: el 101 ocupado, el 102 dañado y el 103 disponible.

## Conceptos utilizados y por qué

**Clase y objetos.** La clase `Computadora` es el molde y cada equipo del laboratorio es un objeto creado a partir de ella. Así cada computadora guarda sus propios datos y su propio estado.

**Atributos privados y encapsulamiento.** `codigo`, `marca`, `memoriaRAM`, `disponible` y `danada` son privados, así que desde `main` no se pueden cambiar directamente. Solo se accede a ellos con los métodos get y set.

**Constructor.** Recibe código, marca y RAM, y deja el equipo disponible y sin daños desde el inicio, tal como pide la actividad.

**Get y set con validación.** El método `setMemoriaRAM` no deja guardar una RAM menor o igual a 0, para que ningún equipo quede con un dato inválido.

**`vector<Computadora>` y `push\\\_back()`.** El vector guarda todos los equipos sin tener que decidir de antemano cuántos son, y `push\\\_back()` agrega cada objeto nuevo al final.

**`for` para registrar los equipos.** Ya sé cuántas vueltas son: la cantidad de equipos que escribió el usuario.

**`do-while` para el menú.** El menú se tiene que mostrar al menos una vez, y se repite mientras la opción sea distinta de 7.

**`switch` para las operaciones.** Cada opción del menú llama a un método distinto, y `switch` lo deja más ordenado que varios `if`.

**Restricciones cumplidas.** No usé herencia ni polimorfismo, no hay atributos públicos ni variables globales, y no usé `goto`.

## 

