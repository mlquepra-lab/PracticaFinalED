#include "estudiante.h"
//#include <string>

using namespace std;

Estudiante::Estudiante(){
    
    //this->algo[id] = nombre;
}
/*
aniadir_est(){
    
}
*/
string Estudiante::getId() const {
    return id;
}

bool Estudiante::operator<(const Estudiante &otro){
	//return this.id<otro.getId();

	int aux, auy;
	aux=stoi(this.id);
	auy=stoi(otro.id);
	
	return aux < auy;

}

/*
string Estudiante::getNombre(int id) const {
    
    string alumno;
    alumno = this.nombre;
    
    //map<int, string> :: iterator it = algo.find(id);
    //auto it = algo.find(id);
    //alumno = it->second;
    
    return alumno;
}
*/
void mostrar() const {
		cout<<"id: "<<this.id<<" nombre: "<<nombre<<endl;
}


