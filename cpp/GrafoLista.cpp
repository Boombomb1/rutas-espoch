// GrafoLista.cpp
// Implementacion del TDA Grafo con Lista de Adyacencia, Dijkstra y BFS
#include "GrafoLista.h"
#include "MinHeap.h"
#include "Cola.h"
#include "Pila.h"

const double INFINITO = 1e18;						//tiempo inicial de los vertices a los que aun no se llega

GrafoLista::GrafoLista(int v) {						//constructor conociendo cantidad maxima de vertices
	setMaxVerts(v);									//cantidad maxima de vertices
	setNumVerts(0);									//al inicio el grafo no tiene vertices
	verts = new Vertice[v];							//inicializa vector de vertices con v elementos
	arcos = new ListaG*[v];							//vector de punteros a listas
	for (int i = 0; i < v; i++) {					//recorre vector de arcos
		arcos[i] = new ListaG;						//a cada elemento del vector le asigna una lista
	}
}

GrafoLista::~GrafoLista() {							//destructor
	for (int i = 0; i < getMaxVerts(); i++) {		//recorre vector de arcos
		arcos[i]->anula();							//libera los nodos de la lista
		delete arcos[i];							//libera la lista
	}
	delete[] arcos;									//libera el vector de listas
	delete[] verts;									//libera el vector de vertices
}

void GrafoLista::setMaxVerts(int n) {				//actualiza cantidad maxima de vertices
	maxVerts = n;
}

void GrafoLista::setNumVerts(int n) {				//actualiza numero de vertices
	numVerts = n;
}

int GrafoLista::getMaxVerts() {						//devuelve cantidad maxima de vertices
	return maxVerts;
}

int GrafoLista::getNumVerts() {						//devuelve cantidad de vertices
	return numVerts;
}

Vertice GrafoLista::getVertice(int va) {			//retorna los atributos del vertice conociendo su numero
	if ((va < 0) || (va >= getNumVerts())) {		//numero de vertice incorrecto
		Vertice x;
		return x;									//como el vertice no existe, devuelve vertice vacio
	}
	return verts[va];								//devuelve atributos del vertice
}

int GrafoLista::getNumVertice(TipoG v) {			//determina el numero de un vertice conociendo su codigo
	int i;											//var para recorrer vertices del grafo
	bool enc = false;								//var bandera para indicar si se encuentra

	for (i = 0; (i < getNumVerts()) && !enc;) {		//ciclo de recorrido de vertices del grafo
		enc = verts[i].esIgualDato(v);				//comprueba si el vertice tiene el codigo buscado
		if (!enc) {									//aun no se encuentra
			i++;									//continua la busqueda
		}
	}
	return (enc ? i : -1);							//retorna i si se encontro, o -1 si no existe
}

bool GrafoLista::nuevoVertice(TipoG v, std::string nombre, std::string tipo) {	//crea un nuevo vertice
	if (getNumVertice(v) >= 0) {					//ya existe un vertice con ese codigo
		return false;
	}
	if (getNumVerts() >= getMaxVerts()) {			//ya no hay espacio en el vector
		return false;
	}
	verts[getNumVerts()] = Vertice(v, getNumVerts(), nombre, tipo);	//incorpora el vertice al vector
	setNumVerts(getNumVerts() + 1);					//incrementa cantidad de vertices existentes
	return true;
}

NodoG* GrafoLista::setArco(TipoG a, TipoG b, int metros) {	//crea un arco de a hacia b
	int va = getNumVertice(a);						//calcula numero de vertice del origen
	int vb = getNumVertice(b);						//calcula numero de vertice del destino

	if ((va < 0) || (vb < 0) || (metros <= 0)) {	//falta un vertice o la distancia es incorrecta
		return NULL;								//Dijkstra solo es correcto si no hay pesos negativos
	}
	NodoG* nuevo = new NodoG(b, vb, metros);		//construye el arco
	arcos[va]->insertarAlFinal(nuevo);				//lo agrega en la lista de adyacencia del origen
	return nuevo;									//lo devuelve para completar medios, accesible y atajo
}

NodoG* GrafoLista::getPrimerArco(int va) {			//devuelve el primer arco que sale del vertice va
	if ((va < 0) || (va >= getNumVerts())) {		//numero de vertice incorrecto
		return NULL;
	}
	return arcos[va]->getPrimero();
}

