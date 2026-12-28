// Pila.h
// TDA Pila de enteros hecha a mano: el ULTIMO en entrar es el PRIMERO en salir (LIFO)
// La usa DFS para recordar el camino por donde vino y poder regresar
#ifndef _PILA_H
#define _PILA_H

#include <cstddef>						//para NULL

class NodoPila {						//nodo de la pila
private:								//privados de la clase: atributos
	int dato;							//numero de vertice guardado
	NodoPila* punt;						//enlace al nodo que esta debajo

public:									//publicos: metodos
	NodoPila(int v, NodoPila* p);		//constructor con el dato y el nodo de abajo
	int getDato();						//devuelve el dato
	NodoPila* getPunt();				//devuelve el enlace
};

class Pila {
private:								//privados de la clase: atributos
	NodoPila* tope;						//direccion del nodo que esta arriba

	Pila(const Pila& otra);				//no se puede copiar: dos pilas borrarian los mismos nodos
	Pila& operator=(const Pila& otra);	//no se puede asignar, por la misma razon

public:									//publicos: metodos
	Pila();								//constructor: pila vacia
	~Pila();							//destructor: libera los nodos
	bool estaVacia();					//true si no hay elementos
	void apilar(int v);					//pone un elemento arriba (push)
	int desapilar();					//saca el elemento de arriba (pop); -1 si esta vacia
	int verTope();						//mira el elemento de arriba sin sacarlo; -1 si esta vacia
};

#endif
