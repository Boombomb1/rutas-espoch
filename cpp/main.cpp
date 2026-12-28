// main.cpp
// RUTAS ESPOCH: ruta mas corta entre los lugares del campus
// Grafo con lista de adyacencia, Dijkstra con MinHeap y BFS
// Estructura de Datos - Grupo 5: Guaraca Odalis, Lopez Alejandro, Sanchez Jesus, Suarez Mateo

#include <iostream>
#include <iomanip>						//para setw: alinear columnas
#include <string>
#include <cstdlib>						//para exit
#include "Campus.h"
using namespace std;

// Lee un entero entre minimo y maximo; si el dato no es valido, avisa y lo vuelve a pedir
int leerEntero(string mensaje, int minimo, int maximo) {
	int n = 0;							//numero leido
	bool valido = false;				//var bandera: true cuando el dato es correcto

	while (!valido) {					//repetir hasta que el dato sea correcto
		cout << mensaje << " (" << minimo << " a " << maximo << "): ";
		cin >> n;
		if (cin.eof() && cin.fail()) {	//se cerro la entrada: no hay nada mas que leer
			cout << "\nFin de la entrada.\n";
			exit(0);
		}
		if (cin.fail()) {				//escribio letras o un numero demasiado grande
			cin.clear();				//quita el estado de error de cin
			cin.ignore(10000, '\n');	//descarta lo que quedo escrito
			cout << "Dato no valido: escriba solo un numero.\n";
		} else {						//si se leyo un numero
			while (cin.peek() == ' ') {	//salta los espacios que haya despues del numero
				cin.get();
			}
			bool sobra = (cin.peek() != '\n' && !cin.eof());	//hay algo mas, como en "3abc" o "2.5"
			if (!cin.eof()) {			//todavia hay entrada
				cin.ignore(10000, '\n');	//descarta el resto de la linea
			}
			if (sobra) {
				cout << "Dato no valido: escriba solo un numero entero.\n";
			} else if (n < minimo || n > maximo) {
				cout << "Fuera de rango.\n";
			} else {
				valido = true;			//el dato es correcto
			}
		}
	}
	return n;
}

// Devuelve el titulo del grupo al que pertenece un tipo de lugar
string tituloDeTipo(string tipo) {
	if (tipo == "facultad")   return "FACULTADES";
	if (tipo == "edificio")   return "EDIFICIOS";
	if (tipo == "biblioteca") return "BIBLIOTECA";
	if (tipo == "comedor")    return "COMEDOR";
	if (tipo == "bar")        return "BARES Y CAFETERIAS";
	if (tipo == "salud")      return "SALUD";
	if (tipo == "deporte")    return "DEPORTE";
	if (tipo == "entrada")    return "PUERTAS";
	if (tipo == "parada")     return "PARADAS DE BUS";
	return "OTROS";
}

// Devuelve el nombre del medio de transporte
string nombreMedio(int medio) {
	if (medio == PIE)  return "a pie";
	if (medio == BICI) return "en bicicleta";
	return "en vehiculo";
}

// Escribe los datos de un arco: medios permitidos, si es accesible y si es atajo
void mostrarDatosArco(NodoG* p) {
	cout << p->getPeso() << " m, ";
	if (p->getPie())       cout << "P";	//P = a pie
	if (p->getBici())      cout << "B";	//B = bicicleta
	if (p->getVehiculo())  cout << "V";	//V = vehiculo
	if (p->getAccesible()) cout << ", accesible";
	if (p->getAtajo())     cout << ", atajo";
}

// Opcion 1: muestra los lugares numerados y agrupados por tipo (los cruces no se muestran)
void mostrarLugares(Campus &campus) {
	GrafoLista &g = campus.getGrafo();
	string tipoAnterior = "";			//para saber cuando empieza otro grupo

	cout << "\n--- LUGARES DEL CAMPUS ---\n";
	for (int i = 0; i < campus.getNumLugares(); i++) {	//los lugares son los primeros vertices
		Vertice v = g.getVertice(i);
		if (v.getTipo() != tipoAnterior) {	//empieza un grupo nuevo
			cout << "\n" << tituloDeTipo(v.getTipo()) << "\n";
			tipoAnterior = v.getTipo();
		}
		cout << setw(4) << i + 1 << ". " << v.getNombre() << "\n";	//se numera desde 1
	}
}

