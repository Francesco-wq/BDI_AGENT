


#include <vector>
#include <string>

class Belief {
public:

    // La forma del belief finale è questa: 
    // belief(ID, functor(Args)) :- rule_1, rule_2, ..., rule_n.
    // annotations(ID, annotation_1).
    // annotations(ID, annotation_2).
    // Tutto il file PROLOG, almeno dal punto di vista dei belief 
    // verrebbe trattato come un database in cui sono tenuti tutti 
    // i belief e le loro annotazioni.
    Belief(std::string functor ,std::string args, std::vector<std::string> annotations, std::string rules) {
        Belief::next_id++;
        this->prologBelief = "belief(" + std::to_string(Belief::next_id) + ", " + functor + "(" + args + ")) :- " + rules + ".";
        for(int i = 0; i<annotations.size(); i++){
            this->prologBelief += "annotations(" + std::to_string(Belief::next_id) + ", " + annotations[i] + ").";
        }
    }
    std::string getPrologBelief() const { return this->prologBelief; }
    ~Belief() {}

private:
    std::string prologBelief;
    static int next_id;
};

int Belief::next_id = 0;