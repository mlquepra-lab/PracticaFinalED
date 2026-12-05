/**
 * @file estudiante.h
 * @brief Especificación de la clase estudiante.
 */

#ifndef ESTUDIANTE
#define ESTUDIANTE

#include <iostream>
#include <string>
#include <vector>

class Estudiante{
    private:
        std::string id;
        std::string nombre;
        std::string apellidos;



    static std::vector<std::string> extraerPalabras(const std::string& cadena);

    void procesarPalabra(std::string& palabra);

    std::string transformarPalabras(std::vector<std::string> &palabras);
    
    public:

    /** 
    * @brief  Constructor con parametros de estudiante.
    * @param i Código identificador único del estudiante.
    * @param nom Nombre del estudiante.
    * @param ape Apellidos del estudiante.
    */
    Estudiante(std::istream &is);

    /**
    * @brief Consultor de id.
    * @return Valor de id.
    */
    std::string getId() const;

    /**
    * @brief Consultor de nombre.
    * @return Cadena de nombre.
    */
    std::string getNombre() const;

    /**
    * @brief Consultor de apellidos.
    * @return Cadena de apellidos.
    */
    std::string getApellidos() const;

    /**
    * @brief Consultor de nombre y apellidos.
    * @return Cadena con el nombre y los apellidos.
    */
    std::string getNomCompleto() const;
    
    void setId(const std::string &i);

    void setNombre(const std::string& nom);

    void setApellidos(const std::string& ap);

    bool operator < (const Estudiante &otro) const;

    friend std::istream& operator>>(std::istream &is, Estudiante &es);

    friend std::ostream& operator<<(std::ostream &os, const Estudiante &es);

};

#endif
