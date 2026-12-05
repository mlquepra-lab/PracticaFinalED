/**
 * @file estudiante.h
 * @brief Especificación de la clase estudiante.
 */

#ifndef ESTUDIANTE
#define ESTUDIANTE

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Estudiante{
    private:
        string id;
        string nombre;
        string apellidos;

    static vector<string> extraerPalabras(const string& cadena);

    void procesarPalabra(string& palabra);

    string transformarPalabras(vector<string> &palabras);
    
    public:
    /** 
    * @brief  Constructor con parametros de estudiante.
    * @param dni Código identificador único del estudiante.
    * @param nombre Nombre del estudiante.
    * @param apellidos Apellidos del estudiante.
    */
    Estudiante(const string& dni, const string& nombre, const string& apellidos);

    /**
    * @brief Constructor leyendo desde un flujo de entrada.
    * @param is Flujo de entrada.
    */
    Estudiante(istream &is);

    /**
    * @brief Consultor de id.
    * @return Valor de id.
    */
    string getId() const;

    /**
    * @brief Consultor de nombre.
    * @return Cadena de nombre.
    */
    string getNombre() const;

    /**
    * @brief Consultor de apellidos.
    * @return Cadena de apellidos.
    */
    string getApellidos() const;

    /**
    * @brief Consultor de nombre y apellidos.
    * @return Cadena con el nombre y los apellidos.
    */
    string getNomCompleto() const;
    
    void setId(const string &i);

    void setNombre(const string& nom);

    void setApellidos(const string& ap);

    bool operator < (const Estudiante &otro) const;

    friend istream& operator>>(istream &is, Estudiante &es);

    friend ostream& operator<<(ostream &os, const Estudiante &es);

};

#endif
