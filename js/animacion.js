/*
 * Animación de la búsqueda: muestra cómo Dijkstra encontró la ruta.
 *
 * 1. Onda: desde el origen crece cada camino por el que se llegó a un punto. Los tiempos son
 *    los que calculó Dijkstra, a escala: lo que está más cerca se enciende primero, en el mismo
 *    orden en que los puntos salieron del MinHeap.
 * 2. Al llegar al destino la onda se apaga y la ruta se dibuja de principio a fin.
 *
 * La ruta ya está calculada antes de empezar: esto no la demora, solo la explica.
 */
const L = window.L;

const ONDA_MAXIMA = 750; // milisegundos
const TRAZADO = 450;
const SUAVE = "cubic-bezier(0.2, 0.8, 0.2, 1)";

// Con pathLength = 1 toda línea "mide" 1, y al mover el guion de 1.02 a 0 se va dibujando.
const OCULTA = { strokeDasharray: "1 2", strokeDashoffset: 1.02 };
const COMPLETA = { strokeDasharray: "1 2", strokeDashoffset: 0 };

function dibujarPocoAPoco(linea, opciones) {
  const elemento = linea.getElement();
  elemento.setAttribute("pathLength", "1");
  // "backwards": antes de que le toque su turno, la línea se queda oculta.
  return elemento.animate([OCULTA, COMPLETA], { fill: "backwards", ...opciones });
}

/** La onda va en su propia capa, debajo de la ruta, para apagarla toda junta. */
function prepararPanel(mapa) {
  if (!mapa.getPane("busqueda")) {
    const panel = mapa.createPane("busqueda");
    panel.style.zIndex = 390;
    panel.style.pointerEvents = "none";
    mapa.rendererBusqueda = L.svg({ pane: "busqueda" });
  }
  return mapa.getPane("busqueda");
}

/**
 * ruta: lo que devuelve dijkstra(). lineas: las líneas de la ruta que ya están en el mapa.
 * Devuelve una función que termina la animación de inmediato.
 */
export function animarBusqueda(mapa, ruta, lineas) {
  if (window.matchMedia("(prefers-reduced-motion: reduce)").matches) return () => {};

  const panel = prepararPanel(mapa);
  const opciones = { pane: "busqueda", renderer: mapa.rendererBusqueda, interactive: false };
  const onda = L.layerGroup().addTo(mapa);
  const duracionOnda = Math.min(ONDA_MAXIMA, 250 + ruta.explorados.length * 60);
  const escala = duracionOnda / ruta.tiempo; // segundos de recorrido -> milisegundos en pantalla
  const animaciones = [];

  for (const { arista, inicio, fin } of ruta.explorados) {
    if (!arista) continue; // el origen: no se llegó a él por ningún camino
    const linea = L.polyline(arista.trazo, { ...opciones, className: "linea-explorada", weight: 5 }).addTo(onda);
    animaciones.push(dibujarPocoAPoco(linea, { delay: inicio * escala, duration: (fin - inicio) * escala }));

    const punto = L.circleMarker(arista.trazo.at(-1), { ...opciones, className: "punto-explorado", radius: 5, weight: 2, fillOpacity: 1 }).addTo(onda);
    animaciones.push(punto.getElement().animate([{ opacity: 0 }, { opacity: 1 }], { delay: fin * escala, duration: 100, fill: "backwards" }));
  }

  for (const linea of lineas) {
    animaciones.push(dibujarPocoAPoco(linea, { delay: duracionOnda, duration: TRAZADO, easing: SUAVE }));
  }
  const apagado = panel.animate([{ opacity: 1 }, { opacity: 0 }], { delay: duracionOnda, duration: 300, fill: "forwards" });
  animaciones.push(apagado);

  // Tocar la pantalla, usar el teclado o mover el mapa salta al final.
  let limpio = false;
  const saltar = () => {
    // finish() revive una animación cancelada: después de limpiar ya no se debe llamar.
    if (!limpio) animaciones.forEach((animacion) => animacion.finish());
  };
  const eventos = ["pointerdown", "keydown", "wheel"];
  eventos.forEach((nombre) => document.addEventListener(nombre, saltar, { passive: true }));
  mapa.on("zoomstart movestart", saltar);

  const limpiar = () => {
    if (limpio) return;
    limpio = true;
    eventos.forEach((nombre) => document.removeEventListener(nombre, saltar));
    mapa.off("zoomstart movestart", saltar);
    onda.remove();
    apagado.cancel(); // la capa vuelve a ser visible para la próxima búsqueda
  };
  Promise.allSettled(animaciones.map((animacion) => animacion.finished)).then(limpiar);

  return () => {
    saltar();
    limpiar();
  };
}
