#ifndef COMPANERO
#define COMPANERO

#include <string>

using namespace std;

class Companero{
    private:
        string dni;
        int numAsigCompartidas;

    public:
        Companero(string dni, int numAsigCompartidas);

        string getDni() const;
        int getNumAsigCompartidas() const;

        void setNumAsigCompartidas(int cantidad);
};

#endif