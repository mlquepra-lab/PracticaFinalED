/**
 * @file estudiante.h
 * @brief Especificación de la clase estudiante.
*/

#ifndef ESTUDIANTE
#define ESTUDIANTE

#include <iostream>
#include <string>
#include <vector>

/**
 * @class Estudiante
 * @brief Gestiona los estudiantes de la base da datos.
*/

class Estudiante{
    private:
        std::string id;
        std::string nombre;
        std::string apellidos;

    /**
    * @brief Extra todas las palabras de una cadena.
    *
    * Se entiende por palabra a todo caracter separado
    * por espacios.
    *
    * @param cadena Cadena de la cual se extraen.
    * @return Vector con cada una de las palabras.
    */
    static std::vector<std::string> extraerPalabras(const std::string& cadena);

    /**
    * @brief Pone primer caracter en mayúscula y el retos en minúscula.
    * @param palabra El string que se procesa.
    */
    void procesarPalabra(std::string& palabra);

    /**
    * @brief Transforma las palabras en una cadena.
    *
    * Pone primer caracter en mayúscula y el retos en minúscula.
    *
    * @param palabras Palabras que forman la cadena.
    * @return Cadena de nombre.
    */
    std::string transformarPalabras(std::vector<std::string> &palabras);
    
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

    /**
    * @brief Modificador de id.
    *
    * Si la cadena no es un valor válido no modifica id.
    *
    * @param i valor por el que sustituye.
    */
    void setId(const std::string &i);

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
    * @brief Modificador de apellidos.
    *
    * Pone la primera letra de cada palabra del nombre en
    * mayúscula y el resto en minúsculas.
    *
    * @param ap Valor por el que sustituye.
    */
    void setApellidos(const std::string& ap);

    /**
    * @brief Sobrecarga del operador <.
    *
    * Calcula la operación según el orden alfabético de
    * forma apellidos - nombre - id.
    *
    * @param otro Valor con el que se compara.
    * @return Resultado de instancia < otro.
    */
    bool operator < (const Estudiante &otro) const;

    /**
    * @brief Sobrecarga del operador >>.
    *
    * El formato es:
    * apellido1 apellido2 , nombre id
    * En caso de no haber segundo apellido pone "-".
    * @param is flujo de datos.
    * @param es Estudiante.
    * @return Devuelve el flujo.
    */
    friend std::istream& operator>>(std::istream &is, Estudiante &es);

    /**
    * @brief Sobrecarga del operador <<.
    *
    * El formato es:
    * apellido1 apellido2 , nombre id
    * En caso de no haber segundo apellido pone "-".
    * @param os flujo de datos.
    * @param es Estudiante.
    * @return Devuelve el flujo.
    */
    friend std::ostream& operator<<(std::ostream &os, const Estudiante &es);

};

#endif
