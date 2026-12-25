/*
 * Buscador de lugares: una ventana con un cuadro de texto y la lista de nodos.
 * La búsqueda es lineal, O(n): revisa cada lugar y se queda con los que contienen
 * todas las palabras escritas. Con pocas decenas de lugares es inmediata.
 */
import { icono, ICONO_TIPO } from "./mapa.js";

// Grupos de la lista, en el orden en que se muestran cuando no se ha escrito nada.
const GRUPOS = [
  ["Facultades", ["facultad"]],
  ["Bares y cafeterías", ["bar"]],
  ["Servicios", ["biblioteca", "comedor", "deporte", "edificio", "salud"]],
  ["Entradas y paradas", ["entrada", "parada"]],
];

const $ = (id) => document.getElementById(id);

/** Quita tildes y mayúsculas: "Mecánica" y "mecanica" se buscan igual. */
export function normalizar(texto) {
  return texto.normalize("NFD").replace(/[\u0300-\u036f]/g, "").toLowerCase().trim();
}

/** Lugares que contienen todas las palabras en su nombre, nombre corto, tipo o alias. */
export function filtrarLugares(lugares, consulta) {
  const palabras = normalizar(consulta).split(/\s+/).filter(Boolean);
  return lugares.filter((lugar) => {
    const texto = normalizar([lugar.nombre, lugar.corto, lugar.tipo, lugar.alias ?? ""].join(" "));
    return palabras.every((palabra) => texto.includes(palabra));
  });
}

/**
 * Prepara el buscador y devuelve la función que lo abre:
 *   abrir({ titulo, extra, alElegir })
 * extra es una opción fija opcional ({ id, nombre, icono }), como "Mi ubicación"
 * o "Bar más cercano".
 */
export function crearBuscador(nodos) {
  const lugares = nodos
    .filter((nodo) => nodo.tipo !== "cruce")
    .sort((a, b) => a.nombre.localeCompare(b.nombre, "es"));
  const ventana = $("buscador");
  const cuadro = $("buscador-texto");
  const lista = $("buscador-lista");
  let opciones = {};

  function crearOpcion({ id, nombre, icono: nombreIcono, tipo }) {
    const boton = document.createElement("button");
    boton.type = "button";
    boton.className = "opcion";
    boton.dataset.id = id;
    boton.innerHTML = icono(nombreIcono ?? ICONO_TIPO[tipo]);
    boton.append(nombre);
    boton.addEventListener("click", () => {
      ventana.close();
      opciones.alElegir(id);
    });
    return boton;
  }

  function mostrar() {
    const consulta = cuadro.value;
    const encontrados = filtrarLugares(lugares, consulta);
    lista.replaceChildren();
    lista.scrollTop = 0;

    if (consulta.trim()) {
      lista.append(...encontrados.map(crearOpcion));
    } else {
      if (opciones.extra) lista.append(crearOpcion(opciones.extra));
      for (const [titulo, tipos] of GRUPOS) {
        const encabezado = document.createElement("h2");
        encabezado.textContent = titulo;
        lista.append(encabezado, ...encontrados.filter((l) => tipos.includes(l.tipo)).map(crearOpcion));
      }
    }

    if (!encontrados.length) {
      const aviso = document.createElement("p");
      aviso.className = "buscador__vacio";
      aviso.textContent = `No hay lugares con "${consulta.trim()}". Prueba con el nombre de una facultad, "comedor" o "puerta".`;
      lista.append(aviso);
    }
    $("buscador-estado").textContent =
      encontrados.length === 1 ? "1 lugar encontrado" : `${encontrados.length} lugares encontrados`;
  }

  cuadro.addEventListener("input", mostrar);
  $("buscador-cerrar").addEventListener("click", () => ventana.close());
  // Tocar fuera de la ventana también la cierra.
  ventana.addEventListener("click", (evento) => {
    if (evento.target === ventana) ventana.close();
  });
  // Enter elige el primer resultado, solo si se escribió algo.
  $("buscador-formulario").addEventListener("submit", (evento) => {
    evento.preventDefault();
    if (cuadro.value.trim()) lista.querySelector(".opcion")?.click();
  });
  // Flechas arriba y abajo para moverse por los resultados con el teclado.
  ventana.addEventListener("keydown", (evento) => {
    if (evento.key !== "ArrowDown" && evento.key !== "ArrowUp") return;
    evento.preventDefault();
    const elementos = [cuadro, ...lista.querySelectorAll(".opcion")];
    const actual = Math.max(0, elementos.indexOf(document.activeElement));
    const siguiente = actual + (evento.key === "ArrowDown" ? 1 : -1);
    elementos[Math.min(Math.max(siguiente, 0), elementos.length - 1)].focus();
  });

  return function abrir(nuevasOpciones) {
    opciones = nuevasOpciones;
    $("buscador-titulo").textContent = opciones.titulo;
    cuadro.value = "";
    mostrar();
    ventana.showModal();
    lista.scrollTop = 0; // solo se puede mover la lista cuando ya está visible
    cuadro.focus();
  };
}
