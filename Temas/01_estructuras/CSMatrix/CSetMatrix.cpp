
#include <iostream>
#include <set>
#include <stdexcept>
using namespace std;

// Cada elemento representa una posición no nula
struct Elemento {
    int fila;
    int columna;
    int valor;
};

// Ordenar primero por fila y luego por columna
struct Comparar {
    bool operator()(const Elemento& a, const Elemento& b) const {
        if (a.fila != b.fila)
            return a.fila < b.fila;

        return a.columna < b.columna;
    }
};

class CSMatrix;

// Objeto auxiliar para permitir m(fila, columna) = valor
class Celda {
private:
    CSMatrix& matriz;
    int fila, columna;

public:
    Celda(CSMatrix& m, int f, int c)
        : matriz(m), fila(f), columna(c) {}

    operator int();

    Celda& operator=(int valor);
};

class CSMatrix {
private:
    int filas;
    int columnas;

    // Almacena únicamente los elementos no nulos
    set<Elemento, Comparar> elementos;

    bool coordenadaValida(int fila, int columna) const {
        return fila >= 0 && fila < filas &&
               columna >= 0 && columna < columnas;
    }

public:
    CSMatrix(int f, int c) {
        if (f <= 0 || c <= 0)
            throw invalid_argument("Dimensiones invalidas");

        filas = f;
        columnas = c;
    }

    // Consultar el valor de una posición
    int get(int fila, int columna) const {
        if (!coordenadaValida(fila, columna))
            throw out_of_range("Coordenada fuera de la matriz");

        Elemento buscado = {fila, columna, 0};

        auto it = elementos.find(buscado);

        if (it != elementos.end())
            return it->valor;

        return 0;
    }

    // Insertar, actualizar o eliminar
    void set(int fila, int columna, int valor) {
        if (!coordenadaValida(fila, columna))
            throw out_of_range("Coordenada fuera de la matriz");

        Elemento buscado = {fila, columna, 0};

        auto it = elementos.find(buscado);

        if (it != elementos.end()) {
            // Si el elemento existe, lo eliminamos
            elementos.erase(it);
        }

        // Si el nuevo valor no es cero, lo insertamos
        if (valor != 0) {
            Elemento nuevo = {fila, columna, valor};
            elementos.insert(nuevo);
        }
    }

    // Acceso para lectura y escritura
    Celda operator()(int fila, int columna) {
        return Celda(*this, fila, columna);
    }

    // Consultar desde una matriz constante
    int operator()(int fila, int columna) const {
        return get(fila, columna);
    }

    // Cantidad de elementos almacenados
    int cantidadElementos() const {
        return elementos.size();
    }
};

// Conversión de Celda a int: lectura
Celda::operator int() {
    return matriz.get(fila, columna);
}

// Asignación a Celda: escritura
Celda& Celda::operator=(int valor) {
    matriz.set(fila, columna, valor);
    return *this;
}

int main() {
    CSMatrix m(4, 5);

    m(0, 2) = 7;
    m(2, 0) = 5;
    m(2, 4) = 9;
    m(3, 3) = 3;

    int a = m(0, 2);
    int b = m(1, 1);

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;

    m(2, 4) = 0;

    cout << "Elementos almacenados: "
         << m.cantidadElementos() << endl;

    return 0;
}
