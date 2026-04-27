#include <SWI-cpp2.h>
#include <iostream>
#include <string>
#include <vector>

// Escapa gli apici singoli e wrappa la stringa per Prolog
std::string quote(const std::string& s) {
    std::string out = "'";
    for (char c : s) {
        if (c == '\'') out += "\\'";
        else out += c;
    }
    out += "'";
    return out;
}

// Query generica: goal come stringa, ritorna vettore di righe
std::vector<std::vector<std::string>> prolog_query(
    const std::string& goal,
    int n_vars)
{
    std::vector<std::vector<std::string>> results;

    std::string vars;
    for (int i = 1; i <= n_vars; i++) {
        if (i > 1) vars += ",";
        vars += "V" + std::to_string(i);
    }

    std::string call =
        "findall(row(" + vars + "), (" + goal + "), Rows),"
        "nb_setval('__rows__', Rows)";

    PlCall(call);

    PlTermv gav(2);
    gav[0] = PlTerm_atom("__rows__");
    PlQuery get_q("nb_getval", gav);
    if (!get_q.next_solution()) return results;

    PlTerm list = gav[1];
    while (PL_is_list(list.C_)) {
        PlTerm_var head, tail;
        if (!list.get_list(head, tail)) break;

        std::vector<std::string> row;
        for (int i = 1; i <= n_vars; i++)
            row.push_back(head[i].as_string());

        results.push_back(row);
        list = tail;
    }

    return results;
}

int main(int argc, char** argv) {
    PlEngine e(argc, argv);

    try {
        // --- Inserimento fatti ---
        PlCall("agente1:assertz(belief('belief', 'colore', '(rosso, 2)'))");
        PlCall("agente1:assertz(belief('belief', 'posizione', '(10, 20)'))");
        PlCall("agente1:assertz(belief('desire', 'meta', '(arrivo, 5)'))");
        std::cout << "--- Fatti inseriti ---\n";

        // --- Lettura completa (nessun filtro) ---
        std::cout << "\n--- Tutti i belief ---\n";
        auto tutti = prolog_query("agente1:belief(Tipo, Chiave, Valore)", 3);
        for (const auto& row : tutti)
            std::cout << "Tipo=" << row[0]
                      << "  Chiave=" << row[1]
                      << "  Valore=" << row[2] << "\n";

        // --- Lettura con filtro su Tipo ---
        std::string tipo_filtro = "belief";
        std::cout << "\n--- Filtro su Tipo=" << tipo_filtro << " ---\n";
        auto per_tipo = prolog_query(
            "agente1:belief(" + quote(tipo_filtro) + ", Chiave, Valore)", 2);
        for (const auto& row : per_tipo)
            std::cout << "Chiave=" << row[0]
                      << "  Valore=" << row[1] << "\n";

        // --- Lettura con filtro su Tipo e Chiave ---
        std::string chiave_filtro = "colore";
        std::cout << "\n--- Filtro su Tipo=" << tipo_filtro
                  << " Chiave=" << chiave_filtro << " ---\n";
        auto per_chiave = prolog_query(
            "agente1:belief(" + quote(tipo_filtro) + ","
                              + quote(chiave_filtro) + ", Valore)", 1);
        for (const auto& row : per_chiave)
            std::cout << "Valore=" << row[0] << "\n";

    } catch (const PlException& ex) {
        std::cerr << "Errore: " << ex.as_string() << std::endl;
        return 1;
    }

    return 0;
}