// ListaG.cpp
// Implementacion del TDA Lista Simplemente enlazada
#include "ListaG.h"

ListaG::ListaG() {							//constructor
	setPrimero(NULL);						//inicializar el apuntador de inicio de la lista
}

void ListaG::setPrimero(NodoG* p) {			//metodo que actualiza el apuntador al primer nodo de la lista
	primero = p;
}

NodoG* ListaG::getPrimero() {				//metodo que devuelve la direccion del primer nodo de la lista
	return primero;
}

bool ListaG::esVacia() {					//metodo que devuelve true si la lista esta vacia
	return getPrimero() == NULL;			//esta vacia si primero apunta a NULL
}

void ListaG::anula() {						//metodo que elimina todos los nodos de la lista
	NodoG* actual = getPrimero();			//empezar en el primer nodo
	NodoG* siguiente;						//guarda el siguiente antes de borrar el actual

	while (actual != NULL) {				//repetir hasta llegar al final de la lista
		siguiente = actual->getPunt();		//recordar a donde seguir
		delete actual;						//liberar la memoria del nodo actual
		actual = siguiente;					//avanzar al siguiente nodo
	}
	setPrimero(NULL);						//la lista queda vacia
}

void ListaG::insertarAlFinal(NodoG* nuevo) {	//metodo que inserta un nodo al final de la lista
	if (esVacia()) {						//lista esta vacia
		setPrimero(nuevo);					//el nuevo es el primer nodo de la lista
	} else {								//existen otros nodos ya en la lista
		ultimoValorDeLista()->setPunt(nuevo);	//el que era ultimo ahora apunta al nuevo
	}
}

NodoG* ListaG::ultimoValorDeLista() {		//metodo que devuelve la direccion del ultimo nodo de la lista
	NodoG* actual = getPrimero();			//empezar en el primer nodo

	while (actual != NULL && actual->getPunt() != NULL) {	//repetir mientras exista un nodo siguiente
		actual = actual->getPunt();			//avanzar al siguiente nodo
	}
	return actual;							//ultimo nodo, o NULL si la lista esta vacia
}
