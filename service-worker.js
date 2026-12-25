/*
 * Service worker: permite instalar la app y abrirla sin internet.
 *
 * - Archivos de la app: primero la red (para recibir cambios) y, si falla o tarda más de
 *   3 segundos, la copia guardada.
 * - Imágenes del mapa: primero la copia guardada. Solo se guardan las zonas que la persona
 *   ya vio, porque OpenStreetMap no permite descargar el mapa en bloque.
 */
const CACHE_APP = "rutas-espoch-app-v5"; // subir el número si cambia la lista de archivos
const CACHE_MAPA = "rutas-espoch-mapa-v1";
const MAX_IMAGENES = 300;

const ARCHIVOS = [
  "./",
  "index.html",
  "css/estilos.css",
  "js/app.js",
  "js/mapa.js",
  "js/animacion.js",
  "js/grafo.js",
  "js/minheap.js",
  "js/dijkstra.js",
  "js/ubicacion.js",
  "js/buscador.js",
  "data/campus.json",
  "manifest.webmanifest",
  "icons/iconos.svg",
  "icons/icono.svg",
  "icons/icono-192.png",
  "icons/icono-512.png",
  "vendor/leaflet/leaflet.js",
  "vendor/leaflet/leaflet.css",
  "vendor/fuentes/atkinson-400.woff2",
  "vendor/fuentes/atkinson-700.woff2",
];

self.addEventListener("install", (evento) => {
  // "reload" descarga del servidor sin usar la copia del navegador, que puede ser vieja.
  const pedidos = ARCHIVOS.map((archivo) => new Request(archivo, { cache: "reload" }));
  evento.waitUntil(caches.open(CACHE_APP).then((cache) => cache.addAll(pedidos)));
  self.skipWaiting();
});

// Al activarse una versión nueva se borran los cachés anteriores de esta app.
self.addEventListener("activate", (evento) => {
  evento.waitUntil(
    caches
      .keys()
      .then((nombres) =>
        Promise.all(
          nombres
            .filter((n) => n.startsWith("rutas-espoch-") && n !== CACHE_APP && n !== CACHE_MAPA)
            .map((n) => caches.delete(n)),
        ),
      )
      .then(() => self.clients.claim()),
  );
});

self.addEventListener("fetch", (evento) => {
  const { request } = evento;
  if (request.method !== "GET") return;
  const url = new URL(request.url);

  if (url.hostname === "tile.openstreetmap.org") evento.respondWith(imagenDelMapa(request));
  else if (url.origin === self.location.origin) evento.respondWith(archivoDeLaApp(evento));
});

async function archivoDeLaApp(evento) {
  const cache = await caches.open(CACHE_APP);
  const guardado = await cache.match(evento.request, { ignoreSearch: true });

  // GitHub Pages pide guardar los archivos 10 minutos. Con "no-cache" siempre se pregunta
  // al servidor si hay una versión nueva, así los cambios se ven al recargar.
  const deLaRed = fetch(evento.request, { cache: "no-cache" }).then(async (respuesta) => {
    // Los links compartidos (con ?de=...) abren la misma página: no se guardan aparte.
    if (respuesta.ok && !new URL(evento.request.url).search) await cache.put(evento.request, respuesta.clone());
    return respuesta;
  });
  if (!guardado) return deLaRed;

  // Que el service worker siga vivo hasta guardar la respuesta, aunque llegue tarde.
  evento.waitUntil(deLaRed.catch(() => {}));
  const espera = new Promise((resolver) => setTimeout(() => resolver(guardado), 3000));
  return Promise.race([deLaRed.catch(() => guardado), espera]);
}

async function imagenDelMapa(request) {
  const cache = await caches.open(CACHE_MAPA);
  const guardada = await cache.match(request);
  if (guardada) return guardada;

  const respuesta = await fetch(request);
  if (respuesta.ok) {
    await cache.put(request, respuesta.clone());
    // Se borran las más antiguas para no llenar la memoria del celular.
    const claves = await cache.keys();
    await Promise.all(claves.slice(0, Math.max(0, claves.length - MAX_IMAGENES)).map((k) => cache.delete(k)));
  }
  return respuesta;
}
