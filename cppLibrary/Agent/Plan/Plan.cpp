#include "Plan.h"

void Plan::ExecuteActions() {
    if(this->instructionCounter < this->instructions.size()) {
        this->instructions.at(this->instructionCounter)->Execute();
        this->instructionCounter++;
    }
}
