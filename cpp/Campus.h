// Campus.h
// Carga en el grafo los lugares, cruces y caminos de la ESPOCH (los mismos de data/campus.json)
#ifndef _CAMPUS_H
#define _CAMPUS_H

#include "GrafoLista.h"

class Campus {
private:								//privados de la clase: atributos y metodos de carga
	GrafoLista grafo;					//grafo con todo el campus
	int numLugares;						//cantidad de lugares, sin contar los cruces

	void setNumLugares(int n);			//actualiza la cantidad de lugares
	void agregarLugar(TipoG codigo, std::string nombre, std::string tipo);	//agrega un lugar que se puede elegir
	void agregarCruce(TipoG codigo, std::string nombre);	//agrega un cruce: solo une caminos
	void agregarCamino(TipoG a, TipoG b, int metros, std::string medios,
	                   bool accesible, bool atajo, double lento = 1.0);	//agrega un camino de doble sentido
	void agregarSentido(TipoG a, TipoG b, int metros, std::string medios,
	                    bool accesible, bool atajo, double lento);	//agrega el arco en un solo sentido
	void cargarLugares();				//carga los lugares
	void cargarCruces();				//carga los cruces
	void cargarCaminos();				//carga los caminos

public:									//publicos: metodos
	Campus();							//constructor: deja el campus cargado
	GrafoLista& getGrafo();				//devuelve el grafo por referencia
	int getNumLugares();				//devuelve la cantidad de lugares
};

#endif
