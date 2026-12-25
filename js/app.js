/*
 * Interfaz de RutasESPOCH: conecta los controles de la página con el grafo y el mapa.
 */
import { Grafo } from "./grafo.js";
import { dijkstra, dijkstraMasCercano } from "./dijkstra.js";
import {
  crearMapa, crearCapaGrafo, dibujarNodos, dibujarRuta, dibujarUbicacion, encuadrarCampus,
  recortarAlCampus, resaltarExtremos, icono,
} from "./mapa.js";
import { animarBusqueda } from "./animacion.js";
import { obtenerUbicacion, nodoMasCercano } from "./ubicacion.js";
import { crearBuscador } from "./buscador.js";

const $ = (id) => document.getElementById(id);
const panel = $("panel");
// Botones "Desde" y "Hasta": su propiedad value guarda el id del nodo elegido.
const campoOrigen = $("origen");
const campoDestino = $("destino");

const MEDIOS = {
  pie: "a pie",
  bici: "en bicicleta",
  vehiculo: "en vehículo",
};

// Valor especial de "Desde" cuando se usa el GPS.
const MI_UBICACION = "MI_UBICACION";

// Valor especial de "Hasta": el destino no es un lugar fijo, lo decide Dijkstra.
const BAR_CERCANO = "BAR_CERCANO";
const esLugarParaComer = (nodo) => nodo.tipo === "bar" || nodo.tipo === "comedor";

const mapa = crearMapa("mapa");
let grafo;
let marcadores;
let abrirBuscador;
let capaRuta = null;
let terminarAnimacion = () => {};
let capaUbicacion = null;
let barEncontrado = ""; // id del bar al que llegó la última búsqueda de "el más cercano"
let ubicacion = null; // { lat, lng, precision, nodo, distancia } cuando se usa el GPS

prepararPanel();
prepararTema();
iniciar();

async function iniciar() {
  try {
    const respuesta = await fetch("data/campus.json");
    if (!respuesta.ok) throw new Error(`HTTP ${respuesta.status}`);
    const campus = await respuesta.json();

    grafo = Grafo.desdeJSON(campus);
    marcadores = dibujarNodos(mapa, campus.nodos, crearGlobo);
    abrirBuscador = crearBuscador(campus.nodos);
    prepararBotonGrafo(campus);
    prepararEventos();
    encuadrarCampus(mapa, marcadores, margenDelPanel());
    recortarAlCampus(mapa, campus.limite, margenDelPanel);
    abrirRutaCompartida();
  } catch (error) {
    console.error(error);
    mostrarAviso("No se pudieron cargar los datos del campus. Revisa tu conexión y vuelve a abrir la app.");
  }
}

/** Texto de los valores especiales, que no son nodos del grafo. */
const NOMBRES_ESPECIALES = {
  [MI_UBICACION]: "Mi ubicación (GPS)",
  [BAR_CERCANO]: "Bar o cafetería más cercano",
};

/** Guarda el lugar en "Desde" o "Hasta" y muestra su nombre. */
function asignar(campo, id) {
  const vacio = campo === campoOrigen ? "Elige el punto de partida" : "Elige el destino";
  campo.value = id;
  campo.firstElementChild.textContent = NOMBRES_ESPECIALES[id] ?? grafo.nodos.get(id)?.nombre ?? vacio;
  if (campo === campoDestino) barEncontrado = "";
}

function prepararEventos() {
  $("formulario").addEventListener("submit", (evento) => {
    evento.preventDefault();
    calcularRuta();
  });

  campoOrigen.addEventListener("click", () => {
    abrirBuscador({
      titulo: "¿Desde dónde sales?",
      extra: { id: MI_UBICACION, nombre: NOMBRES_ESPECIALES[MI_UBICACION], icono: "ubicacion" },
      alElegir: (id) => {
        if (id === MI_UBICACION) return usarMiUbicacion();
        asignar(campoOrigen, id);
        alCambiarPuntos();
      },
    });
  });
  campoDestino.addEventListener("click", () => {
    abrirBuscador({
      titulo: "¿A dónde quieres ir?",
      extra: { id: BAR_CERCANO, nombre: NOMBRES_ESPECIALES[BAR_CERCANO], icono: "cafe" },
      alElegir: (id) => {
        asignar(campoDestino, id);
        alCambiarPuntos();
      },
    });
  });
  $("boton-ubicacion").addEventListener("click", usarMiUbicacion);

  $("intercambiar").addEventListener("click", () => {
    // La ubicación GPS solo sirve como origen: al intercambiar se usa su nodo más cercano.
    // Con "el más cercano" pasa lo mismo: se usa el bar encontrado.
    const origen = idOrigen();
    asignar(campoOrigen, idDestino());
    asignar(campoDestino, origen);
    alCambiarPuntos();
  });

  // Al cambiar el medio o la accesibilidad con una ruta en pantalla, se recalcula sola.
  document.querySelectorAll('input[name="medio"], #accesible').forEach((control) =>
    control.addEventListener("change", () => {
      if (panel.dataset.estado === "ruta") calcularRuta({ animar: false });
    }),
  );
}

