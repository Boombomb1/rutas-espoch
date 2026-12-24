/*
 * Interfaz de RutasESPOCH: conecta los controles de la página con el grafo y el mapa.
 */
import { crearMapa, crearCapaGrafo, dibujarNodos } from "./mapa.js";

const $ = (id) => document.getElementById(id);

const mapa = crearMapa("mapa");
iniciar();

async function iniciar() {
  const respuesta = await fetch("data/campus.json");
  const campus = await respuesta.json();
  dibujarNodos(mapa, campus.nodos, crearGlobo);
  prepararBotonGrafo(campus);
}

/** Contenido del globo que aparece al tocar un marcador. */
function crearGlobo(nodo) {
  const nombre = document.createElement("p");
  nombre.className = "globo__nombre";
  nombre.textContent = nodo.nombre;
  return nombre;
}

/* ---------- Mapa ---------- */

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
