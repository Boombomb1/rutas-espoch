// GrafoLista.cpp
// Implementacion del TDA Grafo con Lista de Adyacencia, Dijkstra y BFS
#include "GrafoLista.h"
#include "MinHeap.h"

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
			int j = p->getNumDestino();				//columna que le toca a este arco
			if (matriz[i][j] == 0 || p->getPeso() < matriz[i][j]) {	//es el primero, o es mas corto que el anterior
				matriz[i][j] = p->getPeso();		//guarda la distancia
			}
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
// Visita primero los vecinos directos, luego los vecinos de esos, y asi sucesivamente.
// Usa una COLA (primero en entrar, primero en salir) y un vector de visitados. Costo: O(V + E).
int GrafoLista::bfs(int inicio, int medio, bool soloAccesible, int orden[]) {
	int total = getNumVerts();						//cantidad de vertices del grafo
	int frente = 0;									//posicion del siguiente que sale de la cola
	int fin = 0;									//posicion donde entra el siguiente a la cola

	if ((inicio < 0) || (inicio >= total)) {		//vertice incorrecto
		return 0;
	}
	bool* visitado = new bool[total];				//marca los vertices que ya entraron a la cola
	for (int i = 0; i < total; i++) {				//al inicio ninguno esta visitado
		visitado[i] = false;
	}
	visitado[inicio] = true;						//el inicio es el primero en entrar
	orden[fin] = inicio;							//orden[] sirve de cola: los que salen se quedan guardados
	fin++;

	while (frente < fin) {							//repetir mientras la cola tenga elementos
		int actual = orden[frente];					//sale el primero de la cola
		frente++;
		for (NodoG* p = getPrimerArco(actual); p != NULL; p = p->getPunt()) {	//recorre sus vecinos
			int vecino = p->getNumDestino();
			if (p->sePuedeUsar(medio, soloAccesible) && !visitado[vecino]) {	//se puede pasar y es nuevo
				visitado[vecino] = true;			//lo marca para no repetirlo
				orden[fin] = vecino;				//entra al final de la cola
				fin++;
			}
		}
	}
	delete[] visitado;								//libera el vector de apoyo
	return fin;										//cantidad de vertices alcanzables (incluye el inicio)
}
