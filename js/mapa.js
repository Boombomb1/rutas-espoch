/*
 * Todo lo que se dibuja con Leaflet: el mapa base, los nodos, las aristas y la ruta.
 * Leaflet solo dibuja; el cálculo de rutas está en grafo.js, minheap.js y dijkstra.js.
 */
const L = window.L;

const CENTRO_ESPOCH = [-1.6568, -78.6775];
const LIMITES = [[-1.678, -78.705], [-1.636, -78.652]];

/** Crea el mapa centrado en la ESPOCH con las imágenes de OpenStreetMap. */
export function crearMapa(idElemento) {
  const mapa = L.map(idElemento, {
    center: CENTRO_ESPOCH,
    zoom: 16,
    minZoom: 14,
    maxBounds: LIMITES,
    zoomControl: false,
    attributionControl: false,
  });

  L.tileLayer("https://tile.openstreetmap.org/{z}/{x}/{y}.png", {
    maxZoom: 19,
    crossOrigin: true, // permite que el service worker guarde bien las imágenes
    attribution: '&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a>',
  }).addTo(mapa);

  // La atribución es obligatoria; va arriba para que el panel no la tape.
  L.control.attribution({ position: "topleft", prefix: false }).addTo(mapa);

  // Con mouse se agregan botones de zoom; en el celular se usa el gesto de pellizco.
  if (window.matchMedia("(pointer: fine)").matches) {
    L.control.zoom({ position: "topright", zoomInTitle: "Acercar", zoomOutTitle: "Alejar" }).addTo(mapa);
  }
  return mapa;
}
