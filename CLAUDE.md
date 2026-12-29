# Proyecto de Grafos: app de rutas del campus ESPOCH

Contexto para Claude Code. Léelo antes de hacer cualquier cosa en esta carpeta.

## Estado (28 de diciembre de 2026)

El proyecto en C++ (lo que se califica) está terminado y probado; faltan Gephi, el informe y la exposición.

La app web funciona y está publicada: https://boombomb1.github.io/rutas-espoch/
GitHub Pages publica solo, uno o dos minutos después de cada push a `main`.

Ya tiene: 30 lugares (6 son bares) y 11 cruces, búsqueda del bar más cercano, rutas a pie, en bici y en vehículo, ruta accesible, GPS,
buscador, compartir ruta por link, panel plegable, modo oscuro, vista del grafo y uso sin internet.

Pendiente (lo de la web queda en pausa: ya no se modifica, ver PARTE PRINCIPAL):
- Probar en celulares reales (Android y iPhone): instalar, compartir, modo avión.
- Probar el GPS dentro del campus. Está cerrado por festividades; hacerlo cuando reabra.
- Copiadoras: el grupo decidió no integrarlas por ahora. No agregarlas hasta que lo pidan. (Ubican 3;
  OpenStreetMap marca "Copiadora 1" y "Copiadora 2" junto a la FADE.)
- Cajeros (3, uno es Banco del Barrio) y baños: hablados, sin fecha; faltan las ubicaciones. Los baños
  que nadie confirme llevarían la etiqueta "Ubicación por confirmar".
- Confirmar si al Auditorio se entra por la Longitudinal 1 (así está) o por el parqueadero de atrás, y si
  la unión de la Longitudinal 3 entre el asfalto y el ripio (36 m) está libre.
- Bar de Ciencias: estaba en reconstrucción y sin servicio. Agregarlo cuando reabra.
- Atajos por pasto o tierra: ya está el de Puerta posterior a La Abejita (649 m en vez de 926; a pie
  y en bici; tierra, pasto y ripio; se pasa con lluvia). El grupo va a mandar más capturas del mapa con las rayas y el tipo de
  suelo. Se agregan como aristas (ver "Cómo agregar un atajo").
- Confirmar en el campus: si siempre hay guardias que ayuden en la Puerta del Barrio Chino, si la
  Puerta posterior sirve para silla de ruedas (OpenStreetMap marca un portón como no apto) y qué
  senderos son accesibles de verdad.
- Por decidir: modo "Ver cómo se calculó" (Dijkstra paso a paso en el mapa, con el contenido del
  MinHeap). Está explicado y propuesto; no hacerlo hasta que el grupo diga que sí.
- Nombre definitivo de la app.

## PARTE PRINCIPAL: proyecto en C++ (.h y .cpp)

Lo que se entrega y se califica es un proyecto de consola en C++ para Dev-C++.

**Decisión del grupo (28 de diciembre de 2026):**
- El C++ usa una versión reducida del campus: 10 vértices y 18 aristas, sin cruces, como pide la guía. Son Puerta
  Principal, Puerta del Barrio Chino, Puerta Posterior, FIE, La Abejita, Biblioteca, FADE, Salud Pública, CASI y Bienestar.
- El Comedor no va porque actualmente no está en funcionamiento.
- La web NO se modifica: se queda como está, con el campus completo. Se presenta como un extra hecho con ayuda de
  la IA; la web y el C++ comparten la misma lógica del grafo.

- Carpeta: `cpp/` dentro de este repo. Proyecto Dev-C++ `cpp/RutasESPOCH.dev` con ISO C++11
  (`CompilerSettings=00000000c0000000000000000`). Debe compilar con g++ 4.9 (TDM-GCC de Dev-C++).
- Basarse en el código del Ing. (Desktop/ProyRutasListo): Vertice, NodoG, ListaG, GrafoLista.
  Mismo estilo: clases con atributos privados, setters/getters, comentarios al final de cada línea,
  NULL, nombres en español. Separar cada clase en .h (declaración) y .cpp (implementación).
- Hechos a mano: Cola (BFS), Pila (DFS), MinHeap (Dijkstra) y ListaG (lista de adyacencia).
- Los datos se cargan en `cpp/Campus.cpp`; nada de librerías externas ni JSON. Las tablas para el informe están en
  `docs/DATOS_GRAFO.md`: si cambia uno, cambiar el otro.