// MATRIZ DE ADYACENCIA
// Fila = vertice de origen, columna = vertice de destino. Ocupa O(V^2) aunque casi todo sea 0;
// la lista ocupa O(V + E), por eso Dijkstra y BFS trabajan con la lista.
void GrafoLista::generarMatriz(int** matriz) {
	for (int i = 0; i < getNumVerts(); i++) {		//recorre las filas
		for (int j = 0; j < getNumVerts(); j++) {	//recorre las columnas
			matriz[i][j] = 0;						//al inicio no hay ningun camino
		}
		for (NodoG* p = getPrimerArco(i); p != NULL; p = p->getPunt()) {	//recorre la lista del vertice i
			matriz[i][p->getNumDestino()] = p->getPeso();	//la columna es el destino del arco
		}
	}
}

// DIJKSTRA CON MINHEAP
// Peso de un arco = distancia / velocidad del medio = segundos que toma recorrerlo.
// Siempre se procesa el vertice pendiente con menor tiempo acumulado. Como no hay pesos negativos,
// cuando un vertice sale del MinHeap su tiempo ya es definitivo. Costo: O((V + E) log V).
int GrafoLista::dijkstra(int origen, int destino, int medio, bool soloAccesible,
                         int ruta[], NodoG* arcoRuta[], double &tiempo) {
	int total = getNumVerts();						//cantidad de vertices del grafo
	int cantidad = 0;								//vertices que tiene la ruta encontrada

	tiempo = 0;										//por defecto, sin ruta
	if ((origen < 0) || (origen >= total) || (destino < 0) || (destino >= total)) {	//vertices incorrectos
		return 0;
	}

	double* tiempos = new double[total];			//mejor tiempo conocido hasta cada vertice
	int* anterior = new int[total];					//vertice desde el que se llego a cada uno
	NodoG** llegada = new NodoG*[total];			//arco por el que se llego a cada uno
	bool* terminado = new bool[total];				//true si su tiempo ya es definitivo
	MinHeap pendientes(total);						//vertices por procesar, ordenados por tiempo

	for (int i = 0; i < total; i++) {				//1. al inicio todos estan a tiempo infinito
		tiempos[i] = INFINITO;
		anterior[i] = -1;
		llegada[i] = NULL;
		terminado[i] = false;
	}
	tiempos[origen] = 0;							//menos el origen, que esta a tiempo 0
	pendientes.insertar(origen, 0);

	while (!pendientes.estaVacio() && !terminado[destino]) {	//termina cuando el destino es definitivo
		int actual = pendientes.extraerMin();		//2. saca el vertice pendiente con menor tiempo

		if (!terminado[actual]) {					//puede estar repetido en el heap: solo vale la primera vez
			terminado[actual] = true;				//su tiempo ya es definitivo

			//3. relajacion: se llega mas rapido a cada vecino pasando por el actual?
			for (NodoG* p = getPrimerArco(actual); p != NULL; p = p->getPunt()) {	//recorre la lista de adyacencia
				if (p->sePuedeUsar(medio, soloAccesible)) {		//ignora los arcos que no sirven
					int vecino = p->getNumDestino();			//vertice al que lleva el arco
					double nuevo = tiempos[actual] + p->calcularTiempo(medio);	//tiempo pasando por el actual
					if (nuevo < tiempos[vecino]) {				//se encontro un camino mejor
						tiempos[vecino] = nuevo;				//guarda el nuevo tiempo
						anterior[vecino] = actual;				//recuerda de donde se vino
						llegada[vecino] = p;					//recuerda por que arco
						pendientes.insertar(vecino, nuevo);		//queda pendiente con su nueva prioridad
					}
				}
			}
		}
	}

	if (terminado[destino]) {						//4. si se llego al destino, se arma la ruta
		for (int v = destino; v != -1; v = anterior[v]) {	//cuenta los vertices desde el destino hacia atras
			cantidad++;
		}
		int pos = cantidad - 1;						//la ruta se llena desde el final
		for (int v = destino; v != -1; v = anterior[v]) {	//vuelve a recorrerla hacia atras
			ruta[pos] = v;							//vertice de la ruta
			arcoRuta[pos] = llegada[v];				//arco usado para llegar (NULL en el origen)
			pos--;
		}
		tiempo = tiempos[destino];					//tiempo total en segundos
	}

	delete[] tiempos;								//libera los vectores de apoyo
	delete[] anterior;
	delete[] llegada;
	delete[] terminado;
	return cantidad;								//0 si no existe ninguna ruta
}

