# Notas vivas para la memoria — Archery

Comentarios crudos hechos en el codigo y en el momento para mi pero para la memoria final, es solo para llevar el track y luego no sea tan pesado pasar todos los apuntes a la memoria

## Disparo con muelle (clic mantenido + barra)
- Decisión: el arco es un `MuelleSR` con ancla sin colisión. Se tensa manteniendo clic izquierdo (la flecha es kinematic mientras se tensa), al soltar pasa a dinámica y el muelle le aplica fuerza mientras la elongación sea positiva; por debajo de un umbral se cancela.
- Por qué: es lo que pidió el profe (muelle para la tensión + tope para disparar), y mantiene el disparo controlable y simple.
- Modelo: muelle lineal (F = k·x) → velocidad de salida ≈ tensión·√(k/m), de igualar la energía potencial del muelle (½·k·A²) con la cinética al cruzar el ancla (½·m·v²). Helpers `velocidadLanzamiento` / `tensionNecesaria` para calcular sin prueba-y-error, con la k (arco) FIJA.
- Validado en escena: k=250, m≈0.96 → tensión 3 da 47.6 reales vs 48.4 teóricos (~1.5 %), y al ×4 la masa la velocidad cae a la mitad (escalado exacto). Es aproximación (ignora gravedad/arrastre; afectan al alcance, no tanto a la velocidad de salida porque el muelle empuja muy rápido).
- k elegida: 600 (fija). A tope de tensión la flecha pasa un poco la diana → queda margen para modular la tensión y clavar el centro (base del diseño de dificultad).
- Dónde: `FinalProject/Prototype_Scene.h` → `update()`, `dispararFlecha()`, `crearFlechaEnArco()`, helpers; `Practica5/MuelleSR.*`.

## Rotación por cuaternión — apartado d)
- Decisión: roll de la flecha sobre su propio eje con un cuaternión construido a mano `qRoll = (0, 0, sin(θ/2), cos(θ/2))`, compuesto con la pose solo en vuelo.
- Por qué: cumple el requisito del cuaternión a mano sin la complejidad de orientar la flecha hacia la trayectoria (se descartó por coste/dificultad frente a lo que aporta).
- Dónde: `Prototype_Scene.h` → `rodarFlechas()`.

## Sólidos rígidos (flechas: tamaño/forma/masa/tensor)
- Decisión: flechas como cajas sobre actores de PhysX envueltos en `SolidoRigido`; tensor explícito con `crearCajaDinamicaInerciaManual` + `calcularInerciaCaja` (inercia calculada de forma+masa).
- [HECHO 2-01] 3 tipos como struct de datos `TipoFlecha` (Ligera/Normal/Pesada) con mitades, masa, color y vida distintos; se cambia con tecla C (recrea la flecha del arco). Observado: las tres llegan a la diana pero el viento las desvía distinto (Ligera mucho más que Pesada) y por masa/tensor salen y tumban distinto → cubre tamaño/forma/masa/tensor. (v_salida ≈ tensión·√(k/m) y desvío del viento ≈ (k1/m)·Vv explican las diferencias.)
- Dónde: `FinalProject/Prototype_Scene.h` (struct + `crearFlechaEnArco` + `keyPress` C); `Practica5/SistemaSolidoRigido::crearCajaDinamicaInerciaManual`, `SolidoRigido::calcularInerciaCaja`.

## Generadores de fuerza (sin contar muelle)
- Decisión [28-12]: los 2 generadores serán VIENTO + EXPLOSIÓN (gravedad de base). Torbellino DESCARTADO (un viento variable ya cubre la dificultad; se podría recuperar en un nivel suelto).
  - Viento (`VientoSR`): arrastre sobre la flecha; VARÍA CON EL TIEMPO (rola cada ~N s, invierte dirección) — esa es su variación/restricción de aplicación, en la misma línea que el "varía con el tiempo" de la explosión del intermedio. Fuente única `_windVel` para flecha y partículas; hay que añadir `setVel` a `WindGenerator` (VientoSR ya tiene `setVelocidad`) para cambiarlo en caliente. Al rolar, las partículas cambian de deriva → telegrafía el cambio al jugador.
  - Explosión (`ExplosionSR`/`ExplosionGenerator`): se dispara en CUALQUIER impacto con la diana (siempre visible/demostrable, no escondida tras la puntería); aplica fuerza con decaimiento (radio + e^(-t/τ) + autoapagado) sobre las partículas del impacto, dispersándolas. Restricción clara (espacial + temporal). El centro se premia por PUNTUACIÓN (opcional: blast mayor al centro). Para la presentación, conviene una tecla de debug que la dispare a demanda.
