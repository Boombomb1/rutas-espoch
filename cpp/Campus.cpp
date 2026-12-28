// Campus.cpp
// Datos del campus de la ESPOCH. Las distancias estan en metros y salen de los caminos de OpenStreetMap
#include <iostream>
#include "Campus.h"

const int MAX_VERTICES = 60;			//espacio para los 41 puntos actuales y algunos mas

Campus::Campus() : grafo(MAX_VERTICES) {	//constructor: crea el grafo con su cantidad maxima de vertices
	setNumLugares(0);					//todavia no hay lugares
	cargarLugares();					//primero los lugares: ocupan los numeros 0, 1, 2...
	cargarCruces();						//despues los cruces: asi no se mezclan en el menu
	cargarCaminos();					//al final los caminos, porque necesitan que existan los vertices
}

GrafoLista& Campus::getGrafo() {		//devuelve el grafo por referencia, sin copiarlo
	return grafo;
}

void Campus::setNumLugares(int n) {		//metodo que actualiza el estado del atributo
	numLugares = n;
}

int Campus::getNumLugares() {			//metodo que devuelve el estado del atributo
	return numLugares;
}

void Campus::agregarLugar(TipoG codigo, std::string nombre, std::string tipo) {	//agrega un lugar
	if (grafo.nuevoVertice(codigo, nombre, tipo)) {	//si se pudo crear el vertice
		setNumLugares(getNumLugares() + 1);	//hay un lugar mas
	} else {							//codigo repetido o grafo lleno
		std::cout << "Error: no se pudo agregar el lugar " << codigo << "\n";
	}
}

void Campus::agregarCruce(TipoG codigo, std::string nombre) {	//agrega un cruce de caminos
	if (!grafo.nuevoVertice(codigo, nombre, "cruce")) {	//codigo repetido o grafo lleno
		std::cout << "Error: no se pudo agregar el cruce " << codigo << "\n";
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
		arco->setLento(lento);			//1.2 en tierra o ripio
	}
}

void Campus::cargarLugares() {			//codigo, nombre y tipo (juntos los del mismo tipo)
	agregarLugar("FIE", "Facultad de Informatica y Electronica (FIE)", "facultad");
	agregarLugar("CIENCIAS", "Facultad de Ciencias", "facultad");
	agregarLugar("MECANICA", "Facultad de Mecanica", "facultad");
	agregarLugar("FADE", "FADE, lado Puerta principal", "facultad");
	agregarLugar("SALUD", "Facultad de Salud Publica", "facultad");
	agregarLugar("PECUARIAS", "Facultad de Ciencias Pecuarias", "facultad");
	agregarLugar("REC_NATURALES", "Facultad de Recursos Naturales", "facultad");
	agregarLugar("ABEJITA", "La Abejita (FIE, Software)", "facultad");
	agregarLugar("FADE_MEDIO", "FADE, lado Puerta del Medio", "facultad");
	agregarLugar("ADMIN", "Edificio Central (Administracion)", "edificio");
	agregarLugar("AUDITORIO", "Auditorio Principal (Dr. Romeo Rodriguez)", "edificio");
	agregarLugar("IDIOMAS", "Centro de Idiomas (Cambridge)", "edificio");
	agregarLugar("BIENESTAR", "Bienestar Estudiantil", "edificio");
	agregarLugar("DTIC", "DTIC (Tecnologias de la Informacion)", "edificio");
	agregarLugar("BIBLIOTECA", "Biblioteca (Centro de Documentacion)", "biblioteca");
	agregarLugar("COMEDOR", "Comedor Politecnico", "comedor");
	agregarLugar("BAR_SALUD", "Bar de Salud Publica", "bar");
	agregarLugar("BAR_FIE", "Cafeteria de la FIE (Telecomunicaciones)", "bar");
	agregarLugar("BAR_MECANICA", "Bar de Mecanica", "bar");
	agregarLugar("BAR_FADE", "Bar de la FADE", "bar");
	agregarLugar("BAR_PECUARIAS", "Bar de Ciencias Pecuarias", "bar");
	agregarLugar("BAR_REC_NATURALES", "Bar de Recursos Naturales", "bar");
	agregarLugar("CASI", "CASI (Centro medico)", "salud");
	agregarLugar("ESTADIO", "Estadio y canchas", "deporte");
	agregarLugar("COLISEO", "Coliseo de la ESPOCH", "deporte");
	agregarLugar("PUERTA_PRINCIPAL", "Puerta principal", "entrada");
	agregarLugar("PUERTA_POSTERIOR", "Puerta posterior", "entrada");
	agregarLugar("PUERTA_MEDIO", "Puerta del Medio", "entrada");
	agregarLugar("PUERTA_BARRIO", "Puerta del Barrio Chino", "entrada");
	agregarLugar("PARADA_PRINCIPAL", "Parada de bus ESPOCH (puerta principal)", "parada");
}

