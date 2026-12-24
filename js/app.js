/*
 * Interfaz de RutasESPOCH: conecta los controles de la página con el grafo y el mapa.
 */
import { Grafo } from "./grafo.js";
import { dijkstra } from "./dijkstra.js";
import {
  crearMapa, crearCapaGrafo, dibujarNodos, dibujarRuta, dibujarUbicacion, encuadrarCampus,
  resaltarExtremos, icono,
} from "./mapa.js";
import { obtenerUbicacion, nodoMasCercano } from "./ubicacion.js";

const $ = (id) => document.getElementById(id);
const panel = $("panel");
const selOrigen = $("origen");
const selDestino = $("destino");

const MEDIOS = {
  pie: "a pie",
  bici: "en bicicleta",
  vehiculo: "en vehículo",
};

// Grupos de las listas, en el orden en que se muestran.
const GRUPOS = [
  ["Facultades", ["facultad"]],
  ["Servicios", ["biblioteca", "comedor", "deporte", "edificio", "salud"]],
  ["Entradas y paradas", ["entrada", "parada"]],
];

// Valor especial de la lista "Desde" cuando se usa el GPS.
const MI_UBICACION = "MI_UBICACION";

const mapa = crearMapa("mapa");
let grafo;
let marcadores;
let capaRuta = null;
let capaUbicacion = null;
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
    llenarLista(selOrigen, campus.nodos);
    llenarLista(selDestino, campus.nodos);
    prepararBotonGrafo(campus);
    prepararEventos();
    encuadrarCampus(mapa, marcadores, margenDelPanel());
  } catch (error) {
    console.error(error);
    mostrarAviso("No se pudieron cargar los datos del campus. Revisa tu conexión y vuelve a abrir la app.");
  }
}

function llenarLista(select, nodos) {
  if (select === selOrigen) select.add(new Option("Mi ubicación (GPS)", MI_UBICACION));
  for (const [titulo, tipos] of GRUPOS) {
    const grupo = document.createElement("optgroup");
    grupo.label = titulo;
    nodos
      .filter((nodo) => tipos.includes(nodo.tipo))
      .sort((a, b) => a.nombre.localeCompare(b.nombre, "es"))
      .forEach((nodo) => grupo.append(new Option(nodo.nombre, nodo.id)));
    select.append(grupo);
  }
}

function prepararEventos() {
  $("formulario").addEventListener("submit", (evento) => {
    evento.preventDefault();
    calcularRuta();
  });

  selOrigen.addEventListener("change", () => {
    if (selOrigen.value === MI_UBICACION) usarMiUbicacion();
    else alCambiarPuntos();
  });
  $("boton-ubicacion").addEventListener("click", usarMiUbicacion);
  selDestino.addEventListener("change", alCambiarPuntos);

  $("intercambiar").addEventListener("click", () => {
    // La ubicación GPS solo sirve como origen: al intercambiar se usa su nodo más cercano.
    const origen = idOrigen();
    selOrigen.value = selDestino.value;
    selDestino.value = origen;
    alCambiarPuntos();
  });

  // Al cambiar el medio o la accesibilidad con una ruta en pantalla, se recalcula sola.
  document.querySelectorAll('input[name="medio"], #accesible').forEach((control) =>
    control.addEventListener("change", () => {
      if (panel.dataset.estado === "ruta") calcularRuta();
    }),
  );
}

/** Id del nodo desde donde se calcula la ruta. */
function idOrigen() {
  if (selOrigen.value === MI_UBICACION) return ubicacion?.nodo.id ?? "";
  return selOrigen.value;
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
  resaltarExtremos(marcadores, idOrigen(), selDestino.value);
  if (panel.dataset.estado === "ruta") {
    if (idOrigen() && selDestino.value) calcularRuta();
    else volverAElegir();
  }
}

/** Valida lo elegido, corre Dijkstra y muestra el resultado. */
function calcularRuta() {
  const origen = idOrigen();
  const destino = selDestino.value;

  if (!origen) return pedirDato(selOrigen, "Elige desde dónde sales.");
  if (!destino) return pedirDato(selDestino, "Elige a dónde quieres ir.");
  if (origen === destino) return pedirDato(selDestino, mensajeMismoPunto(destino));

  ocultarAviso();
  mapa.closePopup();
  capaRuta?.remove();
  capaRuta = null;

  const filtro = leerFiltro();
  const ruta = dijkstra(grafo, origen, destino, filtro);

  panel.dataset.estado = "ruta";
  $("resumen").hidden = false;
  resaltarExtremos(marcadores, origen, destino);

  if (ruta) mostrarRuta(ruta, filtro);
  else mostrarSinRuta(origen, destino, filtro);
  actualizarTextoPanel(ruta ? `${formatearTiempo(ruta.tiempo)}, ${formatearDistancia(ruta.distancia)} ${MEDIOS[filtro.medio]}` : "No hay ruta");
}

