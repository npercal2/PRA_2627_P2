#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
    	private:
        	int nelem;          // Número de elementos almacenados en el ABB.
        	BSNode<T>* root;    // Puntero al nodo raíz del ABB.

        	// Busca recursivamente el nodo que contiene e en el subárbol con raíz n.
        	BSNode<T>* search(BSNode<T>* n, T e) const {
            		if (n == nullptr) {
                		throw std::runtime_error("Element not found!");
            		} else if (n->elem < e) {
                		return search(n->right, e);
            		} else if (n->elem > e) {
                		return search(n->left, e);
            		} else {
                		return n;
            		}
        	}

        	// Inserta recursivamente e manteniendo la propiedad de ABB y devuelve la nueva raíz del subárbol.
        	BSNode<T>* insert(BSNode<T>* n, T e) {
            		if (n == nullptr) {
                		nelem++;
                		return new BSNode<T>(e);
            		} else if (n->elem == e) {
                		throw std::runtime_error("Duplicated element!");
            		} else if (n->elem < e) {
                		n->right = insert(n->right, e);
            		} else {
                		n->left = insert(n->left, e);
            		}
            	return n;
        	}	

        	// Recorrido inorden (izquierdo -> raíz -> derecho) para imprimir en orden ascendente.
        	void print_inorder(std::ostream &out, BSNode<T>* n) const {
            		if (n != nullptr) {
                		print_inorder(out, n->left);
                		out << n->elem << " ";
                		print_inorder(out, n->right);
            		}
        	}

        	// Devuelve el elemento máximo del subárbol cuya raíz es n.
        	T max(BSNode<T>* n) const {
            		if (n == nullptr) {
                		throw std::runtime_error("Element not found!");
            		} else if (n->right != nullptr) {
                		return max(n->right);
            		} else {
                		return n->elem;
            		}
        	}

        	// Elimina el nodo con el elemento máximo del subárbol con raíz n y devuelve la nueva raíz.
        	BSNode<T>* remove_max(BSNode<T>* n) {
            		if (n->right == nullptr) {
                		BSNode<T>* left_child = n->left;
                		delete n;
                		return left_child;
            		} else {
                		n->right = remove_max(n->right);
                		return n;
            		}
        	}	

        	// Elimina recursivamente e del subárbol cuya raíz es n y devuelve la nueva raíz.
        	BSNode<T>* remove(BSNode<T>* n, T e) {
            		if (n == nullptr) {
                		throw std::runtime_error("Element not found!");
            		} else if (n->elem < e) {
                		n->right = remove(n->right, e);
            		} else if (n->elem > e) {
                		n->left = remove(n->left, e);
            		} else {
                		if (n->left != nullptr && n->right != nullptr) {
                    		// Dos descendientes: reemplazar por el máximo del subárbol izquierdo.
                    			n->elem = max(n->left);
                    			n->left = remove_max(n->left);
                    			nelem--;
                	} else {
                    	// Cero o un descendiente: liberar el nodo actual y enlazar su hijo (o nullptr).
                    		BSNode<T>* child = (n->left != nullptr) ? n->left : n->right;
                    		delete n;
                    		nelem--;
                    	return child;
                	}
            	}
            	return n;
        	}

        	// Libera recursivamente todos los nodos en postorden (hijos antes que padre).
        	void delete_cascade(BSNode<T>* n) {
            		if (n != nullptr) {
                		delete_cascade(n->left);
                		delete_cascade(n->right);
                		delete n;
            		}
        	}

    	public:
        	// Constructor: crea un ABB vacío.
        	BSTree() : nelem(0), root(nullptr) {}

        	// Devuelve el número de elementos del árbol.
        	int size() const {
            		return nelem;
        	}

        	// Busca y devuelve el elemento e.
        	T search(T e) const {
            		return search(root, e)->elem;
        	}

        	// Operador []: delega en search(e).
        	T operator[](T e) const {
            		return search(e);
        	}

        	// Inserta e de forma ordenada en el ABB.
        	void insert(T e) {
            		root = insert(root, e);
        	}

        	// Elimina e del ABB.
        	void remove(T e) {
            		root = remove(root, e);
        	}

        	// Destructor: libera toda la memoria dinámica del árbol.
        	~BSTree() {
            		delete_cascade(root);
            		root = nullptr;
            		nelem = 0;
        	}

        	// Imprime los elementos del árbol en inorden.
        	friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
            		bst.print_inorder(out, bst.root);
            		return out;
        	}
};

#endif
