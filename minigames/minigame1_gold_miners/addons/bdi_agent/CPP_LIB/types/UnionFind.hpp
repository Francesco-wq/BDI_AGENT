/**
 * @file UnionFind.hpp
 * @brief Substitution and equivalence engine for logical agent variables.
 */

#ifndef BDI_UNION_FIND_HPP
#define BDI_UNION_FIND_HPP

#include "Term.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace bdi {

/**
 * @class UnionFind
 * @brief Substitution and equivalence engine for logical agent variables.
 * Implements the Disjoint Set Union (DSU) algorithm with path compression.
 * Tracks which logical variables are unified with each other or bound to
 * concrete Term values.
 */
class UnionFind {
private:
  struct Node {
    /**
     * @var name
     * @brief Name of the node / variable
     */
    std::string name;

    /**
     * @var parent
     * @brief Index of parent node in the Union-Find structure
     */
    int parent;

    /**
     * @var bound_value
     * @brief Concrete Term bound/associated to the node
     */
    std::shared_ptr<Term> bound_value;

    Node(std::string n, int p)
        : name(std::move(n)), parent(p), bound_value(nullptr) {}
  };

  /**
   * @var nodes
   * @brief Contiguous node storage for the Union-Find structure
   */
  std::vector<Node> nodes;

public:
  /**
   * @brief Finds the index of a variable by name, or -1 if not present.
   * @param name Variable name.
   * @return Index of the variable, or -1 if not found.
   */
  int find_id(const std::string &name) const {
    for (size_t i = 0; i < nodes.size(); ++i) {
      if (nodes[i].name == name)
        return static_cast<int>(i);
    }
    return -1;
  }

  /**
   * @brief Retrieves or creates a node with the specified name.
   * @param name Name of the node.
   * @return Id of the node.
   */
  int get_or_create(const std::string &name) {
    int existing = find_id(name);
    if (existing >= 0)
      return existing;
    int id = static_cast<int>(nodes.size());
    nodes.emplace_back(name, id);
    return id;
  }

  /**
   * @brief Finds the representative set for a node with path compression.
   * @param i Index of the node.
   * @return Representative root id of the set.
   */
  int find_set(int i) {
    int root = i;
    while (root != nodes[root].parent) {
      root = nodes[root].parent;
    }
    int curr = i;
    while (curr != root) {
      int next = nodes[curr].parent;
      nodes[curr].parent = root;
      curr = next;
    }
    return root;
  }

  /**
   * @brief Unifies two sets.
   * @param i Index of first node.
   * @param j Index of second node.
   * If neither or either node has a bound value, the binding is preserved.
   */
  void unite(int i, int j) {
    int root_i = find_set(i);
    int root_j = find_set(j);

    if (root_i != root_j) {
      if (nodes[root_i].bound_value && !nodes[root_j].bound_value) {
        nodes[root_j].parent = root_i;
      } else {
        nodes[root_i].parent = root_j;
      }
    }
  }

  /**
   * @brief Binds a variable to a concrete term.
   * @param i Index of the variable.
   * @param val Term to bind.
   */
  void bind(int i, const Term &val) {
    int root = find_set(i);
    nodes[root].bound_value = std::make_shared<Term>(val);
  }

  void bind(int i, Term &&val) {
    int root = find_set(i);
    nodes[root].bound_value = std::make_shared<Term>(std::move(val));
  }

  /**
   * @brief Retrieves the bound term associated with a node.
   * @param i Index of the node.
   * @return Shared pointer to bound term, or nullptr if unbound.
   */
  const std::shared_ptr<Term> &get_bound_value(int i) {
    int root = find_set(i);
    return nodes[root].bound_value;
  }

  const Term *get_bound_value_ptr(int i) {
    int root = find_set(i);
    return nodes[root].bound_value.get();
  }

  /**
   * @brief Checks if a variable name is recorded.
   * @param name Variable name.
   * @return true if present, false otherwise.
   */
  bool has_var(const std::string &name) const { return find_id(name) >= 0; }

  /**
   * @brief Retrieves the index of a variable.
   * @param name Variable name.
   * @return Index of the variable.
   */
  int get_id(const std::string &name) const { return find_id(name); }

  /**
   * @brief Retrieves all active variable substitutions.
   * @return Vector of pairs (variable name, bound Term).
   */
  std::vector<std::pair<std::string, Term>> get_bindings() {
    std::vector<std::pair<std::string, Term>> res;
    for (size_t i = 0; i < nodes.size(); ++i) {
      const auto &val = get_bound_value(static_cast<int>(i));
      if (val)
        res.emplace_back(nodes[i].name, *val);
    }
    return res;
  }
};

using Substitution = UnionFind;

} // namespace bdi

#endif
