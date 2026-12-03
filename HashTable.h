#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"  // ¡ADAPTA A TU RUTA!

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
	int max;
	ListLinked<TableEntry<V>>* table;

	int h(std::string key){
		int suma = 0;
		for(std::size_t i = 0; i < key.size(); i++){
			suma += int(key.at(i));
		}
		return suma % max;
	}

    public:
        HashTable(int size) : n(0), max(size), table(nullptr){
		if (size <= 0){
			throw std::invalid_argument("El tamaño debe ser mayor que 0");
		}
		table = new ListLinked<TableEntry<V>>[size];
	}

	~HashTable(){
		delete[] table;
	}
	
	HashTable(const HashTable<V>&) = delete;
	HashTable<V>& operator=(const HashTable<V>&) = delete;

	int capacity(){
		return max;
	}

	void insert(std::string key, V value) override{
		int cubeta = h(key);
		TableEntry<V> entrada(key, value);

		if(table[cubeta].search(entrada) != -1){
			throw std::runtime_error("La clave '"+ key + "' ya existe");
		}

		table[cubeta].append(entrada);
		n++;
	}

	V search(std::string key) override{
		int cubeta = h(key);
		int pos = table[cubeta].search(TableEntry<V>(key));

		if(pos == -1){
			throw std::runtime_error("La clave '"+ key + "' no existe");
		}
		return table[cubeta].get(pos).value;
	}

	V remove(std::string key) override{
                int cubeta = h(key);
                int pos = table[cubeta].search(TableEntry<V>(key));

                if(pos == -1){
                        throw std::runtime_error("La clave '"+ key + "' no existe");
                }
		TableEntry<V> eliminada = table[cubeta].remove(pos);
		n--;
                return eliminada.value;
        }

	int entries() override{
		return n;
	}

	V operator[](std::string key){
		return search(key);
	}

	friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th){
		out<<"HashTable [entradas: "<< th.n <<", cpacidad: " <<th.max<<"]\n";
		for(int i = 0; i < th.max; i++){
			out<<"Cubeta " <<i<<": "<<th.table[i]<<"\n";
		}
		return out;
	}

        
};

#endif
