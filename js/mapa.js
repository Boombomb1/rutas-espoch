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

/** Ícono (del archivo icons/iconos.svg) que le toca a cada tipo de lugar. */
export const ICONO_TIPO = {
  entrada: "puerta",
  parada: "bus",
  facultad: "facultad",
  biblioteca: "libro",
  comedor: "comida",
  deporte: "deporte",
  edificio: "edificio",
};

export function icono(nombre) {
  return `<svg class="icono" aria-hidden="true"><use href="icons/iconos.svg#${nombre}"></use></svg>`;
}

/**
 * Dibuja un marcador por cada lugar. Los cruces no se dibujan: solo conectan caminos.
 * crearContenido(nodo) devuelve el elemento que se muestra al tocar el marcador.
 * Devuelve un Map id -> marcador para poder resaltarlos después.
 */
export function dibujarNodos(mapa, nodos, crearContenido) {
  const marcadores = new Map();
  for (const nodo of nodos) {
    if (nodo.tipo === "cruce") continue;
    const marcador = L.marker([nodo.lat, nodo.lng], {
      title: nodo.nombre,
      alt: nodo.nombre,
      icon: L.divIcon({
        className: "marcador",
        html: `<span class="marcador__punto">${icono(ICONO_TIPO[nodo.tipo])}</span>`,
        iconSize: [44, 44],
      }),
    })
      .bindPopup(() => crearContenido(nodo), { closeButton: false, minWidth: 210, offset: [0, -8] })
      .bindTooltip(nodo.corto, { permanent: true, direction: "bottom", offset: [0, 12], className: "etiqueta" })
      .addTo(mapa);
    marcadores.set(nodo.id, marcador);
  }

  // De lejos los nombres se encimarían: solo se muestran al acercarse.
  const ajustar = () => mapa.getContainer().classList.toggle("mapa--cerca", mapa.getZoom() >= 17);
  mapa.on("zoomend", ajustar);
  ajustar();
  return marcadores;
}

/** Capa con todas las aristas y cruces, para mostrar el campus como grafo. */
export function crearCapaGrafo({ nodos, aristas }) {
  const capa = L.layerGroup();
  for (const arista of aristas) {
    const estilo = arista.accesible ? "" : "6 7"; // punteada = no accesible
    L.polyline(arista.trazo, { color: "#0f172a", weight: 3, opacity: 0.75, dashArray: estilo })
      .bindTooltip(`${arista.distancia} m`, { sticky: true })
      .addTo(capa);
  }
  for (const nodo of nodos) {
    if (nodo.tipo !== "cruce") continue;
    L.circleMarker([nodo.lat, nodo.lng], { radius: 7, color: "#0f172a", weight: 3, fillColor: "#fff", fillOpacity: 1 })
      .bindTooltip(nodo.nombre)
      .addTo(capa);
  }
  return capa;
}
