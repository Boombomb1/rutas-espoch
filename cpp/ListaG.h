// ListaG.h
// TDA Lista Simplemente enlazada para uso con grafos
// Cada vertice tiene una lista con los arcos que salen de el
#ifndef _LISTAG_H
#define _LISTAG_H

#include "NodoG.h"

class ListaG {
private:									//elementos privados: atributos
	NodoG* primero;							//direccion de memoria del primer nodo de la lista

public:										//elementos publicos: metodos
	ListaG();								//constructor
	void setPrimero(NodoG* p);				//actualiza el apuntador al primer nodo de la lista
	NodoG* getPrimero();					//devuelve la direccion del primer nodo de la lista
	bool esVacia();							//devuelve true si la lista esta vacia
	void anula();							//elimina todos los nodos y libera su memoria
	void insertarAlFinal(NodoG* nuevo);		//inserta al final de la lista un nodo ya creado
	NodoG* ultimoValorDeLista();			//devuelve la direccion del ultimo nodo de la lista
};

#endif