/** Id del nodo desde donde se calcula la ruta. */
function idOrigen() {
  if (campoOrigen.value === MI_UBICACION) return ubicacion?.nodo.id ?? "";
  return campoOrigen.value;
}

/** Id del nodo de llegada. Con "el más cercano" está vacío hasta que se calcula la ruta. */
function idDestino() {
  return campoDestino.value === BAR_CERCANO ? barEncontrado : campoDestino.value;
}

/** Resalta en el mapa el origen y el destino actuales. */
function marcarPuntos() {
  resaltarExtremos(marcadores, idOrigen(), idDestino());
}

/** Opciones elegidas, en el formato que esperan Grafo y Dijkstra. */
function leerFiltro() {
  return {
    medio: document.querySelector('input[name="medio"]:checked').value,
    accesible: $("accesible").checked,
  };
}

function alCambiarPuntos() {
  ocultarAviso();
  barEncontrado = ""; // el más cercano depende del origen: hay que buscarlo otra vez
  marcarPuntos();
  if (panel.dataset.estado === "ruta") {
    if (idOrigen() && campoDestino.value) calcularRuta();
    else volverAElegir();
  }
}

/**
 * Valida lo elegido, corre Dijkstra y muestra el resultado.
 * animar: false al cambiar solo el medio o la accesibilidad, para no repetir la animación.
 */
function calcularRuta({ animar = true } = {}) {
  if (campoOrigen.value === MI_UBICACION && ubicacion) ubicarEnGrafo();
  const origen = idOrigen();
  if (!origen) return pedirDato(campoOrigen, "Elige desde dónde sales.");
  if (!campoDestino.value) return pedirDato(campoDestino, "Elige a dónde quieres ir.");

  const filtro = leerFiltro();
  let ruta;
  if (campoDestino.value === BAR_CERCANO) {
    ruta = dijkstraMasCercano(grafo, origen, esLugarParaComer, filtro);
    if (!ruta) return pedirDato(campoDestino, "No hay un bar al que se llegue con estas opciones. Prueba con otro medio.");
    barEncontrado = ruta.nodos.at(-1);
  }
  const destino = idDestino();
  if (origen === destino) return pedirDato(campoDestino, mensajeMismoPunto(destino));

  ocultarAviso();
  mapa.closePopup();
  borrarRuta();
  ruta ??= dijkstra(grafo, origen, destino, filtro);

  panel.dataset.estado = "ruta";
  $("resumen").hidden = false;
  marcarPuntos();

  if (ruta) mostrarRuta(ruta, filtro, animar);
  else mostrarSinRuta(origen, destino, filtro);
  actualizarTextoPanel(ruta ? `${formatearTiempo(ruta.tiempo)}, ${formatearDistancia(ruta.distancia)} ${MEDIOS[filtro.medio]}` : "No hay ruta");
}

function mensajeMismoPunto(destino) {
  if (campoOrigen.value === MI_UBICACION) {
    return `Ya estás junto a ${grafo.nodos.get(destino).nombre}. Elige otro destino.`;
  }
  if (campoDestino.value === BAR_CERCANO) {
    return `${grafo.nodos.get(destino).nombre} ya es un lugar para comer. Elige otro punto de partida o un bar de la lista.`;
  }
  return "El origen y el destino son el mismo lugar. Elige otro destino.";
}

