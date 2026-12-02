/**
 * @file estudiante.h
 * @brief Especificación de la clase estudiante.
 */

#ifndef ESTUDIANTE
#define ESTUDIANTE

#include <iostream>
#include <string>
#include <set>
#include <utility>

using namespace std;

class Estudiante{
    private:
        pair<unsigned,char> dni;
        string nombre;
        string apellidos;
    
    public:

    /** 
    * @brief  Constructor con parametros de estudiante
    * @param dni DNI del estudiante (unicidad controlarlada en SistemaMatriculas)
    * @param nombre Nombre del estudiante.
    * @param apellidos Apellidos del estudiante.
    */
    Estudiante(string& dni, string& nombre, string& apellidos);

    /**
    * 
    */
    int getDni() const;

    string getNombre() const;

    string getApellidos() const;

    string getNomCompleto() const;

    void setDni(string& dni);
    void setNombre(const string& nombre);
    void setApellidos(const string& apellidos);

}

#endif
