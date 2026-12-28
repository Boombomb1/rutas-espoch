# Resumen de la guía del Ing. (Proyecto Grafos P0046)

Aplicación de grafos en una organización. Trabajo en equipo, C++, unos 4 días.
Producto final: aplicación funcional (consola), informe técnico y exposición grupal.

## Restricciones obligatorias
- NO usar contenedores STL: vector, list, queue, stack, map, etc. (todo hecho a mano).
- Grafo con matriz o lista de adyacencia implementada por el grupo.
- Implementar BFS o DFS desde un vértice elegido, mostrando el orden de visita.

## Requisitos mínimos
| Elemento | Requisito |
|---|---|
| Problemática | Situación concreta de una empresa o institución |
| Datos | Reales o simulados |
| Vértices | Entre 6 y 10, aproximadamente |
| Representación | Matriz o lista de adyacencia |
| Algoritmo obligatorio | BFS o DFS (Dijkstra es opcional) |
| Visualización | Grafo dibujado e identificado (imagen en Gephi) |
| Funcionalidad | Mostrar conexiones y ejecutar un recorrido |
| Pruebas | Mínimo tres |
| Informe | Máximo 10 páginas sin anexos, APA 7 |
| Exposición | Demostración de la app y explicación del algoritmo |

Opcionales: vecinos directos, existe camino entre dos vértices, grado de un vértice,
vértices no alcanzables desde un origen, caminos mínimos.

Importante para la defensa: BFS/DFS explora el grafo, no da la ruta más corta en metros.
Para eso está Dijkstra (opcional).

## Pruebas mínimas
1. Representación del grafo: vértices y conexiones bien registrados.
2. Recorrido BFS/DFS desde un vértice: orden de visita.
3. Interpretación del resultado en el problema.
4. Cambiar el vértice inicial y comparar.
Recomendado: una prueba con un vértice aislado o una componente desconectada.
Formato de tabla: Prueba | Datos utilizados | Resultado esperado | Resultado obtenido.

## Estructura del informe (máx. 10 páginas sin anexos)
1. Portada (título, institución, integrantes, carrera y paralelo, fecha)
2. Resumen ejecutivo (máx. 200 palabras)
3. Introducción: 3.1 Contexto, 3.2 Objetivo, 3.3 Justificación
4. Marco teórico: 4.1 Aplicaciones de los grafos (mín. 2 ejemplos), 4.2 Fundamentos
   (grafo, vértices y aristas, dirigido/no dirigido, ponderado/no ponderado, matriz o lista
   de adyacencia, caminos y recorridos), 4.3 Algoritmo de recorrido (qué es, cómo funciona,
   estructura auxiliar cola/pila, por qué se eligió, ejemplo pequeño)
5. Metodología: 5.1 Obtención de datos, 5.2 Modelado (vértices, aristas, tipo de grafo,
   por qué, imagen en Gephi), 5.3 Herramientas
6. Desarrollo: 6.1 Representación del grafo en C++, 6.2 Implementación del algoritmo
   (vértice inicial, vecinos, control de visitados, orden, salida; solo fragmentos),
   6.3 Funcionamiento de la aplicación con capturas
7. Pruebas, análisis y resultados: 7.1 tabla de pruebas, 7.2 análisis (qué información da
   el grafo, vértices visitados, interpretación, utilidad, limitaciones)
8. Conclusiones (mín. 3) y recomendaciones (mín. 2)
9. Referencias APA 7, citadas en el texto
10. Anexos: código completo, datos, grafo, evidencias