- Los tres caminos de la Puerta del Barrio Chino son no accesibles (tiene una grada). Con el filtro queda aislada: es
  la prueba de componente desconectada. En la web sí se permiten, con aviso.
- Requisitos de la guía del Ing. (resumen en docs/GUIA_PROYECTO.md):
  - PROHIBIDO usar contenedores STL (vector, list, queue, stack, map, pair, etc.). Cola, pila,
    MinHeap y listas hechas a mano con arreglos dinámicos o nodos. Sí se puede usar std::string.
  - BFS (con cola propia) y DFS (con pila propia) desde un vértice elegido, mostrando el orden
    de visita y el nivel de cada vértice en BFS. Es lo obligatorio; Dijkstra es el extra.
  - La guía pide entre 6 y 10 vértices aproximadamente: el grafo tiene 10 vértices.
  - Mostrar conexiones, vecinos directos, grado de un vértice, si existe camino entre dos
    vértices y vértices no alcanzables (con el filtro de accesibilidad se forma una componente
    desconectada: sirve para la prueba recomendada).
  - Exportar nodos y aristas a CSV para dibujar el grafo en Gephi.
- Menú con validaciones (cin.fail / cin.clear / cin.ignore), sin `<limits>`.
- El código y los textos del C++ van sin tildes ni ñ: Dev-C++ 5.11 y la consola los muestran mal.
- Menú: 1 lugares, 2 lista de adyacencia, 3 matriz, 4 BFS, 5 DFS, 6 Dijkstra, 7 vecinos, 8 grado, 9 existe camino,
  10 no alcanzables, 11 exportar CSV, 0 salir.

### Pruebas (28 de diciembre de 2026)

Las 7 dieron lo esperado. Tabla, interpretación y limitaciones en `docs/PRUEBAS.md`; capturas de la consola real en
`docs/capturas/`. Si cambian los datos o el menú, repetir las pruebas y las capturas.

| Prueba | Resultado |
|---|---|
| 1. Grafo (lista y matriz) | 10 vértices, 18 aristas, matriz simétrica |
| 2. BFS desde Puerta Principal, a pie | 10 de 10, hasta el nivel 2 |
| 3. BFS desde Salud Pública, a pie | 10 de 10, hasta el nivel 4 |
| 4. DFS desde Puerta Principal, a pie | 10 de 10, en otro orden |
| 5. BFS desde Puerta Principal, solo accesible | 9 de 10; no alcanzable: Puerta del Barrio Chino |
| 6. Dijkstra de Puerta Principal a La Abejita, a pie | 771 m, 9 min 53 s |
| 7. Datos no válidos (`abc`, `15`, `2.5`) | Los rechaza y los vuelve a pedir |

Para la defensa (por qué Dijkstra si ya hay BFS): a La Abejita, el camino con menos tramos pasa solo por Bienestar
(2 caminos, 784 m); Dijkstra va por Bienestar y la Puerta del Barrio Chino (3 caminos, 771 m). BFS cuenta caminos y
Dijkstra suma el peso.

### Lo que falta para entregar

- Gephi (lo hace el grupo): opción 11 del menú, importar `nodos.csv` como tabla de nodos y `aristas.csv` como tabla de
  aristas no dirigidas en el mismo espacio de trabajo, mostrar etiquetas y exportar PNG.
- Datos para la portada del informe: paralelo, nombre completo del Ing. y fecha de entrega. No inventarlos.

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

## Estructuras de datos de la web (JavaScript)

Implementarlas a mano, sin librerías de grafos:

- `Grafo` con lista de adyacencia (`Map` de nodo -> lista de aristas), como el código del
  Ing. en ProyRutasListo pero en JavaScript.
- `Dijkstra` con una cola de prioridad propia (`MinHeap`) para la ruta más corta.
- BFS para saber qué puntos son alcanzables.
- El peso de cada arista depende del medio: distancia / velocidad del medio. Velocidades supuestas:
  a pie 1,3 m/s, bici 4,2 m/s, vehículo 5,6 m/s (`VELOCIDADES` en `js/dijkstra.js`).
