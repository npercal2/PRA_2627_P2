#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {
	private:
		// Árbol binario de búsqueda que almacena pares clave->valor ordenados por clave.
		BSTree<TableEntry<V>>* tree;

	public:
		// Constructor: crea un ABB vacío en memoria dinámica.
		BSTreeDict() {
			tree = new BSTree<TableEntry<V>>();
		}

		// Destructor: libera la memoria dinámica del ABB.
		~BSTreeDict() {
			delete tree;
		}

		// Devuelve el número de entradas del diccionario.
		int entries() override {
			return tree->size();
		}

		// Inserta el par key->value; si la clave ya existe, BSTree lanza std::runtime_error.
		void insert(std::string key, V value) override {
			TableEntry<V> entry(key, value);
			tree->insert(entry);
		}

		// Busca key y devuelve su valor; si no existe, BSTree lanza std::runtime_error.
		V search(std::string key) override {
			TableEntry<V> target(key);
			return tree->search(target).value;
		}

		// Elimina la entrada con clave key y devuelve su valor; si no existe, lanza std::runtime_error.
		V remove(std::string key) override {
			TableEntry<V> target(key);
			V removed_value = tree->search(target).value;
			tree->remove(target);
			return removed_value;
		}

		// Sobrecarga de []: delega en search(key).
		V operator[](std::string key) {
			return search(key);
		}

		// Imprime el diccionario delegando en el recorrido inorden del ABB.
		friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
			out << *(bs.tree);
			return out;
		}
};

#endif

