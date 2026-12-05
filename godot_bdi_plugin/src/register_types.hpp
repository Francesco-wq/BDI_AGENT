/**
 * @file register_types.hpp
 * @brief Header for the initialization of the GDExtension BDI Plugin module in Godot 4.
 */

#ifndef BDI_REGISTER_TYPES_HPP
#define BDI_REGISTER_TYPES_HPP

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

/**
 * @brief Initializes the GDExtension module by registering the native C++ classes in ClassDB.
 * @param p_level The current initialization level of Godot.
 */
void initialize_bdi_module(ModuleInitializationLevel p_level);

/**
 * @brief De-initializes the GDExtension module and releases allocated resources.
 * @param p_level The current de-initialization level of Godot.
 */
void uninitialize_bdi_module(ModuleInitializationLevel p_level);

#endif // BDI_REGISTER_TYPES_HPP
