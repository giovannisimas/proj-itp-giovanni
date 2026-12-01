#include <cstdlib>
#include <fstream>
#include <string>
#include "terreno.h"

using namespace std;

const double ALTITUDE_MAXIMA = 100.0;  // os cantos são sorteados entre 0 e este valor

// calcula o tamanho (linhas e colunas) de um terreno: 2^n + 1, ou 1 se n for 0
int calcularTamanho(int n) {
  if (n <= 0) return 1;
  int tamanho = 1;
  for (int i = 0; i < n; i++) {
    tamanho = tamanho * 2;       // calcula 2^n
  }
  return tamanho + 1;
}

// sorteia um número real entre -amplitude e +amplitude
double deslocamentoAleatorio(double amplitude) {
  double sorteio = rand() / (double) RAND_MAX;   // entre 0.0 e 1.0
  return (sorteio * 2.0 - 1.0) * amplitude;      // entre -amplitude e +amplitude
}

Terreno::Terreno(int n) {
  altitudes = nullptr;                // ainda não há matriz para liberar
  largura = 0;
  profundidade = 0;
  int tamanho = calcularTamanho(n);
  alocar(tamanho, tamanho);
}

Terreno::Terreno(const Terreno& outro) {
  largura = outro.largura;
  profundidade = outro.profundidade;
  altitudes = new double[largura * profundidade];   // matriz própria, não compartilhada
  for (int i = 0; i < largura * profundidade; i++) {
    altitudes[i] = outro.altitudes[i];              // copia cada altitude
  }
}

Terreno::~Terreno() {
  delete[] altitudes;                 // libera a matriz
}

void Terreno::alocar(int largura, int profundidade) {
  if (altitudes != nullptr) {
    delete[] altitudes;               // libera a matriz antiga
  }
  this->largura = largura;
  this->profundidade = profundidade;
  altitudes = new double[largura * profundidade];
  for (int i = 0; i < largura * profundidade; i++) {
    altitudes[i] = 0.0;               // valor default
  }
}

int Terreno::obterLargura() const {
  return largura;
}

int Terreno::obterProfundidade() const {
  return profundidade;
}

double Terreno::obterAltitude(int lin, int col) const {
  if (lin < 0 || lin >= profundidade || col < 0 || col >= largura) {
    return 0.0;                       // coordenada inválida
  }
  return altitudes[lin * largura + col];
}

void Terreno::definirAltitude(int lin, int col, double altitude) {
  if (lin >= 0 && lin < profundidade && col >= 0 && col < largura) {
    altitudes[lin * largura + col] = altitude;
  }
}

void Terreno::gerar(int n, double rugosidade) {
  int tamanho = calcularTamanho(n);
  alocar(tamanho, tamanho);           // nova matriz, toda 0.0

  // sorteia a altitude dos 4 cantos
  int ultimo = tamanho - 1;
  definirAltitude(0, 0, rand() / (double) RAND_MAX * ALTITUDE_MAXIMA);
  definirAltitude(0, ultimo, rand() / (double) RAND_MAX * ALTITUDE_MAXIMA);
  definirAltitude(ultimo, 0, rand() / (double) RAND_MAX * ALTITUDE_MAXIMA);
  definirAltitude(ultimo, ultimo, rand() / (double) RAND_MAX * ALTITUDE_MAXIMA);

  diamondSquare(rugosidade);
}

void Terreno::diamondSquare(double rugosidade) {
  if (largura != profundidade) return;      // precisa ser quadrada

  int passo = largura - 1;                  // distância entre os cantos de cada quadrado
  int potencia = 1;
  while (potencia < passo) {
    potencia = potencia * 2;
  }
  if (passo < 1 || potencia != passo) return;   // o tamanho precisa ser 2^n + 1

  double amplitude = ALTITUDE_MAXIMA * rugosidade;   // deslocamento máximo desta iteração
  while (passo > 1) {
    diamond(passo, amplitude);
    square(passo, amplitude);
    passo = passo / 2;                      // quadrados menores na próxima iteração
    amplitude = amplitude * rugosidade;     // o deslocamento diminui
  }
}

void Terreno::diamond(int passo, double amplitude) {
  int meio = passo / 2;
  // lin e col são o canto superior esquerdo de cada quadrado de lado 'passo'
  for (int lin = 0; lin < profundidade - 1; lin += passo) {
    for (int col = 0; col < largura - 1; col += passo) {
      double soma = obterAltitude(lin, col)                  // superior esquerdo
                  + obterAltitude(lin, col + passo)          // superior direito
                  + obterAltitude(lin + passo, col)          // inferior esquerdo
                  + obterAltitude(lin + passo, col + passo); // inferior direito
      definirAltitude(lin + meio, col + meio, soma / 4.0 + deslocamentoAleatorio(amplitude));
    }
  }
}

void Terreno::square(int passo, double amplitude) {
  int meio = passo / 2;
  for (int lin = 0; lin < profundidade; lin += meio) {
    // linhas "pares" (lin / meio par) têm pontos nas colunas meio, meio + passo...
    // linhas "ímpares" têm pontos nas colunas 0, passo, 2*passo...
    int inicio = 0;
    if ((lin / meio) % 2 == 0) {
      inicio = meio;
    }
    for (int col = inicio; col < largura; col += passo) {
      double soma = 0.0;
      int quantidade = 0;                    // quantos vizinhos existem dentro do terreno
      if (lin - meio >= 0) {                 // vizinho de cima
        soma += obterAltitude(lin - meio, col);
        quantidade++;
      }
      if (lin + meio < profundidade) {       // vizinho de baixo
        soma += obterAltitude(lin + meio, col);
        quantidade++;
      }
      if (col - meio >= 0) {                 // vizinho da esquerda
        soma += obterAltitude(lin, col - meio);
        quantidade++;
      }
      if (col + meio < largura) {            // vizinho da direita
        soma += obterAltitude(lin, col + meio);
        quantidade++;
      }
      definirAltitude(lin, col, soma / quantidade + deslocamentoAleatorio(amplitude));
    }
  }
}

bool Terreno::salvar(const string& nomeArquivo) const {
  ofstream arquivo(nomeArquivo);
  if (!arquivo.is_open()) return false;

  arquivo << largura << " " << profundidade << "\n";   // dimensões
  for (int lin = 0; lin < profundidade; lin++) {
    for (int col = 0; col < largura; col++) {
      arquivo << altitudes[lin * largura + col];
      if (col < largura - 1) arquivo << " ";           // espaço entre as altitudes
    }
    arquivo << "\n";                                   // uma linha da matriz por linha do arquivo
  }
  arquivo.close();
  return true;
}

bool Terreno::ler(const string& nomeArquivo) {
  ifstream arquivo(nomeArquivo);
  if (!arquivo.is_open()) return false;

  int novaLargura, novaProfundidade;
  arquivo >> novaLargura >> novaProfundidade;
  if (arquivo.fail() || novaLargura <= 0 || novaProfundidade <= 0) return false;

  alocar(novaLargura, novaProfundidade);               // descarta a matriz atual e cria a nova
  for (int i = 0; i < largura * profundidade; i++) {
    arquivo >> altitudes[i];
    if (arquivo.fail()) return false;                  // faltaram valores no arquivo
  }
  return true;
}