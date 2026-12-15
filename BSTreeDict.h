#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
	BSTree<TableEntry<V>>* tree;

    public:
        BSTreeDict() : tree(new BSTree<TableEntry<V>>()){}

	~BSTreeDict(){
		delete tree;
	}
	BSTreeDict(const BSTreeDict<V>&) = delete;
	BSTreeDict<V>& operator=(const BSTreeDict<V>&) = delete;
	
	void insert(std::string key, V value) override{
                return tree->search(TableEntry<V>(key, value));
        }


	V search(std::string key) override{
                return tree->search(TableEntry<V>(key)).value;
        }


	V remove(std::string key) override{
		V valor = search(key);
		tree->remove(TableEntry<V>(key));
		return valor;
	}

	int entries() override{
		return tree->size();
	}

	V operator[](std::string key){
		return search(key);
	}

	friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs){
		out<<*bs.tree;
		return out;
	}
        
};

#endif
