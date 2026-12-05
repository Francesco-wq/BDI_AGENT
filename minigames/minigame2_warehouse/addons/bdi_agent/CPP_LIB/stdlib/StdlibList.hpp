/**
 * @file StdlibList.hpp
 * @brief Standard library actions for list processing and manipulation in AgentSpeak.
 * 
 * Provides built-in list primitives including length calculation, nth indexing,
 * element append/delete, membership testing, reversal, sorting, union, and intersection.
 */

#ifndef BDI_STDLIB_LIST_HPP
#define BDI_STDLIB_LIST_HPP

#include "StdlibHelper.hpp"
#include <algorithm>

namespace bdi {

/**
 * @brief AgentSpeak internal action: .length(List, Length)
 * 
 * Computes the number of elements contained in the target list and unifies
 * the integer size with the destination Length parameter.
 * 
 * @param args Vector of terms: [List, Length].
 * @param subst The current variable substitution environment.
 * @return true if the list is valid and length unifies with Length; false otherwise.
 */
inline bool list_length(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument list
    if (args.empty()) return false;

    // Extract constituent elements from the list term without copying
    const auto* l = get_list_elements_ptr(args[0], subst);
    size_t sz = l ? l->size() : 0;

    // Unify numeric size with the destination argument (args[1])
    return unify_result(args, 1, Term::create_number(static_cast<double>(sz)), subst);
}

/**
 * @brief AgentSpeak internal action: .nth(Index, List, Element)
 * 
 * Retrieves the element at the specified zero-based index in the list,
 * unifying it with the destination Element argument.
 * 
 * @param args Vector of terms: [Index, List, Element].
 * @param subst The current variable substitution environment.
 * @return true if the index is within bounds and element unifies; false otherwise.
 */
inline bool list_nth(const std::vector<Term>& args, Substitution& subst) {
    // Validate required parameter count
    if (args.size() < 2) return false;

    // Resolve index as a non-negative integer
    size_t idx = static_cast<size_t>(resolve_num(args[0], subst));
    const auto* l = get_list_elements_ptr(args[1], subst);

    // Check boundary condition
    if (!l || idx >= l->size()) return false;

    // Unify selected element with destination term (args[2])
    return unify_result(args, 2, (*l)[idx], subst);
}

/**
 * @brief AgentSpeak internal action: .concat(List, Element, ResultList) or .add
 * 
 * Appends an element to the end of an existing list and unifies the resulting
 * new list with ResultList.
 * 
 * @param args Vector of terms: [List, Element, ResultList].
 * @param subst The current variable substitution environment.
 * @return true if addition succeeds and unifies with ResultList; false otherwise.
 */
inline bool list_append(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Clone list elements and resolve element to append
    auto l = get_list_elements(args[0], subst);
    Term to_add = find_root(args[1], subst);
    l.push_back(to_add);

    // Unify constructed list with destination term (args[2])
    return unify_result(args, 2, make_list_term(l), subst);
}

/**
 * @brief AgentSpeak internal action: .member(Element, List)
 * 
 * Tests whether the given Element is a member of the specified List.
 * 
 * @param args Vector of terms: [Element, List].
 * @param subst The current variable substitution environment.
 * @return true if Element exists within List; false otherwise.
 */
inline bool list_member(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Resolve root element to find without copying the list
    const Term* elem = find_root_ptr(&args[0], subst);
    const auto* l = get_list_elements_ptr(args[1], subst);
    if (!l) return false;

    // Perform linear search over list items
    auto it = std::find(l->begin(), l->end(), *elem);
    return it != l->end();
}

/**
 * @brief AgentSpeak internal action: .delete(ElementToRemove, OriginalList, ResultList)
 * 
 * Removes all occurrences of ElementToRemove from OriginalList and unifies
 * the updated list with ResultList.
 * 
 * @param args Vector of terms: [ElementToRemove, OriginalList, ResultList].
 * @param subst The current variable substitution environment.
 * @return true if removal succeeds and unifies with ResultList; false otherwise.
 */
inline bool list_delete(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Resolve element to erase and extract elements
    Term target = find_root(args[0], subst);
    auto l = get_list_elements(args[1], subst);

    // Erase matching occurrences via standard erase-remove idiom
    l.erase(std::remove(l.begin(), l.end(), target), l.end());

    // Unify resulting list with destination term (args[2])
    return unify_result(args, 2, make_list_term(l), subst);
}

/**
 * @brief AgentSpeak internal action: .reverse(OriginalList, ReversedList)
 * 
 * Reverses the order of elements in OriginalList and unifies the reversed
 * list with ReversedList.
 * 
 * @param args Vector of terms: [OriginalList, ReversedList].
 * @param subst The current variable substitution environment.
 * @return true if reversal succeeds and unifies with ReversedList; false otherwise.
 */
inline bool list_reverse(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.empty()) return false;

