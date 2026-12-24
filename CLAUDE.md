# Proyecto de Grafos: app de rutas del campus ESPOCH

Contexto para Claude Code. Léelo antes de hacer cualquier cosa en esta carpeta.

## Qué es

App tipo Maps, pero solo del campus de la ESPOCH (Riobamba). El usuario da su ubicación
(GPS o eligiendo un punto), escoge un destino (facultad, biblioteca, comedor, etc.) y la app
le muestra la mejor ruta sobre el mapa.

- La persona es un nodo que elige a dónde moverse.
- El campus es un grafo: los nodos son puntos (edificios, entradas, cruces, paradas) y las
  aristas son caminos con peso (distancia en metros o tiempo).
- Se consideran: atajos, medio de transporte (a pie, bicicleta, vehículo) y accesibilidad
  (rutas sin gradas para silla de ruedas).
- Nombre definitivo: PENDIENTE (provisional: RutasESPOCH).

Materia: Estructura de Datos, 4to semestre de Software, ESPOCH. Grupo 5:
Guaraca Odalis, López Alejandro, Sánchez Jesús, Suárez Mateo.

## Decisión de plataforma

- Fase 1 (ahora): app web móvil (PWA) publicada gratis en GitHub Pages. Se abre con un
  link de GitHub desde cualquier celular Android o iPhone y se puede "Agregar a pantalla
  de inicio" para que parezca app.
- Fase 2 (opcional, más adelante): empaquetar la misma app con Capacitor para generar
  APK (Android) y app de iOS, sin reescribir el código.

## Stack

- HTML + CSS + JavaScript puro (sin frameworks, sin paso de compilación) para que todo el
  grupo lo entienda y GitHub Pages lo sirva directo.
- Mapa: Leaflet + OpenStreetMap (gratis, sin API key).
- Ubicación: `navigator.geolocation` (GitHub Pages ya da HTTPS, necesario para el GPS).
- PWA: `manifest.webmanifest` + `service-worker.js`.
- Datos del grafo: `data/campus.json`.

## Estructuras de datos (lo que se evalúa en la materia)

Implementarlas a mano, sin librerías de grafos:

- `Grafo` con lista de adyacencia (`Map` de nodo -> lista de aristas), como el código del
  Ing. en ProyRutasListo pero en JavaScript.
- `Dijkstra` con una cola de prioridad propia (`MinHeap`) para la ruta más corta.
- BFS para saber qué puntos son alcanzables.
- El peso de cada arista depende del medio: distancia / velocidad del medio.
- Filtro de accesibilidad: ignorar aristas con `accesible: false` cuando el usuario lo pida.
- Comentar el código en español y explicar cada estructura (sirve para la defensa).

## Estructura de carpetas

```
proyecto_est/
├── CLAUDE.md            este archivo
├── README.md            portada del repo en GitHub
├── index.html
├── css/estilos.css
├── js/
│   ├── grafo.js         clase Grafo (lista de adyacencia)
│   ├── minheap.js       cola de prioridad
│   ├── dijkstra.js      ruta más corta
│   ├── ubicacion.js     GPS y nodo más cercano
│   ├── buscador.js      buscador de lugares
│   ├── mapa.js          Leaflet: dibujar nodos, aristas y la ruta
│   └── app.js           interfaz: origen, destino, medio, accesibilidad
├── data/campus.json     nodos y aristas del campus
├── pruebas/pruebas.js   pruebas en consola (node pruebas/pruebas.js)
├── vendor/              Leaflet y la letra, guardados en el proyecto
├── PRODUCT.md, DESIGN.md  usuarios y decisiones de diseño
├── manifest.webmanifest
├── service-worker.js
└── icons/               íconos 192 y 512 px
```

## Formato de data/campus.json

```json
{
  "nodos": [
    { "id": "ING_SOFT", "nombre": "Facultad de Informática", "lat": -1.6555, "lng": -78.6775, "tipo": "edificio" }
  ],
  "aristas": [
    { "origen": "ING_SOFT", "destino": "BIBLIOTECA", "distancia": 180,
      "medios": ["pie", "bici"], "accesible": true, "atajo": false }
  ]
}
```

Cada nodo tiene además `corto` (nombre para el mapa), a veces `alias` (otras palabras para el
buscador) y `soloPeatonal` si es una puerta a la que el auto llega pero que no puede cruzar. `notaAccesible` es el aviso que sale en la ruta accesible y cada arista `trazo` (puntos `[lat, lng]`
por donde pasa el camino, para dibujarla). Los nodos de tipo `cruce` solo conectan caminos: no
se pueden elegir como origen o destino.

Las aristas son no dirigidas salvo que tengan `"dirigida": true` (calles de un solo sentido).
Las coordenadas de ejemplo son aproximadas: el grupo debe tomarlas reales en el campus o
en OpenStreetMap.

## Hoja de ruta

- [x] 1. Crear el repositorio en GitHub y subir esta carpeta (https://github.com/Boombomb1/rutas-espoch)
- [x] 2. `index.html` con mapa Leaflet centrado en la ESPOCH
- [x] 3. `campus.json` con 10–15 puntos de prueba
- [x] 4. Clase `Grafo` + `MinHeap` + `Dijkstra` (con pruebas en consola)
- [x] 5. Dibujar la ruta en el mapa con distancia y tiempo estimado
- [x] 6. Selector de medio de transporte y casilla de accesibilidad
- [x] 7. Ubicación del usuario (GPS) y nodo más cercano como origen
- [ ] 8. Publicar en GitHub Pages y probar en Android y iPhone (falta activar Pages y probar en celulares reales)
- [x] 9. Convertir en PWA (manifest + service worker + íconos)
- [ ] 10. Completar el campus real (todos los edificios y caminos)
- [ ] 11. (Opcional) Capacitor para APK / iOS

## Reglas para Claude Code

- Responder en español y conciso.
- Ir marcando la hoja de ruta de arriba cuando se termine un paso.
- No usar frameworks ni librerías de grafos; solo Leaflet para el mapa.
- Probar en el navegador antes de hacer commit.
- Para el diseño de la interfaz usar las skills del proyecto: ui-ux-pro-max (estilo, colores,
  accesibilidad, botones grandes para el celular) e impeccable (pulir y revisar la interfaz).
  Diseño mobile-first: primero se ve bien en el celular, después en la PC.
- Commits en español, cortos: "Agrega clase Grafo", "Corrige Dijkstra".
