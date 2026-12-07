#pragma once

#include <cmath>
#include <iostream>
#include <iterator>
#include <map>

// Sparse vector of doubles: only the nonzero entries are stored.
class Svector {
private:
  std::map<int, double> entries; // index -> nonzero value

public:
  // Set the i-th entry to x (if x == 0, remove the entry if it exists).
  void set(int i, double x) {
    if (x == 0)
      entries.erase(i); // erase by key is safe even if missing
    else
      entries[i] = x;
  }

  // Return the i-th entry (0 if not present).
  double get(int i) const {
    auto it = entries.find(i);

    if (it != entries.end())
      return it->second;

    return 0.0;
  }

  // Dot product of this vector with that, in time proportional to the
  // total number of nonzero entries in both vectors.
  double dot(const Svector &that) const {
    double total{0};
    for (const auto &[i, v] : entries) {
      auto it = that.entries.find(i);
      if (it != that.entries.end())
        total += v * it->second;
    }
    return total;
  }

  // Euclidean norm.
  double norm() const {
    auto it = entries.begin();
    double total{0};
    while (it != entries.end()) {
      total += std::pow(it->second, 2);
      ++it;
    }
    return std::sqrt(total);
  }

  // Sum of this vector and that.
  Svector add(const Svector &that) const {
    Svector temp = *this;
    for (const auto &[i, v] : that.entries) {
      temp.set(i, v + temp.get(i));
    }
    return temp;
  }

  // Multiply this vector by alpha (scaling by 0 removes every entry).
  void scale(double alpha) {
    if (alpha == 0) {
      entries.clear();
      return;
    }
    auto it = entries.begin();
    while (it != entries.end()) {
      it->second *= alpha;
      ++it;
    }
  }

  // Print the nonzero entries as {(i1,x1), (i2,x2), ...}
  void print() const {
    std::cout << "{ ";
    bool first = true;
    auto it = entries.begin();
    while (it != entries.end()) {
      if (!first)
        std::cout << ", ";
      std::cout << "(" << it->first << "," << it->second << ")";
      first = false;
      ++it;
    }
    std::cout << " } \n";
  }
};
