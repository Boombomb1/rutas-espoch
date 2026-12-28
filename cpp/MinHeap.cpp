// MinHeap.cpp
// Implementacion de la cola de prioridad
#include "MinHeap.h"

MinHeap::MinHeap(int cap) {				//constructor con la capacidad inicial
	if (cap < 1) {						//capacidad incorrecta
		cap = 1;						//al menos un espacio
	}
	capacidad = cap;					//guarda la capacidad
	n = 0;								//empieza vacio
	valores = new int[capacidad];		//reserva el arreglo de valores
	prioridades = new double[capacidad];	//reserva el arreglo de prioridades
}

MinHeap::~MinHeap() {					//destructor
	delete[] valores;					//libera el arreglo de valores
	delete[] prioridades;				//libera el arreglo de prioridades
}

int MinHeap::padre(int i) {				//posicion del padre de i
	return (i - 1) / 2;
}

int MinHeap::izquierdo(int i) {			//posicion del hijo izquierdo de i
	return 2 * i + 1;
}

int MinHeap::derecho(int i) {			//posicion del hijo derecho de i
	return 2 * i + 2;
}

void MinHeap::intercambiar(int a, int b) {	//cambia de lugar los elementos a y b
	int auxV = valores[a];				//guarda el valor de a
	double auxP = prioridades[a];		//guarda la prioridad de a

	valores[a] = valores[b];			//b pasa al lugar de a
	prioridades[a] = prioridades[b];
	valores[b] = auxV;					//a pasa al lugar de b
	prioridades[b] = auxP;
}

void MinHeap::flotar(int i) {			//sube el elemento mientras sea menor que su padre
	while (i > 0 && prioridades[i] < prioridades[padre(i)]) {	//no es la raiz y es menor que su padre
		intercambiar(i, padre(i));		//cambia de lugar con el padre
		i = padre(i);					//sigue desde la nueva posicion
	}
}

void MinHeap::hundir(int i) {			//baja el elemento cambiandolo siempre con el hijo MENOR
	bool enSuLugar = false;				//var bandera: true cuando ya cumple la regla

	while (!enSuLugar) {				//repetir hasta que quede en su lugar
		int menor = i;					//posicion del menor entre el padre y sus dos hijos
		int izq = izquierdo(i);			//posicion del hijo izquierdo
		int der = derecho(i);			//posicion del hijo derecho

		if (izq < n && prioridades[izq] < prioridades[menor]) {	//existe el izquierdo y es menor
			menor = izq;
		}
		if (der < n && prioridades[der] < prioridades[menor]) {	//existe el derecho y es menor
			menor = der;
		}
		if (menor == i) {				//ningun hijo es menor (o es una hoja)
			enSuLugar = true;			//termina
		} else {						//un hijo es menor
			intercambiar(i, menor);		//el hijo sube y el elemento baja
			i = menor;					//sigue desde la nueva posicion
		}
	}
}

void MinHeap::redimensionar() {			//duplica la capacidad
	int* nuevosV = new int[capacidad * 2];			//arreglo de valores mas grande
	double* nuevasP = new double[capacidad * 2];	//arreglo de prioridades mas grande

	for (int i = 0; i < n; i++) {		//copia todos los elementos
		nuevosV[i] = valores[i];
		nuevasP[i] = prioridades[i];
	}
	delete[] valores;					//libera los arreglos anteriores
	delete[] prioridades;
	valores = nuevosV;					//usa los arreglos nuevos
	prioridades = nuevasP;
	capacidad = capacidad * 2;			//actualiza la capacidad
}

bool MinHeap::estaVacio() {				//devuelve true si no hay elementos
	return n == 0;
}

int MinHeap::getCantidad() {			//devuelve cuantos elementos hay
	return n;
}

void MinHeap::insertar(int valor, double prioridad) {	//agrega un elemento
	if (n == capacidad) {				//no queda espacio
		redimensionar();				//duplica los arreglos
	}
	valores[n] = valor;					//lo coloca al final del arreglo
	prioridades[n] = prioridad;
	n++;								//hay un elemento mas
	flotar(n - 1);						//lo sube hasta su lugar
}

int MinHeap::extraerMin() {				//saca y devuelve el valor de menor prioridad
	if (estaVacio()) {					//no hay nada que sacar
		return -1;						//-1 = vertice que no existe
	}
	int minimo = valores[0];			//el menor siempre esta en la raiz
	n--;								//hay un elemento menos
	valores[0] = valores[n];			//el ultimo pasa a la raiz
	prioridades[0] = prioridades[n];
	hundir(0);							//baja hasta su lugar
	return minimo;
}
