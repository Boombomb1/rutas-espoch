// MinHeap.h
// Cola de prioridad hecha a mano: siempre entrega primero el elemento de MENOR prioridad
// Es un arbol binario casi completo guardado en un arreglo:
//    padre de i = (i - 1) / 2     hijo izquierdo = 2i + 1     hijo derecho = 2i + 2
// Regla del monticulo minimo: ningun padre es mayor que sus hijos, por eso el menor esta en la posicion 0
#ifndef _MINHEAP_H
#define _MINHEAP_H

class MinHeap {
private:								//privados de la clase: atributos y metodos de apoyo
	int* valores;						//arreglo con los numeros de vertice
	double* prioridades;				//arreglo con la prioridad de cada valor (tiempo en segundos)
	int capacidad;						//espacio reservado
	int n;								//elementos guardados

	MinHeap(const MinHeap& otro);		//no se puede copiar: dos heaps borrarian los mismos arreglos
	MinHeap& operator=(const MinHeap& otro);	//no se puede asignar, por la misma razon

	int padre(int i);					//posicion del padre
	int izquierdo(int i);				//posicion del hijo izquierdo
	int derecho(int i);					//posicion del hijo derecho
	void intercambiar(int a, int b);	//cambia de lugar dos elementos
	void flotar(int i);					//sube un elemento hasta su lugar
	void hundir(int i);					//baja un elemento hasta su lugar
	void redimensionar();				//duplica la capacidad cuando se llena

public:									//publicos: metodos
	MinHeap(int cap);					//constructor con la capacidad inicial
	~MinHeap();							//destructor: libera los arreglos
	bool estaVacio();					//true si no hay elementos
	int getCantidad();					//devuelve cuantos elementos hay
	void insertar(int valor, double prioridad);	//agrega un elemento: O(log n)
	int extraerMin();					//saca el valor de menor prioridad (-1 si esta vacio): O(log n)
};

#endif
