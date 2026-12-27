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
- Colisiones (callback de contacto PhysX): [27-12 hecho] `onContact` → `onCollision` global en main → escena activa vía `getCurrentScene()`. Cada `SolidoRigido` setea `_actor->userData = this` en su constructor para identificarse. Filtrado de la diana por puntero (`== _diana`, porque diana y flechas comparten `_nombre == "caja"`). Dedup con `bool _impactado` para no repetir en TOUCH_PERSISTS → registro único del impacto. La reacción que mute la escena irá diferida a `update()` (lista de impactos pendientes).
- 2 generadores de partículas integrados: [decidido 27-12] se reutiliza `ParticleSystemWithForces` + `ParticleGenerator` + `EmitterConfig` del intermedio (partículas propias, no PhysX).
  - Emisor A — impacto en la diana: one-shot al colisionar; distribución gaussiana, vida corta (límite temporal), masa baja. Se lanza desde `update()` vaciando la lista de impactos.
  - Emisor B — viento visible: continuo, distribución uniforme en una región (límite espacial), masa distinta; generador identico al (`WindGenerator`/`WhirlwindGenerator` de partículas) para que el jugador vea dirección y zona del viento antes de apuntar.
  - Respecto al Emisor B: el campo de viento es determinista; la aleatoriedad está solo en el emisor (dónde/cuándo nacen las partículas), no en el viento. Hay que dar a la versión partícula los MISMOS parámetros (velocidad/centro/intensidad/radio) que a `VientoSR`/`TorbellinoSR` para que la visualización no mienta.
    - [HECHO 27-12] Emisor B funcionando (desacoplado del viento sobre la flecha): las partículas derivan con el viento; la flecha aún solo con gravedad+muelle. Dos emisores con masas distintas (impacto 0.2 / viento 1.0).
  - [en curso 27-12] Acoplar el viento a la flecha (cuenta como generador de fuerza del req. 5): requiere dar masa real a la flecha (subir densidad) y reajustar el muelle. Relaciones de tuning: velocidad de disparo ≈ 3·√(k/m) (con elongación máx 3) y aceleración lateral del viento sobre la flecha ≈ (k1/m)·Vv, con k1=0.5 en VientoSR. Fuente única del viento = `_windVel`, usado tanto en `activarViento` como en `WindGenerator`. Visual y lógica coinciden en DIRECCIÓN, no en magnitud exacta (modelos de arrastre distintos: VientoSR k1 arbitrario vs WindGenerator físico).
- UI de juego (ImGui):
- Niveles + diana con zonas de puntuación:
