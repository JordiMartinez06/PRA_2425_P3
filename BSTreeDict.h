#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "BSTree.h"

template <typename V>
class BSTreeDict : public Dict<V> {
private:
    BSTree<TableEntry<V>>* tree;

public:
    BSTreeDict() : tree(new BSTree<TableEntry<V>>()) {}

    ~BSTreeDict() {
        delete tree;
        tree = nullptr;
    }

    int entries() override {
        return tree->size();
    }

    void insert(std::string key, V value) override {
        tree->insert(TableEntry<V>(key, value));
    }

    V search(std::string key) override {
        TableEntry<V> te = tree->search(TableEntry<V>(key));
        return te.value;
    }

    V remove(std::string key) override {
        TableEntry<V> te = tree->search(TableEntry<V>(key));
        tree->remove(te);
        return te.value;
    }

    // >>> Corrección: sobrecarga válida de operator[]
    V operator[](const std::string& key) {
        return search(key);
    }

    friend std::ostream& operator<<(std::ostream& out, const BSTreeDict<V>& bs) {
        out << *(bs.tree);
        return out;
    }
};

#endif
  
