/*
 * Pruebas en consola de las estructuras de datos.
 * Ejecutar desde la carpeta del proyecto:  node pruebas/pruebas.js
 */
import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { Grafo } from "../js/grafo.js";
import { MinHeap } from "../js/minheap.js";
import { dijkstra, dijkstraMasCercano, pesoArista, VELOCIDADES } from "../js/dijkstra.js";

const campus = JSON.parse(readFileSync(new URL("../data/campus.json", import.meta.url), "utf8"));

function prueba(nombre, funcion) {
  funcion();
  console.log("OK  " + nombre);
}

prueba("MinHeap devuelve los elementos de menor a mayor", () => {
  const heap = new MinHeap();
  const numeros = Array.from({ length: 500 }, () => Math.floor(Math.random() * 1000));
  numeros.forEach((n) => heap.insertar(n, n));
  const salida = [];
  while (!heap.estaVacio()) salida.push(heap.extraerMin().valor);
  assert.deepEqual(salida, numeros.sort((a, b) => a - b));
  assert.equal(heap.extraerMin(), null);
});

// Grafo pequeño: A-B-C mide 200 m por un camino con gradas; A-C directo mide 500 m.
const arista = (origen, destino, distancia, extra = {}) => ({
  origen, destino, distancia, medios: ["pie"], accesible: true, atajo: false, ...extra,
});
const pequenio = Grafo.desdeJSON({
  nodos: ["A", "B", "C", "D"].map((id) => ({ id })),
  aristas: [
    arista("A", "B", 100),
    arista("B", "C", 100, { accesible: false }),
    arista("A", "C", 500, { medios: ["pie", "vehiculo"] }),
    arista("C", "D", 50, { dirigida: true }),
  ],
});

prueba("Dijkstra elige el camino más corto aunque tenga más tramos", () => {
  const ruta = dijkstra(pequenio, "A", "C", { medio: "pie" });
  assert.deepEqual(ruta.nodos, ["A", "B", "C"]);
  assert.equal(ruta.distancia, 200);
  assert.ok(Math.abs(ruta.tiempo - 200 / VELOCIDADES.pie) < 1e-9);
});

prueba("Los nodos explorados salen de menor a mayor tiempo y terminan en el destino", () => {
  const { explorados, tiempo } = dijkstra(Grafo.desdeJSON(campus), "ABEJITA", "FADE", { medio: "pie" });
  assert.equal(explorados[0].id, "ABEJITA");
  assert.equal(explorados.at(-1).id, "FADE");
  assert.equal(explorados.at(-1).fin, tiempo);
  assert.equal(new Set(explorados.map((e) => e.id)).size, explorados.length);
  explorados.slice(1).forEach((e, i) => assert.ok(e.fin >= explorados[i].fin && e.inicio < e.fin));
});

prueba("Con accesibilidad se evitan las aristas no accesibles", () => {
  assert.deepEqual(dijkstra(pequenio, "A", "C", { medio: "pie", accesible: true }).nodos, ["A", "C"]);
});

prueba("Se respetan los medios y las aristas de un solo sentido", () => {
  assert.equal(dijkstra(pequenio, "A", "B", { medio: "vehiculo" }), null);
  assert.ok(dijkstra(pequenio, "A", "D", { medio: "pie" }));
  assert.equal(dijkstra(pequenio, "D", "A", { medio: "pie" }), null);
});

prueba("BFS encuentra solo los nodos alcanzables", () => {
  assert.deepEqual([...pequenio.alcanzables("A", { medio: "vehiculo" })], ["A", "C"]);
});

prueba("campus.json: 30 lugares y aristas con datos completos", () => {
  assert.equal(campus.nodos.filter((n) => n.tipo !== "cruce").length, 30);
  for (const a of campus.aristas) {
    assert.ok(a.distancia > 0 && a.medios.length && a.trazo.length >= 2);
    assert.equal(typeof a.accesible, "boolean");
    assert.equal(typeof a.atajo, "boolean");
  }
});

prueba("El contorno del campus encierra a todos los lugares, menos los que están en el borde", () => {
  const dentro = ({ lat, lng }) => {
    let resultado = false; // regla par-impar: cuántos lados cruza una línea hacia el este
    campus.limite.forEach(([lat1, lng1], i) => {
      const [lat2, lng2] = campus.limite.at(i - 1);
      if (lat1 > lat !== lat2 > lat && lng < ((lng2 - lng1) * (lat - lat1)) / (lat2 - lat1) + lng1) resultado = !resultado;
    });
    return resultado;
  };
  assert.deepEqual(campus.nodos.filter((n) => !dentro(n)).map((n) => n.id), ["PARADA_PRINCIPAL", "PUERTA_MEDIO"]);
});

prueba("Puerta del Barrio Chino: se llega en auto y también con ruta accesible", () => {
  const grafo = Grafo.desdeJSON(campus);
  assert.ok(dijkstra(grafo, "PUERTA_BARRIO", "FIE", { medio: "pie" }));
  assert.ok(dijkstra(grafo, "FIE", "PUERTA_BARRIO", { medio: "vehiculo" }));
  assert.ok(dijkstra(grafo, "PUERTA_BARRIO", "FIE", { medio: "pie", accesible: true }));
});

