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
        BSTreeDict(){
            this->tree = new BSTree<TableEntry<V>>{};
        }
        ~BSTreeDict(){
            delete tree;
        }
        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs){
            out << *bs.tree;
            return out;
        }
        V operator[](std::string key){
            return tree->search(TableEntry<V>(key)).value;
        }
        void insert(string key, V value) override{
            return tree->insert(TableEntry<V>(key, value));
        }
        V search(string key) override{
            return tree->search(TableEntry<V>(key)).value;
        }
        V remove(string key) override{
            V aux = tree->search(TableEntry<V>(key)).value;
            tree->remove(TableEntry<V>(key));
            return aux;
        }

        int entries() override{
            return tree->size();
        }
        
};

#endif