function mostrarRuta(ruta, filtro, animar) {
  const distanciaTotal = formatearDistancia(ruta.distancia);
  $("resumen").innerHTML = `
    ${htmlTrayecto(ruta.nodos[0], ruta.nodos.at(-1))}
    <div class="resumen__datos">
      <span class="resumen__tiempo">${formatearTiempo(ruta.tiempo)}</span>
      <span class="resumen__distancia">${distanciaTotal} ${MEDIOS[filtro.medio]}</span>
      <button type="button" id="compartir" class="boton-icono" aria-label="Compartir ruta">${icono("compartir")}</button>
    </div>
    <p id="compartir-estado" class="resumen__nota" role="status" hidden></p>
    ${htmlNotaBar()}
    ${htmlNotaUbicacion()}
    ${htmlNotaPuerta(ruta, filtro)}
    ${htmlNotaCamino(ruta)}
  `;
  conectarBotonCambiar();
  $("compartir").addEventListener("click", () => compartirRuta(ruta, filtro));

  $("detalle").hidden = false;
  $("detalle-titulo").textContent = `Ver los ${ruta.nodos.length} puntos de la ruta`;
  $("puntos").innerHTML = ruta.nodos
    .map((id, i) => {
      const nodo = grafo.nodos.get(id);
      const tramo = ruta.aristas[i]; // camino hacia el siguiente punto (el último no tiene)
      const texto = tramo ? `${formatearDistancia(tramo.distancia)}${tramo.atajo ? ", por un atajo" : ""}` : "Llegaste";
      return `
        <li class="punto ${nodo.tipo === "cruce" ? "punto--cruce" : ""}">
          <span class="punto__nombre">${nodo.nombre}</span>
          <span class="punto__tramo">${texto}</span>
        </li>`;
    })
    .join("");

  const punto = campoOrigen.value === MI_UBICACION && estaEnCampus() ? [ubicacion.lat, ubicacion.lng] : null;
  const { capa, lineas } = dibujarRuta(mapa, ruta, margenDelPanel(), punto);
  capaRuta = capa;
  if (animar) terminarAnimacion = animarBusqueda(mapa, ruta, lineas);
}

/** Con "el más cercano" hay que decir a cuál se llegó: en la PC el campo no lo muestra. */
function htmlNotaBar() {
  if (campoDestino.value !== BAR_CERCANO) return "";
  return `<p class="resumen__nota">El más cercano es <strong>${grafo.nodos.get(barEncontrado).nombre}</strong>.</p>`;
}

/**
 * Avisos de la puerta de salida o de llegada:
 * - en vehículo se llega a una puerta peatonal, pero no se cruza;
 * - en ruta accesible, si la puerta tiene un obstáculo que se pasa con ayuda, hay que decirlo.
 */
function htmlNotaPuerta(ruta, { medio, accesible }) {
  return [ruta.nodos[0], ruta.nodos.at(-1)]
    .map((id) => grafo.nodos.get(id))
    .map((nodo) => {
      if (medio === "vehiculo") {
        return nodo.soloPeatonal ? `${nodo.nombre}: el auto llega hasta ahí, pero no puede cruzar. Es solo peatonal.` : "";
      }
      return accesible && nodo.notaAccesible ? `${nodo.nombre}: ${nodo.notaAccesible}` : "";
    })
    .filter(Boolean)
    .map((texto) => `<p class="resumen__nota">${texto}</p>`)
    .join("");
}

/** Avisos de los caminos por los que pasa la ruta, por ejemplo el tipo de suelo de un atajo. */
function htmlNotaCamino(ruta) {
  const notas = new Set(ruta.aristas.map((arista) => arista.nota).filter(Boolean));
  return [...notas].map((texto) => `<p class="resumen__nota">${texto}</p>`).join("");
}

/** Mensaje cuando los puntos no están conectados con las opciones elegidas. */
function mostrarSinRuta(origen, destino, filtro) {
  $("detalle").hidden = true;

  // Con BFS se revisa qué otras opciones sí llegan al destino, para poder ofrecerlas.
  const alternativas = [];
  for (const medio of Object.keys(MEDIOS)) {
    for (const accesible of filtro.accesible ? [true, false] : [false]) {
      const esLaActual = medio === filtro.medio && accesible === filtro.accesible;
      if (!esLaActual && grafo.alcanzables(origen, { medio, accesible }).has(destino)) {
        alternativas.push({ medio, accesible });
      }
    }
  }
  // Se ofrecen primero las que mantienen la accesibilidad y máximo dos, para no saturar.
  alternativas.sort((a, b) => b.accesible - a.accesible);

  const condicion = `${MEDIOS[filtro.medio]}${filtro.accesible ? " que sea accesible" : ""}`;
  $("resumen").innerHTML = `
    ${htmlTrayecto(origen, destino)}
    <div class="sin-ruta">
      <p class="sin-ruta__titulo">${icono("alerta")} No hay una ruta ${condicion} entre estos dos puntos.</p>
      <p>${alternativas.length ? "Sí puedes llegar de otra forma:" : "Prueba con otro origen o destino."}</p>
      <div class="sin-ruta__opciones"></div>
    </div>`;
  conectarBotonCambiar();

  for (const opcion of alternativas.slice(0, 2)) {
    const texto = `Ir ${MEDIOS[opcion.medio]}${filtro.accesible && !opcion.accesible ? " (no accesible)" : ""}`;
    const boton = crearBoton(texto, () => {
      document.querySelector(`input[name="medio"][value="${opcion.medio}"]`).checked = true;
      $("accesible").checked = opcion.accesible;
      calcularRuta();
    });
    document.querySelector(".sin-ruta__opciones").append(boton);
  }
}

