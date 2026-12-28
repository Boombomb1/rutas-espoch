// NodoG.cpp
// Implementacion de los nodos (arcos) de la lista de adyacencia
#include "NodoG.h"

const double VELOCIDADES[3] = {1.3, 4.2, 5.6};	//metros por segundo: pie, bici y vehiculo (valores supuestos)

NodoG::NodoG() {						//constructor sin parametros
	setDato("");						//sin destino
	setNumDestino(-1);					//-1 = vertice que no existe
	setPeso(0);							//sin distancia
	setMedios(false, false, false);		//nadie puede pasar todavia
	setAccesible(false);				//por defecto no es accesible
	setAtajo(false);					//por defecto no es atajo
	setLento(1.0);						//1.0 = suelo normal
	setPunt(NULL);						//no apunta a otro nodo
}

NodoG::NodoG(TipoG v, int num, int q) {	//constructor con destino, numero del destino y distancia
	setDato(v);							//guarda el codigo del destino
	setNumDestino(num);					//guarda el numero del destino
	setPeso(q);							//guarda la distancia
	setMedios(false, false, false);		//los medios se indican despues con setMedios
	setAccesible(false);				//se indica despues con setAccesible
	setAtajo(false);					//se indica despues con setAtajo
	setLento(1.0);						//1.0 = suelo normal
	setPunt(NULL);						//no apunta a otro nodo
}

void NodoG::setDato(TipoG v) {			//metodo que actualiza el estado del atributo
	dato = v;
}

void NodoG::setNumDestino(int n) {		//metodo que actualiza el estado del atributo
	numDestino = n;
}

void NodoG::setPeso(int q) {			//metodo que actualiza el estado del atributo
	peso = q;
}

void NodoG::setMedios(bool p, bool b, bool v) {	//metodo que actualiza los tres medios permitidos
	pie = p;							//a pie
	bici = b;							//en bicicleta
	vehiculo = v;						//en vehiculo
}

void NodoG::setAccesible(bool a) {		//metodo que actualiza el estado del atributo
	accesible = a;
}

void NodoG::setAtajo(bool a) {			//metodo que actualiza el estado del atributo
	atajo = a;
}

void NodoG::setLento(double l) {		//metodo que actualiza el estado del atributo
	lento = l;
}

void NodoG::setPunt(NodoG* p) {			//metodo que actualiza el estado del atributo
	punt = p;
}

TipoG NodoG::getDato() {				//metodo que devuelve el estado del atributo
	return dato;
}

int NodoG::getNumDestino() {			//metodo que devuelve el estado del atributo
	return numDestino;
}

int NodoG::getPeso() {					//metodo que devuelve el estado del atributo
	return peso;
}

bool NodoG::getPie() {					//metodo que devuelve el estado del atributo
	return pie;
}

bool NodoG::getBici() {					//metodo que devuelve el estado del atributo
	return bici;
}

bool NodoG::getVehiculo() {				//metodo que devuelve el estado del atributo
	return vehiculo;
}

bool NodoG::getAccesible() {			//metodo que devuelve el estado del atributo
	return accesible;
}

bool NodoG::getAtajo() {				//metodo que devuelve el estado del atributo
	return atajo;
}

double NodoG::getLento() {				//metodo que devuelve el estado del atributo
	return lento;
}

NodoG* NodoG::getPunt() {				//metodo que devuelve el estado del atributo
	return punt;
}

bool NodoG::sePuedeUsar(int medio, bool soloAccesible) {	//determina si el arco sirve para ese medio y filtro
	bool permitido = false;				//por defecto, el medio no esta permitido

	if (medio == PIE) {					//la persona va a pie
		permitido = getPie();
	} else if (medio == BICI) {			//la persona va en bicicleta
		permitido = getBici();
	} else if (medio == VEHICULO) {		//la persona va en vehiculo
		permitido = getVehiculo();
	}
	if (soloAccesible && !getAccesible()) {	//se pidio ruta accesible y este camino no lo es
		permitido = false;				//se ignora el arco
	}
	return permitido;
}

double NodoG::calcularTiempo(int medio) {	//segundos que toma recorrer el arco en ese medio
	double segundos = getPeso() / VELOCIDADES[medio];	//tiempo = distancia / velocidad

	if (medio != PIE) {					//a pie, la tierra o el ripio casi no cambian el tiempo
		segundos = segundos * getLento();	//en bici o vehiculo se tarda mas en tierra o ripio
	}
	return segundos;
}
