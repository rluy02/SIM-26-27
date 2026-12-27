# Notas vivas para la memoria — Archery

Comentarios crudos hechos en el codigo y en el momento para mi pero para la memoria final, es solo para llevar el track y luego no sea tan pesado pasar todos los apuntes a la memoria

## Disparo con muelle (clic mantenido + barra)
- Decisión: el arco es un `MuelleSR` con ancla sin colisión. Se tensa manteniendo clic izquierdo (la flecha es kinematic mientras se tensa), al soltar pasa a dinámica y el muelle le aplica fuerza mientras la elongación sea positiva; por debajo de un umbral (X) se cancela.
- Por qué: es lo que pidió el profe (muelle para la tensión + tope para disparar), y mantiene el disparo controlable y simple.
- Dónde: `FinalProject/Prototype_Scene.h` → `update()`, `dispararFlecha()`, `crearFlechaEnArco()`; `Practica5/MuelleSR.*`.

## Rotación por cuaternión — apartado d)
- Decisión: roll de la flecha sobre su propio eje con un cuaternión construido a mano `qRoll = (0, 0, sin(θ/2), cos(θ/2))`, compuesto con la pose solo en vuelo.
- Por qué: cumple el requisito del cuaternión a mano sin la complejidad de orientar la flecha hacia la trayectoria (se descartó por coste/dificultad frente a lo que aporta).
- Dónde: `Prototype_Scene.h` → `rodarFlechas()`.

## Sólidos rígidos (flechas: tamaño/forma/masa/tensor)
- Decisión: flechas como cajas finas sobre actores de PhysX envueltos en `SolidoRigido`; para el tensor explícito se usará `crearCajaDinamicaInerciaManual` con `calcularInerciaCaja`.
- Pendiente: definir 2–3 tipos de flecha (struct de datos) con masa/forma/tensor distintos.
- Dónde: `Practica5/SistemaSolidoRigido.*`, `SolidoRigido.*`.

## Generadores de fuerza (sin contar muelle)
- Decisión: gravedad activa; torbellino (restricción espacial: cilindro vertical) y explosión (restricción temporal: decaimiento exponencial + autoapagado a t≥4τ) portados a SR, pendientes de activar/integrar.
- Dónde: `Practica5/GravedadSR`, `VientoSR`, `TorbellinoSR`, `ExplosionSR`.

## Destrucción al salir
- Decisión: un sólido muere por tiempo de vida o al caer por debajo de y=-50; al salir de la escena `cleanup()` libera todo.
- Dónde: `SistemaSolidoRigido::update()`, `Prototype_Scene::cleanup()`.

---

## Pendientes (se irán rellenando)
- Colisiones (callback de contacto PhysX): [27-12 en curso]
- 2 generadores de partículas integrados:
- UI de juego (ImGui):
- Niveles + diana con zonas de puntuación:
