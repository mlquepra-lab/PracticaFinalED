/**
 * @file asignatura.h
 * @brief Especificación de la clase asignatura.
*/

#ifndef ASIGNATURA
#define ASIGNATURA

#include <iostream>
#include <string>
/**
 * @class Asignatura
 * @brief Gestiona las asignaturas de la base da datos.
*/
class Asignatura {
    
    private:

        std::string nombre;

    public:

    /** 
    * @brief  Constructor con parametros de asignatura.
    * @param nom Nombre de la asignatura.
    */
    Asignatura(std::string nom);

    /** 
    * @brief  Constructor con flujo de entrada.
    * @param is flujo de entrada.
    */
    Asignatura(std::istream &is);

    /**
    * @brief Consultor de nombre.
    * @return Cadena de nombre.
    */
    std::string getNombre() const;


    /**
    * @brief Modificador de nombre.
    *
    * Pone la primera letra de cada palabra del nombre en
    * mayúscula y el resto en minúsculas.
    *
    * @param nom Valor por el que sustituye.
    */
    void setNombre(const std::string& nom);


    /**
    * @brief Sobrecarga del operador <.
    *
    * Calcula la operación según el orden alfabético.
    *
    * @param otro Valor con el que se compara.
    * @return Resultado de instancia < otro.
    */
    bool operator < (const Asignatura &otro) const;

    /**
    * @brief Sobrecarga del operador >>.
    *
    * El formato es:
    * nombre 
    * @param is flujo de datos.
    * @param as Asignatura.
    * @return Devuelve el flujo.
    */
    friend std::istream& operator>>(std::istream &is, Asignatura &as);

    /**
    * @brief Sobrecarga del operador <<.
    *
    * El formato es:
    * nombre
    * @param os flujo de datos.
    * @param es Asignatura.
    * @return Devuelve el flujo.
    */
    friend std::ostream& operator<<(std::ostream &os, const Asignatura &as);

    
};
#endif
