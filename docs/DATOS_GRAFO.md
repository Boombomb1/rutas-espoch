# Datos del grafo (proyecto en C++)

Versión reducida del campus de la ESPOCH: **10 vértices y 18 aristas**. Son los mismos datos que carga
`cpp/Campus.cpp`.

## Tipo de grafo

**No dirigido y ponderado**, representado con **lista de adyacencia**.

- **No dirigido:** los caminos se recorren en los dos sentidos. Si se puede ir de la FIE a la Biblioteca, también se
  puede volver por el mismo camino. En la lista de adyacencia cada arista se guarda dos veces (ida y vuelta). No se
  consideran calles de un solo sentido.
- **Ponderado:** cada arista tiene la distancia en metros. Sin el peso solo se sabría qué lugares están conectados,
  no cuál ruta conviene. BFS y DFS no usan el peso; Dijkstra sí.
- **Conexo:** sin el filtro de accesibilidad se llega a todos los lugares desde cualquiera, con los tres medios.
- **Simple:** no hay lazos ni dos aristas entre el mismo par de lugares.
- **Lista y no matriz:** hay 18 aristas de 45 posibles. La lista guarda 36 nodos (18 × 2); la matriz tendría
  100 celdas y 64 serían 0.

## Vértices

| N.º | Id | Nombre | Significado | Grado |
|---|---|---|---|---|
| 1 | PUERTA_PRINCIPAL | Puerta Principal | Entrada principal del campus | 3 |
| 2 | PUERTA_BARRIO | Puerta del Barrio Chino | Entrada solo para personas; tiene una grada | 3 |
| 3 | PUERTA_POSTERIOR | Puerta Posterior | Entrada por la parte de atrás del campus | 3 |
| 4 | FIE | Facultad de Informática y Electrónica (FIE) | Edificio principal de la facultad, frente a Mecánica | 6 |
| 5 | ABEJITA | La Abejita (carrera de Software) | Edificio de la FIE donde funciona Software | 5 |
| 6 | BIBLIOTECA | Biblioteca | Centro de Documentación | 3 |
| 7 | FADE | Facultad de Administración de Empresas (FADE) | Facultad, por el lado de la Puerta Principal | 3 |
| 8 | SALUD | Facultad de Salud Pública | Escuela de Medicina, cerca de la FIE | 2 |
| 9 | CASI | CASI (Centro médico) | Atención médica | 2 |
| 10 | BIENESTAR | Bienestar Estudiantil | Servicios para los estudiantes | 6 |

La suma de los grados es 36, el doble de las 18 aristas.

## Conexiones

Medios: P = a pie, B = bicicleta, V = vehículo.

| N.º | Origen | Destino | Metros | Medios | Accesible | Atajo |
|---|---|---|---|---|---|---|
| 1 | Puerta Principal | FADE | 272 | P, B, V | Sí | No |
| 2 | Puerta Principal | Bienestar Estudiantil | 604 | P, B, V | Sí | No |
| 3 | Puerta Principal | FIE | 672 | P, B, V | Sí | No |
| 4 | FADE | Bienestar Estudiantil | 711 | P, B, V | Sí | No |
| 5 | FADE | FIE | 639 | P, B, V | Sí | No |
| 6 | FIE | Salud Pública | 205 | P, B, V | Sí | No |
| 7 | FIE | Puerta Posterior | 384 | P, B, V | Sí | No |
| 8 | FIE | Biblioteca | 661 | P, B, V | Sí | No |
| 9 | FIE | La Abejita | 477 | P, B | No | Sí |
| 10 | Salud Pública | Puerta Posterior | 272 | P, B, V | Sí | No |
| 11 | Puerta Posterior | La Abejita | 649 | P, B | No | Sí |
| 12 | La Abejita | Biblioteca | 195 | P, B | Sí | Sí |
| 13 | La Abejita | Bienestar Estudiantil | 180 | P, B, V | Sí | No |
| 14 | Biblioteca | Bienestar Estudiantil | 117 | P, B, V | Sí | No |
| 15 | CASI | Bienestar Estudiantil | 123 | P, B, V | Sí | No |
| 16 | Puerta del Barrio Chino | Bienestar Estudiantil | 49 | P, B, V | No | No |
| 17 | Puerta del Barrio Chino | CASI | 79 | P, B, V | No | Sí |
| 18 | Puerta del Barrio Chino | La Abejita | 118 | P, B | No | Sí |

## De dónde salen los datos

- Las distancias vienen de los caminos de OpenStreetMap, no de la línea recta. Cada arista suma los tramos de calle
  que hay entre los dos lugares. Ejemplo: Puerta Principal - FADE = 48 + 224 = 272 m.
- Se eligieron las 18 conexiones que mejor conservan las distancias del campus completo. Aun así es un modelo
  simplificado: algunas rutas salen más largas que en la realidad o que en la web, porque aquí solo se puede pasar por los 10 lugares.
- El Comedor Politécnico no se incluye porque actualmente no está en funcionamiento.
- Para Dijkstra, el peso es el tiempo: distancia / velocidad. Velocidades supuestas: a pie 1,3 m/s, bicicleta 4,2 m/s
  y vehículo 5,6 m/s. En Puerta Posterior - La Abejita la bicicleta tarda un 15 % más, porque la mayor parte es de
  tierra y ripio (valor supuesto).
- En vehículo se llega hasta la Puerta del Barrio Chino, pero no se la puede cruzar. La calle hasta ella difiere del camino a pie
  en 10 m o menos; se usó la distancia a pie.

## Accesibilidad y componente desconectada

La Puerta del Barrio Chino tiene una grada, así que sus tres caminos se marcaron como **no accesibles**. Con el
filtro de accesibilidad el grafo se divide en dos componentes:

1. Puerta del Barrio Chino, aislada.
2. Los otros 9 lugares.

Sirve para la prueba recomendada en la guía: desde la Puerta Principal, con el filtro, BFS visita 9 de 10 lugares.
En la web esos caminos sí se permiten, con un aviso de pedir ayuda al guardia; aquí se considera que una persona en
silla de ruedas no puede pasar sola.

Los senderos hacia la FIE y la Puerta Posterior desde La Abejita también son no accesibles. La accesibilidad es una estimación del grupo.

## Archivos para Gephi

La opción 11 del programa crea `nodos.csv` y `aristas.csv` con estos mismos datos.