// Opcion 2: muestra cada vertice con su lista de adyacencia
void mostrarGrafo(GrafoLista &g) {
	int arcos = 0;						//cuenta los nodos de todas las listas

	cout << "\n--- GRAFO DEL CAMPUS (lista de adyacencia) ---\n";
	cout << "P = a pie, B = bicicleta, V = vehiculo\n";
	for (int i = 0; i < g.getNumVerts(); i++) {	//recorre el vector de vertices
		cout << "\n" << g.getVertice(i).getDato();
		for (NodoG* p = g.getPrimerArco(i); p != NULL; p = p->getPunt()) {	//recorre su lista
			cout << "\n   -> [" << p->getDato() << ": ";
			mostrarDatosArco(p);
			cout << "]";
			arcos++;
		}
		cout << "\n   -> NULL\n";
	}
	cout << "\nVertices: " << g.getNumVerts() << "   Caminos: " << arcos / 2
	     << " (cada uno se guarda en los dos sentidos)\n";
}

// Pide un lugar por su numero y devuelve el numero de vertice
int pedirLugar(Campus &campus, string mensaje) {
	return leerEntero(mensaje, 1, campus.getNumLugares()) - 1;	//el usuario cuenta desde 1 y el vector desde 0
}

// Pide el medio de transporte
int pedirMedio() {
	cout << "Medio: 1. A pie   2. Bicicleta   3. Vehiculo\n";
	return leerEntero("Medio", 1, 3) - 1;	//PIE = 0, BICI = 1, VEHICULO = 2
}

// Pregunta si solo se usan caminos accesibles
bool pedirAccesible() {
	return leerEntero("Solo caminos accesibles para silla de ruedas? 1 = si, 0 = no", 0, 1) == 1;
}

// Opcion 3: calcula y muestra la ruta mas corta con Dijkstra
void mostrarRuta(Campus &campus) {
	GrafoLista &g = campus.getGrafo();

	mostrarLugares(campus);
	cout << "\n";
	int origen = pedirLugar(campus, "Origen");
	int destino = pedirLugar(campus, "Destino");
	if (origen == destino) {			//no hay nada que calcular
		cout << "El origen y el destino son el mismo lugar.\n";
		return;
	}
	int medio = pedirMedio();
	bool accesible = pedirAccesible();

	int* ruta = new int[g.getMaxVerts()];				//vertices por donde pasa la ruta
	NodoG** arcoRuta = new NodoG*[g.getMaxVerts()];		//arco usado para llegar a cada vertice
	double tiempo;										//tiempo total en segundos
	int cantidad = g.dijkstra(origen, destino, medio, accesible, ruta, arcoRuta, tiempo);

	if (cantidad == 0) {				//no estan conectados con ese medio y filtro
		cout << "\nNo existe una ruta " << nombreMedio(medio) << " entre esos lugares.\n";
	} else {
		int distancia = 0;				//suma de los metros de cada arco
		bool pasaBarrioChino = false;	//esa puerta tiene una grada pequena

		cout << "\n--- RUTA MAS CORTA " << nombreMedio(medio) << (accesible ? " (accesible)" : "") << " ---\n";
		for (int i = 0; i < cantidad; i++) {	//recorre la ruta desde el origen
			Vertice v = g.getVertice(ruta[i]);
			cout << setw(3) << i + 1 << ". " << v.getNombre();
			if (arcoRuta[i] != NULL) {	//el origen no tiene arco de llegada
				distancia = distancia + arcoRuta[i]->getPeso();
				cout << "  (+" << arcoRuta[i]->getPeso() << " m" << (arcoRuta[i]->getAtajo() ? ", atajo" : "") << ")";
			}
			cout << "\n";
			if (v.esIgualDato("PUERTA_BARRIO")) {
				pasaBarrioChino = true;
			}
		}
		int segundos = (int)(tiempo + 0.5);		//redondea al segundo mas cercano
		cout << "Distancia: " << distancia << " m\n";
		cout << "Tiempo aproximado: " << segundos / 60 << " min " << segundos % 60 << " s\n";
		if (accesible && pasaBarrioChino) {
			cout << "Aviso: la Puerta del Barrio Chino tiene una grada pequena. Pida ayuda al guardia.\n";
		}
	}
	delete[] ruta;						//libera los vectores
	delete[] arcoRuta;
}

// Opcion 4: muestra a que lugares se puede llegar desde un punto (BFS)
void mostrarAlcanzables(Campus &campus) {
	GrafoLista &g = campus.getGrafo();

	mostrarLugares(campus);
	cout << "\n";
	int inicio = pedirLugar(campus, "Punto de partida");
	int medio = pedirMedio();
	bool accesible = pedirAccesible();

	int* orden = new int[g.getMaxVerts()];	//vertices en el orden en que los visita BFS
	int cantidad = g.bfs(inicio, medio, accesible, orden);
	int lugares = 0;					//cuenta los lugares, sin los cruces

	cout << "\nDesde " << g.getVertice(inicio).getNombre() << " se llega " << nombreMedio(medio)
	     << (accesible ? " (accesible)" : "") << " a:\n";
	for (int i = 1; i < cantidad; i++) {	//empieza en 1 porque orden[0] es el mismo inicio
		Vertice v = g.getVertice(orden[i]);
		if (!v.esCruce()) {				//los cruces solo unen caminos
			lugares++;
			cout << setw(4) << lugares << ". " << v.getNombre() << "\n";
		}
	}
	cout << "Total: " << lugares << " de " << campus.getNumLugares() - 1 << " lugares.\n";
	delete[] orden;						//libera el vector
}

