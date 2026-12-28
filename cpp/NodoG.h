// NodoG.h
// Nodos de una lista simplemente enlazada para emplearse en grafos
// Cada nodo es un ARCO: dice a que vertice se llega, cuantos metros hay y quien puede pasar
#ifndef _NODOG_H
#define _NODOG_H

#include "Vertice.h"

const int PIE = 0;						//medio de transporte: a pie
const int BICI = 1;						//medio de transporte: bicicleta
const int VEHICULO = 2;					//medio de transporte: vehiculo

class NodoG {							//definicion de la clase a la que pertenecen los nodos de la lista
private:								//privados de la clase: atributos
	TipoG dato;							//codigo del vertice de destino
	int numDestino;						//numero del vertice de destino (evita buscarlo por su codigo)
	int peso;							//distancia del camino en metros
	bool pie;							//true si se puede ir a pie
	bool bici;							//true si se puede ir en bicicleta
	bool vehiculo;						//true si se puede ir en vehiculo
	bool accesible;						//true si sirve para silla de ruedas
	bool atajo;							//true si es un atajo
	double lento;						//veces que se tarda mas en bici o vehiculo (1.2 en tierra o ripio)
	NodoG* punt;						//permite enlazar este nodo con el siguiente

public:									//publicos: metodos
	NodoG();							//constructor
	NodoG(TipoG v, int num, int q);		//constructor con destino, numero del destino y distancia
	void setDato(TipoG v);				//actualiza el codigo del destino
	void setNumDestino(int n);			//actualiza el numero del destino
	void setPeso(int q);				//actualiza la distancia
	void setMedios(bool p, bool b, bool v);	//actualiza los medios permitidos: pie, bici y vehiculo
	void setAccesible(bool a);			//actualiza si es accesible
	void setAtajo(bool a);				//actualiza si es atajo
	void setLento(double l);			//actualiza el factor de lentitud
	void setPunt(NodoG* p);				//actualiza el enlace al siguiente nodo
	TipoG getDato();					//devuelve el codigo del destino
	int getNumDestino();				//devuelve el numero del destino
	int getPeso();						//devuelve la distancia
	bool getPie();						//devuelve si se permite ir a pie
	bool getBici();						//devuelve si se permite ir en bicicleta
	bool getVehiculo();					//devuelve si se permite ir en vehiculo
	bool getAccesible();				//devuelve si es accesible
	bool getAtajo();					//devuelve si es atajo
	double getLento();					//devuelve el factor de lentitud
	NodoG* getPunt();					//devuelve el enlace al siguiente nodo
	bool sePuedeUsar(int medio, bool soloAccesible);	//true si el arco sirve para ese medio y filtro
	double calcularTiempo(int medio);	//segundos que toma recorrer el arco en ese medio
};

#endif
