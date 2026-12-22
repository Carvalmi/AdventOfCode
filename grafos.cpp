#include <cstdio>
#include <string>
#include <vector>

using namespace std;

struct Nodo {
    int valor;
    bool visitado;
    vector<int> conexiones;
};

class Grafo {

private:
    vector<Nodo> nodos;

public:

    // comprueba si existe un nodo con ese valor, sino crea uno
    int comprobar_lista(int numero) {
        for (int i = 0; i < nodos.size(); i++) {
            if (nodos[i].valor == numero) {
                return i;
            }
        }

        Nodo nuevo;
        nuevo.valor = numero;
        nuevo.visitado = false;
        nodos.push_back(nuevo);

        return nodos.size() - 1;
    }

    int añadir5(int valor) {
        return valor * 10 + 5;
    }

    int añadir9(int valor) {
        return valor * 10 + 9;
    }

    int multiplicar9(int valor) {
        return valor * 9;
    }

    int multiplicar5(int valor) {
        return valor * 5;
    }

    int dividir(int valor) {
        return valor / 3;
    }

    int sustituir03(int valor) {
        string aux = to_string(valor);

        for (int i = 0; i < aux.length(); i++) {
            if (aux[i] == '0') {
                aux[i] = '3';
            }
        }
        return stoi(aux);
    }

    int sustituir19(int valor) {
        string aux = to_string(valor);

        for (int i = 0; i < aux.length(); i++) {
            if (aux[i] == '1') {
                aux[i] = '9';
            }
        }
        return stoi(aux);
    }

    int octal(int valor) {
        int resultado = 0;
        int posicion = 1;

        while (valor > 0) {
            int resto = valor % 8;
            resultado = resultado + resto * posicion;

            valor = valor / 8;
            posicion = posicion * 10;
        }
        return resultado;
    }

    int bksp(int valor) {
        return valor / 10;
    }
    void conectar(int origen, int numero) {//añade las relaciones entre nodos del grafo
        if (numero < 0 || numero > 9999) {
            return;
        }

        int destino = comprobar_lista(numero);//comprobar si ya exitia

        for (int i = 0; i < nodos[origen].conexiones.size(); i++) {//recorrer las conexiones del nodo para saber si ya habiamos encontrado este enlace
            if (nodos[origen].conexiones[i] == destino) {
                return;
            }
        }
        nodos[origen].conexiones.push_back(destino);// si es nuevo lo añadimos en el vector conexiones que guarda los nodos a los que puede llegar
    }
    void aplicarOperaciones(int origen) {
        int valor = nodos[origen].valor;

        conectar(origen, añadir5(valor));
        conectar(origen, añadir9(valor));
        conectar(origen, multiplicar9(valor));
        conectar(origen, multiplicar5(valor));
        conectar(origen, dividir(valor));
        conectar(origen, sustituir03(valor));
        conectar(origen, sustituir19(valor));
        conectar(origen, octal(valor));
        conectar(origen, bksp(valor));
    }
    int sumarAlcanzables() {
        int suma = 0;

        vector<int> pendientes;//vector para saber que nodos faltan por recorrer

        int inicio = comprobar_lista(0);
        pendientes.push_back(inicio);
        nodos[inicio].visitado = true;

        for (int i = 0; i < pendientes.size(); i++) {
            int actual = pendientes[i];

            suma += nodos[actual].valor;
            aplicarOperaciones(actual);
            int vecino;
            for (int j = 0; j < nodos[actual].conexiones.size(); j++) {//recorrer todas las conexiones 
                vecino = nodos[actual].conexiones[j];

                if (nodos[vecino].visitado == false) {
                    nodos[vecino].visitado = true;
                    pendientes.push_back(vecino);// en caso de ser un valor nuevo, se añade a la lista de nodos que recorreremos
                }
            }
        }
        return suma;
    }
};

int main() {

    Grafo grafo;

    printf("El resultado es: %i\n", grafo.sumarAlcanzables());

    return 0;
}
