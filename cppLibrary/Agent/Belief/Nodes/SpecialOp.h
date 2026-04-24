#pragma once
#include "../Core/Types.h"
#include <memory>

//  Operazione che serve per unificare i vari operandi
//  presenti all'interno del linguaggio PROLOG-like
//  Presente in logica pura
class UNIFY {
public:
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;
    UNIFY(std::shared_ptr<Node> left, std::shared_ptr<Node> right)
        : left(std::move(left)), right(std::move(right)) {}
};

//  Operazione che serve per trovare tutte le soluzioni di un goal
//  e ritornare la lista delle soluzioni
//  Non è presente in AgentSpeak ma serve per estendere il linguaggio
class FINDALL {
public:
    std::shared_ptr<Node> term;   
    std::shared_ptr<Node> goal;    
    std::shared_ptr<Node> result;  
    FINDALL(std::shared_ptr<Node> term, std::shared_ptr<Node> goal, std::shared_ptr<Node> result)
        : term(std::move(term)), goal(std::move(goal)), result(std::move(result)) {}
};
