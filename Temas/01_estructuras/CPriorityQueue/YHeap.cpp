#include <iostream>
#include <vector>
using namespace std;

struct Greater {
    bool operator()(int a, int b) {
        return a > b;
    }
};

struct Less {
    bool operator()(int a, int b) {
        return a < b;
    }
};


class YHeap {
private:
    vector<int> heap;

public:
    ~YHeap() { // PENDIENTE

    }

    void sift_up() {

        int last_node = heap.size() - 1;  // índice del último nodo

        // Comparaciones
        Greater gt;
        int parent; // índice del padre

        while (last_node > 0) { // manejamos el caso donde last_node = 0, es decir, agregamos el primer elemento al heap
            parent = (last_node - 1) / 2; // índice del padre

            if (!gt(heap[last_node], heap[parent])) { // si el criterio se cumple, nos detenemos
                break;
            }
            else {                                    // si no, seguimos reorganizando
                swap(heap[last_node], heap[parent]);
            }

            last_node = parent; // actualizamos los índices para ir subiendo
        }
    }

    void push(int n) {
        heap.push_back(n); // agregar el elemento 
        sift_up();         // reorganizar el heap según el criterio
    }

    void sift_down() {
        Greater gt;
        
        int parent = 0; // empezamos en la raíz
        int left;
        int right;

        int max;
        
        while (parent < heap.size() - 1) {

            left = (parent * 2) + 1;
            right = (parent * 2) + 2;
            
            // Comparamos los hijos y guardamos el mayor
            if (gt(heap[left], heap[right])) {
                max = left;
            }
            else {
                max = right;
            }

            // Comparamos el hijo mayor con el padre
            if (gt(heap[max], heap[parent])) {
                swap(heap[max], heap[parent]);
            }

            parent = max;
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
};

int main() {

    return 0;
}