function htmlTrayecto(origen, destino) {
  const desde = campoOrigen.value === MI_UBICACION ? "Mi ubicación" : grafo.nodos.get(origen).corto;
  return `
    <div class="resumen__trayecto">
      <p>De <strong>${desde}</strong> a <strong>${grafo.nodos.get(destino).corto}</strong></p>
      <button type="button" id="cambiar" class="boton-secundario">Cambiar</button>
    </div>`;
}

function conectarBotonCambiar() {
  $("cambiar").addEventListener("click", () => {
    volverAElegir();
    campoDestino.focus();
  });
}

/** Quita la ruta del mapa y, si se estaba animando, detiene la animación. */
function borrarRuta() {
  terminarAnimacion();
  terminarAnimacion = () => {};
  capaRuta?.remove();
  capaRuta = null;
}

/** Borra la ruta y vuelve a mostrar las listas de origen y destino. */
function volverAElegir() {
  borrarRuta();
  panel.dataset.estado = "elegir";
  $("resumen").hidden = true;
  $("detalle").hidden = true;
  $("detalle").open = false;
  actualizarTextoPanel("¿A dónde vas?");
}

/* ---------- Compartir una ruta ---------- */

/**
 * La ruta viaja en el link: ?de=FIE&a=COMEDOR&medio=bici&accesible=1
 * Si el origen es el GPS se comparte el nodo más cercano, nunca la ubicación exacta.
 */
async function compartirRuta(ruta, { medio, accesible }) {
  const link = new URL(location.pathname, location.origin);
  link.searchParams.set("de", ruta.nodos[0]);
  link.searchParams.set("a", ruta.nodos.at(-1));
  link.searchParams.set("medio", medio);
  if (accesible) link.searchParams.set("accesible", "1");

  const desde = grafo.nodos.get(ruta.nodos[0]).corto;
  const hasta = grafo.nodos.get(ruta.nodos.at(-1)).corto;
  try {
    // En el celular se abre el menú de compartir (WhatsApp, etc.); en la PC se copia el link.
    if (navigator.share && window.matchMedia("(pointer: coarse)").matches) {
      await navigator.share({ title: "RutasESPOCH", text: `Ruta de ${desde} a ${hasta}`, url: link.href });
      return;
    }
    await navigator.clipboard.writeText(link.href);
    $("compartir").innerHTML = icono("listo");
    mostrarEstadoCompartir("Link copiado. Pégalo donde quieras compartirlo.");
  } catch (error) {
    if (error.name === "AbortError") return; // la persona cerró el menú: no es un error
    mostrarEstadoCompartir(`No se pudo compartir. Copia este link: ${link.href}`);
  }
}

function mostrarEstadoCompartir(texto) {
  $("compartir-estado").hidden = false;
  $("compartir-estado").textContent = texto;
}

/** Si la app se abrió con un link compartido, carga esa ruta. */
function abrirRutaCompartida() {
  const datos = new URLSearchParams(location.search);
  const origen = datos.get("de");
  const destino = datos.get("a");
  if (!origen && !destino) return;

  // Se limpia la dirección para que al recargar no vuelva a salir esta ruta.
  history.replaceState(null, "", location.pathname);

  // El link pudo editarse o ser viejo: solo se aceptan lugares y medios que existan.
  const esLugar = (id) => grafo.nodos.has(id) && grafo.nodos.get(id).tipo !== "cruce";
  if (esLugar(origen)) asignar(campoOrigen, origen);
  if (esLugar(destino)) asignar(campoDestino, destino);
  if (Object.hasOwn(MEDIOS, datos.get("medio"))) {
    document.querySelector(`input[name="medio"][value="${datos.get("medio")}"]`).checked = true;
  }
  $("accesible").checked = datos.get("accesible") === "1";

  if (esLugar(origen) && esLugar(destino)) calcularRuta();
  else mostrarAviso("El link tiene un lugar que no está en el mapa. Elige el punto que falta.");
}

