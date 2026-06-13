# Constructores, destructores, herencia y polimorfismo en C++

Este proyecto contiene una serie de experimentos en C++ organizados en distintos commits de Git. El objetivo es estudiar el comportamiento de constructores y destructores en una jerarquía de herencia, así como comprender la importancia de las funciones virtuales y de los destructores virtuales cuando se trabaja con polimorfismo.

El ejemplo utiliza dos clases:

- `A`: clase base.
- `B`: clase derivada de `A`.

A medida que se avanza por el historial del repositorio, se realizan modificaciones al código para observar distintos comportamientos relacionados con compilación, herencia, enlace dinámico, polimorfismo y destrucción correcta de objetos.

## Archivos del proyecto

```text
.
├── Makefile
├── a.h
├── a.cc
├── b.h
├── b.cc
└── main.cc
```

## Compilación

Para compilar el proyecto:

```bash
make
```

Esto genera el ejecutable:

```bash
./test
```

## Ejecución

Para ejecutar el programa:

```bash
./test
```

## Qué observar en el programa

El proyecto permite observar el orden de ejecución de constructores y destructores.

Cuando se crea un objeto derivado, primero se construye la parte correspondiente a la clase base y luego la parte correspondiente a la clase derivada.

Por ejemplo:

```cpp
B b;
```

produce:

```text
A::A()
B::B()
```

Cuando el objeto se destruye, el orden se invierte:

```text
B::~B()
A::~A()
```

Es decir:

```text
Construcción: base -> derivada
Destrucción: derivada -> base
```

## Uso de punteros a clase base

Una instrucción como:

```cpp
A* a = new B;
```

crea dinámicamente un objeto de tipo `B`, pero almacena su dirección en un puntero de tipo `A*`.

El polimorfismo aparece cuando se invoca una función virtual mediante dicho puntero:

```cpp
a->foo();
```

Si `foo()` es virtual en `A`, la versión ejecutada dependerá del tipo real del objeto. Si el objeto es de tipo `B`, se ejecutará:

```cpp
B::foo()
```

## Destructor virtual

Cuando una clase base se utiliza de forma polimórfica, su destructor debe declararse virtual:

```cpp
virtual ~A();
```

Esto garantiza que una instrucción como:

```cpp
A* a = new B;
delete a;
```

destruya correctamente tanto la parte correspondiente a `B` como la correspondiente a `A`.

El orden esperado es:

```text
B::~B()
A::~A()
```

Si el destructor de `A` no es virtual, destruir un objeto derivado mediante un puntero a la clase base produce comportamiento indefinido.

## Evolución del proyecto

El repositorio está pensado para ser recorrido paso a paso. Cada versión introduce una idea nueva o corrige un problema observado en la versión anterior.

De manera general, el recorrido es el siguiente:

1. Se comienza con una clase sencilla y un Makefile que todavía presenta problemas.
2. Se corrige el proceso de compilación.
3. Se introduce una clase derivada.
4. Se observa que la herencia por sí sola no produce polimorfismo.
5. Se agregan funciones virtuales para habilitar el enlace dinámico.
6. Se añaden comentarios explicativos para identificar dónde ocurre el polimorfismo.
7. Se realizan pruebas de llamadas a métodos heredados.
8. Se verifica el comportamiento correcto de constructores y destructores para objetos automáticos.
9. Se estudia qué ocurre al destruir objetos creados dinámicamente mediante punteros a la clase base.
10. Finalmente se corrige el problema utilizando un destructor virtual.

## Sobre `HEAD` en Git

En Git, `HEAD` representa la posición actual del repositorio.

De forma sencilla:

```text
HEAD indica el commit en el que te encuentras actualmente.
```

Puedes visualizar el historial con:

```bash
git log --oneline
```

La salida mostrará una lista de commits ordenados desde el más reciente hasta el más antiguo.

## Cómo recorrer el proyecto commit por commit

La forma más recomendable de estudiar este repositorio es avanzar por el historial observando cada etapa de la evolución del código.

### Paso 1: Ver el historial

Ejecuta:

```bash
git log --oneline
```

Obtendrás una lista de commits.

### Paso 2: Ir al commit más antiguo

Identifica el commit más antiguo mostrado por Git y muévete a él:

```bash
git checkout <codigo-del-commit>
```

Compila y ejecuta:

```bash
make
./test
```

Observa el comportamiento del programa y revisa el código fuente.

### Paso 3: Avanzar al siguiente commit

Para estudiar la siguiente versión, identifica el commit inmediatamente posterior en el historial y cambia a él:

```bash
git checkout <codigo-del-siguiente-commit>
```

Luego vuelve a compilar:

```bash
make
./test
```

Compara los cambios con la versión anterior.

### Paso 4: Repetir el proceso

Continúa avanzando versión por versión.

En cada etapa intenta responder preguntas como:

