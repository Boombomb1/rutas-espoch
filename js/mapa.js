/*
 * Todo lo que se dibuja con Leaflet: el mapa base, los nodos, las aristas y la ruta.
 * Leaflet solo dibuja; el cálculo de rutas está en grafo.js, minheap.js y dijkstra.js.
 */
const L = window.L;

const CENTRO_ESPOCH = [-1.6568, -78.6775];
const TODO_EL_MUNDO = [[-85, -180], [-85, 180], [85, 180], [85, -180]];

/** Crea el mapa centrado en la ESPOCH con las imágenes de OpenStreetMap. */
export function crearMapa(idElemento) {
  const mapa = L.map(idElemento, {
    center: CENTRO_ESPOCH,
    zoom: 16,
    minZoom: 14,
    zoomSnap: 0.5, // niveles intermedios: el campus se ajusta mejor a pantallas pequeñas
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

/**
 * Recorta el mapa al campus:
 * - tapa lo de afuera con un polígono del tamaño del mundo que tiene un hueco con la forma del campus;
 * - si la persona arrastra el mapa fuera del campus, lo regresa.
 * limite: contorno del campus. obtenerMargen(): espacio que ocupa el panel en este momento.
 */
export function recortarAlCampus(mapa, limite, obtenerMargen) {
  // Capa propia: encima de las imágenes del mapa y debajo de las rutas y los marcadores.
  const panel = mapa.createPane("afuera");
  panel.style.zIndex = 250;
  panel.style.pointerEvents = "none";
  // padding 1: se dibuja también una pantalla a cada lado, para que al arrastrar no aparezcan huecos.
  const opciones = { pane: "afuera", renderer: L.svg({ pane: "afuera", padding: 1 }), interactive: false };
  L.polygon([TODO_EL_MUNDO, limite], { ...opciones, className: "afuera", stroke: false, fillOpacity: 1 }).addTo(mapa);
  L.polygon(limite, { ...opciones, className: "borde-campus", fill: false, weight: 2 }).addTo(mapa);

  // No se usa maxBounds de Leaflet porque no sabe que el panel tapa una parte del mapa.
  const limites = L.latLngBounds(limite);
  mapa.on("moveend", () => {
    const { izquierda, derecha, abajo } = obtenerMargen();
    const { x: ancho, y: alto } = mapa.getSize();
    const centroVisible = L.point((izquierda + ancho - derecha) / 2, (alto - abajo) / 2);
    const { lat, lng } = mapa.containerPointToLatLng(centroVisible);
    const dentro = L.latLng(
      Math.min(Math.max(lat, limites.getSouth()), limites.getNorth()),
      Math.min(Math.max(lng, limites.getWest()), limites.getEast()),
    );
    const falta = mapa.latLngToContainerPoint(dentro).subtract(centroVisible).round();
    if (Math.abs(falta.x) > 1 || Math.abs(falta.y) > 1) mapa.panBy(falta);
  });
}

/** Ícono (del archivo icons/iconos.svg) que le toca a cada tipo de lugar. */
export const ICONO_TIPO = {
  entrada: "puerta",
  parada: "bus",
  facultad: "facultad",
  biblioteca: "libro",
  comedor: "comida",
  bar: "cafe",
  deporte: "deporte",
  edificio: "edificio",
  salud: "salud",
};

/** Altura de un marcador sin resaltar: los bares quedan debajo de los demás lugares. */
const nivelNormal = (tipo) => (tipo === "bar" ? -1000 : 0);

export function icono(nombre) {
  return `<svg class="icono" aria-hidden="true"><use href="icons/iconos.svg#${nombre}"></use></svg>`;
}

/**
 * Dibuja un marcador por cada lugar. Los cruces no se dibujan: solo conectan caminos.
 * Los bares van debajo de los demás y, de lejos, más pequeños (ver .marcador--bar en estilos.css).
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
      zIndexOffset: nivelNormal(nodo.tipo),
      icon: L.divIcon({
        className: `marcador marcador--${nodo.tipo}`,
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
    L.polyline(arista.trazo, { className: "linea-grafo", weight: 3, opacity: 0.75, dashArray: estilo })
      .bindTooltip(`${arista.distancia} m`, { sticky: true })
      .addTo(capa);
  }
  for (const nodo of nodos) {
    if (nodo.tipo !== "cruce") continue;
    L.circleMarker([nodo.lat, nodo.lng], { className: "cruce-grafo", radius: 7, weight: 3, fillOpacity: 1 })
      .bindTooltip(nodo.nombre)
      .addTo(capa);
  }
  return capa;
}

/** Resalta en el mapa el origen y el destino elegidos. */
export function resaltarExtremos(marcadores, origen, destino) {
  for (const [id, marcador] of marcadores) {
    const elemento = marcador.getElement();
    elemento.classList.toggle("marcador--origen", id === origen);
    elemento.classList.toggle("marcador--destino", id === destino);
    const esBar = elemento.classList.contains("marcador--bar");
    marcador.setZIndexOffset(id === origen || id === destino ? 1000 : nivelNormal(esBar ? "bar" : ""));
  }
}

/**
 * Dibuja la ruta: une el trazo de cada arista en una sola línea.
 * Van dos líneas, un borde ancho debajo y la ruta encima, para que se distinga del mapa.
 * Los colores están en estilos.css, porque cambian con el modo oscuro.
 * Devuelve { capa, lineas }: lineas son las que dibuja poco a poco animacion.js.
 * margen = { derecha, abajo, izquierda }: espacio que ocupa el panel, en píxeles.
 */
export function dibujarRuta(mapa, ruta, margen, puntoUsuario = null) {
  const puntos = ruta.aristas.flatMap((arista) => arista.trazo);
  const capa = L.layerGroup().addTo(mapa);

  const lineas = [
    L.polyline(puntos, { className: "linea-borde", weight: 12, opacity: 0.95, interactive: false }).addTo(capa),
    L.polyline(puntos, { className: "linea-ruta", weight: 7, interactive: false }).addTo(capa),
  ];

  // Tramo recto y punteado desde la posición GPS hasta el primer nodo.
  if (puntoUsuario) {
    L.polyline([puntoUsuario, puntos[0]], { className: "linea-ruta", weight: 5, dashArray: "2 10", interactive: false }).addTo(capa);
  }

  const limites = L.latLngBounds(puntos);
  if (puntoUsuario) limites.extend(puntoUsuario);
  mapa.fitBounds(limites, {
    paddingTopLeft: [margen.izquierda + 40, 56],
    paddingBottomRight: [margen.derecha + 40, margen.abajo + 36],
    maxZoom: 18,
    animate: false, // con animación, Leaflet ignora un segundo encuadre si el primero no terminó
  });
  return { capa, lineas };
}

/** Acomoda el mapa para que se vean todos los lugares en la parte que no tapa el panel. */
export function encuadrarCampus(mapa, marcadores, margen) {
  const limites = L.latLngBounds([...marcadores.values()].map((marcador) => marcador.getLatLng()));
  mapa.fitBounds(limites, {
    paddingTopLeft: [margen.izquierda + 12, 32],
    paddingBottomRight: [margen.derecha, margen.abajo + 16],
    animate: false,
  });
  // Solo se puede alejar un poco más que esto: lo que sigue ya no es el campus.
  mapa.setMinZoom(mapa.getZoom() - 0.5);
}

/** Punto azul con la posición del usuario y un círculo con la precisión del GPS. */
export function dibujarUbicacion(mapa, { lat, lng, precision }) {
  const capa = L.layerGroup().addTo(mapa);
  L.circle([lat, lng], { className: "gps-precision", radius: precision, weight: 1, fillOpacity: 0.15, interactive: false }).addTo(capa);
  L.circleMarker([lat, lng], { className: "gps-punto", radius: 9, weight: 3, fillOpacity: 1, interactive: false }).addTo(capa);
  return capa;
}
