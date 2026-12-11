#pragma once

#include <list>
#include <string>
#include <vector>

// A set of strings, implemented as a hash table with separate chaining.
class HashTable {
private:
  std::vector<std::list<std::string>>
      table_; // table_[i] is the chain of keys with index i
  int n_ = 0; // number of keys

  // Polynomial hash code of key: s[0]*31^(k-1) + s[1]*31^(k-2) + ... + s[k-1],
  // computed by Horner's rule (the arithmetic wraps around modulo 2^32).
  unsigned int hashCode(const std::string &key) const {
    // TODO  ---- COMPLETED----
    unsigned int h{0};
    for (char i : key) {
      h = 31 * h + i;
    }
    return h;
  }

  // Index of the chain for key, between 0 and tableSize() - 1.
  int index(const std::string &key) const {
    return hashCode(key) % table_.size();
  }

  // Rehash every key into a new table with the given number of chains.
  void resize(int capacity) {
    // TODO ---COMPLETED----
    std::vector<std::list<std::string>> newTable_(capacity);

    for (const auto &bigman : table_) {
      for (const auto &littleman : bigman) {
        int newIndex = hashCode(littleman) % capacity;
        newTable_[newIndex].push_front(littleman);
      }
    }

    table_ = std::move(newTable_);
  }

  static bool isPrime(int p) {
    if (p < 2)
      return false;
    for (int i = 2; i * i <= p; i++)
      if (p % i == 0)
        return false;
    return true;
  }

public:
  // Smallest prime >= n.
  static int nextPrime(int n) {
    while (!isPrime(n))
      n++;
    return n;
  }

  // Create an empty table with nextPrime(capacity) chains.
  explicit HashTable(int capacity = 101) : table_(nextPrime(capacity)) {}

  // Insert key if it is not already present. If the table is full
  // (size() == tableSize()), first resize to nextPrime(2 * tableSize()) chains.
  void insert(const std::string &key) {
    // TODO ----COMPLETED----
    if (contains(key))
      return;

    if (n_ == tableSize())
      resize(nextPrime(2 * table_.size()));

    table_[index(key)].push_back(key);
    n_++;
  }

  // Return true if key is present.
  bool contains(const std::string &key) const {
    // TODO ----COMPLETED----
    int hashIdx = index(key);
    for (const auto &s : table_[hashIdx]) {
      if (s == key) {
        return true;
      }
    }
    return false;
  }

  int size() const { return n_; }
  bool empty() const { return n_ == 0; }
  int tableSize() const { return table_.size(); }
  double loadFactor() const { return double(n_) / table_.size(); }
};