- ¿Qué cambió en el código?
- ¿Qué problema se intentaba resolver?
- ¿Qué comportamiento nuevo aparece?
- ¿Se modificó el Makefile?
- ¿Se agregó herencia?
- ¿Se agregó una función virtual?
- ¿Se observa polimorfismo?
- ¿Los destructores se ejecutan correctamente?

## Qué observar en cada etapa

A continuación se describe el propósito general de cada versión del proyecto.

### Etapa 1: Clase simple y problemas de compilación

La primera versión contiene una clase sencilla utilizada para comenzar las pruebas.

El interés principal es observar cómo se organiza un proyecto básico en varios archivos y detectar problemas relacionados con el proceso de compilación.

Compila esta versión con:

```bash
make
```

### Etapa 2: Corrección del Makefile

En esta etapa se corrige la forma en que se invoca el compilador.

Es una buena oportunidad para revisar cómo se construye un programa C++ compuesto por varios archivos fuente.

Después de cambiar a este commit, ejecuta nuevamente:

```bash
make
```

para reconstruir el proyecto con los cambios introducidos.

### Etapa 3: Introducción de la herencia

Se agrega una clase derivada `B` que hereda de `A`.

Aquí puede observarse la relación entre clase base y clase derivada.

### Etapa 4: Herencia sin polimorfismo

Aunque existe herencia, todavía no se obtiene comportamiento polimórfico.

Esta etapa ayuda a comprender que herencia y polimorfismo son conceptos relacionados pero distintos.

### Etapa 5: Incorporación de funciones virtuales

Se modifica el código para permitir enlace dinámico.

A partir de este punto las llamadas realizadas mediante punteros o referencias a la clase base pueden resolverse según el tipo real del objeto.

### Etapa 6: Identificación del polimorfismo

Se agregan explicaciones y comentarios que ayudan a localizar exactamente dónde ocurre el enlace dinámico y por qué el comportamiento cambia.

### Etapa 7: Pruebas de llamadas heredadas

Se realizan experimentos con llamadas a métodos heredados para observar cómo interactúan la herencia y las funciones virtuales.

### Etapa 8: Constructores y destructores

Se verifica que el orden de construcción y destrucción es el esperado cuando los objetos se crean normalmente.

Esta etapa permite confirmar que:

```text
Construcción: base -> derivada
Destrucción: derivada -> base
```

### Etapa 9: Objetos creados dinámicamente

Se estudia el caso:

```cpp
A* a = new B;
delete a;
```

En esta etapa aparece un comportamiento inesperado durante la ejecución. Observa cuidadosamente la salida del programa, compara con las etapas anteriores e intenta formular una explicación.

### Etapa 10: Destructor virtual

Finalmente se declara virtual el destructor de la clase base.

Con ello la destrucción del objeto se realiza correctamente y se ejecutan tanto el destructor de `B` como el de `A`.

## Estado `detached HEAD`

Al moverte a un commit específico, Git puede mostrar un mensaje indicando que estás en estado `detached HEAD`.

Esto significa que `HEAD` apunta directamente a un commit y no a una rama.

Para este proyecto no representa ningún problema, ya que el objetivo es inspeccionar y ejecutar versiones anteriores del código.

## Volver a la rama principal

La rama principal de este repositorio es `master`.

Para regresar al último commit:

```bash
git checkout master
```

Puedes verificar tu rama actual con:

```bash
git branch
```

## Avanzar y retroceder usando `HEAD`

Git permite navegar por el historial utilizando referencias relativas.

Retroceder un commit:

```bash
git checkout HEAD~1
```

Retroceder dos commits:

```bash
git checkout HEAD~2
```

Retroceder tres commits:

```bash
git checkout HEAD~3
```

Después de revisar una versión anterior, vuelve a la rama principal:

```bash
git checkout master
```

## Recomendación para este proyecto

La mejor forma de estudiar los experimentos es recorrer el historial completo desde la versión más antigua hasta la más reciente.

Para cada commit:

1. Cambia a la versión correspondiente.
2. Compila con `make`.
3. Ejecuta `./test`.
4. Observa la salida.
5. Revisa el código fuente.
6. Compara con la versión anterior.
7. Identifica qué concepto nuevo se introdujo.

Este enfoque permite comprender gradualmente cómo aparecen la herencia, el polimorfismo, las funciones virtuales y los destructores virtuales.

## Comandos útiles

Ver historial compacto:

```bash
git log --oneline
```

Ver el estado actual:

```bash
git status
```

Ver la rama actual:

```bash
git branch
```

Moverse a un commit específico:

```bash
git checkout <codigo-del-commit>
```

Retroceder un commit:

```bash
git checkout HEAD~1
```

Volver a la rama principal:

```bash
git checkout master
```

Compilar y ejecutar:

```bash
make
./test
```

## Advertencia importante

Al cambiar de commit, recuerda volver a ejecutar:

```bash
make
```

para reconstruir el programa correspondiente a esa versión del código.

Cuando termines de explorar versiones antiguas, vuelve a la rama principal:

```bash
git checkout master
```
