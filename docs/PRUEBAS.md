# Pruebas del programa en C++

Ejecutadas el 28 de diciembre de 2026 con `cpp/RutasESPOCH.exe`. Sirven para la sección 7 del informe.
Las capturas están en `docs/capturas/`.

## Tabla de pruebas

| Prueba | Datos utilizados | Resultado esperado | Resultado obtenido |
|---|---|---|---|
| 1. Representación del grafo | Opciones 2 y 3 | 10 vértices, 18 aristas y matriz simétrica, con las distancias de `DATOS_GRAFO.md` | 10 vértices y 18 aristas; la matriz es simétrica y coincide. **Correcto** |
| 2. Recorrido BFS | Inicio: Puerta Principal, a pie, sin filtro | Visita los 10 lugares por niveles: primero FADE, Bienestar y FIE (nivel 1) y después los demás (nivel 2) | 10 de 10 visitados; 3 en el nivel 1 y 6 en el nivel 2. **Correcto** |
| 3. Cambio del vértice inicial | BFS, inicio: Salud Pública, a pie, sin filtro | Visita los mismos 10 lugares en otro orden, empezando por la FIE y la Puerta Posterior | 10 de 10 visitados; llega hasta el nivel 4 (CASI). **Correcto** |
| 4. Recorrido DFS | Inicio: Puerta Principal, a pie, sin filtro | Visita los 10 lugares, pero avanzando por un camino antes de regresar | 10 de 10 visitados, en un orden distinto al de BFS. **Correcto** |
| 5. Componente desconectada | BFS, inicio: Puerta Principal, a pie, solo accesible | Visita 9 lugares; la Puerta del Barrio Chino no es alcanzable | 9 de 10 visitados; no alcanzable: Puerta del Barrio Chino. **Correcto** |
| 6. Ruta más corta (Dijkstra) | Puerta Principal a La Abejita, a pie, sin filtro | 604 + 49 + 118 = 771 m, menos que los 784 m de ir solo por Bienestar | 771 m, 9 min 53 s, por Bienestar y la Puerta del Barrio Chino. **Correcto** |
| 7. Validación de datos | `abc`, `15` y `2.5` en el menú; luego opción 9: Puerta Principal a Puerta del Barrio Chino, a pie, solo accesible | Rechaza los tres datos, los vuelve a pedir y responde que no existe camino | Rechaza los tres y responde "NO existe camino". **Correcto** |

## Orden de visita

| Orden | BFS desde Puerta Principal (nivel) | BFS desde Salud Pública (nivel) | DFS desde Puerta Principal |
|---|---|---|---|
| 1 | Puerta Principal (0) | Salud Pública (0) | Puerta Principal |
| 2 | FADE (1) | FIE (1) | FADE |
| 3 | Bienestar (1) | Puerta Posterior (1) | Bienestar |
| 4 | FIE (1) | Puerta Principal (2) | La Abejita |
| 5 | La Abejita (2) | FADE (2) | FIE |
| 6 | Biblioteca (2) | Biblioteca (2) | Salud Pública |
| 7 | CASI (2) | La Abejita (2) | Puerta Posterior |
| 8 | Puerta del Barrio Chino (2) | Bienestar (3) | Biblioteca |
| 9 | Salud Pública (2) | Puerta del Barrio Chino (3) | Puerta del Barrio Chino |
| 10 | Puerta Posterior (2) | CASI (4) | CASI |

El orden entre lugares del mismo nivel depende del orden en que se guardaron los caminos en la lista de adyacencia.

## Interpretación

- **La Puerta Principal es un buen punto de partida:** en este modelo, cualquier lugar está a 2 caminos o menos. Desde Salud Pública
  hacen falta hasta 4, así que está menos conectada (su grado es 2).
- **BFS y DFS visitan los mismos lugares** porque el grafo es conexo; lo que cambia es el orden. BFS avanza por niveles
  gracias a la cola. DFS avanza hasta donde puede y regresa con la pila: por eso Biblioteca aparece después de volver
  de la Puerta Posterior.
- **El nivel de BFS no son metros:** La Abejita está en el nivel 2 desde la Puerta Principal (por Bienestar, 784 m), pero
  la ruta más corta usa 3 caminos (771 m). Para la distancia se necesita Dijkstra.
- **Accesibilidad:** la grada de la Puerta del Barrio Chino la deja aislada para una persona en silla de ruedas que va
  sola. Una rampa la conectaría de nuevo con el resto del campus. Es información útil para la institución.

## Limitaciones

- Solo hay 10 lugares, y las rutas pasan únicamente por ellos.
- Las velocidades son supuestas y no se consideran cuestas, tráfico ni horarios.
- La accesibilidad es una estimación: falta confirmarla en el campus.

## Capturas

**Prueba 1. Lista y matriz de adyacencia**

![Lista de adyacencia, primera parte](capturas/1a_lista_adyacencia.png)
![Lista de adyacencia, segunda parte](capturas/1b_lista_adyacencia.png)
![Matriz de adyacencia](capturas/1c_matriz.png)

**Prueba 2. BFS desde la Puerta Principal**

![BFS desde la Puerta Principal](capturas/2_bfs_puerta_principal.png)

**Prueba 3. BFS desde Salud Pública**

![BFS desde Salud Pública](capturas/3_bfs_salud.png)

**Prueba 4. DFS desde la Puerta Principal**

![DFS desde la Puerta Principal](capturas/4_dfs_puerta_principal.png)

**Prueba 5. BFS solo con caminos accesibles**

![BFS accesible](capturas/5_bfs_accesible.png)

**Prueba 6. Ruta más corta con Dijkstra**

![Ruta más corta](capturas/6_dijkstra.png)

**Prueba 7. Validación de datos y consulta de camino**

![Validaciones](capturas/7_validaciones.png)
