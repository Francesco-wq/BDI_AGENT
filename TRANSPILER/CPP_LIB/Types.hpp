/**
 * @file Types.hpp
 * @brief Shim di retrocompatibilità: include tutti i tipi base del motore BDI.
 *
 * Questo file esiste per i moduli che includevano il vecchio Types.hpp monolitico.
 * Include semplicemente i quattro header separati nell'ordine corretto.
 */

#ifndef BDI_TYPES_HPP
#define BDI_TYPES_HPP

#include "Term.hpp"
#include "UnionFind.hpp"
#include "Literal.hpp"
#include "Unify.hpp"

#endif // BDI_TYPES_HPP