/* ---------- Panel plegable ---------- */

function prepararPanel() {
  const boton = $("plegar");
  let inicioY = null;
  let deslizo = false;

  boton.addEventListener("click", () => {
    // Al terminar de deslizar, el navegador también manda un click: ese no cuenta.
    if (!deslizo) plegarPanel(panel.dataset.plegado === "false");
    deslizo = false;
  });

  // Deslizar la barra: hacia abajo oculta el panel y hacia arriba lo muestra.
  boton.addEventListener("pointerdown", (evento) => {
    inicioY = evento.clientY;
    deslizo = false;
    boton.setPointerCapture(evento.pointerId);
  });
  boton.addEventListener("pointerup", (evento) => {
    if (inicioY === null) return; // se arrastraba el mapa y se soltó encima de la barra
    const recorrido = evento.clientY - inicioY;
    inicioY = null;
    if (panelAlCostado() || Math.abs(recorrido) < 20) return;
    deslizo = true;
    plegarPanel(recorrido > 0);
  });
}

function plegarPanel(plegar) {
  if (panel.dataset.plegado === String(plegar)) return;
  const antes = panel.getBoundingClientRect();
  panel.dataset.plegado = String(plegar);
  $("plegar").setAttribute("aria-expanded", String(!plegar));
  etiquetarBotonPanel();

  // El panel se desliza desde donde estaba hasta su nuevo lugar.
  if (window.matchMedia("(prefers-reduced-motion: reduce)").matches) return;
  const despues = panel.getBoundingClientRect();
  const x = antes.right - despues.right;
  const y = antes.top - despues.top;
  panel.animate([{ transform: `translate(${x}px, ${y}px)` }, { transform: "none" }], {
    duration: 220,
    easing: "cubic-bezier(0.2, 0.8, 0.2, 1)",
  });
}

/** En PC y con el celular acostado, el panel va a la izquierda y no abajo. */
function panelAlCostado() {
  return panel.getBoundingClientRect().height >= window.innerHeight;
}

/** Texto que queda a la vista en el celular cuando el panel está oculto. */
function actualizarTextoPanel(texto) {
  $("plegar-texto").textContent = texto;
  etiquetarBotonPanel();
}

function etiquetarBotonPanel() {
  const plegado = panel.dataset.plegado === "true";
  $("plegar").setAttribute("aria-label", plegado ? `Mostrar panel: ${$("plegar-texto").textContent}` : "Ocultar panel");
}

/* ---------- Modo oscuro ---------- */

function prepararTema() {
  aplicarTema(document.documentElement.dataset.tema);
  $("boton-tema").addEventListener("click", () => {
    const tema = document.documentElement.dataset.tema === "oscuro" ? "claro" : "oscuro";
    aplicarTema(tema);
    try {
      localStorage.setItem("tema", tema); // se recuerda para la próxima visita
    } catch {
      // Con el almacenamiento bloqueado el tema cambia igual, solo que no se recuerda.
    }
  });
}

function aplicarTema(tema) {
  const oscuro = tema === "oscuro";
  document.documentElement.dataset.tema = tema;
  $("boton-tema").setAttribute("aria-pressed", String(oscuro));
  $("boton-tema").querySelector("use").setAttribute("href", `icons/iconos.svg#${oscuro ? "sol" : "luna"}`);
  document.querySelector('meta[name="theme-color"]').content = oscuro ? "#141b2b" : "#1d4ed8";
}

/* ---------- Ubicación del usuario ---------- */

async function usarMiUbicacion() {
  const boton = $("boton-ubicacion");
  if (boton.getAttribute("aria-busy") === "true") return;
  boton.setAttribute("aria-busy", "true");
  ocultarAviso();
  try {
    const posicion = await obtenerUbicacion();
    ubicacion = posicion;
    ubicarEnGrafo();
    asignar(campoOrigen, MI_UBICACION);

    capaUbicacion?.remove();
    capaUbicacion = null;
    if (estaEnCampus()) {
      capaUbicacion = dibujarUbicacion(mapa, ubicacion);
      if (panel.dataset.estado !== "ruta") mapa.setView([ubicacion.lat, ubicacion.lng], 17);
    } else {
      mostrarAviso(`Estás lejos del campus (${formatearDistancia(ubicacion.distancia)}). La ruta empezará en ${ubicacion.nodo.nombre}, el punto más cercano a ti.`);
    }
    barEncontrado = "";
    marcarPuntos();
    if (panel.dataset.estado === "ruta") calcularRuta();
  } catch (error) {
    mostrarAviso(error.message);
  } finally {
    boton.removeAttribute("aria-busy");
  }
}

