/**
 * @file estudiante.h
 * @brief Especificación de la clase estudiante.
 */

#ifndef ESTUDIANTE
#define ESTUDIANTE

#include <iostream>
#include <string>
#include <set>

class Estudiante{
    private:
        std::string id;
        std::string nombre;
        std::string apellido1;
        std::string apellido2;
    

    /**
    * @brief Modificador de id.
    * @param i Nuevo id.
    */
    void setId(const std::string& i);


    static std::vector<std::string> extraerPalabras(const string& cadena);

    public:

    /** 
    * @brief  Constructor con parametros de estudiante.
    * @param i Código identificador único del estudiante.
    * @param nom Nombre del estudiante.
    * @param ape Apellidos del estudiante.
    */
    Estudiante(string& i, string& nom, string& ape1, string& ape2);

    /**
    * @brief Consultor de id.
    * @return Valor de id.
    */
    int getId() const;

    /**
    * @brief Consultor de nombre.
    * @return Cadena de nombre.
    */
    string getNombre() const;

    /**
    * @brief Consultor de apellido1.
    * @return Cadena de apellido1.
    */
    string getApellido1() const;

    /**
    * @brief Consultor de apellido2.
    * @return Cadena de apellido2.
    */
    string getApellido2() const;

    /**
    * @brief Consultor de nombre y apellidos.
    * @return Cadena con el nombre y los apellidos.
    */
    string getNomCompleto() const;


    // ! SI MODIFICO ALGO ROMPO ORDEN
    /**
    * @brief Modificador de nombre.
    * @param nombre Nuevo nombre.
    */
    void setNombre(const string& nom);

    /**
    * @brief Modificador de apellidos.
    * @param ap Nuevos apellidos.
    */
    void setApellidos(const string& ap);

    bool operator < (const Estudiante &otro) const;

    friend istream& operator>>(istream &is, Estudiante &es);

    friend ostream& operator<<(ostream &os, const Estudiante &es);

}

#endif
