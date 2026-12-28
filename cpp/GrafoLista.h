// GrafoLista.h
// TDA Grafo ponderado implementado con Lista de Adyacencia
// Es NO dirigido (cada camino se guarda en los dos sentidos) y ponderado (peso = metros)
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
	//Debe tener getNumVerts() filas y columnas
	void generarMatriz(int** matriz);

	//DIJKSTRA: ruta mas rapida. Llena ruta[] con los vertices y arcoRuta[] con el arco usado para llegar a cada uno
	//Los dos vectores deben tener getMaxVerts() espacios. Devuelve cuantos vertices tiene la ruta (0 = no hay)
	int dijkstra(int origen, int destino, int medio, bool soloAccesible,
	             int ruta[], NodoG* arcoRuta[], double &tiempo);

	//BFS con cola: llena orden[] con los vertices en el orden de visita y nivel[] con el nivel de cada vertice
	//(caminos recorridos desde el inicio; -1 = no alcanzable). Devuelve cuantos vertices visito
	int bfs(int inicio, int medio, bool soloAccesible, int orden[], int nivel[]);

	//DFS con pila: llena orden[] con los vertices en el orden de visita. Devuelve cuantos vertices visito
	int dfs(int inicio, int medio, bool soloAccesible, int orden[]);

	int grado(int va);								//cantidad de caminos que tocan al vertice va (-1 si no existe)
	bool existeCamino(int va, int vb, int medio, bool soloAccesible);	//true si se puede llegar de va a vb
};

#endif
