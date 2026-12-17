#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {
    private:
        int n;                          // Número de pares clave->valor almacenados.
        int max;                        // Número total de cubetas.
        ListLinked<TableEntry<V>>* table; // Array dinámico de listas enlazadas.

        // Función hash: suma de valores ASCII de la clave módulo capacidad (max).
        int h(std::string key) {
            int sum = 0;
            for (size_t i = 0; i < key.size(); ++i) {
                sum += static_cast<int>(key.at(i));
            }
            return sum % max;
        }

    public:
        // Reserva el array de cubetas e inicializa cada lista enlazada.
        HashTable(int size) {
            if (size <= 0) {
                throw std::invalid_argument("El tamaño de la tabla hash debe ser mayor que cero.");
            }
            n = 0;
            max = size;
            table = new ListLinked<TableEntry<V>>[max];
        }

        // Libera la memoria dinámica del array de cubetas.
        ~HashTable() {
            delete[] table;
        }

        // Devuelve el número total de cubetas.
        int capacity() {
            return max;
        }

        // Devuelve el número actual de entradas almacenadas.
        int entries() override {
            return n;
        }

        // Inserta key->value si la clave no existe; si existe, lanza std::runtime_error.
        void insert(std::string key, V value) override {
            int bucket = h(key);
            TableEntry<V> entry(key, value);

            // Comprueba si ya existe una entrada con la misma clave (operator== compara por key).
            if (table[bucket].search(entry) != -1) {
                throw std::runtime_error("La clave '" + key + "' ya existe en el diccionario.");
            }

            // Inserta al principio de la cubeta
            table[bucket].insert(0, entry);
            n++;
        }

        // Busca key y devuelve su valor asociado; si no está, lanza std::runtime_error.
        V search(std::string key) override {
            int bucket = h(key);
            TableEntry<V> target(key);
            int pos = table[bucket].search(target);

            if (pos == -1) {
                throw std::runtime_error("La clave '" + key + "' no se ha encontrado.");
            }

            return table[bucket].get(pos).value;
        }

        // Elimina key y devuelve su valor asociado; si no está, lanza std::runtime_error.
        V remove(std::string key) override {
            int bucket = h(key);
            TableEntry<V> target(key);
            int pos = table[bucket].search(target);

            if (pos == -1) {
                throw std::runtime_error("La clave '" + key + "' no se ha encontrado.");
            }

            V removed_value = table[bucket].get(pos).value;
            table[bucket].remove(pos);
            n--;
            return removed_value;
        }

        // Acceso por índice con clave: equivalente a search(key).
        V operator[](std::string key) {
            return search(key);
        }

        // Imprime entradas, capacidad y el contenido de cada cubeta.
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]" << std::endl;
            out << "==============" << std::endl << std::endl;

            for (int i = 0; i < th.max; ++i) {
                out << "== Cubeta " << i << " ==" << std::endl << std::endl;
                out << th.table[i] << std::endl << std::endl;
            }

            out << "==============" << std::endl;
            return out;
        }
};

#endif