- Pendiente (no es del prototipo): temporizador del rolado del viento + activar la explosión al impactar.
- Dónde: `Practica5/GravedadSR`, `VientoSR`, `ExplosionSR`, `Generators/ExplosionGenerator`.

## Destrucción al salir
- Decisión: un sólido muere por tiempo de vida o al caer por debajo de y=-50; al salir de la escena `cleanup()` libera todo.
- Dónde: `SistemaSolidoRigido::update()`, `Prototype_Scene::cleanup()`.

---

## Pendientes (se irán rellenando)
- Colisiones (callback de contacto PhysX): [HECHO 27-12] `onContact` → `onCollision` global en main → escena activa vía `getCurrentScene()`. Cada `SolidoRigido` setea `_actor->userData = this` en su constructor para identificarse. Filtrado de la diana por puntero (`== _diana`, porque diana y flechas comparten `_nombre == "caja"`) + guard `== _suelo`. Dedup con `bool _impactado` para no repetir en TOUCH_PERSISTS → registro único. La reacción que mute la escena va diferida a `update()` (lista de impactos pendientes).
- 2 generadores de partículas integrados: [HECHO 27-12] se reutiliza `ParticleSystemWithForces` + `ParticleGenerator` + `EmitterConfig` del intermedio (partículas propias, no PhysX).
  - Emisor A — impacto en la diana: one-shot al colisionar; gaussiana en pos/vel, vida corta (límite temporal), masa 0.2. Se lanza desde `update()` vaciando la lista de impactos (burst en el punto de impacto).
  - Emisor B — viento visible: continuo, partículas gaussianas sobre una región (nube ancha), vida 2–4 s (límite temporal) + corte por radio del sistema (límite espacial), masa 1.0 (distinta a A); advectado por el MISMO `WindGenerator` de partículas para que el jugador vea dirección/zona del viento. (El generador siempre muestrea gaussiana; los dos emisores se distinguen por config, rol burst-vs-continuo, masa y ciclo de vida.)
  - Coherencia: el campo de viento es determinista; la aleatoriedad está solo en el emisor (dónde/cuándo nacen las partículas), no en el viento. Hay que dar a la versión partícula el MISMO vector de viento (`_windVel`) que a `VientoSR` para que la visualización no mienta. Las k1/k2 difieren por diseño (modelos distintos) y solo comparten dirección.
- Viento acoplado a la flecha: [HECHO 27-12] `activarViento(true, _windVel)` con `_windVel=(12,0,0)`; fuente única `_windVel` usada en `VientoSR` (flecha) y `WindGenerator` (partículas). Visual y lógica coinciden en DIRECCIÓN, no en magnitud (modelos de arrastre distintos). Flecha con densidad 6 (≈0.96 kg) para que el viento no la vuele y para que el muelle (k=600) la lance razonable.
- UI de juego (ImGui): pendiente (puntuación, disparos, info flecha, distancia a diana, feedback de impacto).
- Niveles + diana con zonas de puntuación:
  - [idea 27-12] Dificultad con ARCO FIJO (k=600 constante): nivel 1 fácil = tensar al máximo + viento flojo → centro fácil; último = tensar a medias + viento fuerte lateral → hay que calcular tensión + dirección. Elegir la k tal que a tope la flecha pase un poco la diana más lejana (margen de modulación). No implementar aún; solo guía de diseño/tuning.
