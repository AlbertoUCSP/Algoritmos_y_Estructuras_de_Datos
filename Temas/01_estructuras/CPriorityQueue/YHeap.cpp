#include <iostream>
#include <vector>
#include <cassert>
using namespace std;
template<typename T>
struct Greater {
    bool operator()(T a, T b) {
        return a > b;
    }
};
template<typename T>
struct Less {
    bool operator()(T a, T b) {
        return a < b;
    }
};


template<typename T, typename Ord = Greater<T>>
// T: Tipo de dato almacenado
// Ord: Tipo de comparador, para min heap o max heap
class YHeap {
private:
    vector<T> heap;
    Ord ord;

public:
    // Destructor innecesario ya que vector administra su propia memoria 

    void sift_up() {

        int last_node = heap.size() - 1;  // índice del último nodo, asi lo reordenaremos

        // Comparaciones
        int parent; // índice del padre

        while (last_node > 0) { // manejamos el caso donde last_node = 0, es decir, agregamos el primer elemento al heap(evitamos el reordenamiento con un solo elemento)
            parent = (last_node - 1) / 2; // índice del padre

            if (!ord(heap[last_node], heap[parent])) { // si el criterio se cumple, nos detenemos
                break;
            }
            else {                                    // si no, seguimos reorganizando
                swap(heap[last_node], heap[parent]);
            }

            last_node = parent; // actualizamos los índices para ir subiendo y reorganizando
        }
    }

    void push(T n) {
        heap.push_back(n); // agregar el elemento 
        sift_up();         // reorganizar el heap según el criterio
    }

    void sift_down() {
        
        int parent = 0; // empezamos en la raíz
        int left;
        int right;

        int max;
        
        while (true) {

            /**ANALIZANDO LOS HIJOS**/
            // Un hijo existe si su índice es menor que heap.size()

            // Calculamos los índices de los hijos
            left = (parent * 2) + 1;
            right = (parent * 2) + 2;

            // Caso 1: No hay hijos
            if (left >= heap.size()) {
                break;
            }

            // Caso 2: Ambos hijos
            if (right < heap.size()) {
                max = ord(heap[left], heap[right]) ? left : right;
            }
            // Caso 3: Solo hay hijo izquierdo
            else {
                max = left;
            }

            // Comparamos el hijo mayor con el padre
            if (ord(heap[max], heap[parent])) {
                swap(heap[max], heap[parent]);
                parent = max;
            }
            else {
                break;
            }
        }
    }

    void pop() {
        if (heap.empty()) {
            return;
        }
        else {
            swap(heap[0],heap[heap.size() - 1]); // intercambiamos la raíz con el último elemento del heap/array
            heap.pop_back(); // eliminamos la raíz
            sift_down();     // reorganizamos el heap según el criterío
        }
        
    }

    T& top() {
        assert(!heap.empty()); // verificamos si hay elementos en el heap antes de devolver el top
        return heap[0];
    }

    bool empty() {
        return heap.empty();
    }

    int size() {
        return heap.size();
    }
};

int main() {

    cout << "========== MAX HEAP ==========" << endl;

    YHeap<int, Greater<int>> maxHeap;

    maxHeap.push(10);
    maxHeap.push(30);
    maxHeap.push(5);
    maxHeap.push(20);
    maxHeap.push(40);

    cout << "Top: " << maxHeap.top() << endl; 
    cout << "Size: " << maxHeap.size() << endl;

    maxHeap.pop();

    cout << "Despues de pop(): " << maxHeap.top() << endl;
    cout << "Size: " << maxHeap.size() << endl;

    maxHeap.push(50);

    cout << "Despues de push(50): " << maxHeap.top() << endl;

    cout << "\nElementos eliminados del MaxHeap:" << endl;

    while (!maxHeap.empty()) {
        cout << maxHeap.top() << " ";
        maxHeap.pop();
    }


    cout << "\n\n========== MIN HEAP ==========" << endl;

    YHeap<int, Less<int>> minHeap;

    minHeap.push(10);
    minHeap.push(30);
    minHeap.push(5);
    minHeap.push(20);
    minHeap.push(40);

    cout << "Top: " << minHeap.top() << endl;
    cout << "Size: " << minHeap.size() << endl;

    cout << "\nElementos eliminados del MinHeap:" << endl;

    while (!minHeap.empty()) {
        cout << minHeap.top() << " ";
        minHeap.pop();
    }

    cout << "\n\n========== PRUEBAS COMPLETADAS ==========" << endl;

    return 0;
}