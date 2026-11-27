#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Nodo de la matriz dispersa: solo guardamos las casillas que tienen mina
struct Nodo {
    int fila;
    int col;
    int valor;      // 1 = mina
    Nodo* sig;
};

class MatrizDispersa {
private:
    int filas, cols;
    Nodo* cabeza;   // lista enlazada de elementos NO cero

public:
    MatrizDispersa(int f, int c) : filas(f), cols(c), cabeza(nullptr) {}

    ~MatrizDispersa() {
        while (cabeza != nullptr) {
            Nodo* tmp = cabeza;
            cabeza = cabeza->sig;
            delete tmp;
        }
    }

    // Devuelve el valor en (f, c). Si no hay nodo, es 0 (casilla vacia)
    int obtener(int f, int c) const {
        for (Nodo* p = cabeza; p != nullptr; p = p->sig)
            if (p->fila == f && p->col == c)
                return p->valor;
        return 0;
    }

    // Inserta un valor en (f, c). Retorna false si ya habia algo ahi
    bool insertar(int f, int c, int valor) {
        if (f < 0 || f >= filas || c < 0 || c >= cols) return false;
        if (obtener(f, c) != 0) return false;   // ya ocupada
        Nodo* nuevo = new Nodo{f, c, valor, cabeza};
        cabeza = nuevo;
        return true;
    }

    // Coloca 'cantidad' minas en posiciones aleatorias (max 1 por casilla)
    void colocarMinas(int cantidad) {
        if (cantidad > filas * cols) cantidad = filas * cols;
        int colocadas = 0;
        while (colocadas < cantidad) {
            int f = rand() % filas;
            int c = rand() % cols;
            if (insertar(f, c, 1))   // si la casilla estaba ocupada, reintenta
                colocadas++;
        }
    }

    // Imprime el tablero: '*' = mina, '.' = vacio
    void mostrar() const {
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++)
                cout << (obtener(i, j) == 1 ? '*' : '.') << ' ';
            cout << '\n';
        }
    }

    // Imprime solo los nodos guardados (para ver que es dispersa)
    void mostrarNodos() const {
        for (Nodo* p = cabeza; p != nullptr; p = p->sig)
            cout << "(" << p->fila << ", " << p->col << ") -> " << p->valor << '\n';
    }
};

int main() {
    srand(time(nullptr));

    const int N = 5;
    const int MINAS = 5;

    MatrizDispersa tablero(N, N);
    tablero.colocarMinas(MINAS);

    cout << "Tablero " << N << "x" << N << " con " << MINAS << " minas:\n\n";
    tablero.mostrar();

    cout << "\nNodos almacenados (solo las minas):\n";
    tablero.mostrarNodos();

    return 0;
}