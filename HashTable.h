#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"

#include "/home/jordi/Escritorio/PROGRAMACIÓN AVANZADA/p1/PRA_2526_P1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {
private:
    int n;
    int max;
    ListLinked<TableEntry<V>>* table;

    int h(const std::string& key) {
        unsigned long sum = 0;
        for (size_t i = 0; i < key.size(); ++i) {
            sum += static_cast<unsigned char>(key[i]);
        }
        return static_cast<int>(sum % max);
    }

public:
    explicit HashTable(int size) : n(0), max(size), table(nullptr) {
        if (max <= 0) throw std::invalid_argument("invalid hash table size");
        table = new ListLinked<TableEntry<V>>[max];
    }

    ~HashTable() override {
        delete[] table;
        table = nullptr;
        n = 0;
        max = 0;
    }

    void insert(std::string key, V value) override {
        int b = h(key);
        int pos = table[b].search(TableEntry<V>(key));
        if (pos != -1) throw std::runtime_error("key already exists");
        table[b].append(TableEntry<V>(key, value));
        ++n;
    }

    V search(std::string key) override {
        int b = h(key);
        int pos = table[b].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("key not found");
        return table[b].get(pos).value;
    }

    V remove(std::string key) override {
        int b = h(key);
        int pos = table[b].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("key not found");
               TableEntry<V> te = table[b].remove(pos);
        --n;
        return te.value;
    }

    int entries() override {
        return n;
    }

    int capacity() {
        return max;
    }

    friend std::ostream& operator<<(std::ostream& out, const HashTable<V>& th) {
        out << "HashTable(capacity=" << th.max << ", entries=" << th.n << ")\n";
        for (int i = 0; i < th.max; ++i) {
            out << "  [" << i << "] " << th.table[i] << "\n";
        }
        return out;
    }

    
	V operator[](const std::string& key) {
        	return search(key);
    	}

};

#endif