// BFS (RECORRIDO EN ANCHURA)
// Visita primero los vecinos directos (nivel 1), luego los vecinos de esos (nivel 2), y asi sucesivamente.
// Usa una COLA y marca los visitados para no repetirlos ni quedarse dando vueltas en un ciclo. Costo: O(V + E).
// El nivel cuenta caminos, no metros: BFS no da la ruta mas corta en distancia (para eso esta Dijkstra).
int GrafoLista::bfs(int inicio, int medio, bool soloAccesible, int orden[], int nivel[]) {
	int cantidad = 0;								//vertices visitados
	Cola cola;										//vertices descubiertos que esperan su turno

	for (int i = 0; i < getNumVerts(); i++) {		//al inicio ninguno esta visitado
		nivel[i] = -1;								//nivel -1 = no visitado
	}
	if ((inicio < 0) || (inicio >= getNumVerts())) {	//vertice incorrecto
		return 0;
	}
	nivel[inicio] = 0;								//el inicio esta en el nivel 0
	cola.encolar(inicio);							//es el primero en entrar

	while (!cola.estaVacia()) {						//repetir mientras la cola tenga elementos
		int actual = cola.desencolar();				//sale el primero de la cola
		orden[cantidad] = actual;					//se registra la visita
		cantidad++;
		for (NodoG* p = getPrimerArco(actual); p != NULL; p = p->getPunt()) {	//recorre sus vecinos
			int vecino = p->getNumDestino();
			if (p->sePuedeUsar(medio, soloAccesible) && nivel[vecino] == -1) {	//se puede pasar y es nuevo
				nivel[vecino] = nivel[actual] + 1;	//esta un nivel mas lejos que el actual (queda visitado)
				cola.encolar(vecino);				//espera su turno al final de la cola
			}
		}
	}
	return cantidad;								//incluye el inicio
}

// DFS (RECORRIDO EN PROFUNDIDAD)
// Avanza por un camino hasta donde se pueda; cuando no hay vecinos nuevos, regresa al vertice anterior.
// Usa una PILA: el tope es el vertice donde se esta y debajo queda el camino para regresar.
int GrafoLista::dfs(int inicio, int medio, bool soloAccesible, int orden[]) {
	int cantidad = 0;								//vertices visitados
	Pila pila;										//camino desde el inicio hasta el vertice actual

	if ((inicio < 0) || (inicio >= getNumVerts())) {	//vertice incorrecto
		return 0;
	}
	bool* visitado = new bool[getNumVerts()];		//marca los vertices ya visitados
	for (int i = 0; i < getNumVerts(); i++) {		//al inicio ninguno esta visitado
		visitado[i] = false;
	}
	visitado[inicio] = true;						//se visita el inicio
	orden[cantidad] = inicio;
	cantidad++;
	pila.apilar(inicio);

	while (!pila.estaVacia()) {						//repetir mientras haya camino para regresar
		int actual = pila.verTope();				//vertice donde se esta (no se saca todavia)
		int siguiente = -1;							//primer vecino sin visitar (-1 = no hay)

		for (NodoG* p = getPrimerArco(actual); p != NULL && siguiente == -1; p = p->getPunt()) {	//lo busca
			if (p->sePuedeUsar(medio, soloAccesible) && !visitado[p->getNumDestino()]) {
				siguiente = p->getNumDestino();		//encontrado: termina el ciclo
			}
		}
		if (siguiente != -1) {						//hay por donde avanzar
			visitado[siguiente] = true;				//se visita el vecino
			orden[cantidad] = siguiente;
			cantidad++;
			pila.apilar(siguiente);					//ahora se esta en ese vecino
		} else {									//no hay vecinos nuevos
			pila.desapilar();						//regresa al vertice anterior
		}
	}
	delete[] visitado;								//libera el vector de apoyo
	return cantidad;								//incluye el inicio
}

// GRADO: como el grafo no es dirigido, es la cantidad de nodos de su lista de adyacencia
int GrafoLista::grado(int va) {
	int cantidad = 0;								//contador de arcos

	if ((va < 0) || (va >= getNumVerts())) {		//numero de vertice incorrecto
		return -1;
	}
	for (NodoG* p = getPrimerArco(va); p != NULL; p = p->getPunt()) {	//recorre la lista
		cantidad++;
	}
	return cantidad;
}

// EXISTE CAMINO: hay camino de va a vb si BFS desde va llega a vb
bool GrafoLista::existeCamino(int va, int vb, int medio, bool soloAccesible) {
	if ((va < 0) || (va >= getNumVerts()) || (vb < 0) || (vb >= getNumVerts())) {	//vertices incorrectos
		return false;
	}
	int* orden = new int[getNumVerts()];			//orden de visita (aqui no se usa)
	int* nivel = new int[getNumVerts()];			//nivel de cada vertice
	bfs(va, medio, soloAccesible, orden, nivel);	//recorre desde va
	bool existe = (nivel[vb] != -1);				//-1 = no se llego
	delete[] orden;									//libera los vectores
	delete[] nivel;
	return existe;
}
