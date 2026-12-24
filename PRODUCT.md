# Product

<!-- impeccable:product-schema 1 -->

> Escrito a partir de CLAUDE.md y del pedido del equipo, sin entrevista. Lo marcado como
> (supuesto) falta confirmarlo con el grupo.

## Platform

web

## Stack
HTML, CSS y JavaScript puro, sin compilación. Leaflet para el mapa. Se publica en GitHub Pages.

## Users
Estudiantes de la ESPOCH que caminan por el campus con el celular en la mano y necesitan llegar
a una facultad o servicio. También personas que necesitan una ruta accesible y visitantes que no
conocen el campus (supuesto).

## Product Purpose
Dar la mejor ruta entre dos puntos del campus según el medio de transporte y la accesibilidad.
Además es el proyecto de Estructura de Datos: el grafo, el MinHeap y Dijkstra se hacen a mano y
el código se defiende ante el docente.

## Positioning
Solo cubre el campus, pero incluye sus senderos, atajos y condiciones de accesibilidad.

## Operating Context
Celulares Android e iPhone, al aire libre, con sol y a veces con mala señal. Se abre con un link
y se puede agregar a la pantalla de inicio.

## Capabilities and Constraints
- Origen por lista, por el mapa o por GPS (nodo más cercano). GPS requiere HTTPS.
- Medios: a pie, bicicleta y vehículo. Filtro de accesibilidad.
- Sin servidor, sin API keys y sin librerías de grafos.
- Nombre definitivo pendiente; RutasESPOCH es provisional.

## Evidence on Hand
Coordenadas y caminos de OpenStreetMap en `data/campus.json`. La accesibilidad de cada camino es
una estimación: falta verificarla en el campus.

## Product Principles
1. La respuesta primero: cuánto tardo y por dónde voy.
2. Se usa con una mano y a pleno sol.
3. Nunca dejar a la persona sin salida: todo error dice qué hacer.
4. El código se entiende y se puede explicar.

## Accessibility & Inclusion
Contraste WCAG AA, controles de 48 px, uso con teclado y lector de pantalla, y el color nunca es
la única señal.