function mensajeMismoPunto(destino) {
  if (selOrigen.value === MI_UBICACION) {
    return `Ya estás junto a ${grafo.nodos.get(destino).nombre}. Elige otro destino.`;
  }
  return "El origen y el destino son el mismo lugar. Elige otro destino.";
}

function mostrarRuta(ruta, filtro) {
  const distanciaTotal = formatearDistancia(ruta.distancia);
  $("resumen").innerHTML = `
    ${htmlTrayecto(ruta.nodos[0], ruta.nodos.at(-1))}
    <p class="resumen__datos">
      <span class="resumen__tiempo">${formatearTiempo(ruta.tiempo)}</span>
      <span class="resumen__distancia">${distanciaTotal} ${MEDIOS[filtro.medio]}</span>
    </p>
    ${htmlNotaUbicacion()}
  `;
  conectarBotonCambiar();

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

  const punto = selOrigen.value === MI_UBICACION && estaEnCampus() ? [ubicacion.lat, ubicacion.lng] : null;
  capaRuta = dibujarRuta(mapa, ruta, margenDelPanel(), punto);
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
  const desde = selOrigen.value === MI_UBICACION ? "Mi ubicación" : grafo.nodos.get(origen).corto;
  return `
    <div class="resumen__trayecto">
      <p>De <strong>${desde}</strong> a <strong>${grafo.nodos.get(destino).corto}</strong></p>
      <button type="button" id="cambiar" class="boton-secundario">Cambiar</button>
    </div>`;
}

function conectarBotonCambiar() {
  $("cambiar").addEventListener("click", () => {
    volverAElegir();
    selDestino.focus();
  });
}

/** Borra la ruta y vuelve a mostrar las listas de origen y destino. */
function volverAElegir() {
  capaRuta?.remove();
  capaRuta = null;
  panel.dataset.estado = "elegir";
  $("resumen").hidden = true;
  $("detalle").hidden = true;
  $("detalle").open = false;
  actualizarTextoPanel("¿A dónde vas?");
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
    const recorrido = evento.clientY - inicioY;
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
    ubicacion = { ...posicion, ...nodoMasCercano(grafo.nodos.values(), posicion) };
    selOrigen.value = MI_UBICACION;

    capaUbicacion?.remove();
    capaUbicacion = null;
    if (estaEnCampus()) {
      capaUbicacion = dibujarUbicacion(mapa, ubicacion);
      if (panel.dataset.estado !== "ruta") mapa.setView([ubicacion.lat, ubicacion.lng], 17);
    } else {
      mostrarAviso(`Estás lejos del campus (${formatearDistancia(ubicacion.distancia)}). La ruta empezará en ${ubicacion.nodo.nombre}, el punto más cercano a ti.`);
    }
    resaltarExtremos(marcadores, ubicacion.nodo.id, selDestino.value);
    if (panel.dataset.estado === "ruta") calcularRuta();
  } catch (error) {
    // Sin ubicación, "Mi ubicación" no puede quedar elegida.
    if (selOrigen.value === MI_UBICACION && !ubicacion) selOrigen.value = "";
    if (panel.dataset.estado === "ruta" && !idOrigen()) volverAElegir();
    mostrarAviso(error.message);
  } finally {
    boton.removeAttribute("aria-busy");
  }
}

/** A más de 500 m del nodo más cercano se considera que la persona está fuera del campus. */
function estaEnCampus() {
  return ubicacion !== null && ubicacion.distancia <= 500;
}

function htmlNotaUbicacion() {
  if (selOrigen.value !== MI_UBICACION) return "";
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
    crearBoton("Salir de aquí", () => elegirDesdeMapa(selOrigen, nodo.id)),
    crearBoton("Ir aquí", () => elegirDesdeMapa(selDestino, nodo.id)),
  );
  globo.append(nombre, acciones);
  return globo;
}

function elegirDesdeMapa(select, id) {
  select.value = id;
  mapa.closePopup();
  alCambiarPuntos();
  if (panel.dataset.estado !== "ruta" && idOrigen() && selDestino.value) calcularRuta();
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

function pedirDato(select, mensaje) {
  if (panel.dataset.estado === "ruta") volverAElegir();
  mostrarAviso(mensaje);
  select.setAttribute("aria-invalid", "true");
  select.focus();
}

function mostrarAviso(mensaje) {
  $("aviso").textContent = mensaje;
  $("aviso").hidden = false;
  plegarPanel(false); // con el panel oculto no se leería
}

function ocultarAviso() {
  $("aviso").hidden = true;
  selOrigen.removeAttribute("aria-invalid");
  selDestino.removeAttribute("aria-invalid");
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