    // Extract elements and construct reversed vector in a single pass
    const auto* l = get_list_elements_ptr(args[0], subst);
    std::vector<Term> rev;
    if (l) {
        rev.assign(l->rbegin(), l->rend());
    }

    // Unify with destination term (args[1])
    return unify_result(args, 1, Term::create_list(std::move(rev)), subst);
}

/**
 * @brief AgentSpeak internal action: .empty(List)
 * 
 * Succeeds if the given list contains zero elements.
 * 
 * @param args Vector of terms: [List].
 * @param subst The current variable substitution environment.
 * @return true if List is empty; false if it contains elements or is not a list.
 */
inline bool list_empty(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.empty()) return false;

    // Check emptiness without copying
    const auto* l = get_list_elements_ptr(args[0], subst);
    return !l || l->empty();
}

/**
 * @brief AgentSpeak internal action: .sort(OriginalList, SortedList)
 * 
 * Sorts the elements of OriginalList in ascending lexicographical string order,
 * unifying the sorted sequence with SortedList.
 * 
 * @param args Vector of terms: [OriginalList, SortedList].
 * @param subst The current variable substitution environment.
 * @return true if sorting succeeds and unifies with SortedList; false otherwise.
 */
inline bool list_sort(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.empty()) return false;

    // Extract elements and sort using lexicographical comparator
    auto l = get_list_elements(args[0], subst);
    std::sort(l.begin(), l.end(), [](const Term& a, const Term& b) {
        return a.to_string() < b.to_string();
    });

    // Unify sorted result with destination term (args[1])
    return unify_result(args, 1, make_list_term(l), subst);
}

/**
 * @brief AgentSpeak internal action: .union(List1, List2, ResultList)
 * 
 * Computes the set union of two lists (preserving order of List1 and appending
 * non-duplicate elements from List2), unifying the result with ResultList.
 * 
 * @param args Vector of terms: [List1, List2, ResultList].
 * @param subst The current variable substitution environment.
 * @return true if union succeeds and unifies with ResultList; false otherwise.
 */
inline bool list_union(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Extract elements from both lists
    auto l1 = get_list_elements(args[0], subst);
    auto l2 = get_list_elements(args[1], subst);
    
    // Combine unique elements without duplicates
    std::vector<Term> res = l1;
    for (const auto& item : l2) {
        if (std::find(res.begin(), res.end(), item) == res.end()) {
            res.push_back(item);
        }
    }

    // Unify union list with destination term (args[2])
    return unify_result(args, 2, make_list_term(res), subst);
}

/**
 * @brief AgentSpeak internal action: .intersection(List1, List2, ResultList)
 * 
 * Computes the set intersection of two lists (retaining elements present in both),
 * unifying the result with ResultList.
 * 
 * @param args Vector of terms: [List1, List2, ResultList].
 * @param subst The current variable substitution environment.
 * @return true if intersection succeeds and unifies with ResultList; false otherwise.
 */
inline bool list_intersection(const std::vector<Term>& args, Substitution& subst) {
    // Validate argument count
    if (args.size() < 2) return false;

    // Extract elements from both lists
    auto l1 = get_list_elements(args[0], subst);
    auto l2 = get_list_elements(args[1], subst);
    
    // Filter elements present in both sets
    std::vector<Term> res;
    for (const auto& item : l1) {
        if (std::find(l2.begin(), l2.end(), item) != l2.end()) {
            res.push_back(item);
        }
    }

    // Unify intersection list with destination term (args[2])
    return unify_result(args, 2, make_list_term(res), subst);
}

}

#endif // BDI_STDLIB_LIST_HPP
