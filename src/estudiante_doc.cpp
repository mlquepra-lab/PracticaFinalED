/**
 * @file estudiante.cpp
 * @brief clase tiempo
 */

#include <string>
#include <cctype>
#include <vector>
#include <iostream>
#include "estudiante.h"

using namespace std;
/**
 * @brief constructor //de copia
 * @brief es un constructor con parametros
 * @param dni es un string que tiene el dni
 * @param nombre es el nombre
 * @param apellidos son los apellidos

*/
Estudiante::Estudiante(const string& dni, const string& nombre, const string& apellidos) {
    setId(dni);
    setNombre(nombre);
    setApellidos(apellidos);
}
/**
 *  
 * 
 *
 
*/
Estudiante::Estudiante(istream &is){
    is >> *this;
}
/**
 * @brief constructor con parametros
 * @param i es el id
 * @param nom es el nombre
 * @param ap son los apellidos
 * 
*/
Estudiante::Estudiante(string i, string nom, string ap){
    setId(i);
    setNombre(nom);
    setApellidos(ap);
}
/**
 * @brief getter de id
 * @return id

*/
string Estudiante::getId() const{
    return id;
}
/**
 * @brief getter de nombre
 * @return nombre

*/

string Estudiante::getNombre() const{
    return nombre;
}
/**
 * @brief getter de apellidos
 * @return apellidos
*/


string Estudiante::getApellidos() const{
    return apellidos;
}
/**
 * @brief devuelve el nombre completo del estudiante
 * @return el nombre del esudiante y sus apellidos
*/

string Estudiante::getNomCompleto() const{
    return nombre + " " + apellidos;
}

/**
 * @brief setter del atributo id
 * @param i, su valor sera el nuevo valor de id
 */
// ? VERIFICAR FUNCIONAMIENTO RESPECTO A LA IMPLEMENTACIÓN
void Estudiante::setId(const string& i) {
    id = "";    // Si el DNI no es válido, el id queda vacío (no conserva el anterior)

    if (i.length() == 9) {
        bool valido = true;

        for (int j = 0; j < 8 && valido; j++) {
            if (i[j] < '0' || i[j] > '9') {
                valido = false;
            }
        }

        if (valido) {
            int num = stoi(i.substr(0, 8));
            char letra = i[8];

            // Si la letra está en minúscula, la pasamos a mayúscula
            if (letra >= 'a' && letra <= 'z') {
                letra -= 32;
            }

            string letras = "TRWAGMYFPDXBNJZSQVHLCKE";

            if (letra == letras[num % 23]) {
                id = i;
                id[8] = letra;
            }
        }
    }

}

/**
 * @brief cambia el valor del atributo nombre
 * @param nom es el nuevo valor del  atributo nombre
 * */

void Estudiante::setNombre(const string& nom){

    nombre = "";

    if (!nom.empty()){
        vector<string> palabras = extraerPalabras(nom);
        nombre = transformarPalabras(palabras);
        if(nombre == "")
            nombre = "John";
    }
    else
        nombre = "John";
}
/**
 * @brief cambia el valor del atributo apellido
 * @param ap es el nuevo valor del atributo apellido
 * */
void Estudiante::setApellidos(const string& ap){
    if (!ap.empty()){
        vector<string> palabras = extraerPalabras(ap);
        apellidos = transformarPalabras(palabras);
        if(apellidos == "" || apellidos == "-")
            apellidos = "Doe -";
        else if(palabras.size() == 1)
            apellidos += " -";
    }
    else
        apellidos = "Doe -";
}


// ! Bug, Puede haber 2 con misma id
// * Solucion, Usar 2 set en la clase gestora.
// * No diferencia entre mayúsculas y minúsculas.
/**
 * @brief sobrecarga del operador menor que
 * @param otro, estudiante a comparar
 * @return estudiante con menor id*/
bool Estudiante::operator < (const Estudiante &otro) const
{
    bool menor = true;

    if(apellidos != otro.apellidos)
        menor =  (apellidos < otro.apellidos);
    else if(nombre != otro.nombre)
        menor = (nombre < otro.nombre);
    else 
        menor = (id < otro.id);

    return menor;
}

vector<string> Estudiante::extraerPalabras(const string& cadena)
{
    vector<string> palabras;
    string palabra = "";
    bool inicio = false;

    for(int i=0; i<cadena.size();i++) {
        if (cadena[i] == ' '){
            if(inicio) {
                palabras.push_back(palabra);
                inicio = false;
                palabra = "";
            }
                
        }
        if(cadena[i] != ' '){
            inicio=true;
            palabra += cadena[i];
        }
    }
    
    if(inicio)
        palabras.push_back(palabra);

    return palabras;

}

// * No funciona con tildes y ñs
/**
 * @brief toma como parametro un string, convierte las mayusculas a minuscula y minuscula a mayuscula
 * @param palabra, es un string
 */
void Estudiante::procesarPalabra(string& palabra)
{
    if (!palabra.empty()){
        if(palabra[0]>='a' && palabra[0]<='z')
            palabra[0] -= 32;
        for(int i=1;i<palabra.size();i++){
            if(palabra[i]>='A' && palabra[i]<='Z')
                palabra[i] += 32;
        }       
    }

}
/**
 * @brief convierte un vector a sting
 * @param 
 * @return string*/
string Estudiante::transformarPalabras(vector<string> &palabras)
{
    string cadena="";
    for(int i=0;i<palabras.size();i++){
        procesarPalabra(palabras[i]);
        cadena += palabras[i];
        cadena += " ";
    }
    if(!cadena.empty())
        cadena.pop_back();

    return cadena;
}

// * Implementar << y >> 

/**
 * @brief sobrecarga operador >> (flujo de entrada)
 * @param es, un dato de tipo estudiante
 * @param is, flujo de entrada
 * @return flujo de entrada*/
istream& operator>>(istream &is, Estudiante &es){
    string linea;
    string aux;
    int i=0;
    const int PALABRAS_MINIMAS=3;
    bool coma=false;

    getline(is >> ws, linea);
    vector<string> palabras = es.extraerPalabras(linea);

    //Retornamos flujo si el número de palabras no es suficiente
    if(palabras.size()<PALABRAS_MINIMAS){
        es.setApellidos("");
        es.setNombre("");
        es.setId("");
        return is;
    }
        
    
    aux="";
    while (i < palabras.size() && !coma){
        if(palabras[i].back() == ','){
            palabras[i].pop_back();
            coma=true;
        }
        if(!palabras[i].empty()) {
            aux+=palabras[i];
            aux+=" ";
        }

        i++;
    }
    if(!aux.empty())
        aux.pop_back();

    es.setApellidos(aux);
    
    aux="";
    while(i<palabras.size()-1){
        aux+=palabras[i];
        aux+=" ";
        i++;
    }
    if(!aux.empty())
        aux.pop_back();
    es.setNombre(aux);

    es.setId(palabras[i]);
    
    return is;

}
/**
 * @brief sobrecarga del operador << (flujo de salida)
 * @param os, flujo de salida
 * @param es, dato tipo estudiante
 * @return os, flujo e salida*/

ostream& operator<<(ostream &os, const Estudiante &es){

    os << es.apellidos;
    os << ",";
    os << " ";
    os << es.nombre;
    os << " ";
    os << es.id;

    return os;
}
