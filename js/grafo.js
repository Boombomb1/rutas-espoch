/*
 * Grafo ponderado con LISTA DE ADYACENCIA, hecho a mano.
 *
 *   nodos:      Map  id -> datos del punto (nombre, lat, lng, tipo)
 *   adyacencia: Map  id -> arreglo con las aristas que SALEN de ese nodo
 *
 * ¿Por qué lista y no matriz de adyacencia?
 * El campus es un grafo disperso: cada punto se conecta con unos pocos vecinos.
 * Con V nodos y E aristas, la matriz ocupa O(V²) casi toda vacía; la lista ocupa O(V + E)
 * y permite recorrer los vecinos de un nodo sin revisar todos los demás.
 */
export class Grafo {
  constructor() {
    this.nodos = new Map();
    this.adyacencia = new Map();
  }

  /** Construye el grafo a partir del contenido de data/campus.json. */
  static desdeJSON({ nodos, aristas }) {
    const grafo = new Grafo();
    nodos.forEach((nodo) => grafo.agregarNodo(nodo));
    aristas.forEach((arista) => grafo.agregarArista(arista));
    return grafo;
  }

  agregarNodo(nodo) {
    this.nodos.set(nodo.id, nodo);
    if (!this.adyacencia.has(nodo.id)) this.adyacencia.set(nodo.id, []);
  }

  /**
   * Agrega un camino. Como casi todos son de doble sentido (arista no dirigida),
   * se guarda dos veces: A -> B en la lista de A, y B -> A en la lista de B.
   * Si tiene "dirigida": true (calle de un solo sentido), solo se guarda la ida.
   */
  agregarArista(arista) {
    const { origen, destino, distancia, dirigida = false, trazo = [] } = arista;

    if (!this.nodos.has(origen) || !this.nodos.has(destino)) {
      throw new Error(`Arista con un nodo que no existe: ${origen} - ${destino}`);
    }
    // Dijkstra solo es correcto si ningún peso es negativo.
    if (!(distancia > 0)) {
      throw new Error(`Distancia no válida en la arista ${origen} - ${destino}`);
    }

    this.adyacencia.get(origen).push({ ...arista });
    if (!dirigida) {
      this.adyacencia.get(destino).push({
        ...arista,
        origen: destino,
        destino: origen,
        trazo: [...trazo].reverse(), // el dibujo del camino también se invierte
      });
    }
  }

  /**
   * Aristas que salen de un nodo y que se pueden usar con el filtro elegido.
   * filtro.medio:     "pie", "bici" o "vehiculo"
   * filtro.accesible: si es true, se ignoran las aristas con accesible: false
   */
  vecinos(id, { medio, accesible = false }) {
    return this.adyacencia
      .get(id)
      .filter((arista) => arista.medios.includes(medio) && (!accesible || arista.accesible));
  }

  /**
   * BFS (recorrido en anchura): devuelve el conjunto de nodos a los que se puede llegar.
   * Usa una COLA (el primero que entra es el primero que sale) y un conjunto de visitados
   * para no repetir nodos ni quedarse dando vueltas en un ciclo. Costo: O(V + E).
   */
  alcanzables(inicio, filtro) {
    const visitados = new Set([inicio]);
    const cola = [inicio];

    // "frente" avanza por el arreglo: evita usar shift(), que mueve todos los elementos.
    for (let frente = 0; frente < cola.length; frente++) {
      for (const arista of this.vecinos(cola[frente], filtro)) {
        if (!visitados.has(arista.destino)) {
          visitados.add(arista.destino);
          cola.push(arista.destino);
        }
      }
    }
    return visitados;
  }
}
