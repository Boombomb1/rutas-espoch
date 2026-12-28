// Campus.cpp
// Datos del campus de la ESPOCH, version reducida. Las distancias estan en metros y salen de OpenStreetMap:
// cada camino une dos lugares directamente y suma los tramos de calle que hay entre ellos
#include <iostream>
#include "Campus.h"

const int MAX_VERTICES = 10;			//cantidad maxima de lugares

Campus::Campus() : grafo(MAX_VERTICES) {	//constructor: crea el grafo con su cantidad maxima de vertices
	cargarLugares();					//primero los lugares
	cargarCaminos();					//despues los caminos, porque necesitan que existan los lugares
}

GrafoLista& Campus::getGrafo() {		//devuelve el grafo por referencia, sin copiarlo
	return grafo;
}

void Campus::agregarLugar(TipoG codigo, std::string nombre, std::string tipo) {	//agrega un lugar
	if (!grafo.nuevoVertice(codigo, nombre, tipo)) {	//codigo repetido o grafo lleno
		std::cout << "Error: no se pudo agregar el lugar " << codigo << "\n";
	}
}

void Campus::agregarCamino(TipoG a, TipoG b, int metros, std::string medios,
                           bool accesible, bool atajo, double lento) {	//agrega un camino de doble sentido
	agregarSentido(a, b, metros, medios, accesible, atajo, lento);	//grafo NO dirigido = dos arcos: la ida
	agregarSentido(b, a, metros, medios, accesible, atajo, lento);	//y la vuelta
}

void Campus::agregarSentido(TipoG a, TipoG b, int metros, std::string medios,
                            bool accesible, bool atajo, double lento) {	//agrega el arco de a hacia b
	NodoG* arco = grafo.setArco(a, b, metros);	//crea el arco en la lista de adyacencia de a

	if (arco == NULL) {					//algun codigo no existe o la distancia es incorrecta
		std::cout << "Error: camino incorrecto " << a << " - " << b << "\n";
	} else {							//arco creado: completa sus datos
		arco->setMedios(medios.find('P') != std::string::npos,		//P = a pie
		                medios.find('B') != std::string::npos,		//B = bicicleta
		                medios.find('V') != std::string::npos);		//V = vehiculo
		arco->setAccesible(accesible);	//sirve para silla de ruedas
		arco->setAtajo(atajo);			//es un atajo
		arco->setLento(lento);			//mayor que 1.0 en tierra o ripio
	}
}

void Campus::cargarLugares() {			//codigo, nombre y tipo
	agregarLugar("PUERTA_PRINCIPAL", "Puerta Principal", "entrada");
	agregarLugar("PUERTA_BARRIO", "Puerta del Barrio Chino", "entrada");
	agregarLugar("PUERTA_POSTERIOR", "Puerta Posterior", "entrada");
	agregarLugar("FIE", "Facultad de Informatica y Electronica (FIE)", "facultad");
	agregarLugar("ABEJITA", "La Abejita (carrera de Software)", "facultad");
	agregarLugar("BIBLIOTECA", "Biblioteca", "biblioteca");
	agregarLugar("FADE", "Facultad de Administracion de Empresas (FADE)", "facultad");
	agregarLugar("SALUD", "Facultad de Salud Publica", "facultad");
	agregarLugar("CASI", "CASI (Centro medico)", "salud");
	agregarLugar("BIENESTAR", "Bienestar Estudiantil", "edificio");
}

void Campus::cargarCaminos() {			//origen, destino, metros, medios, accesible, atajo y (opcional) lento
	agregarCamino("PUERTA_PRINCIPAL", "FADE", 272, "PBV", true, false);
	agregarCamino("PUERTA_PRINCIPAL", "BIENESTAR", 604, "PBV", true, false);
	agregarCamino("PUERTA_PRINCIPAL", "FIE", 672, "PBV", true, false);
	agregarCamino("FADE", "BIENESTAR", 711, "PBV", true, false);
	agregarCamino("FADE", "FIE", 639, "PBV", true, false);
	agregarCamino("FIE", "SALUD", 205, "PBV", true, false);
	agregarCamino("FIE", "PUERTA_POSTERIOR", 384, "PBV", true, false);
	agregarCamino("FIE", "BIBLIOTECA", 661, "PBV", true, false);
	agregarCamino("FIE", "ABEJITA", 477, "PB", false, true);
	agregarCamino("SALUD", "PUERTA_POSTERIOR", 272, "PBV", true, false);
	agregarCamino("PUERTA_POSTERIOR", "ABEJITA", 649, "PB", false, true, 1.15);	//la mayor parte es tierra y ripio
	agregarCamino("ABEJITA", "BIBLIOTECA", 195, "PB", true, true);
	agregarCamino("ABEJITA", "BIENESTAR", 180, "PBV", true, false);
	agregarCamino("BIBLIOTECA", "BIENESTAR", 117, "PBV", true, false);
	agregarCamino("CASI", "BIENESTAR", 123, "PBV", true, false);
	//la Puerta del Barrio Chino tiene una grada: ninguno de sus caminos es accesible
	agregarCamino("PUERTA_BARRIO", "BIENESTAR", 49, "PBV", false, false);
	agregarCamino("PUERTA_BARRIO", "CASI", 79, "PBV", false, true);
	agregarCamino("PUERTA_BARRIO", "ABEJITA", 118, "PB", false, true);
}
