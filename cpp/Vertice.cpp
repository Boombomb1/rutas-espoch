// Vertice.cpp
// Implementacion del TDA Vertice
#include "Vertice.h"

Vertice::Vertice() {					//constructor sin parametros
	setDato("");						//sin codigo
	setNum(-1);							//-1 = vertice que no existe
	setNombre("");						//sin nombre
	setTipo("");						//sin tipo
}

Vertice::Vertice(TipoG d, int n, std::string nom, std::string t) {	//constructor con parametros
	setDato(d);							//guarda el codigo
	setNum(n);							//guarda el numero
	setNombre(nom);						//guarda el nombre
	setTipo(t);							//guarda el tipo
}

void Vertice::setDato(TipoG d) {		//metodo que actualiza el estado del atributo
	dato = d;
}

void Vertice::setNum(int n) {			//metodo que actualiza el estado del atributo
	num = n;
}

void Vertice::setNombre(std::string nom) {	//metodo que actualiza el estado del atributo
	nombre = nom;
}

void Vertice::setTipo(std::string t) {	//metodo que actualiza el estado del atributo
	tipo = t;
}

TipoG Vertice::getDato() {				//metodo que devuelve el estado del atributo
	return dato;
}

int Vertice::getNum() {					//metodo que devuelve el estado del atributo
	return num;
}

std::string Vertice::getNombre() {		//metodo que devuelve el estado del atributo
	return nombre;
}

std::string Vertice::getTipo() {		//metodo que devuelve el estado del atributo
	return tipo;
}

bool Vertice::esIgualDato(TipoG d) {	//compara el codigo del vertice con el recibido
	return dato == d;
}

bool Vertice::esCruce() {				//determina si el vertice es un cruce de caminos
	return tipo == "cruce";
}
