#ifndef BDI_AGENT_NODE_HPP
#define BDI_AGENT_NODE_HPP

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/variant.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <string>
#include <memory>
#include <vector>

#include "../../TRANSPILER/CPP_LIB/bdi_core.hpp"

namespace godot {

class BDIAgentNode;

/**
 * @class BDIActionHandle
 * @brief Handle passato a GDScript per completare o fallire azioni ambientali asincrone.
 */
class BDIActionHandle : public RefCounted {
    // GDCLASS: definisce le proprietà e i metodi che saranno esposti a GDScript.
    GDCLASS(BDIActionHandle, RefCounted)

private:
    bdi::Intention* intention = nullptr;
    BDIAgentNode* agent_node = nullptr;
    bool resolved = false;

protected:
    static void _bind_methods();

public:
    BDIActionHandle() = default;

    void init(bdi::Intention* p_intention, BDIAgentNode* p_node);
    void complete();
    void fail();
    bool is_resolved() const { return resolved; }
};

/**
 * @class BDIAgentNode
 * @brief Nodo Godot che incapsula un agente BDI.
 */
class BDIAgentNode : public Node {
    // GDCLASS: definisce le proprietà e i metodi che saranno esposti a GDScript.
    GDCLASS(BDIAgentNode, Node)

private:
    String agent_name = "cleaner_robot";
    int cycles_per_frame = 1;
    bool active = true;

    bdi::Agent* agent = nullptr;

protected:
    static void _bind_methods();

public:
    BDIAgentNode();
    ~BDIAgentNode();

    void _ready() override;
    void _process(double delta) override;
    void set_agent_name(const String& p_name);
    String get_agent_name() const;
    void set_cycles_per_frame(int p_cycles);
    int get_cycles_per_frame() const;
    void set_active(bool p_active);
    bool is_active() const;
    void add_belief(const String& functor, const Array& args);
    void remove_belief(const String& functor, const Array& args);
    bool check_belief(const String& functor, const Array& args);
    void post_event(const String& trigger_type, const String& functor, const Array& args);
    void handle_env_action(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention);
};

} 

#endif 
