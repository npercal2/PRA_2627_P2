#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T>
class BSNode {
	public:
        	// Elemento almacenado en el nodo (en el ABB del diccionario será un TableEntry<V>).
        	T elem;

        	// Punteros a los hijos izquierdo y derecho del árbol.
        	BSNode<T>* left;
        	BSNode<T>* right;

        	// Constructor con valores por defecto nullptr para los hijos.
        	BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr)
            		: elem(elem), left(left), right(right) {}

        	// Imprime el nodo mostrando su elemento elem.
        	friend std::ostream& operator<<(std::ostream &out, const BSNode<T> &bsn) {
            		out << bsn.elem;
            		return out;
        	}
};

#endif
