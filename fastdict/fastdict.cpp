#include <cassert>
#include <iostream>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

template<typename K, typename V>
struct Node {
    K key;
    V val;

    Node *l = nullptr;
    Node *r = nullptr;
    Node *parent = nullptr;

    Node(const K &key, const V &val) : key(key), val(val), l(nullptr), r(nullptr), parent(nullptr) {};
};

template<typename K, typename V>
struct SplayTree {
private:
    Node<K, V> *root_ = nullptr;
    long long size = 0;

    static void SetLeft(Node<K, V> *parent, Node<K, V> *child) {
        if (Exists(parent)) {
            parent->l = child;
        }
        if (Exists(child)) {
            child->parent = parent;
        }
    }

    static void SetRight(Node<K, V> *parent, Node<K, V> *child) {
        if (Exists(parent)) {
            parent->r = child;
        }
        if (Exists(child)) {
            child->parent = parent;
        }
    }

    static void LeftRotation(Node<K, V> *cur_vertex) {
        Node<K, V> *cur = cur_vertex->r;
        Node<K, V> *grand = cur_vertex->parent;
        SetRight(cur_vertex, cur->l);
        SetLeft(cur, cur_vertex);
        cur->parent = grand;
        if (Exists(grand)) {
            if (grand->l == cur_vertex) {
                grand->l = cur;
            } else {
                grand->r = cur;
            }
        }
    }

    static void RightRotation(Node<K, V> *cur_vertex) {
        Node<K, V> *cur = cur_vertex->l;
        Node<K, V> *grand = cur_vertex->parent;
        SetLeft(cur_vertex, cur->r);
        SetRight(cur, cur_vertex);
        cur->parent = grand;
        if (Exists(grand)) {
            if (grand->l == cur_vertex) {
                grand->l = cur;
            } else {
                grand->r = cur;
            }
        }
    }

    Node<K, V> *Merge(Node<K, V> *left, Node<K, V> *right) {
        if (!left) {
            return right;
        }
        if (!right) {
            return left;
        }

        auto l_max = left;
        while (l_max->r != nullptr) {
            l_max = l_max->r;
        }
        l_max = Splay(l_max);
        l_max->r = right;
        right->parent = l_max;
        return l_max;
    }

    Node<K, V> *Splay(Node<K, V> *cur) {
        if (!Exists(cur)) {
            return cur;
        }
        while (Exists(cur->parent)) {
            Node<K, V> *par = cur->parent;
            Node<K, V> *grand = par->parent;
            if (cur == par->l) {
                if (!Exists(grand)) {
                    RightRotation(par);
                } else if (par == grand->l) {
                    RightRotation(grand);
                    RightRotation(par);
                } else {
                    RightRotation(par);
                    LeftRotation(grand);
                }
            } else {
                if (!Exists(grand)) {
                    LeftRotation(par);
                } else if (par == grand->r) {
                    LeftRotation(grand);
                    LeftRotation(par);
                } else {
                    LeftRotation(par);
                    RightRotation(grand);
                }
            }
        }
        root_ = cur;
        return cur;
    }

    Node<K, V> *Find(Node<K, V> *cur, const K &key) {
        if (!Exists(cur)) {
            return nullptr;
        }

        Node<K, V> *cur_ans = nullptr;
        if (cur->key == key) {
            cur_ans = cur;
        }
        else if (cur->key < key) {
            cur_ans = Find(cur->r, key);
        }
        else if (cur->key > key) {
            cur_ans = Find(cur->l, key);
        }

        return (Exists(cur_ans) ? cur_ans : cur);
    }

    std::pair<Node<K, V> *, Node<K, V> *> Split(Node<K, V> *cur, const K &key) {
        if (!Exists(cur)) {
            return {nullptr, nullptr};
        }

        cur = Find(cur, key);

        Splay(cur);
        Node<K, V> *left;
        Node<K, V> *right;
        if (cur->key >= key) {
            left = cur->l;
            cur->l = nullptr;
            if (Exists(left)) {
                left->parent = nullptr;
            }
            right = cur;
        } else {
            right = cur->r;
            cur->r = nullptr;
            if (Exists(right)) {
                right->parent = nullptr;
            }
            left = cur;
        }
        return {left, right};
    }

