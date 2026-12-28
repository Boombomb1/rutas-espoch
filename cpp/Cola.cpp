// Cola.cpp
// Implementacion del TDA Cola
#include "Cola.h"

NodoCola::NodoCola(int v) {				//constructor con parametro dato
	dato = v;							//guarda el dato
	setPunt(NULL);						//todavia no hay nadie detras
}

void NodoCola::setPunt(NodoCola* p) {	//metodo que actualiza el estado del atributo
	punt = p;
}

int NodoCola::getDato() {				//metodo que devuelve el estado del atributo
	return dato;
}

NodoCola* NodoCola::getPunt() {			//metodo que devuelve el estado del atributo
	return punt;
}

Cola::Cola() {							//constructor
	frente = NULL;						//empieza vacia
	fin = NULL;
}

Cola::~Cola() {							//destructor
	while (!estaVacia()) {				//repetir hasta que no quede ninguno
		desencolar();					//saca y libera el primero
	}
}

bool Cola::estaVacia() {				//devuelve true si no hay elementos
	return frente == NULL;
}

void Cola::encolar(int v) {				//agrega un elemento al final
	NodoCola* nuevo = new NodoCola(v);	//crea el nodo

	if (estaVacia()) {					//es el unico de la cola
		frente = nuevo;
	} else {							//ya hay otros
		fin->setPunt(nuevo);			//el que era ultimo apunta al nuevo
	}
	fin = nuevo;						//el nuevo es el ultimo
}

int Cola::desencolar() {				//saca el primero de la cola
	if (estaVacia()) {					//no hay nada que sacar
		return -1;						//-1 = vertice que no existe
	}
	NodoCola* aux = frente;				//recuerda el nodo que va a salir
	int v = aux->getDato();				//guarda su dato
	frente = aux->getPunt();			//el de detras pasa a ser el primero
	if (frente == NULL) {				//la cola quedo vacia
		fin = NULL;
	}
	delete aux;							//libera la memoria del nodo
	return v;
}
