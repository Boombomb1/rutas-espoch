/*
 * MinHeap: cola de prioridad hecha a mano.
 *
 * Es un árbol binario casi completo guardado en un arreglo. No hacen falta punteros,
 * porque la posición de cada elemento dice dónde están sus parientes:
 *
 *   padre de i          = (i - 1) / 2   (parte entera)
 *   hijo izquierdo de i = 2 * i + 1
 *   hijo derecho de i   = 2 * i + 2
 *
 * Propiedad del montículo mínimo: ningún padre tiene mayor prioridad numérica que sus hijos.
 * Por eso el menor siempre está en la posición 0.
 *
 * Costos: insertar O(log n), extraerMin O(log n), ver el mínimo O(1).
 */
export class MinHeap {
  constructor() {
    // Cada elemento es { valor, prioridad }.
    this.datos = [];
  }

  get tamanio() {
    return this.datos.length;
  }

  estaVacio() {
    return this.datos.length === 0;
  }

  /** Agrega al final del arreglo y lo sube hasta su lugar. */
  insertar(valor, prioridad) {
    this.datos.push({ valor, prioridad });
    this.#subir(this.datos.length - 1);
  }

  /** Saca y devuelve el elemento de menor prioridad, o null si no hay nada. */
  extraerMin() {
    if (this.estaVacio()) return null;

    const minimo = this.datos[0];
    const ultimo = this.datos.pop();

    // Si aún quedan elementos, el último pasa a la raíz y se hunde hasta su lugar.
    if (!this.estaVacio()) {
      this.datos[0] = ultimo;
      this.#bajar(0);
    }
    return minimo;
  }

  /** Mientras sea menor que su padre, se intercambia con él. */
  #subir(i) {
    while (i > 0) {
      const padre = Math.floor((i - 1) / 2);
      if (this.datos[padre].prioridad <= this.datos[i].prioridad) break;
      this.#intercambiar(i, padre);
      i = padre;
    }
  }

  /** Mientras tenga un hijo menor, se intercambia con el más pequeño de los dos. */
  #bajar(i) {
    const n = this.datos.length;
    while (true) {
      const izquierdo = 2 * i + 1;
      const derecho = 2 * i + 2;
      let menor = i;

      if (izquierdo < n && this.datos[izquierdo].prioridad < this.datos[menor].prioridad) menor = izquierdo;
      if (derecho < n && this.datos[derecho].prioridad < this.datos[menor].prioridad) menor = derecho;
      if (menor === i) break;

      this.#intercambiar(i, menor);
      i = menor;
    }
  }

  #intercambiar(a, b) {
    [this.datos[a], this.datos[b]] = [this.datos[b], this.datos[a]];
  }
}
