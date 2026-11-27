//ejercicio 1 - control 2 - aed
#include <iostream>
#include <utility>
using namespace std;

// Criterios de prioridad: prio(a, b) es true si a debe quedar mas arriba que b
struct MayorPrimero {                 // max-heap
    bool operator()(int a, int b) const { return a > b; }
};

struct MenorPrimero {                 // min-heap
    bool operator()(int a, int b) const { return a < b; }
};

// Heap X-ario (cada nodo tiene hasta X hijos) almacenado por niveles en un arreglo
template <typename T, int X, typename Prioridad>
class HeapXario {
private:
    T* datos;
    int capacidad;
    int n;
    Prioridad prio;

public:
    HeapXario(int cap) {
        capacidad = cap;
        n = 0;
        datos = new T[cap];
    }

    ~HeapXario() {
        delete[] datos;
    }

    bool empty() const { return n == 0; }

    int size() const { return n; }

    T top() const { return datos[0]; }

    void printArray() const {
        cout << "[";
        for (int i = 0; i < n; i++) {
            cout << datos[i];
            if (i + 1 < n)
                cout << ", ";
        }
        cout << "]" << endl;
    }

    void push(const T& valor) {

        // Si el heap esta lleno, no insertamos
        if (n == capacidad)
            return;

        // Insertamos en la primera posicion libre
        datos[n] = valor;

        int i = n;
        n++;

        // Subimos mientras tenga mayor prioridad que su padre
        while (i > 0) {

            int parent = (i - 1) / X;

            if (prio(datos[i], datos[parent])) {

                swap(datos[i], datos[parent]);

                i = parent;
            }
            else {
                break;
            }
        }
    }

    void pop() {
        // Si esta vacio, no hacemos nada
        if (n == 0) {
            return;
        }

        // El ultimo elemento pasa a la raiz
        datos[0] = datos[n - 1];

        n--;

        // Si ya no quedan elementos, terminamos
        if (n == 0) {
            return;
        }

        int parent = 0;
        int first;
        int best;

        while (true) {
            // Primera posicion de los hijos
            first = X * parent + 1;

            // Si no tiene hijos, terminamos
            if (first >= n) {
                break;
            }

            // Suponemos que el primer hijo tiene mayor prioridad
            best = first;

            // Buscamos al hijo con mayor prioridad
            for (int j = first + 1; j < first + X && j < n; j++) {

                if (prio(datos[j], datos[best])) {
                    best = j;
                }
            }

            // Comparamos el mejor hijo con el padre
            if (prio(datos[best], datos[parent])) {

                swap(datos[parent], datos[best]);

                // Continuamos desde la posicion del hijo
                parent = best;
            }
            else {
                break;
            }
        }
    }
};

template <int X, typename Prioridad>
void runTest(const int* valores, int cantidad, int pops) {
    HeapXario<int, X, Prioridad> heap(50);

    for (int i = 0; i < cantidad; i++)
        heap.push(valores[i]);

    cout << "Tras insertar:          ";
    heap.printArray();

    for (int k = 0; k < pops; k++)
        heap.pop();

    cout << "Tras " << pops << " pop:             ";
    heap.printArray();

    cout << endl;
}

void runTestBordes() {
    HeapXario<int, 4, MenorPrimero> heap(3);

    heap.pop();                       // heap vacio: no debe hacer nada
    cout << "Pop en vacio:           ";
    heap.printArray();

    heap.push(8);
    heap.push(3);
    heap.push(6);
    heap.push(1);                     // capacidad 3: no se inserta
    cout << "Push en lleno:          ";
    heap.printArray();

    cout << endl;
}

int main() {
    int a[] = {10, 40, 5, 25, 60, 1, 30, 15, 50, 3, 45};
    int b[] = {7, 2, 9, 4, 1, 8, 3};

    cout << "===== TEST 1 (max-heap, X = 3) =====" << endl;
    cout << "Esperado tras insertar: [60, 40, 50, 45, 10, 1, 30, 5, 15, 3, 25]" << endl;
    cout << "Esperado tras 3 pop:    [40, 30, 25, 3, 10, 1, 15, 5]" << endl;
    runTest<3, MayorPrimero>(a, 11, 3);

    cout << "===== TEST 2 (min-heap, X = 3) =====" << endl;
    cout << "Esperado tras insertar: [1, 5, 3, 25, 60, 40, 30, 15, 50, 10, 45]" << endl;
    cout << "Esperado tras 3 pop:    [10, 30, 15, 25, 60, 40, 45, 50]" << endl;
    runTest<3, MenorPrimero>(a, 11, 3);

    cout << "===== TEST 3 (max-heap, X = 2) =====" << endl;
    cout << "Esperado tras insertar: [9, 4, 8, 2, 1, 7, 3]" << endl;
    cout << "Esperado tras 2 pop:    [7, 4, 3, 2, 1]" << endl;
    runTest<2, MayorPrimero>(b, 7, 2);

    cout << "===== TEST 4 (min-heap, X = 4) =====" << endl;
    cout << "Esperado tras insertar: [1, 3, 9, 4, 2, 8, 7]" << endl;
    cout << "Esperado tras 3 pop:    [4, 8, 9, 7]" << endl;
    runTest<4, MenorPrimero>(b, 7, 3);

    cout << "===== TEST 5 (bordes: heap vacio y heap lleno, X = 4) =====" << endl;
    cout << "Esperado pop en vacio:  []" << endl;
    cout << "Esperado push en lleno: [3, 8, 6]" << endl;
    runTestBordes();

    return 0;
}
