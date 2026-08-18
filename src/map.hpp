/**
 * A map implemented with a red-black tree.
 */
#ifndef SJTU_MAP_HPP
#define SJTU_MAP_HPP

#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {

template<class Key, class T, class Compare = std::less<Key> >
class map {
 private:
  typedef pair<const Key, T> value_type_internal;

  struct Node {
    value_type_internal value;
    Node *left, *right, *parent;
    bool red;

    explicit Node(const value_type_internal &v, Node *p = NULL)
        : value(v), left(NULL), right(NULL), parent(p), red(true) {}
  };

  Node *root;
  size_t node_count;
  Compare compare;

  static bool is_red(const Node *p) { return p != NULL && p->red; }
  static bool is_black(const Node *p) { return p == NULL || !p->red; }

  static Node *minimum(Node *p) {
    while (p != NULL && p->left != NULL) p = p->left;
    return p;
  }
  static const Node *minimum(const Node *p) {
    while (p != NULL && p->left != NULL) p = p->left;
    return p;
  }
  static Node *maximum(Node *p) {
    while (p != NULL && p->right != NULL) p = p->right;
    return p;
  }
  static const Node *maximum(const Node *p) {
    while (p != NULL && p->right != NULL) p = p->right;
    return p;
  }

  Node *successor(Node *p) const {
    if (p->right != NULL) return minimum(p->right);
    Node *q = p->parent;
    while (q != NULL && p == q->right) {
      p = q;
      q = q->parent;
    }
    return q;
  }
  const Node *successor(const Node *p) const {
    if (p->right != NULL) return minimum(p->right);
    const Node *q = p->parent;
    while (q != NULL && p == q->right) {
      p = q;
      q = q->parent;
    }
    return q;
  }
  Node *predecessor(Node *p) const {
    if (p->left != NULL) return maximum(p->left);
    Node *q = p->parent;
    while (q != NULL && p == q->left) {
      p = q;
      q = q->parent;
    }
    return q;
  }
  const Node *predecessor(const Node *p) const {
    if (p->left != NULL) return maximum(p->left);
    const Node *q = p->parent;
    while (q != NULL && p == q->left) {
      p = q;
      q = q->parent;
    }
    return q;
  }

