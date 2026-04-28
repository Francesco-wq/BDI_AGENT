#include <string>

//  La classe padre di tutte le possibili 
//  azioni che un agente può compiere all'interno 
//  del proprio piano. 
//  Dovrebbe essere la classe che defacto definisce 
//  e stabilisce cosa può essere fatto in un piano.
//  Tutte le istruzioni interne dovranno essere 
//  figlie di questa classe 
class Action {
public:
    virtual void Execute() = 0;
    

};