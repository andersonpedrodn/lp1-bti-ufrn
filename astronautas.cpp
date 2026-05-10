#include <iostream>
#include <string>
#include <vector>

using namespace std;

// --- CLASSE ASTRONAUTA ---
class Astronauta {
public:
    string cpf;
    string nome;
    int idade;
    bool vivo;
    bool disponivel;

    Astronauta(string _cpf, int _idade, string _nome) {
        cpf = _cpf;
        idade = _idade;
        nome = _nome;
        vivo = true;
        disponivel = true;
    }
};

// --- CLASSE VOO ---
class Voo {
public:
    int codigo;
    vector<string> passageiros;
    string estado;

    Voo(int _codigo) {
        codigo = _codigo;
        estado = "planejado";
    }
};

// --- FUNÇÕES DE BUSCA ---
int buscarAst(string cpf, const vector<Astronauta>& lista) {
    for (int i = 0; i < (int)lista.size(); i++) {
        if (lista[i].cpf == cpf) return i;
    }
    return -1;
}

int buscarVoo(int codigo, const vector<Voo>& lista) {
    for (int i = 0; i < (int)lista.size(); i++) {
        if (lista[i].codigo == codigo) return i;
    }
    return -1;
}

int main() {
    vector<Astronauta> astronautas;
    vector<Voo> voos;
    string comando;

    while (cin >> comando && comando != "FIM") {

        if (comando == "CADASTRAR_ASTRONAUTA") {
            string cpf, nome;
            int idade;
            cin >> cpf >> idade;
            cin >> ws;
            getline(cin, nome);

            if (buscarAst(cpf, astronautas) != -1) {
                cout << "Erro: CPF ja cadastrado." << endl;
            } else {
                astronautas.push_back(Astronauta(cpf, idade, nome));
                cout << "Astronauta cadastrado com sucesso." << endl;
            }
        }

        else if (comando == "CADASTRAR_VOO") {
            int codigo;
            cin >> codigo;
            if (buscarVoo(codigo, voos) != -1) {
                cout << "Erro: Codigo de voo ja existe." << endl;
            } else {
                voos.push_back(Voo(codigo));
                cout << "Voo cadastrado com sucesso." << endl;
            }
        }

        else if (comando == "ADICIONAR_ASTRONAUTA") {
            string cpf;
            int codigo;
            cin >> cpf >> codigo;
            int iA = buscarAst(cpf, astronautas);
            int iV = buscarVoo(codigo, voos);

            if (iA == -1 || iV == -1) cout << "Erro: Dados invalidos." << endl;
            else if (voos[iV].estado != "planejado") cout << "Erro: Voo nao planejado." << endl;
            else if (!astronautas[iA].vivo) cout << "Erro: Astronauta morto." << endl;
            else {
                bool jaEsta = false;
                for (string p : voos[iV].passageiros) {
                    if (p == cpf) jaEsta = true;
                }
                if (jaEsta) cout << "Erro: Astronauta ja esta no voo." << endl;
                else {
                    voos[iV].passageiros.push_back(cpf);
                    cout << "Astronauta adicionado ao voo." << endl;
                }
            }
        }

        else if (comando == "REMOVER_ASTRONAUTA") {
            string cpf;
            int codigo;
            cin >> cpf >> codigo;
            int iA = buscarAst(cpf, astronautas);  
            int iV = buscarVoo(codigo, voos);

            if (iA == -1 || iV == -1) {
                cout << "Erro: Dados invalidos." << endl;
            } else if (voos[iV].estado != "planejado") {
                cout << "Erro: Voo nao planejado." << endl;
            } else {
                bool achei = false;
                for (int i = 0; i < (int)voos[iV].passageiros.size(); i++) {
                    if (voos[iV].passageiros[i] == cpf) {
                        voos[iV].passageiros.erase(voos[iV].passageiros.begin() + i);
                        achei = true;
                        cout << "Astronauta removido." << endl;
                        break;
                    }
                }
                if (!achei) cout << "Erro: Astronauta nao esta no voo." << endl;
            }
        }

        else if (comando == "LANCAR_VOO") {
            int codigo;
            cin >> codigo;
            int iV = buscarVoo(codigo, voos);

            if (iV != -1 && voos[iV].estado == "planejado" && !voos[iV].passageiros.empty()) {
                bool todosProntos = true;
                for (string p : voos[iV].passageiros) {
                    int iA = buscarAst(p, astronautas);
                    if (!astronautas[iA].vivo || !astronautas[iA].disponivel) todosProntos = false;
                }
                if (todosProntos) {
                    voos[iV].estado = "em curso";
                    for (string p : voos[iV].passageiros) {
                        int iA = buscarAst(p, astronautas);
                        astronautas[iA].disponivel = false;
                    }
                    cout << "Voo lancado com sucesso." << endl;
                } else cout << "Erro: Nem todos os astronautas estao disponiveis ou vivos." << endl;
            } else cout << "Erro: Condicoes de lancamento nao atendidas." << endl;
        }

        else if (comando == "EXPLODIR_VOO") {
            int codigo;
            cin >> codigo;
            int iV = buscarVoo(codigo, voos);
            if (iV != -1 && voos[iV].estado == "em curso") {
                voos[iV].estado = "finalizado com explosao";
                for (string p : voos[iV].passageiros) {
                    int iA = buscarAst(p, astronautas);
                    astronautas[iA].vivo = false;
                    astronautas[iA].disponivel = false;
                }
                cout << "Voo explodiu. Todos morreram." << endl;
            } else cout << "Erro: Apenas voos em curso podem explodir." << endl;
        }

        else if (comando == "FINALIZAR_VOO") {
            int codigo;
            cin >> codigo;
            int iV = buscarVoo(codigo, voos);
            if (iV != -1 && voos[iV].estado == "em curso") {
                voos[iV].estado = "finalizado com sucesso";
                for (string p : voos[iV].passageiros) {
                    int iA = buscarAst(p, astronautas);
                    astronautas[iA].disponivel = true;
                }
                cout << "Voo finalizado com sucesso." << endl;
            } else cout << "Erro: Apenas voos em curso podem ser finalizados." << endl;
        }

        else if (comando == "LISTAR_VOOS") {
            string estados[] = {"planejado", "em curso", "finalizado com sucesso", "finalizado com explosao"};
            for (int i = 0; i < 4; i++) {
                string est = estados[i];
                cout << "Voos " << est << ":" << endl;
                for (int j = 0; j < (int)voos.size(); j++) {
                    if (voos[j].estado == est) {
                        cout << "Codigo: " << voos[j].codigo
                             << " | Estado: " << voos[j].estado  
                             << " | Astronautas: ";
                        for (string p : voos[j].passageiros) {
                            int iA = buscarAst(p, astronautas);
                            cout << astronautas[iA].nome << " (" << p << ") ";
                        }
                        cout << endl;
                    }
                }
            }
        }

        else if (comando == "LISTAR_MORTOS") {
            cout << "Astronautas Mortos:" << endl;
            for (int i = 0; i < (int)astronautas.size(); i++) {
                if (!astronautas[i].vivo) {
                    cout << "CPF: " << astronautas[i].cpf << " | Nome: " << astronautas[i].nome << " | Voos: ";
                    for (int j = 0; j < (int)voos.size(); j++) {
                        if (voos[j].estado != "planejado") {
                            for (string p : voos[j].passageiros) {
                                if (p == astronautas[i].cpf) cout << voos[j].codigo << " ";
                            }
                        }
                    }
                    cout << endl;
                }
            }
        }
    }
    return 0;
}