prueba("Atajo Puerta posterior - La Abejita: a pie y en bici, nunca en la ruta accesible", () => {
  const grafo = Grafo.desdeJSON(campus);
  const pasa = (filtro) => dijkstra(grafo, "PUERTA_POSTERIOR", "ABEJITA", filtro).nodos.includes("CRUCE_ATAJO");
  assert.ok(pasa({ medio: "pie" }));
  assert.ok(pasa({ medio: "bici" }));
  const distancia = (filtro) => dijkstra(grafo, "PUERTA_POSTERIOR", "ABEJITA", filtro).distancia;
  assert.ok(distancia({ medio: "pie" }) < distancia({ medio: "pie", accesible: true }) - 200);
});

prueba("Longitudinal 3 (ripio): sirve en los tres medios, pero no en la ruta accesible", () => {
  const grafo = Grafo.desdeJSON(campus);
  const ripio = grafo.adyacencia.get("CRUCE_L3_SUR").find((a) => a.destino === "CRUCE_L3_NORTE");
  assert.deepEqual(ripio.medios, ["pie", "bici", "vehiculo"]);
  assert.equal(ripio.accesible, false);
  assert.ok(pesoArista(ripio, "vehiculo") > ripio.distancia / VELOCIDADES.vehiculo);
  assert.ok(dijkstra(grafo, "BAR_FIE", "BAR_REC_NATURALES", { medio: "vehiculo" }).nodos.includes("CRUCE_L3_NORTE"));
});

prueba("La subida del Coliseo es solo a pie", () => {
  const grafo = Grafo.desdeJSON(campus);
  const distancia = (filtro) => dijkstra(grafo, "COLISEO", "ADMIN", filtro).distancia;
  assert.ok(distancia({ medio: "pie" }) < 200);
  for (const filtro of [{ medio: "bici" }, { medio: "vehiculo" }, { medio: "pie", accesible: true }]) {
    assert.ok(distancia(filtro) > 600);
  }
});

prueba("En vehículo se puede llegar a todos los lugares", () => {
  const alcanzables = Grafo.desdeJSON(campus).alcanzables("PUERTA_PRINCIPAL", { medio: "vehiculo" });
  for (const nodo of campus.nodos) assert.ok(alcanzables.has(nodo.id), nodo.id);
});

prueba("El bar más cercano es el de menor tiempo entre todos los bares", () => {
  const grafo = Grafo.desdeJSON(campus);
  const esMeta = (nodo) => nodo.tipo === "bar" || nodo.tipo === "comedor";
  const metas = campus.nodos.filter(esMeta);
  assert.equal(metas.length, 7); // 6 bares y el Comedor
  for (const medio of Object.keys(VELOCIDADES)) {
    for (const accesible of [false, true]) {
      for (const { id } of campus.nodos) {
        // Comprobación por fuerza bruta: una ruta a cada bar y quedarse con la menor.
        const menor = Math.min(...metas.map((m) => dijkstra(grafo, id, m.id, { medio, accesible })?.tiempo ?? Infinity));
        const ruta = dijkstraMasCercano(grafo, id, esMeta, { medio, accesible });
        if (menor === Infinity) {
          // Solo pasa en un cruce rodeado de ripio con la ruta accesible: no se elige como origen.
          assert.ok(ruta === null && accesible && grafo.nodos.get(id).tipo === "cruce", id);
          continue;
        }
        assert.ok(Math.abs(ruta.tiempo - menor) < 1e-9, id);
        assert.ok(esMeta(grafo.nodos.get(ruta.nodos.at(-1))));
      }
    }
  }
  assert.equal(dijkstraMasCercano(grafo, "FIE", () => false, { medio: "pie" }), null);
});

prueba("Campus: Dijkstra coincide con Floyd-Warshall en todos los pares", () => {
  const grafo = Grafo.desdeJSON(campus);
  const ids = [...grafo.nodos.keys()];
  for (const medio of Object.keys(VELOCIDADES)) {
    for (const accesible of [false, true]) {
      // Floyd-Warshall es otro algoritmo de rutas mínimas: sirve para comprobar el nuestro.
      const d = new Map(ids.map((i) => [i, new Map(ids.map((j) => [j, i === j ? 0 : Infinity]))]));
      for (const i of ids)
        for (const a of grafo.vecinos(i, { medio, accesible }))
          d.get(i).set(a.destino, Math.min(d.get(i).get(a.destino), pesoArista(a, medio)));
      for (const k of ids) for (const i of ids) for (const j of ids)
        d.get(i).set(j, Math.min(d.get(i).get(j), d.get(i).get(k) + d.get(k).get(j)));

      for (const i of ids) {
        const alcanzables = grafo.alcanzables(i, { medio, accesible });
        for (const j of ids) {
          const ruta = dijkstra(grafo, i, j, { medio, accesible });
          const esperado = d.get(i).get(j); // en segundos
          assert.ok(ruta ? Math.abs(ruta.tiempo - esperado) < 1e-6 : esperado === Infinity, `${i} -> ${j} (${medio})`);
          assert.equal(ruta !== null, alcanzables.has(j));
        }
      }
    }
  }
});

console.log("\nTodas las pruebas pasaron.");