    std::vector<Node<K, V> *> GetAll(Node<K, V> *cur) const {
        std::vector<Node<K, V> *> ret;

        if (cur->l) {
            ret = GetAll(cur->l);
        }
        ret.push_back(cur);
        if (cur->r) {
            auto tmp = GetAll(cur->r);
            for (auto elem: tmp) {
                ret.push_back(elem);
            }
        }
        return ret;
    }

public:
    static bool Exists(Node<K, V> *cur) { return (cur != nullptr); }

    void Insert(const K &key, const V &val) {
        if (root_ ==  nullptr) {
            root_ = new Node<K, V>(key, val);
        } else {
            auto [left, right] = Split(root_, key);
            Node<K, V> *cur_node = new Node<K, V>(key, val);

            cur_node->l = left;
            if (Exists(left)) {
                left->parent = cur_node;
            }
            cur_node->r = right;
            if (Exists(right)) {
                right->parent = cur_node;
            }
            root_ = cur_node;
        }
    }

    Node<K, V> *Find(const K &key) {
        Node<K, V> *cur = Find(root_, key);
        root_ = Splay(cur);
        return root_;
    }

    static void Clear(Node<K, V> *cur) {
        if (!Exists(cur)) {
            return;
        }
        Clear(cur->l);
        Clear(cur->r);
        delete cur;
    }

    bool Contains(const K &key) {
        Node<K, V> *cur = Find(key);
        if (cur && cur->key == key) {
            return true;
        }
        return false;
    }

    V GetItem(const K &key) {
        Node<K, V> *cur = Find(key);
        if (cur && cur->key == key) {
            return cur->val;
        }
        throw py::key_error("Key not found");
    }

    void SetItem(const K &key, const V &val) {
        Node<K, V> *cur = Find(key);
        if (!cur || cur->key != key) {
            Insert(key, val);
            size++;
        }
        if (cur && cur->key == key) {
            cur->val = val;
        }

    }

    void DelItem(const K &key) { // needs rework
        if (!Contains(key)) {
            throw py::key_error("Key not found");
        }

        Find(key);

        auto l = root_->l;
        auto r = root_->r;

        root_->r = nullptr;
        root_->l = nullptr;
        if (l) l->parent = nullptr;
        if (r) r->parent = nullptr;

        Clear(root_);
        size--;
        root_ = Merge(l, r);
    }

    long long GetSize() const { return size; }

    std::vector<K> Keys() const {
        auto ret = GetAll(root_);
        std::vector<K> keys;
        for (auto elem: ret) {
            keys.push_back(elem->key);
        }
        return keys;
    }

    std::vector<V> Values() const {
        auto ret = GetAll(root_);
        std::vector<V> values;
        for (auto elem: ret) {
            values.push_back(elem->val);
        }
        return values;
    }

    std::vector<std::pair<K, V>> Items() const {
        auto ret = GetAll(root_);
        std::vector<std::pair<K, V>> items;
        for (auto elem: ret) {
            items.push_back({elem->key, elem->val});
        }
        return items;
    }

    SplayTree() {
        root_ = nullptr;
        size = 0;
    }

    ~SplayTree() { Clear(root_); }
};


using tree = SplayTree<py::object, py::object>;

PYBIND11_MODULE(fastdict, m) {
    py::class_<tree>(m, "FastDict")
            .def(py::init<>())
            .def("__setitem__", &tree::SetItem)
            .def("__getitem__", &tree::GetItem)
            .def("__delitem__", &tree::DelItem)
            .def("__len__", &tree::GetSize)
            .def("__contains__", &tree::Contains)
            .def("keys", &tree::Keys)
            .def("items", &tree::Items)
            .def("values", &tree::Values);
}

int main() {}
