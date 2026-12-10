# Archery — Tiro con Arco

## 1. Proyectiles y generadores de fuerzas

### Proyectiles
- Diferentes tipos de flechas con propiedades físicas distintas:
  - Masa.
  - Superficie expuesta al aire.
  - Resistencia aerodinámica.
  - Otras propiedades que puedan afectar a su trayectoria.

### Generadores de fuerzas

- **Gravedad:**
  - Aplicable a los proyectiles y/o a diferentes entidades del escenario.
- **Viento:**
  - Modificar la trayectoria de los proyectiles y/o el movimiento de otras entidades.
- **Torbellino:**
  - Similar al viento, pero con un campo de fuerzas rotacional.
  - Valorar si se utiliza como elemento de dificultad adicional, si puede afectar a los proyectiles o si se limita a efectos visuales.
- **Explosiones:**
  - Generar fuerzas como consecuencia de determinados eventos, como la colisión de proyectiles con elementos del entorno. (¿Sist. de partículas + explosión para VFX?)
- **Muelle:**
  - Es el responsable del disparo, con él se puede simular la tensión para generar la fuerza que disparará el proyectil. 

## 2. PhysX: cuerpos físicos y colisiones

### Cuerpos físicos
- Diana.
- Proyectiles. [En tensión]: Se mostraría una flecha solo visual al tensar y crearía el sólido al soltar, aplicándole la fuerza del muelle mientras la elongación sea positiva. Si sueltas por debajo de un umbral, se cancela. [En disparo]: se muestra tal cual.
- Planos y superficies del escenario.

### Diana
- Posibles geometrías:
  - Cilindro.
  - Rectángulo.
  - Círculo.
- División en anillos o zonas de puntuación.
- La colisión de la flecha con las distintas zonas puede producir diferentes interacciones:
  - Balanceo.
  - Giro.
  - Destrucción.
  - Otras reacciones físicas.
-Idea del profe: Uso de joints para la construcción de la diana o lo que la sostiene (supongo que principalmente para visualizar la inercia de la colisión que tenga con el proyectil). 

## 3. UI / ImGui

Interfaz destinada tanto a proporcionar información al jugador como a facilitar el desarrollo y las pruebas del proyecto.

Posibles elementos:
- Sistema de puntuación.
- Número de disparos disponibles.
- Información sobre los proyectiles.
- Distancia en metros hasta la diana.
- Feedback de los disparos y colisiones.
- Menús de interacción y selección para el usuario.
- Controles de depuración y visualización de información física.

## 4. Inputs — Por decidir

**Importante:** mantener un sistema de controles sencillo e intuitivo.

### Opción A: Solo ratón (cámara fija)
- Movimiento de cámara mediante clic derecho.
- Botón o sección de interfaz para cambiar el tipo de proyectil.
- Control de potencia mediante:
  - Mantener click izquierdo pulsado para aumentar la tensión del arco y soltar para disparar. (Feedback con una barra del 0 al 100 de fuerza)

### Opción B: Teclado y ratón
- WASD para modificar el ángulo o la dirección de disparo.
- Mantener pulsada una tecla o botón para aplicar la potencia del disparo.
- Tecla para cambiar el tipo de proyectil.
- Ratón para controlar la cámara y/o apuntar.

## 5. Jugador — Por decidir

Definir el funcionamiento del jugador y la experiencia de juego en función del sistema de controles seleccionado.

Aspectos pendientes:
- Sistema de apuntado.
- Forma de selección de proyectiles.
- Posibilidad de movimiento del jugador o posición fija. //MUY PROBABLEMENTE, fija tal cual el juego de Wii

---

## 6. Dudas resueltas por los profesores

### Física y proyectiles

1. **Geometría de los proyectiles:**
   - ¿Deberíamos simular la flecha utilizando un cuerpo físico diferente de una esfera?
   - Por ejemplo, un rectángulo u otra geometría que represente mejor su forma.
     
R= A efectos prácticos lo que sea mas conveniente ya sea visual o conceptualmente. Un rectángulo sería ideal pero una esfera tampoco supone un problema.

2. **Resistencia aerodinámica:**
   - ¿Deberían tener estos cuerpos resistencia aerodinámica para conseguir una simulación más realista?
   - Por ejemplo, ¿sería conveniente ampliar el modelo actual de resistencia del aire (k1), que actualmente esta con la implementación de Stokes.

R=En principio no hace falta, para el prototipo inicial mejor mantener una lógica simple y funcional. (Si la k produce un efecto satisfactorio no tiene por que mantener el realismo de un modelo distinto al de la simulación).

3. **Fuerza de lanzamiento:**
   - ¿Cómo sería más adecuado modelar la fuerza del disparo?
   - ¿Sería conveniente aplicar dicha fuerza durante un intervalo de tiempo, partiendo de una velocidad inicial nula, para que la velocidad resultante se obtenga mediante la simulación física? o de forma inmediata, como si fuese una explosión.
   - ¿sería preferible utilizar otro modelo de lanzamiento, como un impulso o tensión?

R= Uso de muelles para simular la tensión y el generador de la fuerza para el disparo. Para el prototipo es suficiente con que haya un tope de elongación o tiempo para disparar. (Nota mia: Si es fácil y no da problemas seria interesante implementar el efecto de que si se mantiene en tension cierto tiempo pierda la concentración y tenga que volver a prepararse para disparar).

PD: con la nuevas anotaciones falta releer el gdd y ver si hay alguna contradiccion.

Apuntes extra para la memoria:
Utilizar tablas para que sea modular, y se puede dividir en partes conceptuales y partes técnicas.
Posible organización: Aparatado modelo( lo que se hace); Aparatado de lo que hace mi juego; Apartado de los requisitos que se cumplieron (descripción corta).
imp. Cuando se explique un requisito (ej. A.1), hay que describirlo brevemente. A.1)Req. de fuerzas: bla bla bla
