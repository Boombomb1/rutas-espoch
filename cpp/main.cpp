// main.cpp
// RUTAS ESPOCH: como moverse entre los lugares principales del campus
// Grafo con lista de adyacencia, BFS con cola, DFS con pila y Dijkstra con MinHeap (todo hecho a mano)
// Estructura de Datos - Grupo 5: Guaraca Odalis, Lopez Alejandro, Sanchez Jesus, Suarez Mateo

#include <iostream>
#include <iomanip>						//para setw: alinear columnas
#include <fstream>						//para ofstream: crear los archivos CSV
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

// Opcion 1: muestra los lugares numerados
void mostrarLugares(GrafoLista &g) {
	cout << "\n--- LUGARES DEL CAMPUS ---\n";
	for (int i = 0; i < g.getNumVerts(); i++) {	//recorre el vector de vertices
		cout << setw(4) << i + 1 << ". " << g.getVertice(i).getNombre() << "\n";	//se numera desde 1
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
	cout << "\nVertices: " << g.getNumVerts() << "   Aristas: " << arcos / 2
	     << " (cada una se guarda en los dos sentidos)\n";
}

// Opcion 3: genera y muestra la matriz de adyacencia
void mostrarMatriz(GrafoLista &g) {
	int n = g.getNumVerts();			//la matriz es de n x n
	int** matriz = new int*[n];			//vector de filas

	for (int i = 0; i < n; i++) {		//reserva cada fila
		matriz[i] = new int[n];
	}
	g.generarMatriz(matriz);			//la llena a partir de las listas

	cout << "\n--- MATRIZ DE ADYACENCIA (metros; 0 = no hay camino directo) ---\n";
	cout << setw(23) << "";				//espacio sobre los nombres de las filas
	for (int j = 0; j < n; j++) {		//encabezado con los numeros de columna
		cout << setw(5) << j + 1;
	}
	cout << "\n";
	for (int i = 0; i < n; i++) {		//recorre las filas
		cout << setw(3) << i + 1 << ". " << left << setw(18) << g.getVertice(i).getDato() << right;
		for (int j = 0; j < n; j++) {	//recorre las columnas
			cout << setw(5) << matriz[i][j];
		}
		cout << "\n";
	}
	for (int i = 0; i < n; i++) {		//libera cada fila
		delete[] matriz[i];
	}
	delete[] matriz;					//libera el vector de filas
}

// Pide un lugar por su numero y devuelve el numero de vertice
int pedirLugar(GrafoLista &g, string mensaje) {
	return leerEntero(mensaje, 1, g.getNumVerts()) - 1;	//el usuario cuenta desde 1 y el vector desde 0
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

// Escribe los lugares a los que no se pudo llegar (nivel -1) y cuantos son
void mostrarNoAlcanzables(GrafoLista &g, int nivel[]) {
	int cantidad = 0;					//cuenta los no alcanzables

	cout << "Lugares no alcanzables:\n";
	for (int i = 0; i < g.getNumVerts(); i++) {	//revisa todos los vertices
		if (nivel[i] == -1) {			//BFS nunca llego a este
			cout << "  - " << g.getVertice(i).getNombre() << "\n";
			cantidad++;
		}
	}
	if (cantidad == 0) {
		cout << "  Ninguno: se llega a todos los lugares.\n";
	} else {
		cout << "Total: " << cantidad << ". Con ese filtro quedan desconectados del origen.\n";
	}
}

// Opcion 4: recorrido BFS, con el orden de visita y el nivel de cada lugar
void mostrarBFS(GrafoLista &g) {
	mostrarLugares(g);
	cout << "\n";
	int inicio = pedirLugar(g, "Lugar de inicio");
	int medio = pedirMedio();
	bool accesible = pedirAccesible();

	int* orden = new int[g.getNumVerts()];	//vertices en el orden de visita
	int* nivel = new int[g.getNumVerts()];	//nivel de cada vertice
	int cantidad = g.bfs(inicio, medio, accesible, orden, nivel);

	cout << "\n--- BFS " << nombreMedio(medio) << (accesible ? " (accesible)" : "") << " ---\n";
	cout << "Orden  Nivel  Lugar\n";
	for (int i = 0; i < cantidad; i++) {	//recorre en el orden de visita
		cout << setw(5) << i + 1 << setw(7) << nivel[orden[i]] << "  " << g.getVertice(orden[i]).getNombre() << "\n";
	}
	cout << "Nivel = cuantos caminos hay que recorrer desde el inicio (no son metros).\n";
	cout << "Visitados: " << cantidad << " de " << g.getNumVerts() << "\n";
	mostrarNoAlcanzables(g, nivel);
	delete[] orden;						//libera los vectores
	delete[] nivel;
}

// Opcion 5: recorrido DFS, con el orden de visita
void mostrarDFS(GrafoLista &g) {
	mostrarLugares(g);
	cout << "\n";
	int inicio = pedirLugar(g, "Lugar de inicio");
	int medio = pedirMedio();
	bool accesible = pedirAccesible();

	int* orden = new int[g.getNumVerts()];	//vertices en el orden de visita
	int cantidad = g.dfs(inicio, medio, accesible, orden);

	cout << "\n--- DFS " << nombreMedio(medio) << (accesible ? " (accesible)" : "") << " ---\n";
	cout << "Orden  Lugar\n";
	for (int i = 0; i < cantidad; i++) {	//recorre en el orden de visita
		cout << setw(5) << i + 1 << "  " << g.getVertice(orden[i]).getNombre() << "\n";
	}
	cout << "Visitados: " << cantidad << " de " << g.getNumVerts() << "\n";
	delete[] orden;						//libera el vector
}

// Opcion 6: calcula y muestra la ruta mas corta con Dijkstra
void mostrarRuta(GrafoLista &g) {
	mostrarLugares(g);
	cout << "\n";
	int origen = pedirLugar(g, "Origen");
	int destino = pedirLugar(g, "Destino");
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
		cout << "\nNo existe una ruta " << nombreMedio(medio) << (accesible ? " (accesible)" : "")
		     << " entre esos lugares.\n";
	} else {
		int distancia = 0;				//suma de los metros de cada arco

		cout << "\n--- RUTA MAS CORTA " << nombreMedio(medio) << (accesible ? " (accesible)" : "") << " ---\n";
		for (int i = 0; i < cantidad; i++) {	//recorre la ruta desde el origen
			cout << setw(3) << i + 1 << ". " << g.getVertice(ruta[i]).getNombre();
			if (arcoRuta[i] != NULL) {	//el origen no tiene arco de llegada
				distancia = distancia + arcoRuta[i]->getPeso();
				cout << "  (+" << arcoRuta[i]->getPeso() << " m" << (arcoRuta[i]->getAtajo() ? ", atajo" : "") << ")";
			}
			cout << "\n";
		}
		int segundos = (int)(tiempo + 0.5);		//redondea al segundo mas cercano
		cout << "Distancia: " << distancia << " m\n";
		cout << "Tiempo aproximado: " << segundos / 60 << " min " << segundos % 60 << " s\n";
	}
	delete[] ruta;						//libera los vectores
	delete[] arcoRuta;
}

// Opcion 7: muestra los vecinos directos de un lugar
void mostrarVecinos(GrafoLista &g) {
	mostrarLugares(g);
	cout << "\n";
	int v = pedirLugar(g, "Lugar");
	cout << "\nDesde " << g.getVertice(v).getNombre() << " se llega directo a:\n";
	cout << "(P = a pie, B = bicicleta, V = vehiculo)\n";
	for (NodoG* p = g.getPrimerArco(v); p != NULL; p = p->getPunt()) {	//recorre la lista de adyacencia
		cout << "  - " << g.getVertice(p->getNumDestino()).getNombre() << ": ";
		mostrarDatosArco(p);
		cout << "\n";
	}
}

// Opcion 8: muestra el grado de un lugar
void mostrarGrado(GrafoLista &g) {
	mostrarLugares(g);
	cout << "\n";
	int v = pedirLugar(g, "Lugar");
	cout << "\nGrado de " << g.getVertice(v).getNombre() << ": " << g.grado(v)
	     << " (caminos directos que llegan a ese lugar)\n";
}

// Opcion 9: dice si se puede llegar de un lugar a otro
void consultarCamino(GrafoLista &g) {
	mostrarLugares(g);
	cout << "\n";
	int a = pedirLugar(g, "Origen");
	int b = pedirLugar(g, "Destino");
	int medio = pedirMedio();
	bool accesible = pedirAccesible();

	cout << "\n" << (g.existeCamino(a, b, medio, accesible) ? "SI" : "NO") << " existe camino "
	     << nombreMedio(medio) << (accesible ? " (accesible)" : "") << " de " << g.getVertice(a).getNombre()
	     << " a " << g.getVertice(b).getNombre() << ".\n";
}

// Opcion 10: muestra los lugares a los que no se puede llegar desde un origen
void consultarNoAlcanzables(GrafoLista &g) {
	mostrarLugares(g);
	cout << "\n";
	int inicio = pedirLugar(g, "Origen");
	int medio = pedirMedio();
	bool accesible = pedirAccesible();

	int* orden = new int[g.getNumVerts()];	//vertices en el orden de visita
	int* nivel = new int[g.getNumVerts()];	//nivel de cada vertice; -1 = no alcanzable
	g.bfs(inicio, medio, accesible, orden, nivel);
	cout << "\nDesde " << g.getVertice(inicio).getNombre() << ", " << nombreMedio(medio)
	     << (accesible ? " (accesible)" : "") << ":\n";
	mostrarNoAlcanzables(g, nivel);
	delete[] orden;						//libera los vectores
	delete[] nivel;
}

// Opcion 11: crea nodos.csv y aristas.csv con las columnas que reconoce Gephi
void exportarCSV(GrafoLista &g) {
	ofstream nodos("nodos.csv");		//se crean en la carpeta donde se ejecuta el programa
	ofstream aristas("aristas.csv");

	nodos << "Id,Label,Tipo\n";			//encabezado: una fila por vertice
	aristas << "Source,Target,Type,Weight,Label,Medios,Accesible,Atajo\n";	//encabezado: una fila por arista
	for (int i = 0; i < g.getNumVerts(); i++) {	//recorre el vector de vertices
		Vertice v = g.getVertice(i);
		nodos << v.getDato() << ",\"" << v.getNombre() << "\"," << v.getTipo() << "\n";
		for (NodoG* p = g.getPrimerArco(i); p != NULL; p = p->getPunt()) {	//recorre su lista
			if (i < p->getNumDestino()) {	//cada arista esta dos veces: se escribe solo una
				aristas << v.getDato() << "," << p->getDato() << ",Undirected," << p->getPeso() << ","
				        << p->getPeso() << " m," << (p->getPie() ? "P" : "") << (p->getBici() ? "B" : "")
				        << (p->getVehiculo() ? "V" : "") << "," << (p->getAccesible() ? "si" : "no") << ","
				        << (p->getAtajo() ? "si" : "no") << "\n";
			}
		}
	}
	nodos.close();						//termina de escribir y cierra los archivos
	aristas.close();
	if (nodos.fail() || aristas.fail()) {	//no se pudieron crear o escribir
		cout << "\nError: no se pudieron guardar los archivos (estan abiertos en otro programa?).\n";
	} else {
		cout << "\nListo: se crearon nodos.csv y aristas.csv en la carpeta del programa.\n";
		cout << "En Gephi: Archivo > Importar hoja de calculo, primero nodos.csv y luego aristas.csv.\n";
	}
}

int main() {
	Campus campus;						//el constructor deja el campus cargado
	GrafoLista &g = campus.getGrafo();	//referencia al grafo, para no copiarlo
	int op;								//opcion del menu

	do {
		cout << "\n===== RUTAS ESPOCH =====\n"
		     << " 1. Ver lugares del campus\n"
		     << " 2. Ver el grafo (lista de adyacencia)\n"
		     << " 3. Ver la matriz de adyacencia\n"
		     << " 4. Recorrido BFS (anchura, con cola)\n"
		     << " 5. Recorrido DFS (profundidad, con pila)\n"
		     << " 6. Ruta mas corta (Dijkstra con MinHeap)\n"
		     << " 7. Vecinos directos de un lugar\n"
		     << " 8. Grado de un lugar\n"
		     << " 9. Existe camino entre dos lugares?\n"
		     << "10. Lugares no alcanzables desde un origen\n"
		     << "11. Exportar nodos.csv y aristas.csv para Gephi\n"
		     << " 0. Salir\n";
		op = leerEntero("Opcion", 0, 11);

		if (op == 1) {
			mostrarLugares(g);
		} else if (op == 2) {
			mostrarGrafo(g);
		} else if (op == 3) {
			mostrarMatriz(g);
		} else if (op == 4) {
			mostrarBFS(g);
		} else if (op == 5) {
			mostrarDFS(g);
		} else if (op == 6) {
			mostrarRuta(g);
		} else if (op == 7) {
			mostrarVecinos(g);
		} else if (op == 8) {
			mostrarGrado(g);
		} else if (op == 9) {
			consultarCamino(g);
		} else if (op == 10) {
			consultarNoAlcanzables(g);
		} else if (op == 11) {
			exportarCSV(g);
		}
	} while (op != 0);
	cout << "Hasta luego.\n";
	return 0;
}
