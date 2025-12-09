#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2324_P1/ListLinked.h" // Esta es mi ruta en local

using namespace std;

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;
        int h(string key){
            int pos;
            int sum = 0;
            for(int i = 0; i < key.size(); i++){
                sum+=int(key.at(i));
            }
            pos = sum % max;
            return pos;
        }
    public:
        HashTable(int size){
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable(){
            delete[] table;
        }

        int capacity(){
            return this->max;
        }

        friend ostream& operator<<(ostream &out, const HashTable<V> &th){
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "] \n";
            for(int i = 0; i < th.max; i++){
                out << "== Cubeta " << i << " ==\n";
                out << "List => [ \n" << th.table[i] << "\n";
            }
            return out;
        }

        V operator[](string key){
            if(table->search(key)){
                return search(key);
            }else{
                throw runtime_error("Error. Value in key not found. (operator method) \n");
            }
        }

	    void insert(string key, V value) override {
            if((table[h(key)].search(TableEntry<V> (key))) != -1){
                throw runtime_error("Error. A value already exists in the key purposed. (insert method)");
            }else{
                table[h(key)].prepend(TableEntry<V>(key, value));
            }
	    }

	    V search(string key) override{
            int p = table[h(key)].search(TableEntry<V>(key));
            if(p == -1){
                throw runtime_error("Error. Value not found in key. (search method)\n");
            }return (table[h(key)].get(p).value);
	    }

	    V remove(string key) override {
            int p = table[h(key)].search(TableEntry<V>(key));
            if(p == -1){
                throw runtime_error("Error. Key doesn't exist.\n");
            }
            V value = table[h(key)]. get(p).value;
            table[h(key)].remove(p);
            n--;
            return value;
	    }

        int entries() override {
            return n;
        }
};

#endif
