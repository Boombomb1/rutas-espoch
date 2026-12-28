// Campus.h
// Carga en el grafo la version reducida del campus de la ESPOCH: 10 lugares y 18 caminos
#ifndef _CAMPUS_H
#define _CAMPUS_H

#include "GrafoLista.h"

class Campus {
private:								//privados de la clase: atributos y metodos de carga
	GrafoLista grafo;					//grafo con el campus

	void agregarLugar(TipoG codigo, std::string nombre, std::string tipo);	//agrega un lugar (vertice)
	void agregarCamino(TipoG a, TipoG b, int metros, std::string medios,
	                   bool accesible, bool atajo, double lento = 1.0);	//agrega un camino de doble sentido
	void agregarSentido(TipoG a, TipoG b, int metros, std::string medios,
	                    bool accesible, bool atajo, double lento);	//agrega el arco en un solo sentido
	void cargarLugares();				//carga los lugares
	void cargarCaminos();				//carga los caminos

public:									//publicos: metodos
	Campus();							//constructor: deja el campus cargado
	GrafoLista& getGrafo();				//devuelve el grafo por referencia
};

#endif
