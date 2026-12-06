#include <string>
#include <vector>
#include "utils.h"

using namespace std;

vector<string> extraerPalabras(const string& cadena)
{
    vector<string> palabras;
    string palabra = "";
    bool inicio = false;

    for(size_t i=0; i<cadena.size();i++) {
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
void procesarPalabra(string& palabra)
{
    if (!palabra.empty()){
        if(palabra[0]>='a' && palabra[0]<='z')
            palabra[0] -= 32;
        for(size_t i=1;i<palabra.size();i++){
            if(palabra[i]>='A' && palabra[i]<='Z')
                palabra[i] += 32;
        }       
    }

}

string transformarPalabras(vector<string> &palabras)
{
    string cadena="";
    for(size_t i=0;i<palabras.size();i++){
        procesarPalabra(palabras[i]);
        cadena += palabras[i];
        cadena += " ";
    }
    if(!cadena.empty())
        cadena.pop_back();

    return cadena;
}