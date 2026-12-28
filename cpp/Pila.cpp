// Pila.cpp
// Implementacion del TDA Pila
#include "Pila.h"

NodoPila::NodoPila(int v, NodoPila* p) {	//constructor con parametros
	dato = v;							//guarda el dato
	punt = p;							//apunta al nodo de abajo
}

int NodoPila::getDato() {				//metodo que devuelve el estado del atributo
	return dato;
}

NodoPila* NodoPila::getPunt() {			//metodo que devuelve el estado del atributo
	return punt;
}

Pila::Pila() {							//constructor
	tope = NULL;						//empieza vacia
}

Pila::~Pila() {							//destructor
	while (!estaVacia()) {				//repetir hasta que no quede ninguno
		desapilar();					//saca y libera el nodo de arriba
	}
}

bool Pila::estaVacia() {				//devuelve true si no hay elementos
	return tope == NULL;
}

void Pila::apilar(int v) {				//pone un elemento arriba
	tope = new NodoPila(v, tope);		//el nuevo apunta al que era tope y pasa a ser el tope
}

int Pila::desapilar() {					//saca el elemento de arriba
	if (estaVacia()) {					//no hay nada que sacar
		return -1;						//-1 = vertice que no existe
	}
	NodoPila* aux = tope;				//recuerda el nodo que va a salir
	int v = aux->getDato();				//guarda su dato
	tope = aux->getPunt();				//el de abajo pasa a ser el tope
	delete aux;							//libera la memoria del nodo
	return v;
}

int Pila::verTope() {					//mira el elemento de arriba sin sacarlo
	if (estaVacia()) {					//no hay nada que mirar
		return -1;						//-1 = vertice que no existe
	}
	return tope->getDato();
}
