/*
 * Algoritmo de Dijkstra: el camino de menor costo entre dos nodos.
 *
 * Peso de una arista = distancia / velocidad del medio = segundos que toma recorrerla
 * (un poco más si es de tierra o ripio: ver pesoArista).
 *
 * Idea: siempre se procesa el nodo pendiente con menor tiempo acumulado. Como no hay pesos
 * negativos, cuando un nodo sale del MinHeap su tiempo ya es definitivo (algoritmo voraz).
 * Costo con MinHeap: O((V + E) log V).
 */
import { MinHeap } from "./minheap.js";

/** Velocidades promedio en metros por segundo (estimadas para moverse dentro del campus). */
export const VELOCIDADES = {
  pie: 1.3, //      4,7 km/h
  bici: 4.2, //     15 km/h
  vehiculo: 5.6, // 20 km/h
};

/**
 * Segundos que toma recorrer una arista. Si el camino es de tierra o ripio tiene "lento": 1.2,
 * es decir, en bici o en vehículo se tarda un 20 % más (valor supuesto). A pie casi no cambia.
 */
export function pesoArista(arista, medio) {
  const lento = medio === "pie" ? 1 : (arista.lento ?? 1);
  return (arista.distancia / VELOCIDADES[medio]) * lento;
}

/**
 * Ruta más rápida entre dos nodos.
 * Devuelve { nodos, aristas, distancia, tiempo, explorados }, o null si no existe ninguna ruta.
 * explorados: los nodos en el orden en que salieron del MinHeap (lo usa la animación).
 * filtro = { medio, accesible }
 */
export function dijkstra(grafo, origen, destino, filtro) {
  return buscarRuta(grafo, origen, (nodo) => nodo.id === destino, filtro);
}

/**
 * Ruta al nodo más cercano que cumpla una condición, por ejemplo "que sea un bar".
 *
 * No hace falta correr Dijkstra una vez por cada bar: los nodos salen del MinHeap de menor a
 * mayor tiempo, así que el PRIMER bar que sale es el más cercano. Cuesta lo mismo que una ruta.
 * esMeta(nodo) devuelve true si el nodo sirve como destino.
 */
export function dijkstraMasCercano(grafo, origen, esMeta, filtro) {
  return buscarRuta(grafo, origen, esMeta, filtro);
}

/** Dijkstra: se detiene en el primer nodo definitivo que sea una meta. */
function buscarRuta(grafo, origen, esMeta, filtro) {
  const tiempos = new Map(); //   mejor tiempo conocido hasta cada nodo
  const anteriores = new Map(); // arista por la que se llegó a cada nodo
  const terminados = new Set(); // nodos con tiempo definitivo
  const explorados = []; //       lo mismo, en orden: por qué arista y en qué tiempo se llegó
  const pendientes = new MinHeap();

  // 1. Al inicio todos están a distancia infinita, menos el origen.
  for (const id of grafo.nodos.keys()) tiempos.set(id, Infinity);
  tiempos.set(origen, 0);
  pendientes.insertar(origen, 0);

  while (!pendientes.estaVacio()) {
    // 2. Sacar el nodo pendiente más cercano.
    const { valor: actual } = pendientes.extraerMin();

    // Un nodo puede estar repetido en el heap si se encontró un camino mejor después
    // de insertarlo. La primera vez que sale es la buena; las demás se descartan.
    if (terminados.has(actual)) continue;
    terminados.add(actual);
    const llegada = anteriores.get(actual); // el origen no tiene
    explorados.push({ id: actual, arista: llegada, inicio: llegada ? tiempos.get(llegada.origen) : 0, fin: tiempos.get(actual) });

    // 3. Si ya salió una meta, su tiempo es definitivo y no hace falta seguir.
    if (esMeta(grafo.nodos.get(actual))) {
      return { ...reconstruir(origen, actual, anteriores, tiempos.get(actual)), explorados };
    }

    // 4. Relajación: ¿se llega más rápido a cada vecino pasando por el nodo actual?
    for (const arista of grafo.vecinos(actual, filtro)) {
      const nuevoTiempo = tiempos.get(actual) + pesoArista(arista, filtro.medio);
      if (nuevoTiempo < tiempos.get(arista.destino)) {
        tiempos.set(arista.destino, nuevoTiempo);
        anteriores.set(arista.destino, arista);
        pendientes.insertar(arista.destino, nuevoTiempo);
      }
    }
  }

  // El heap se vació sin llegar a una meta: no están conectados con este filtro.
  return null;
}

/** Arma la ruta desde el destino hacia atrás, siguiendo la arista anterior de cada nodo. */
function reconstruir(origen, destino, anteriores, tiempo) {
  const aristas = [];
  for (let actual = destino; actual !== origen; ) {
    const arista = anteriores.get(actual);
    aristas.push(arista);
    actual = arista.origen;
  }
  aristas.reverse();

  return {
    nodos: [origen, ...aristas.map((arista) => arista.destino)],
    aristas,
    distancia: aristas.reduce((suma, arista) => suma + arista.distancia, 0),
    tiempo,
  };
}
