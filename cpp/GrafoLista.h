// GrafoLista.h
// TDA Grafo ponderado implementado con Lista de Adyacencia
// Es un multigrafo: entre dos vertices puede haber varios arcos (uno a pie y otro en vehiculo)
#ifndef _GRAFOLISTA_H
#define _GRAFOLISTA_H

#include "Vertice.h"
#include "ListaG.h"

class GrafoLista {									//definicion de la clase
private:											//declaracion de atributos
	int maxVerts;									//maximo numero de vertices
	int numVerts;									//numero de vertices que contiene el grafo
	Vertice* verts;									//vector de vertices
	ListaG** arcos;									//lista de adyacencia: vector de punteros a listas

	GrafoLista(const GrafoLista& otro);				//no se puede copiar: se pasa siempre por referencia (&)
	GrafoLista& operator=(const GrafoLista& otro);	//no se puede asignar, por la misma razon
	void setMaxVerts(int n);						//actualiza numero maximo de vertices
	void setNumVerts(int n);						//actualiza numero de vertices existentes en grafo

public:												//metodos publicos de la clase GrafoLista
	GrafoLista(int v);								//constructor conociendo cantidad maxima de vertices
	~GrafoLista();									//destructor: libera vertices y listas

	int getMaxVerts();								//devuelve numero maximo de vertices
	int getNumVerts();								//devuelve cantidad de vertices existentes en grafo
	Vertice getVertice(int va);						//devuelve los atributos de un vertice, conociendo su numero
	int getNumVertice(TipoG v);						//devuelve el numero de vertice conociendo su codigo (-1 si no existe)
	bool nuevoVertice(TipoG v, std::string nombre, std::string tipo);	//crea un vertice; false si no se pudo

	//crea un arco de a hacia b; devuelve su direccion para completar sus datos, o NULL si no se pudo
	NodoG* setArco(TipoG a, TipoG b, int metros);
	NodoG* getPrimerArco(int va);					//primer arco de la lista de adyacencia del vertice va

	//MATRIZ DE ADYACENCIA: la genera a partir de las listas. matriz[i][j] = metros de i a j (0 = no hay camino)
	//Debe tener getNumVerts() filas y columnas. Si hay varios caminos entre dos vertices, guarda el mas corto
	void generarMatriz(int** matriz);

	//DIJKSTRA: ruta mas rapida. Llena ruta[] con los vertices y arcoRuta[] con el arco usado para llegar a cada uno
	//Los dos vectores deben tener getMaxVerts() espacios. Devuelve cuantos vertices tiene la ruta (0 = no hay)
	int dijkstra(int origen, int destino, int medio, bool soloAccesible,
	             int ruta[], NodoG* arcoRuta[], double &tiempo);

	//BFS: llena orden[] con los vertices alcanzables, en el orden en que se visitan. Devuelve cuantos son
	int bfs(int inicio, int medio, bool soloAccesible, int orden[]);
};

#endif
