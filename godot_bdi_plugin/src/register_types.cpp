/**
 * @file register_types.cpp
 * @brief Implementation of the GDExtension entry point and registration of C++ classes for Godot 4.
 */

#include "register_types.hpp"

#include "bdi_agent_node.hpp"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

/*
 * @brief Function to initialize the BDI module.
 * @param p_level Initialization level.
 * @return void
*/
void initialize_bdi_module(ModuleInitializationLevel p_level) {
    printf("[BDI Plugin DEBUG] initialize_bdi_module called with level: %d\n", (int)p_level);
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    // Register the following within the game engine 
    // godot in such a way that once the 
    // relative classes are executed they are available within 
    // the editor and the game engine. 
    // So the only thing left to do is see 
    // if the following classes integrate or not the transition
    // to the Agent classes for the bdi engine
    ClassDB::register_class<BDIActionHandle>();
    ClassDB::register_class<BDIAgentNative>();
    printf("[BDI Plugin DEBUG] Registered BDIActionHandle and BDIAgentNative in ClassDB!\n");
}

void uninitialize_bdi_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
}

extern "C" {
/**
 * @brief Main entry point exported by the dynamic library (.so / .dll) loaded by Godot.
 * @param p_get_proc_address Pointer to the GDExtension symbol resolution function.
 * @param p_library Handle of the loaded dynamic library.
 * @param r_initialization Structure for registering init/deinit functions.
 * @return GDExtensionBool true if initialization was successful.
 */
GDExtensionBool GDE_EXPORT bdi_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
    godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

    init_obj.register_initializer(initialize_bdi_module);
    init_obj.register_terminator(uninitialize_bdi_module);
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

    return init_obj.init();
}
}
