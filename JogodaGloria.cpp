#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

// ======= Cores =======
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"

int atirarDado() {
    return rand() % 6 + 1;
}

void mostrarTabuleiro(int pos1, int pos2, const char jogador1[], const char jogador2[], int META) {
    cout << "\n" << YELLOW << "===== TABULEIRO =====" << RESET << "\n";

    for (int i = 0; i <= META; i++) {
        string cor = RESET;
        if (i == 5 || i == 9 || i == 21) cor = RED;
        else if (i == 12 || i == 15) cor = GREEN;
        else if (i == META) cor = YELLOW;

        if (i == pos1 && i == pos2)
            cout << cor << "[" << jogador1 << "&" << jogador2 << "]" << RESET;
        else if (i == pos1)
            cout << cor << "[" << jogador1 << "]" << RESET;
        else if (i == pos2)
            cout << cor << "[" << jogador2 << "]" << RESET;
        else
            cout << cor << "[" << setw(2) << i << "]" << RESET;
    }

    cout << "\n" << YELLOW << "=====================" << RESET << "\n";
}

void jogarTurno(const char jogador[], int &pos, int &perdeVez, int &espera, int outraPos, int META) {
    if (espera) {
        if (outraPos > pos) {
            cout << GREEN << jogador << " já foi ultrapassado e pode voltar a jogar!" << RESET << "\n";
            espera = 0;
        } else {
            cout << RED << jogador << " está à espera do outro jogador..." << RESET << "\n\n";
            return;
        }
    }

    if (perdeVez) {
        cout << RED << jogador << " perdeu a vez!" << RESET << "\n\n";
        perdeVez = 0;
        return;
    }

    cout << jogador << ", ENTER para atirar o dado...";
    cin.get();
    int dado = atirarDado();
    cout << " Saiu " << dado << "!\n";
    pos += dado;
    if (pos > META) pos = META;

    // Casas especiais
    if (pos == 5) { 
        cout << RED << jogador << " tropeçou e voltou 3 casas." << RESET << "\n"; 
        pos -= 3; if (pos < 0) pos = 0;
    }
    else if (pos == 9) { 
        cout << RED << jogador << " ficou com sono e perdeu a vez!" << RESET << "\n"; 
        perdeVez = 1; 
    }
    else if (pos == 12) { 
        cout << GREEN << jogador << " teve sorte e joga novamente!" << RESET << "\n";
        cout << jogador << ", ENTER para jogar novamente...";
        cin.get();
        int dadoExtra = atirarDado();
        cout << " Saiu " << dadoExtra << "!\n";
        pos += dadoExtra;
        if (pos > META) pos = META;
    }
    else if (pos == 15) { 
        cout << GREEN << jogador << " encontrou um atalho e avançou 3 casas}!" << RESET << "\n"; 
        pos += 3; if (pos > META) pos = META;
    }
    else if (pos == 21) { 
        cout << RED << jogador << " deve esperar até o outro jogador ultrapassar!" << RESET << "\n"; 
        espera = 1; 
    }

    cout << jogador << " está na casa " << pos << ".\n\n";
}

int main() {
    srand(time(0));

    const int META = 30;
    int pos1 = 0, pos2 = 0;
    int p1PerdeVez = 0, p2PerdeVez = 0;
    int p1Espera = 0, p2Espera = 0;

    char jogador1[50], jogador2[50];

    cout << YELLOW << "=== JOGO DA GLÓRIA ===" << RESET << "\n\n";
    cout << "Nome do Jogador 1: "; cin >> jogador1;
    cout << "Nome do Jogador 2: "; cin >> jogador2;
    cin.ignore();

    cout << "\nObjetivo: chegar na casa " << META << "!\n\n";
    cout << "REGRAS ESPECIAIS:\n";
    cout << RED << "5, 9, 21" << RESET << "  - Casas perigosas\n";
    cout << GREEN << "12, 15" << RESET << "   - Casas de sorte\n";
    cout << YELLOW << META << RESET << "       - META (vitória)\n\n";

    int turno = 1;

    while (pos1 < META && pos2 < META) {
        cout << "-----------------------------\n";
        cout << "Rodada " << turno++ << "\n";

        mostrarTabuleiro(pos1, pos2, jogador1, jogador2, META);

        jogarTurno(jogador1, pos1, p1PerdeVez, p1Espera, pos2, META);
        if (pos1 >= META) break;

        jogarTurno(jogador2, pos2, p2PerdeVez, p2Espera, pos1, META);
    }

    mostrarTabuleiro(pos1, pos2, jogador1, jogador2, META);

    if (pos1 >= META)
        cout << "\n" << YELLOW << "🏆 " << jogador1 << " Ganhou o Jogo!" << RESET << "\n";
    else
        cout << "\n" << YELLOW << "🏆 " << jogador2 << " Ganhou o Jogo!" << RESET << "\n";

    cout << "\nFim de jogo!\n";
    return 0;
}