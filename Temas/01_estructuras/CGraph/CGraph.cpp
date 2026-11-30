#include <iostream>
#include <vector>
#include <list>
using namespace std;

struct Edge {

    // Atributos para conectar vértices entre si (desde A hasta B)
    int from;   // vértice A (desde)
    int to;     // vértice B (hasta)
    int weight; // peso/costo de la arista

    // Inicializamos la arista pasandole de dónde a dónde irá y su peso
    Edge(int f, int t, int w) {
        from = f;
        to = t;
        weight = w;
    }
};

struct Node {
    int data; // valor del nodo
    int index; // índice del nodo
    list<Edge> edges; // lista de aristas (cada nodo tendrá su propia lista)

    Node(int v, int i) {
        data = v;
        index = i;
    }   

    void addEdge(int to, int weight) {
        edges.push_back(Edge(index, to, weight));
        
        /***ALTERNATIVAS EQUIVALENTES***/

        /**Puntero this**/
        //this->edges.push_back(Edge(index, to, weight));

        /**Declarando directamente el objeto Edge**/
        //Edge e(index, to, weight);
        //edges.push_back(e);
    }

    void removeEdge(int to) {
        // Recorremos edges usando un iterador hasta llegar al final
        for (auto i = edges.begin(); i != edges.end(); i++) {
            if ( i->to == to) { // vamos buscando la arista que queremos eliminar, eliminamos y terminamos
                edges.erase(i);
                break;
            }
        }
    }

    bool hasEdge(int to) {
        // Recorremos usando un iterador
        for (auto i = edges.begin(); i != edges.end(); i++) {
            if ( i->to == to) { // buscamos si existe alguna arista del nodo actual hasta el nodo "to"
                return true;
            }
        }
        return false;
    }
};

// desde imperio español hasta lo de hoy 28/11/2026