void Campus::cargarCruces() {			//codigo y nombre
	agregarCruce("CRUCE_REDONDEL", "Redondel central");
	agregarCruce("CRUCE_AUTOMOTRIZ", "Cruce de Ing. Automotriz");
	agregarCruce("CRUCE_PARQUE_SUR", "Parque del Estudiante (sur)");
	agregarCruce("CRUCE_PARQUE_NORTE", "Parque del Estudiante (norte)");
	agregarCruce("CRUCE_IDIOMAS", "Cruce de la Longitudinal 2");
	agregarCruce("CRUCE_AGRONOMIA", "Cruce de Pecuarias");
	agregarCruce("CRUCE_CIENCIAS", "Cruce de Ciencias (norte)");
	agregarCruce("CRUCE_TRANSVERSAL", "Cruce de la Transversal 1");
	agregarCruce("CRUCE_ATAJO", "Longitudinal 2, frente a Ciencias");
	agregarCruce("CRUCE_L3_SUR", "Longitudinal 3 (inicio del ripio)");
	agregarCruce("CRUCE_L3_NORTE", "Longitudinal 3 (lado de Recursos Naturales)");
}

void Campus::cargarCaminos() {			//origen, destino, metros, medios, accesible, atajo y (opcional) lento
	agregarCamino("PUERTA_PRINCIPAL", "CRUCE_TRANSVERSAL", 48, "PBV", true, false);
	agregarCamino("PUERTA_PRINCIPAL", "PARADA_PRINCIPAL", 64, "PBV", true, false);
	agregarCamino("FIE", "CRUCE_AUTOMOTRIZ", 99, "PBV", true, false);
	agregarCamino("CIENCIAS", "CRUCE_CIENCIAS", 104, "PBV", true, false);
	agregarCamino("SALUD", "CRUCE_AUTOMOTRIZ", 106, "PBV", true, false);
	agregarCamino("PUERTA_POSTERIOR", "IDIOMAS", 112, "PBV", true, false);
	agregarCamino("MECANICA", "CRUCE_AUTOMOTRIZ", 112, "PBV", true, false);
	agregarCamino("CASI", "CRUCE_AGRONOMIA", 113, "PBV", true, false);
	agregarCamino("BIBLIOTECA", "BIENESTAR", 117, "PBV", true, false);
	agregarCamino("BIENESTAR", "CASI", 123, "PBV", true, false);
	agregarCamino("MECANICA", "CRUCE_REDONDEL", 124, "PBV", true, false);
	agregarCamino("FIE", "MECANICA", 135, "PBV", true, false);
	agregarCamino("ADMIN", "BIENESTAR", 135, "PBV", true, false);
	agregarCamino("ABEJITA", "CRUCE_CIENCIAS", 139, "PBV", true, false);
	agregarCamino("FADE_MEDIO", "CRUCE_IDIOMAS", 143, "PBV", true, false);
	agregarCamino("BIBLIOTECA", "ADMIN", 143, "PBV", true, false);
	agregarCamino("PUERTA_MEDIO", "FADE_MEDIO", 158, "PBV", true, false);
	agregarCamino("DTIC", "CRUCE_REDONDEL", 167, "PBV", true, false);
	agregarCamino("FIE", "CRUCE_REDONDEL", 170, "PBV", true, false);
	agregarCamino("ESTADIO", "CRUCE_PARQUE_SUR", 171, "PBV", true, false);
	agregarCamino("ABEJITA", "CASI", 172, "PBV", true, false);
	agregarCamino("COMEDOR", "CRUCE_REDONDEL", 174, "PBV", true, false);
	agregarCamino("COMEDOR", "CRUCE_IDIOMAS", 177, "PBV", true, false);
	agregarCamino("CRUCE_REDONDEL", "CRUCE_AUTOMOTRIZ", 179, "PBV", true, false);
	agregarCamino("ABEJITA", "BIENESTAR", 180, "PBV", true, false);
	agregarCamino("BIENESTAR", "CRUCE_AGRONOMIA", 182, "PBV", true, false);
	agregarCamino("DTIC", "CRUCE_PARQUE_NORTE", 184, "PBV", true, false);
	agregarCamino("PUERTA_MEDIO", "CRUCE_IDIOMAS", 197, "PBV", true, false);
	agregarCamino("BIBLIOTECA", "CASI", 200, "PBV", true, false);
	agregarCamino("FADE", "CRUCE_IDIOMAS", 211, "PBV", true, false);
	agregarCamino("CRUCE_REDONDEL", "CRUCE_PARQUE_NORTE", 216, "PBV", true, false);
	agregarCamino("CRUCE_REDONDEL", "CRUCE_PARQUE_SUR", 218, "PBV", true, false);
	agregarCamino("ESTADIO", "CRUCE_TRANSVERSAL", 220, "PBV", true, false);
	agregarCamino("SALUD", "IDIOMAS", 222, "PBV", true, false);
	agregarCamino("FADE", "CRUCE_TRANSVERSAL", 224, "PBV", true, false);
	agregarCamino("PECUARIAS", "CRUCE_AGRONOMIA", 233, "PBV", true, false);
	agregarCamino("IDIOMAS", "CRUCE_AUTOMOTRIZ", 236, "PBV", true, false);
	agregarCamino("CRUCE_PARQUE_SUR", "CRUCE_TRANSVERSAL", 236, "PBV", true, false);
	agregarCamino("CRUCE_PARQUE_NORTE", "CRUCE_CIENCIAS", 236, "PBV", true, false);
	agregarCamino("DTIC", "CRUCE_CIENCIAS", 238, "PBV", true, false);
	agregarCamino("ABEJITA", "CRUCE_AGRONOMIA", 239, "PBV", true, false);
	agregarCamino("CIENCIAS", "CRUCE_PARQUE_NORTE", 254, "PBV", true, false);
	agregarCamino("BIBLIOTECA", "ABEJITA", 256, "PBV", true, false);
	agregarCamino("CRUCE_REDONDEL", "CRUCE_IDIOMAS", 258, "PBV", true, false);
	agregarCamino("CASI", "CRUCE_CIENCIAS", 260, "PBV", true, false);
	agregarCamino("BIENESTAR", "CRUCE_CIENCIAS", 268, "PBV", true, false);
	agregarCamino("PUERTA_MEDIO", "CRUCE_AUTOMOTRIZ", 269, "PBV", true, false);
	agregarCamino("CIENCIAS", "DTIC", 270, "PBV", true, false);
	agregarCamino("PUERTA_POSTERIOR", "SALUD", 272, "PBV", true, false);
	agregarCamino("ADMIN", "CRUCE_PARQUE_SUR", 272, "PBV", true, false);
	agregarCamino("BIBLIOTECA", "CRUCE_PARQUE_SUR", 273, "PBV", true, false);
	agregarCamino("PUERTA_POSTERIOR", "CRUCE_AUTOMOTRIZ", 285, "PBV", true, false);
	agregarCamino("BIENESTAR", "CRUCE_PARQUE_SUR", 320, "PBV", true, false);
	agregarCamino("CRUCE_AGRONOMIA", "CRUCE_CIENCIAS", 327, "PBV", true, false);
	agregarCamino("BIBLIOTECA", "CRUCE_CIENCIAS", 345, "PBV", true, false);
	agregarCamino("CRUCE_REDONDEL", "CRUCE_CIENCIAS", 347, "PBV", true, false);
	agregarCamino("CIENCIAS", "CRUCE_REDONDEL", 372, "PBV", true, false);
	agregarCamino("FADE", "ESTADIO", 376, "PBV", true, false);
	agregarCamino("FADE", "CRUCE_PARQUE_SUR", 391, "PBV", true, false);
	agregarCamino("PECUARIAS", "REC_NATURALES", 491, "PBV", true, false);
	agregarCamino("REC_NATURALES", "CRUCE_AGRONOMIA", 641, "PBV", true, false);
	agregarCamino("REC_NATURALES", "CRUCE_CIENCIAS", 753, "PBV", true, false);
	agregarCamino("PUERTA_BARRIO", "BIENESTAR", 59, "V", true, false);
	agregarCamino("PUERTA_BARRIO", "CASI", 78, "V", true, false);
	agregarCamino("ABEJITA", "PUERTA_BARRIO", 135, "V", true, false);
	agregarCamino("PUERTA_BARRIO", "CRUCE_AGRONOMIA", 137, "V", true, false);
	agregarCamino("PUERTA_BARRIO", "CRUCE_CIENCIAS", 223, "V", true, false);
	agregarCamino("PUERTA_BARRIO", "BIENESTAR", 49, "PB", true, false);
	agregarCamino("PUERTA_BARRIO", "CASI", 79, "PB", true, true);
	agregarCamino("ABEJITA", "PUERTA_BARRIO", 118, "PB", true, true);
	agregarCamino("PUERTA_BARRIO", "CRUCE_AGRONOMIA", 138, "PB", true, true);
	agregarCamino("FIE", "DTIC", 165, "PB", false, true);
	agregarCamino("BIBLIOTECA", "ABEJITA", 195, "PB", true, true);
	agregarCamino("MECANICA", "DTIC", 227, "PB", false, true);
	agregarCamino("ADMIN", "ABEJITA", 240, "PB", true, true);
	agregarCamino("CRUCE_PARQUE_SUR", "CRUCE_PARQUE_NORTE", 259, "PB", false, true);
	agregarCamino("BIBLIOTECA", "CRUCE_PARQUE_NORTE", 355, "PB", true, true);
	agregarCamino("PUERTA_BARRIO", "CRUCE_PARQUE_NORTE", 365, "PB", false, true);
	agregarCamino("BAR_SALUD", "SALUD", 88, "PBV", true, false);
	agregarCamino("BAR_SALUD", "FIE", 151, "PBV", true, false);
	agregarCamino("BAR_SALUD", "MECANICA", 164, "PBV", true, false);
	agregarCamino("BAR_SALUD", "IDIOMAS", 217, "PBV", true, false);
	agregarCamino("BAR_SALUD", "CRUCE_REDONDEL", 231, "PBV", true, false);
	agregarCamino("BAR_SALUD", "PUERTA_POSTERIOR", 267, "PBV", true, false);
	agregarCamino("BAR_SALUD", "PUERTA_MEDIO", 320, "PBV", true, false);
	agregarCamino("BAR_FIE", "FIE", 258, "PBV", true, false);
	agregarCamino("BAR_FIE", "SALUD", 265, "PBV", true, false);
	agregarCamino("BAR_FIE", "MECANICA", 271, "PBV", true, false);
	agregarCamino("BAR_FIE", "CRUCE_REDONDEL", 338, "PBV", true, false);
	agregarCamino("BAR_FIE", "IDIOMAS", 394, "PBV", true, false);
	agregarCamino("BAR_FIE", "PUERTA_MEDIO", 428, "PBV", true, false);
	agregarCamino("BAR_FIE", "PUERTA_POSTERIOR", 444, "PBV", true, false);
	agregarCamino("BAR_FIE", "FIE", 65, "PB", false, false);
	agregarCamino("BAR_FIE", "DTIC", 141, "PB", false, false);
	agregarCamino("BAR_FIE", "MECANICA", 153, "PB", true, false);
	agregarCamino("BAR_FIE", "CRUCE_REDONDEL", 184, "PB", true, false);
	agregarCamino("BAR_MECANICA", "CRUCE_REDONDEL", 163, "PBV", true, false);
	agregarCamino("BAR_MECANICA", "CRUCE_PARQUE_SUR", 216, "PBV", true, false);
	agregarCamino("BAR_FADE", "FADE", 99, "PBV", true, false);
	agregarCamino("BAR_FADE", "CRUCE_TRANSVERSAL", 191, "PBV", true, false);
	agregarCamino("BAR_FADE", "PARADA_PRINCIPAL", 267, "PBV", true, false);
	agregarCamino("BAR_FADE", "ESTADIO", 343, "PBV", true, false);
	agregarCamino("BAR_FADE", "CRUCE_PARQUE_SUR", 359, "PBV", true, false);
	agregarCamino("BAR_FADE", "CRUCE_REDONDEL", 510, "PBV", true, false);
	agregarCamino("BAR_PECUARIAS", "PECUARIAS", 112, "PBV", true, false);
	agregarCamino("BAR_PECUARIAS", "CRUCE_AGRONOMIA", 200, "PBV", true, false);
	agregarCamino("BAR_PECUARIAS", "REC_NATURALES", 521, "PBV", true, false);
	agregarCamino("BAR_REC_NATURALES", "REC_NATURALES", 162, "PBV", true, false);
	agregarCamino("BAR_REC_NATURALES", "PECUARIAS", 485, "PBV", true, false);
	agregarCamino("BAR_REC_NATURALES", "CRUCE_CIENCIAS", 608, "PBV", true, false);
	agregarCamino("BAR_REC_NATURALES", "CRUCE_AGRONOMIA", 634, "PBV", true, false);
	agregarCamino("PUERTA_POSTERIOR", "CRUCE_L3_SUR", 294, "PB", false, true, 1.2);
	agregarCamino("CRUCE_L3_SUR", "CRUCE_ATAJO", 202, "PB", false, true, 1.2);
	agregarCamino("CRUCE_ATAJO", "ABEJITA", 153, "PB", false, true);
	agregarCamino("CRUCE_ATAJO", "CIENCIAS", 83, "PB", false, true);
	agregarCamino("CRUCE_ATAJO", "CRUCE_CIENCIAS", 79, "PBV", true, false);
	agregarCamino("CRUCE_ATAJO", "DTIC", 159, "PBV", true, false);
	agregarCamino("CRUCE_ATAJO", "CRUCE_PARQUE_NORTE", 157, "PBV", true, false);
	agregarCamino("CRUCE_L3_SUR", "CRUCE_L3_NORTE", 715, "PBV", false, false, 1.2);
	agregarCamino("CRUCE_L3_NORTE", "BAR_REC_NATURALES", 216, "PBV", true, false);
	agregarCamino("CRUCE_L3_NORTE", "BAR_PECUARIAS", 709, "PBV", true, false);
	agregarCamino("CRUCE_L3_NORTE", "CRUCE_CIENCIAS", 758, "PBV", true, false);
	agregarCamino("CRUCE_L3_SUR", "BAR_FIE", 171, "PBV", false, false);
	agregarCamino("CRUCE_L3_SUR", "BAR_SALUD", 241, "PBV", false, false);
	agregarCamino("CRUCE_L3_SUR", "SALUD", 292, "PBV", false, false);
	agregarCamino("CRUCE_L3_SUR", "FIE", 296, "PBV", false, false);
	agregarCamino("CRUCE_L3_SUR", "MECANICA", 309, "PBV", false, false);
	agregarCamino("CRUCE_L3_SUR", "CRUCE_REDONDEL", 376, "PBV", false, false);
	agregarCamino("CRUCE_L3_SUR", "PUERTA_MEDIO", 467, "PBV", false, false);
	agregarCamino("COLISEO", "ESTADIO", 282, "PBV", true, false);
	agregarCamino("COLISEO", "CRUCE_PARQUE_SUR", 418, "PBV", true, false);
	agregarCamino("COLISEO", "CRUCE_TRANSVERSAL", 467, "PBV", true, false);
	agregarCamino("COLISEO", "BAR_FADE", 590, "PBV", true, false);
	agregarCamino("COLISEO", "FADE", 623, "PBV", true, false);
	agregarCamino("AUDITORIO", "CRUCE_TRANSVERSAL", 68, "PBV", true, false);
	agregarCamino("AUDITORIO", "ESTADIO", 238, "PBV", true, false);
	agregarCamino("AUDITORIO", "CRUCE_PARQUE_SUR", 264, "PBV", true, false);
	agregarCamino("AUDITORIO", "CRUCE_IDIOMAS", 443, "PBV", true, false);
	agregarCamino("COLISEO", "ADMIN", 163, "P", false, true);
	agregarCamino("COLISEO", "BIENESTAR", 251, "P", false, true);
	agregarCamino("BAR_PECUARIAS", "CRUCE_AGRONOMIA", 167, "P", false, true);
	agregarCamino("BAR_PECUARIAS", "BAR_REC_NATURALES", 499, "P", false, true);
	agregarCamino("BAR_FADE", "BAR_MECANICA", 520, "P", false, true);
	agregarCamino("CRUCE_IDIOMAS", "ESTADIO", 530, "P", false, true);
	agregarCamino("BAR_MECANICA", "FADE", 552, "P", false, true);
}
