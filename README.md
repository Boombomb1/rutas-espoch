# RutasESPOCH (nombre provisional)

App web móvil para encontrar la mejor ruta dentro del campus de la ESPOCH, usando grafos
y el algoritmo de Dijkstra.

Proyecto de Estructura de Datos, Ingeniería de Software, ESPOCH. Grupo 5:
Guaraca Odalis, López Alejandro, Sánchez Jesús, Suárez Mateo.

## Usar la app

Link: https://boombomb1.github.io/rutas-espoch/

En el celular: abrir el link y elegir "Agregar a pantalla de inicio".

## Correr en la PC

Abrir la carpeta en VS Code y usar la extensión Live Server sobre `index.html`.

Desde la terminal también sirve `python -m http.server 8000` y abrir http://localhost:8000.
No funciona abriendo `index.html` con doble clic, porque el navegador bloquea los módulos.

## Cómo funciona

| Archivo | Qué hace |
|---|---|
| `js/grafo.js` | Clase `Grafo` con lista de adyacencia, filtro por medio y accesibilidad, y BFS |
| `js/minheap.js` | Cola de prioridad `MinHeap` sobre un arreglo |
| `js/dijkstra.js` | Ruta más rápida. Peso = distancia / velocidad del medio |
| `js/ubicacion.js` | GPS y nodo más cercano |
| `js/buscador.js` | Buscador de lugares por nombre o alias |
| `js/animacion.js` | Muestra en el mapa el orden en que Dijkstra revisó los puntos |
| `js/mapa.js` | Dibujo con Leaflet |
| `js/app.js` | Interfaz |
| `data/campus.json` | 29 lugares, 11 cruces y los caminos entre ellos |

El botón de nodos conectados, arriba a la derecha, muestra el grafo sobre el mapa. Los caminos
punteados son los que se evitan con la ruta accesible.

El panel se oculta con la flecha (en el celular también deslizando) y el botón de la luna activa
el modo oscuro, que se recuerda para la próxima visita.

Una ruta se comparte con un link como `?de=FIE&a=COMEDOR&medio=pie`.

Velocidades usadas: a pie 1,3 m/s, bicicleta 4,2 m/s y vehículo 5,6 m/s.

## Pruebas

Con Node.js instalado: `node pruebas/pruebas.js`. Comparan Dijkstra con Floyd-Warshall en todos
los pares de nodos.

## Datos

Coordenadas y distancias calculadas a partir de OpenStreetMap (© colaboradores de OpenStreetMap,
licencia ODbL). La accesibilidad es una estimación: los senderos se marcaron como no accesibles
y falta confirmarlo en el campus.

Mapa: Leaflet (BSD-2). Íconos: Lucide (ISC). Letra: Atkinson Hyperlegible.
