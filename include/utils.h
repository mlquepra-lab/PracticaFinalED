#ifndef UTILS
#define UTILS

#include <string>
#include <vector>

/**
* @brief Extra todas las palabras de una cadena.
*
* Se entiende por palabra a todo caracter separado
* por espacios.
*
* @param cadena Cadena de la cual se extraen.
* @return Vector con cada una de las palabras.
*/
std::vector<std::string> extraerPalabras(const std::string& cadena);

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

#endif