// Opcion 5: muestra los vecinos directos de un lugar (su lista de adyacencia)
void mostrarVecinos(Campus &campus) {
	GrafoLista &g = campus.getGrafo();

	mostrarLugares(campus);
	cout << "\n";
	int v = pedirLugar(campus, "Lugar");
	cout << "\nDesde " << g.getVertice(v).getNombre() << " se llega directo a:\n";
	cout << "(P = a pie, B = bicicleta, V = vehiculo)\n";
	for (NodoG* p = g.getPrimerArco(v); p != NULL; p = p->getPunt()) {	//recorre la lista de adyacencia
		Vertice vecino = g.getVertice(p->getNumDestino());
		cout << "  - " << vecino.getNombre() << (vecino.esCruce() ? " [cruce]" : "") << ": ";
		mostrarDatosArco(p);
		cout << "\n";
	}
}

// Opcion 6: genera y muestra la matriz de adyacencia
void mostrarMatriz(GrafoLista &g) {
	const int COLUMNAS = 14;			//columnas por parte, para que quepa en la consola
	int n = g.getNumVerts();			//la matriz es de n x n
	int** matriz = new int*[n];			//vector de filas

	for (int i = 0; i < n; i++) {		//reserva cada fila
		matriz[i] = new int[n];
	}
	g.generarMatriz(matriz);			//la llena a partir de las listas

	cout << "\n--- MATRIZ DE ADYACENCIA (" << n << " x " << n << ") ---\n";
	cout << "Numero de cada vertice:\n";
	for (int i = 0; i < n; i++) {
		cout << setw(4) << i + 1 << " = " << g.getVertice(i).getDato() << "\n";
	}
	cout << "\nCada celda = metros del camino directo mas corto, con cualquier medio.\n";
	cout << "El punto (.) es un 0: no hay camino directo.\n";

	for (int inicio = 0; inicio < n; inicio = inicio + COLUMNAS) {	//muestra la matriz por partes
		int fin = inicio + COLUMNAS;	//columna donde termina esta parte
		if (fin > n) {					//la ultima parte puede ser mas pequena
			fin = n;
		}
		cout << "\nColumnas " << inicio + 1 << " a " << fin << "\n     ";
		for (int j = inicio; j < fin; j++) {	//encabezado con los numeros de columna
			cout << setw(5) << j + 1;
		}
		cout << "\n     " << string((fin - inicio) * 5, '-') << "\n";
		for (int i = 0; i < n; i++) {	//recorre las filas
			cout << setw(3) << i + 1 << " |";
			for (int j = inicio; j < fin; j++) {	//recorre las columnas de esta parte
				if (matriz[i][j] == 0) {	//no hay camino directo
					cout << setw(5) << ".";
				} else {
					cout << setw(5) << matriz[i][j];
				}
			}
			cout << "\n";
		}
	}

	for (int i = 0; i < n; i++) {		//libera cada fila
		delete[] matriz[i];
	}
	delete[] matriz;					//libera el vector de filas
}

int main() {
	Campus campus;						//el constructor deja el campus cargado
	int op;								//opcion del menu

	do {
		cout << "\n===== RUTAS ESPOCH =====\n"
		     << "1. Ver lugares del campus\n"
		     << "2. Ver el grafo (lista de adyacencia)\n"
		     << "3. Ruta mas corta (Dijkstra)\n"
		     << "4. Lugares alcanzables desde un punto (BFS)\n"
		     << "5. Vecinos directos de un lugar\n"
		     << "6. Ver la matriz de adyacencia\n"
		     << "0. Salir\n";
		op = leerEntero("Opcion", 0, 6);

		if (op == 1) {
			mostrarLugares(campus);
		} else if (op == 2) {
			mostrarGrafo(campus.getGrafo());
		} else if (op == 3) {
			mostrarRuta(campus);
		} else if (op == 4) {
			mostrarAlcanzables(campus);
		} else if (op == 5) {
			mostrarVecinos(campus);
		} else if (op == 6) {
			mostrarMatriz(campus.getGrafo());
		}
	} while (op != 0);
	cout << "Hasta luego.\n";
	return 0;
}
