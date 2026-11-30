//Pietryck Ferreira dos santos conte alves
#include <cstdlib> //limpa o a tela 
#include <iostream> 
#include <string>
#include <conio.h>// usado pra ler uma tecla sem esperar que clique Enter
#include <windows.h> // Fornece os recursos do Windows ussado quando for rodar no Windows

using namespace std;

const string PERSONAGEM = "😢";

// define o tamanho do mapa
const int LINHAS = 10;
const int COLUNAS = 20;
const int CHAO = 0, PAREDE = 1, JOGADOR = 2, ESCADA = 3, SAIDA = 4, BURACO = 5; // define oque é cada coisa

// No Windows, lê a tecla do jogador sem esperar que ele aperte Enter.
int LerTecla() {
  return _getch();// Devolve para o jogo o código da tecla apertada.
}
// Escolhe conde vamos escrever
void PosicionaCursor(int coluna, int linha){
    cout.flush();
     // Guarda o endereço de onde vamos escrever: coluna e linha
    COORD pos{static_cast<SHORT>(coluna), static_cast<SHORT>(linha)};
     // Pede ao Windows para colocar o cursor nesse endereço.
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
// Cor da Parede
void ParedeAzul() {
  cout.flush();
  HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
  // COR DA PAREDE: BACKGROUND_BLUE deixa o fundo azul.
  // BACKGROUND_INTENSITY deixa esse azul mais claro.
  SetConsoleTextAttribute(console, BACKGROUND_BLUE | BACKGROUND_INTENSITY);
  cout << "  " << flush;
  
  SetConsoleTextAttribute(console, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
  }
    void LimpaTela() {
      system("cls");//Chama o comando cls do Windows para limpar o console.
    }
    
    void MostraCursor(bool visivel) {
      HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
      CONSOLE_CURSOR_INFO info{};
      if (GetConsoleCursorInfo(console, &info)) {
        info.bVisible = visivel;
        SetConsoleCursorInfo(console, &info);
      }
    }
const int MAPAS[2][LINHAS][COLUNAS] = {
  {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1},
    {1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1},
    {1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1},
    {1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 4, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  },
    {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1},
    {1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1},
    {1, 1, 1, 0, 1, 0, 5, 5, 5, 5, 5, 5, 5, 5, 0, 1, 1, 3, 1, 1},
    {1, 1, 1, 0, 1, 0, 5, 5, 5, 5, 5, 5, 5, 5, 0, 1, 1, 1, 1, 1},
    {1, 1, 1, 0, 1, 0, 5, 5, 5, 5, 5, 5, 5, 5, 0, 1, 1, 1, 1, 1},
    {1, 1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1},
    {1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1},
    {1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  }
};
    void Desenha(int andar, int linha, int coluna) {
      PosicionaCursor(0, 0);
      cout << "Andar " << andar + 1 << " | W A S D para mover\n";
      for (int l = 0; l < LINHAS; l++) {
        for (int c = 0; c < COLUNAS; c++) {
          switch (MAPAS[andar][l][c]) {
            case PAREDE: ParedeAzul(); break;
            case ESCADA: cout << "E "; break;
            case SAIDA: cout << "S "; break;
            case BURACO: cout << "XX"; break;
            default: cout << "  "; break;
          }
        }
        cout << '\n';
      }
      cout << "E = escada | S = saida | XX = buraco\n";
      // Cada casa tem duas colunas. Desenhar o emoji por último mantém a grade alinhada.
        PosicionaCursor(coluna * 2, linha + 1);
        cout << PERSONAGEM << flush;
    }
    void Jogar() {
      int andar = 0;
      int linha = 0, coluna = 0;
      for (int l = 0; l < LINHAS; l++) {
        for (int c = 0; c < COLUNAS; c++) {
          if (MAPAS[0][l][c] == JOGADOR) {
            linha = l;
            coluna = c;
          }
        }
      }
      LimpaTela();
      while (true) {
        Desenha(andar, linha, coluna);
        int novaLinha = linha, novaColuna = coluna;
        switch (LerTecla()) {
          case 'w': case 'W': novaLinha--; break;
          case 's': case 'S': novaLinha++; break;
          case 'a': case 'A': novaColuna--; break;
          case 'd': case 'D': novaColuna++; break;
          case EOF: return;
          default: continue;
        }
        if (novaLinha < 0 || novaLinha >= LINHAS ||
            novaColuna < 0 || novaColuna >= COLUNAS)
          continue;
        int destino = MAPAS[andar][novaLinha][novaColuna];
        if (destino == PAREDE)
          continue;
          linha = novaLinha;
        coluna = novaColuna;
        if (destino == ESCADA)
          andar = 1 - andar;
          if (destino == BURACO || destino == SAIDA) {
          PosicionaCursor(0, LINHAS + 2);
          cout << (destino == BURACO ? "Voce caiu no buraco!\n" : "Voce encontrou a saida!\n");
          cout << "Pressione uma tecla para voltar ao menu." << flush;
          LerTecla();
          return;
        }
      }
    }
int main() {
  const UINT codigoOriginal = GetConsoleOutputCP();
  SetConsoleOutputCP(CP_UTF8);
  MostraCursor(false);
  bool aberto = true;
  while (aberto) {
    LimpaTela();
    cout << "CAMINHO PARA A SALA\n\n"
         << "1. Jogar\n2. Como jogar\n3. Sair\n" << flush;
    switch (LerTecla()) {
      case '1':
        Jogar();
        break;
        case '2':
        LimpaTela();
        cout << "Use W A S D para andar uma casa. Paredes bloqueiam o caminho.\n"
             << "Pise numa escada (E) para trocar de andar.\n"
             << "Contorne o buraco (XX) e encontre a saida (S) no primeiro andar.\n\n"
             << "Pressione uma tecla para voltar ao menu." << flush;
        LerTecla();
        break;
          case '3': case EOF:
            aberto = false;
            break;
        }
      }
      LimpaTela();
      MostraCursor(true);
      SetConsoleOutputCP(codigoOriginal);
    }
    