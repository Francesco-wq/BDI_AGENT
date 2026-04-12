#include <string>
#include <vector>
#include "Belief/Visitor.h"
#include "Plan/Plan.h"

//  Agent dentro Agnet Speak sono le entità principali
//  che vengono utilizzate e che funzionano all'interno del sistema
class Agent {
public:
  Agent(std::vector<Belief> beliefs, std::vector<Plan> plans) : Beliefs(beliefs), AvailablePlans(plans) {}
  ~Agent() {}

private:
  //  Per ora non penso a come possano essere usati o
  //  impostati i GOALS all'interno di agent speak perchè
  //  non ha forse senso usarli, in quanto a parte per la
  //  richiesta di esecuzione essi non servono davvero
  //  Probabilmente il modo corretto potrebbe essere qualcosa
  //  del tipo: Piani, attivato un Goal, preso piano e viene poi
  //  messo nelle intenzioni è eseguito.
  std::string name;
  std::vector<Belief> Beliefs;
  std::vector<Plan>   AvailablePlans;
  std::vector<Plan>   Intentions;
};