- Es un multigrafo: entre dos nodos puede haber más de una arista (una a pie y otra en vehículo).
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
│   ├── animacion.js     onda de Dijkstra y trazado de la ruta
│   ├── mapa.js          Leaflet: dibujar nodos, aristas y la ruta
│   └── app.js           interfaz: origen, destino, medio, accesibilidad
├── data/campus.json     nodos y aristas del campus
├── cpp/                 proyecto de consola en C++ (parte principal)
├── docs/                guía del Ing., datos del grafo, pruebas con capturas y QR de la web
├── pruebas/pruebas.js   pruebas en consola (node pruebas/pruebas.js)
├── .nojekyll            GitHub Pages sirve los archivos tal cual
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
    { "id": "FIE", "nombre": "Facultad de Informática y Electrónica (FIE)", "corto": "FIE",
      "lat": -1.65612, "lng": -78.67588, "tipo": "facultad", "alias": "informatica telecomunicaciones" }
  ],
  "aristas": [
    { "origen": "FIE", "destino": "DTIC", "distancia": 165, "medios": ["pie", "bici"],
      "accesible": false, "atajo": true, "trazo": [[-1.65612, -78.67588], [-1.65619, -78.67703]] }
  ]
}
```

Nodos:
- `tipo`: facultad, biblioteca, comedor, deporte, edificio, salud, bar, entrada, parada o cruce. Define
  el ícono (`ICONO_TIPO` en `mapa.js`) y el grupo en el buscador (`GRUPOS` en `buscador.js`).
- Los `cruce` solo conectan caminos: no se dibujan ni se eligen como origen o destino.
- `corto`: nombre en el mapa. `alias` (opcional): otras palabras para el buscador.
- `soloPeatonal` (opcional): puerta a la que el auto llega pero que no puede cruzar.
- `notaAccesible` (opcional): aviso que sale en la ruta accesible.

Aristas:
- `trazo`: puntos `[lat, lng]` por donde pasa el camino, del origen al destino.
- `nota` (opcional): aviso del camino que sale en la ruta, como el tipo de suelo.
- `lento` (opcional): cuántas veces más se tarda en bici o vehículo; 1.2 en tierra y ripio (supuesto).
- No dirigidas, salvo que tengan `"dirigida": true`. Hoy ninguna lo usa: no se consideran las
  calles de un solo sentido.

Las coordenadas y distancias salen de los caminos de OpenStreetMap, no de la línea recta. La
accesibilidad es una estimación: los senderos se marcaron como no accesibles.

### Cómo agregar un atajo

Editar `data/campus.json` y añadir una arista con `"medios": ["pie"]`, `"accesible": false`,
`"atajo": true`, la distancia en metros y su `trazo`. Si empieza a mitad de un camino, crear antes un
nodo `cruce` y conectarlo. Después correr `node pruebas/pruebas.js`.

El archivo se generó con `.claude/herramientas/generar-campus.js` (solo en la PC de desarrollo, no está
en GitHub). Volver a generarlo borra lo que se haya editado a mano.

## Datos del campus confirmados por el grupo

OpenStreetMap repite nombres y tiene errores; esto es lo correcto:
- **FIE**: el edificio grande frente a Mecánica, no los laboratorios de la Longitudinal 2.
- **La Abejita**: edificio "FIE-Sistemas", de la carrera de Software.
- **Salud Pública**: Escuela de Medicina, cerca de la FIE; no los edificios junto a la FADE.
- **FADE**: es muy extensa, por eso tiene dos nodos (`FADE` y `FADE_MEDIO`).
- **Centro de Idiomas**: el edificio Cambridge. **Bienestar Estudiantil**: "ESPOCH-BodegaG".
- **CASI**: el centro médico. OpenStreetMap lo escribe mal ("CAISE").
- **Comedor**: el Comedor Politécnico (lo ubicó Claude; nadie lo ha corregido).
- **Bares**: Salud Pública, FIE (Telecomunicaciones), Mecánica, FADE, Pecuarias y Recursos Naturales.
  No existen o no van: FSP Bar, APPOCH, ESPOCH-comedor y Esquina del Sabor (salen en OpenStreetMap).
- **Coliseo**: junto a la piscina y el gimnasio, al oeste de las canchas. A pie se sube recto al Edificio Central y a
  Bienestar por una cuesta de césped (también hay gradas), entre las canchas sintéticas y el gimnasio (confirmado); en bici y vehículo se va por la calle.
- **Parqueaderos**: a pie se cruzan todos en línea recta. Hay aristas solo donde eso ahorra camino.
- **Auditorio Principal**: Dr. Romeo Rodríguez, junto a la Puerta principal.
- **Longitudinal 3**: después del asfalto sigue de ripio, sin veredas, hasta la calle de Recursos Naturales.
  Pasan autos, bicis y peatones. Casi nunca es la mejor ruta: la Longitudinal 2 va paralela y es más corta.
- **Puertas**: los autos entran por todas menos por la del Barrio Chino, que es solo para personas
  y tiene una gradita. El auto llega hasta ella sin cruzarla, y la ruta accesible la permite con un
  aviso de pedir ayuda al guardia.
- Por la Puerta del Medio no pasan buses: no es una parada.

## Decisiones tomadas

- No seguir a la persona mientras camina ni avisar "te saliste de la ruta": la gente corta por el
  pasto y sería molesto. El GPS solo se usa para el punto de partida.
- Al compartir una ruta que sale del GPS se manda el nodo más cercano, nunca la ubicación exacta.
- "Bar o cafetería más cercano" es una opción de "Hasta": un solo Dijkstra que se detiene en el
  primer bar que sale del MinHeap (`dijkstraMasCercano`). Cuenta también el Comedor.
- Los bares se ven siempre en el mapa; de lejos salen más pequeños y debajo de los demás lugares.
- Animación al pedir una ruta (`js/animacion.js`, cerca de 1 s): una onda con los tiempos y el orden
  reales de Dijkstra y luego el trazado. No es una espera falsa: el resultado sale de inmediato en el
  panel. Se salta al tocar; no sale al cambiar de medio ni con "reducir movimiento".
- Por hacer después: botón para esconder grupos de íconos (Facultades, Bares, Servicios, Puertas y paradas).
- El mapa se recorta al campus: `limite` en `campus.json` es el contorno de OpenStreetMap. Lo de afuera
  va casi tapado y, si se arrastra el mapa fuera del campus, regresa (`recortarAlCampus` en `mapa.js`).
- Sin filas, horarios ni precios: el grupo decidió que no hacen falta.
- Logo: grafo de seis nodos en forma de panal con una abejita en el centro, por Software.
- El service worker pide siempre la versión nueva (`cache: "no-cache"`), porque GitHub Pages hace
  guardar los archivos 10 minutos. Si se agrega un archivo a la app, ponerlo en `ARCHIVOS` y subir
  el número de `CACHE_APP`.
- Los encuadres del mapa van sin animación: con ella, Leaflet ignora un segundo encuadre seguido.

## Hoja de ruta

- [x] 1. Crear el repositorio en GitHub y subir esta carpeta (https://github.com/Boombomb1/rutas-espoch)
- [x] 2. `index.html` con mapa Leaflet centrado en la ESPOCH
- [x] 3. `campus.json` con 10–15 puntos de prueba
- [x] 4. Clase `Grafo` + `MinHeap` + `Dijkstra` (con pruebas en consola)
- [x] 5. Dibujar la ruta en el mapa con distancia y tiempo estimado
- [x] 6. Selector de medio de transporte y casilla de accesibilidad
- [x] 7. Ubicación del usuario (GPS) y nodo más cercano como origen
- [ ] 8. Publicar en GitHub Pages y probar en Android y iPhone (ya está publicada; falta probarla en celulares antes de la exposición)
- [x] 9. Convertir en PWA (manifest + service worker + íconos)
- [ ] 10. (En pausa) Completar el campus real de la web (30 lugares listos; falta el resto de atajos)
- [ ] 11. (En pausa, opcional) Capacitor para APK / iOS
- [x] 12. Proyecto C++ en `cpp/` (parte principal, ver arriba)
- [ ] 13. Imagen del grafo en Gephi (con nodos.csv y aristas.csv)
- [x] 14. Pruebas con capturas: grafo, BFS desde dos lugares, DFS, componente desconectada (docs/PRUEBAS.md)
- [ ] 15. Informe (máx. 10 páginas sin anexos, APA 7, estructura de docs/GUIA_PROYECTO.md)
- [ ] 16. Exposición (demo del C++ y la web como extra con el QR)

## Reglas para Claude Code

- Responder en español y conciso.
- Ir marcando la hoja de ruta de arriba cuando se termine un paso.
- No usar frameworks ni librerías de grafos; solo Leaflet para el mapa.
- Probar en el navegador (también en tamaño de celular) y correr `node pruebas/pruebas.js` antes
  de hacer commit.
- Si se cambia el grafo, comparar las rutas de antes y después: una arista nueva puede alterar otras.
- Para el diseño de la interfaz usar las skills del proyecto: ui-ux-pro-max (estilo, colores,
  accesibilidad, botones grandes para el celular) e impeccable (pulir y revisar la interfaz).
  Diseño mobile-first: primero se ve bien en el celular, después en la PC.
- Commits en español, cortos: "Agrega clase Grafo", "Corrige Dijkstra".