  void rotate_left(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    if (y->left != NULL) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NULL) root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
  }
  void rotate_right(Node *x) {
    Node *y = x->left;
    x->left = y->right;
    if (y->right != NULL) y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == NULL) root = y;
    else if (x == x->parent->right) x->parent->right = y;
    else x->parent->left = y;
    y->right = x;
    x->parent = y;
  }

  void insert_fixup(Node *z) {
    while (z->parent != NULL && z->parent->red) {
      if (z->parent == z->parent->parent->left) {
        Node *y = z->parent->parent->right;
        if (is_red(y)) {
          z->parent->red = false;
          y->red = false;
          z->parent->parent->red = true;
          z = z->parent->parent;
        } else {
          if (z == z->parent->right) {
            z = z->parent;
            rotate_left(z);
          }
          z->parent->red = false;
          z->parent->parent->red = true;
          rotate_right(z->parent->parent);
        }
      } else {
        Node *y = z->parent->parent->left;
        if (is_red(y)) {
          z->parent->red = false;
          y->red = false;
          z->parent->parent->red = true;
          z = z->parent->parent;
        } else {
          if (z == z->parent->left) {
            z = z->parent;
            rotate_right(z);
          }
          z->parent->red = false;
          z->parent->parent->red = true;
          rotate_left(z->parent->parent);
        }
      }
    }
    root->red = false;
  }

  void transplant(Node *u, Node *v) {
    if (u->parent == NULL) root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    if (v != NULL) v->parent = u->parent;
  }

  /* x may be NULL; parent is then the parent x would have had. */
  void erase_fixup(Node *x, Node *parent) {
    while (x != root && is_black(x)) {
      if (parent == NULL) break;
      if (x == parent->left) {
        Node *w = parent->right;
        if (is_red(w)) {
          w->red = false;
          parent->red = true;
          rotate_left(parent);
          w = parent->right;
        }
        if (is_black(w == NULL ? NULL : w->left) &&
            is_black(w == NULL ? NULL : w->right)) {
          if (w != NULL) w->red = true;
          x = parent;
          parent = x->parent;
        } else {
          if (is_black(w == NULL ? NULL : w->right)) {
            if (w != NULL && w->left != NULL) w->left->red = false;
            if (w != NULL) {
              w->red = true;
              rotate_right(w);
            }
            w = parent->right;
          }
          if (w != NULL) {
            w->red = parent->red;
            if (w->right != NULL) w->right->red = false;
          }
          parent->red = false;
          rotate_left(parent);
          x = root;
          parent = NULL;
        }
      } else {
        Node *w = parent->left;
        if (is_red(w)) {
          w->red = false;
          parent->red = true;
          rotate_right(parent);
          w = parent->left;
        }
        if (is_black(w == NULL ? NULL : w->right) &&
            is_black(w == NULL ? NULL : w->left)) {
          if (w != NULL) w->red = true;
          x = parent;
          parent = x->parent;
        } else {
          if (is_black(w == NULL ? NULL : w->left)) {
            if (w != NULL && w->right != NULL) w->right->red = false;
            if (w != NULL) {
              w->red = true;
              rotate_left(w);
            }
            w = parent->left;
          }
          if (w != NULL) {
            w->red = parent->red;
            if (w->left != NULL) w->left->red = false;
          }
          parent->red = false;
          rotate_right(parent);
          x = root;
          parent = NULL;
        }
      }
    }
    if (x != NULL) x->red = false;
  }

  void erase_node(Node *z) {
    Node *y = z;
    Node *x;
    Node *x_parent;
    bool y_was_red = y->red;
    if (z->left == NULL) {
      x = z->right;
      x_parent = z->parent;
      transplant(z, z->right);
    } else if (z->right == NULL) {
      x = z->left;
      x_parent = z->parent;
      transplant(z, z->left);
    } else {
      y = minimum(z->right);
      y_was_red = y->red;
      x = y->right;
      if (y->parent == z) {
        x_parent = y;
        if (x != NULL) x->parent = y;
      } else {
        x_parent = y->parent;
        transplant(y, y->right);
        y->right = z->right;
        y->right->parent = y;
      }
      transplant(z, y);
      y->left = z->left;
      y->left->parent = y;
      y->red = z->red;
    }
    delete z;
    --node_count;
    if (!y_was_red) erase_fixup(x, x_parent);
  }

  Node *find_node(const Key &key) {
    Node *p = root;
    while (p != NULL) {
      if (compare(key, p->value.first)) p = p->left;
      else if (compare(p->value.first, key)) p = p->right;
      else return p;
    }
    return NULL;
  }
  const Node *find_node(const Key &key) const {
    const Node *p = root;
    while (p != NULL) {
      if (compare(key, p->value.first)) p = p->left;
      else if (compare(p->value.first, key)) p = p->right;
      else return p;
    }
    return NULL;
  }

  void destroy(Node *p) {
    if (p == NULL) return;
    destroy(p->left);
    destroy(p->right);
    delete p;
  }
  Node *clone(Node *p, Node *parent) {
    if (p == NULL) return NULL;
    Node *q = new Node(p->value, parent);
    q->red = p->red;
    try {
      q->left = clone(p->left, q);
      q->right = clone(p->right, q);
    } catch (...) {
      destroy(q);
      throw;
    }
    return q;
  }

 public:
  typedef pair<const Key, T> value_type;
  class const_iterator;

  class iterator {
    friend class map;
    friend class const_iterator;
   private:
    Node *node;
    const map *owner;
    iterator(Node *p, const map *m) : node(p), owner(m) {}
   public:
    iterator() : node(NULL), owner(NULL) {}
    iterator(const iterator &other) : node(other.node), owner(other.owner) {}
    iterator &operator=(const iterator &other) {
      node = other.node;
      owner = other.owner;
      return *this;
    }

    iterator operator++(int) { iterator old(*this); ++*this; return old; }
    iterator &operator++() {
      if (owner == NULL || node == NULL) throw invalid_iterator();
      node = owner->successor(node);
      return *this;
    }
    iterator operator--(int) { iterator old(*this); --*this; return old; }
    iterator &operator--() {
      if (owner == NULL) throw invalid_iterator();
      if (node == NULL) node = maximum(owner->root);
      else node = owner->predecessor(node);
      if (node == NULL) throw invalid_iterator();
      return *this;
    }
    value_type &operator*() const {
      if (owner == NULL || node == NULL) throw invalid_iterator();
      return node->value;
    }
    value_type *operator->() const {
      if (owner == NULL || node == NULL) throw invalid_iterator();
      return &node->value;
    }
    bool operator==(const iterator &rhs) const {
      return node == rhs.node && owner == rhs.owner;
    }
    bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
    bool operator==(const const_iterator &rhs) const;
    bool operator!=(const const_iterator &rhs) const;
  };

  class const_iterator {
    friend class map;
    friend class iterator;
   private:
    const Node *node;
    const map *owner;
    const_iterator(const Node *p, const map *m) : node(p), owner(m) {}
   public:
    const_iterator() : node(NULL), owner(NULL) {}
    const_iterator(const const_iterator &other)
        : node(other.node), owner(other.owner) {}
    const_iterator &operator=(const const_iterator &other) {
      node = other.node;
      owner = other.owner;
      return *this;
    }
    const_iterator(const iterator &other)
        : node(other.node), owner(other.owner) {}

    const_iterator operator++(int) { const_iterator old(*this); ++*this; return old; }
    const_iterator &operator++() {
      if (owner == NULL || node == NULL) throw invalid_iterator();
      node = owner->successor(node);
      return *this;
    }
    const_iterator operator--(int) { const_iterator old(*this); --*this; return old; }
    const_iterator &operator--() {
      if (owner == NULL) throw invalid_iterator();
      if (node == NULL) node = maximum(owner->root);
      else node = owner->predecessor(node);
      if (node == NULL) throw invalid_iterator();
      return *this;
    }
    const value_type &operator*() const {
      if (owner == NULL || node == NULL) throw invalid_iterator();
      return node->value;
    }
    const value_type *operator->() const {
      if (owner == NULL || node == NULL) throw invalid_iterator();
      return &node->value;
    }
    bool operator==(const const_iterator &rhs) const {
      return node == rhs.node && owner == rhs.owner;
    }
    bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
    bool operator==(const iterator &rhs) const {
      return node == rhs.node && owner == rhs.owner;
    }
    bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
  };

  map() : root(NULL), node_count(0), compare(Compare()) {}

  map(const map &other) : root(NULL), node_count(other.node_count), compare(other.compare) {
    try { root = clone(other.root, NULL); }
    catch (...) { node_count = 0; throw; }
  }

  map &operator=(const map &other) {
    if (this == &other) return *this;
    map temp(other);
    clear();
    root = temp.root;
    node_count = temp.node_count;
    compare = temp.compare;
    temp.root = NULL;
    temp.node_count = 0;
    return *this;
  }

  ~map() { clear(); }

  T &at(const Key &key) {
    Node *p = find_node(key);
    if (p == NULL) throw index_out_of_bound();
    return p->value.second;
  }
  const T &at(const Key &key) const {
    const Node *p = find_node(key);
    if (p == NULL) throw index_out_of_bound();
    return p->value.second;
  }

  T &operator[](const Key &key) {
    Node *p = find_node(key);
    if (p != NULL) return p->value.second;
    return insert(value_type(key, T())).first->second;
  }
  const T &operator[](const Key &key) const { return at(key); }

  iterator begin() { return iterator(minimum(root), this); }
  const_iterator cbegin() const { return const_iterator(minimum(root), this); }
  iterator end() { return iterator(NULL, this); }
  const_iterator cend() const { return const_iterator(NULL, this); }

  bool empty() const { return node_count == 0; }
  size_t size() const { return node_count; }

  void clear() {
    destroy(root);
    root = NULL;
    node_count = 0;
  }

  pair<iterator, bool> insert(const value_type &value) {
    Node *parent = NULL;
    Node *p = root;
    while (p != NULL) {
      parent = p;
      if (compare(value.first, p->value.first)) p = p->left;
      else if (compare(p->value.first, value.first)) p = p->right;
      else return pair<iterator, bool>(iterator(p, this), false);
    }
    Node *q = new Node(value, parent);
    if (parent == NULL) root = q;
    else if (compare(value.first, parent->value.first)) parent->left = q;
    else parent->right = q;
    ++node_count;
    insert_fixup(q);
    return pair<iterator, bool>(iterator(q, this), true);
  }

  void erase(iterator pos) {
    if (pos.owner != this || pos.node == NULL) throw invalid_iterator();
    erase_node(pos.node);
  }

  size_t count(const Key &key) const { return find_node(key) == NULL ? 0 : 1; }
  iterator find(const Key &key) { return iterator(find_node(key), this); }
  const_iterator find(const Key &key) const { return const_iterator(find_node(key), this); }
};

template<class Key, class T, class Compare>
bool map<Key, T, Compare>::iterator::operator==(
    const typename map<Key, T, Compare>::const_iterator &rhs) const {
  return node == rhs.node && owner == rhs.owner;
}

template<class Key, class T, class Compare>
bool map<Key, T, Compare>::iterator::operator!=(
    const typename map<Key, T, Compare>::const_iterator &rhs) const {
  return !(*this == rhs);
}

}

#endif
