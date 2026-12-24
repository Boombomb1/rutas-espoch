/*
 * Ubicación del usuario (GPS del navegador) y búsqueda del nodo más cercano.
 * El navegador solo da la ubicación con HTTPS o en localhost.
 */

const MENSAJES = {
  1: "No diste permiso para usar tu ubicación. Actívalo en los ajustes del navegador o elige un punto de partida de la lista.",
  2: "No se pudo obtener tu ubicación. Revisa que el GPS esté encendido o elige un punto de partida de la lista.",
  3: "El GPS tardó demasiado. Intenta de nuevo al aire libre o elige un punto de partida de la lista.",
};

/** Pide la posición una vez. Devuelve una promesa con { lat, lng, precision }. */
export function obtenerUbicacion() {
  return new Promise((resolver, rechazar) => {
    if (!navigator.geolocation) {
      rechazar(new Error("Este navegador no permite usar la ubicación. Elige un punto de partida de la lista."));
      return;
    }
    navigator.geolocation.getCurrentPosition(
      ({ coords }) => resolver({ lat: coords.latitude, lng: coords.longitude, precision: coords.accuracy }),
      (error) => rechazar(new Error(MENSAJES[error.code] ?? MENSAJES[2])),
      { enableHighAccuracy: true, timeout: 12000, maximumAge: 15000 },
    );
  });
}

/** Distancia en metros entre dos coordenadas (fórmula de Haversine, sobre una esfera). */
export function distanciaMetros(a, b) {
  const RADIO_TIERRA = 6371000;
  const rad = (grados) => (grados * Math.PI) / 180;
  const dLat = rad(b.lat - a.lat);
  const dLng = rad(b.lng - a.lng);
  const h = Math.sin(dLat / 2) ** 2 + Math.cos(rad(a.lat)) * Math.cos(rad(b.lat)) * Math.sin(dLng / 2) ** 2;
  return 2 * RADIO_TIERRA * Math.asin(Math.sqrt(h));
}

/**
 * Nodo más cercano a una posición. Es una búsqueda lineal O(V): con pocos nodos
 * es inmediata y no justifica una estructura más compleja.
 */
export function nodoMasCercano(nodos, posicion) {
  let mejor = null;
  let menor = Infinity;
  for (const nodo of nodos) {
    const distancia = distanciaMetros(posicion, nodo);
    if (distancia < menor) {
      menor = distancia;
      mejor = nodo;
    }
  }
  return { nodo: mejor, distancia: menor };
}