/**
 * Busca el nodo más cercano a la persona, solo entre los que tienen salida con el medio y la
 * accesibilidad elegidos. Así no se empieza en un punto del que no se puede avanzar.
 */
function ubicarEnGrafo() {
  const filtro = leerFiltro();
  const utiles = [...grafo.nodos.values()].filter((nodo) => grafo.vecinos(nodo.id, filtro).length > 0);
  Object.assign(ubicacion, nodoMasCercano(utiles, ubicacion));
}

/** A más de 500 m del nodo más cercano se considera que la persona está fuera del campus. */
function estaEnCampus() {
  return ubicacion !== null && ubicacion.distancia <= 500;
}

function htmlNotaUbicacion() {
  if (campoOrigen.value !== MI_UBICACION) return "";
  const nombre = ubicacion.nodo.nombre;
  const texto = estaEnCampus()
    ? `Antes camina unos ${formatearDistancia(ubicacion.distancia)} hasta ${nombre} (no incluidos en el total).`
    : `Estás fuera del campus: la ruta empieza en ${nombre}.`;
  return `<p class="resumen__nota">${texto}</p>`;
}

/* ---------- Mapa ---------- */

/** Contenido del globo que aparece al tocar un marcador. */
function crearGlobo(nodo) {
  const globo = document.createElement("div");
  const nombre = document.createElement("p");
  nombre.className = "globo__nombre";
  nombre.textContent = nodo.nombre;

  const acciones = document.createElement("div");
  acciones.className = "globo__acciones";
  acciones.append(
    crearBoton("Salir de aquí", () => elegirDesdeMapa(campoOrigen, nodo.id)),
    crearBoton("Ir aquí", () => elegirDesdeMapa(campoDestino, nodo.id)),
  );
  globo.append(nombre, acciones);
  return globo;
}

function elegirDesdeMapa(campo, id) {
  asignar(campo, id);
  mapa.closePopup();
  alCambiarPuntos();
  if (panel.dataset.estado !== "ruta" && idOrigen() && campoDestino.value) calcularRuta();
}

function crearBoton(texto, alTocar) {
  const boton = document.createElement("button");
  boton.type = "button";
  boton.className = "boton-secundario";
  boton.textContent = texto;
  boton.addEventListener("click", alTocar);
  return boton;
}

/** Espacio que tapa el panel, para que la ruta quede centrada en la parte visible. */
function margenDelPanel() {
  const caja = panel.getBoundingClientRect();
  const alCostado = panelAlCostado();
  return {
    izquierda: alCostado ? caja.width : 0,
    abajo: alCostado ? 0 : caja.height,
    derecha: 48, // botones redondos de la derecha
  };
}

/** Botón que muestra u oculta todas las aristas y cruces del grafo. */
function prepararBotonGrafo(campus) {
  const capa = crearCapaGrafo(campus);
  const boton = $("boton-grafo");
  boton.addEventListener("click", () => {
    const visible = !mapa.hasLayer(capa);
    if (visible) capa.addTo(mapa);
    else capa.remove();
    boton.setAttribute("aria-pressed", String(visible));
  });
}

/* ---------- Mensajes y formatos ---------- */

function pedirDato(campo, mensaje) {
  if (panel.dataset.estado === "ruta") volverAElegir();
  mostrarAviso(mensaje);
  campo.dataset.error = "true";
  campo.focus();
}

function mostrarAviso(mensaje) {
  $("aviso").textContent = mensaje;
  $("aviso").hidden = false;
  plegarPanel(false); // con el panel oculto no se leería
}

function ocultarAviso() {
  $("aviso").hidden = true;
  delete campoOrigen.dataset.error;
  delete campoDestino.dataset.error;
}

function formatearDistancia(metros) {
  if (metros < 1000) return `${Math.round(metros)} m`;
  return `${(metros / 1000).toLocaleString("es-EC", { maximumFractionDigits: 1 })} km`;
}

/** El tiempo se redondea hacia arriba: es mejor llegar antes que tarde. */
function formatearTiempo(segundos) {
  return `${Math.max(1, Math.ceil(segundos / 60))} min`;
}

/* ---------- App instalable ---------- */

if ("serviceWorker" in navigator) {
  navigator.serviceWorker.register("service-worker.js").catch((error) => console.error(error));
}
