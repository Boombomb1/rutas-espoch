// Vertice.h
// Define el tipo de dato que guardan los vertices (TipoG) y el TDA Vertice
// Un vertice es un punto del campus: un lugar (FIE, Biblioteca...) o un cruce de caminos
#ifndef _VERTICE_H
#define _VERTICE_H

#include <string>
#include <cstddef>						//para NULL

typedef std::string TipoG;				//dato que identifica a cada vertice (aqui: un codigo como "FIE")

class Vertice {
private:								//privados de la clase: atributos
	TipoG dato;							//codigo del vertice (ej. "FIE"), no se repite
	int num;							//numero del vertice = posicion en el vector de vertices
	std::string nombre;					//nombre completo que ve el usuario
	std::string tipo;					//facultad, bar, entrada... o "cruce"

public:									//publicos: metodos
	Vertice();							//vertice vacio
	Vertice(TipoG d, int n, std::string nom, std::string t);	//vertice con todos sus datos
	void setDato(TipoG d);				//actualiza el codigo
	void setNum(int n);					//actualiza el numero
	void setNombre(std::string nom);	//actualiza el nombre
	void setTipo(std::string t);		//actualiza el tipo
	TipoG getDato();					//devuelve el codigo
	int getNum();						//devuelve el numero
	std::string getNombre();			//devuelve el nombre
	std::string getTipo();				//devuelve el tipo
	bool esIgualDato(TipoG d);			//compara el codigo con el recibido
	bool esCruce();						//true si solo une caminos (no se elige como origen ni destino)
};

#endif
