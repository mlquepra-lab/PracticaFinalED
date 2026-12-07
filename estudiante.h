#ifndef ESTUDIANTE__H
#define ESTUDIANTE__H

#include <iostream>
#include <string>
#include <map>
#include <set>
#include <sting>

using namespace std;


class Estudiante {
    private:
    
    //int id;
    string id;
    //funcional nombre;
    
    //map <int ,string> algo;
    //int num_esetudiantes;
    public:

    Estudiante(int id, const string& nombre);//: id(id), nombre(nombre) {}
    
	bool operator<(const Estudiante &otro);
    
    string getId( string nom) const;
    //string getNombre( int id) const;
    void mostrar() const;

};






#endif
