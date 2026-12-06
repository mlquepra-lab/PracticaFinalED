#include "asignatura.h"
#include "utils.h"
using namespace std;

Asignatura::Asignatura(istream &is){
    is >> *this;
}

Asignatura::Asignatura(string nom){
    setNombre(nom);
}

string Asignatura::getNombre() const{
    return nombre;
}

void Asignatura::setNombre(const string& nom){

    nombre = "";

    if (!nom.empty()){
        vector<string> palabras = extraerPalabras(nom);
        nombre = transformarPalabras(palabras);
        if(nombre == "")
            nombre = "Indeterminado";
    }
    else{
        nombre = "Indeterminado";
    }
}

istream& operator>>(istream &is, Asignatura &as){
    string linea;
    const int PALABRAS_MINIMAS=1;

    getline(is >> ws, linea);
    vector<string> palabras = extraerPalabras(linea);

    //Retornamos flujo si el número de palabras no es suficiente
    if(palabras.size()<PALABRAS_MINIMAS){
        as.setNombre("");
        return is;
    }

    as.setNombre(linea);
    
    return is;

}

ostream& operator<<(ostream &os, const Asignatura &as){

    os << as.nombre;

    return os;
}


bool Asignatura::operator < (const Asignatura &otro) const
{
    return nombre < otro.nombre;
}
