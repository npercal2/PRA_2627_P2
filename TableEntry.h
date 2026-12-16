#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
    public:
        // Atributos públicos: clave de tipo string y valor genérico V.
        std::string key;
        V value;

        // Constructor por defecto: clave vacía "" y valor por defecto de V.
        TableEntry() : key(""), value() {}

        // Constructor solo con clave: sin valor inicializado explícitamente.
        TableEntry(std::string key) : key(key) {}

        // Constructor completo con par clave -> valor.
        TableEntry(std::string key, V value) : key(key), value(value) {}

        // Dos entradas son iguales si tienen la misma clave (independientemente del valor).
        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        // Dos entradas son distintas si sus claves son diferentes.
        friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key != te2.key;
        }

        // Imprime la entrada con el formato ('clave' => valor).
        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

#endif
