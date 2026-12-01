#include <iostream>
#include <vector>
#include <list>
#include <cassert>
using namespace std;

struct Edge {

    // Atributos para conectar vértices entre si (desde A hasta B)
    int from;   // índice del vértice de origen(A - Desde).
    int to;     // índice del vértice de destino(B - Hasta).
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

    Node(int i, int d) {
        index = i;
        data = d;
        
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

class CGraph {
protected:
    vector<Node> nodes; // vector de vértices/nodos del grafo
    int nNodes;         // número de nodos del grafo
    bool directed;      // grafo dirijido o no dirijido 

public:
    CGraph(bool dir = false) {
        directed = dir;
        nNodes = 0;
    }

    void validateVertex(int u) {
        assert(u >= 0 && u < nNodes);
    }

    int addNode(int data) {
        int index = nNodes; // índice del vértice/nodo que agregaremos 
        nodes.push_back(Node(index, data)); // creamos y agregamos el nuevo vértice/nodo

        nNodes++;

        return index;

        /**EQUIVALENTE**/
        //nodes.push_back(Node(nNodes, data));
        //nNodes++;
        //return nNodes - 1;

        //OBERVACIÓN: Se aprovecha el momento de la inserción, cuando ya se conoce el índice asignado, para devolverlo directamente.
        // Por eso la función es int y no void, esto facilitará otras acciones como agregar aristas entre vértices/nodos.
    };

    void removeNode(int u) {
        // Recorremos nodes y vamos eliminando (de los otros nodos) aristas entrantes hacia u
        for (auto i = nodes.begin(); i != nodes.end(); i++) {
            if (i->hasEdge(u)) {
                i->removeEdge(u);
            }
        }

        nodes.erase(nodes.begin() + u); // eliminamos el nodos u con todas sus aristas salientes

        // Actualizamos los índices - PENDIENTE
      

        for (int i{0}; i < nNodes - 1; i++) {
            nodes[i].index = i;
        }


        nNodes--;
    };

    void addEdge(int u, int v, int data) { // desde u hasta v con peso data
        // Agregamos una arista desde u hacia v
        nodes[u].addEdge(v, data);

        // Si el grafo no es dirigido, se agrega tambien una arista de regreso para mantener la propiedad
        if(!directed) { 
            nodes[v].addEdge(u, data);
        }
    };

    void removeEdge(int u, int v) {
        nodes[u].removeEdge(v);

        if(!directed) { 
            nodes[v].removeEdge(u);
        }
    };

    bool hasEdge(int u, int v) {
        nodes[u].hasEdge(v);
    };

    Node& getNode(int u) {

    };
    
    int vertexCount() {
        return nNodes;
    };

    void print() {
        
    };
};

// desde imperio español hasta lo de hoy 28/11/2026