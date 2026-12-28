// Cola.h
// TDA Cola de enteros hecha a mano: el PRIMERO en entrar es el PRIMERO en salir (FIFO)
// La usa BFS para visitar los lugares por niveles
#ifndef _COLA_H
#define _COLA_H

#include <cstddef>						//para NULL

class NodoCola {						//nodo de la cola
private:								//privados de la clase: atributos
	int dato;							//numero de vertice guardado
	NodoCola* punt;						//enlace al nodo que esta detras

public:									//publicos: metodos
	NodoCola(int v);					//constructor con el dato
	void setPunt(NodoCola* p);			//actualiza el enlace
	int getDato();						//devuelve el dato
	NodoCola* getPunt();				//devuelve el enlace
};

class Cola {
private:								//privados de la clase: atributos
	NodoCola* frente;					//direccion del primero de la cola (por aqui se sale)
	NodoCola* fin;						//direccion del ultimo de la cola (por aqui se entra)

	Cola(const Cola& otra);				//no se puede copiar: dos colas borrarian los mismos nodos
	Cola& operator=(const Cola& otra);	//no se puede asignar, por la misma razon

public:									//publicos: metodos
	Cola();								//constructor: cola vacia
	~Cola();							//destructor: libera los nodos
	bool estaVacia();					//true si no hay elementos
	void encolar(int v);				//agrega un elemento al final
	int desencolar();					//saca el primero; -1 si esta vacia
};

#endif
