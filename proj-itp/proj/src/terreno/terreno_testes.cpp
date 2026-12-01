#define DOCTEST_CONFIG_IMPLEMENT
#include <cstdlib>
#include <fstream>
#include <string>
#include "../doctest.h"
#include "terreno.h"  // veja que esse arquivo não existe ainda, você precisará criá-lo para definir a classe Terreno.

TEST_CASE("Testa a criação de um terreno de uma única célula") {
  Terreno terreno(0); // 2^0 + 1 = 1
  CHECK(terreno.obterLargura() == 1);
  CHECK(terreno.obterProfundidade() == 1);
}

TEST_CASE("Testa a geração aleatória de altitudes") {
  Terreno terreno(2);
  CHECK(terreno.obterLargura() == 5);
  CHECK(terreno.obterProfundidade() == 5);
}

// Você precisará criar testes adicionais para cobrir os métodos privados da classe.
// Os testes vão depender de como você estruturou o algoritmo de geração do terreno (Square e Diamond).
// Então, escreva seus próprios testes para os métodos das etapas Square e Diamond.
// Você pode torná-los públicos temporariamente para fins de teste.


TEST_CASE("Testa se todas as células de um terreno novo têm o valor default") {
  Terreno terreno(2);   // 5x5
  for (int lin = 0; lin < 5; lin++) {
    for (int col = 0; col < 5; col++) {
      CHECK(terreno.obterAltitude(lin, col) == 0.0);
    }
  }
}

TEST_CASE("Testa o acesso a uma coordenada inválida") {
  Terreno terreno(1);   // 3x3
  terreno.definirAltitude(1, 1, 7.0);
  CHECK(terreno.obterAltitude(1, 1) == 7.0);
  CHECK(terreno.obterAltitude(-1, 0) == 0.0);
  CHECK(terreno.obterAltitude(0, 3) == 0.0);
  CHECK(terreno.obterAltitude(3, 0) == 0.0);
}

TEST_CASE("Testa o salvamento de um terreno 5x5 em arquivo") {
  Terreno terreno(2);
  bool salvou = terreno.salvar("terreno_5x5_teste.txt");
  CHECK(salvou);

  std::ifstream arquivo("terreno_5x5_teste.txt");
  CHECK(arquivo.is_open());

  int largura, profundidade;
  arquivo >> largura >> profundidade;
  CHECK(largura == 5);
  CHECK(profundidade == 5);

  double valor;
  for (int i = 0; i < 25; i++) {
    arquivo >> valor;
    CHECK(valor == 0.0);
  }
  arquivo.close();
}

TEST_CASE("Testa a leitura de um terreno 3x3 a partir de um arquivo") {
  std::ofstream saida("terreno_3x3_teste.txt");
  saida << "3 3\n10 20 30\n40 50 60\n70 80 90\n";
  saida.close();

  Terreno terreno(3);   // começa 9x9: a leitura deve trocar a matriz por uma 3x3
  bool leu = terreno.ler("terreno_3x3_teste.txt");
  CHECK(leu);
  CHECK(terreno.obterLargura() == 3);
  CHECK(terreno.obterProfundidade() == 3);
  CHECK(terreno.obterAltitude(0, 0) == 10.0);
  CHECK(terreno.obterAltitude(0, 2) == 30.0);
  CHECK(terreno.obterAltitude(1, 1) == 50.0);
  CHECK(terreno.obterAltitude(2, 0) == 70.0);
  CHECK(terreno.obterAltitude(2, 2) == 90.0);
}

TEST_CASE("Testa a leitura de um arquivo inexistente") {
  Terreno terreno(1);
  CHECK_FALSE(terreno.ler("arquivo_que_nao_existe.txt"));
  CHECK(terreno.obterLargura() == 3);   // o terreno não foi alterado
}

TEST_CASE("Testa o Diamond-Square com rugosidade 0 e cantos iguais") {
  Terreno terreno(3);   // 9x9
  terreno.definirAltitude(0, 0, 42.0);
  terreno.definirAltitude(0, 8, 42.0);
  terreno.definirAltitude(8, 0, 42.0);
  terreno.definirAltitude(8, 8, 42.0);

  terreno.diamondSquare(0.0);   // sem deslocamento: tudo deve valer 42

  for (int lin = 0; lin < 9; lin++) {
    for (int col = 0; col < 9; col++) {
      CHECK(terreno.obterAltitude(lin, col) == 42.0);
    }
  }
}

TEST_CASE("Testa uma iteração do Diamond-Square (Diamond e Square) em um terreno 3x3") {
  Terreno terreno(1);   // 3x3: só há uma iteração
  terreno.definirAltitude(0, 0, 10.0);
  terreno.definirAltitude(0, 2, 20.0);
  terreno.definirAltitude(2, 0, 30.0);
  terreno.definirAltitude(2, 2, 40.0);

  terreno.diamondSquare(0.0);   // sem deslocamento: só médias

  // cantos não mudam
  CHECK(terreno.obterAltitude(0, 0) == 10.0);
  CHECK(terreno.obterAltitude(0, 2) == 20.0);
  CHECK(terreno.obterAltitude(2, 0) == 30.0);
  CHECK(terreno.obterAltitude(2, 2) == 40.0);

  // Diamond: centro = média dos 4 cantos = (10 + 20 + 30 + 40) / 4
  CHECK(terreno.obterAltitude(1, 1) == doctest::Approx(25.0));

  // Square: cada lado = média dos 3 vizinhos dentro do terreno
  CHECK(terreno.obterAltitude(0, 1) == doctest::Approx((10.0 + 20.0 + 25.0) / 3.0));
  CHECK(terreno.obterAltitude(1, 0) == doctest::Approx((10.0 + 30.0 + 25.0) / 3.0));
  CHECK(terreno.obterAltitude(1, 2) == doctest::Approx((20.0 + 40.0 + 25.0) / 3.0));
  CHECK(terreno.obterAltitude(2, 1) == doctest::Approx((30.0 + 40.0 + 25.0) / 3.0));
}

TEST_CASE("Testa se a geração aleatória preenche o terreno") {
  Terreno terreno;
  terreno.gerar(4, 0.5);   // 17x17
  CHECK(terreno.obterLargura() == 17);
  CHECK(terreno.obterProfundidade() == 17);

  // com sorteio de cantos entre 0 e 100, é quase impossível que todas as células valham 0
  bool algumaDiferenteDeZero = false;
  for (int lin = 0; lin < 17; lin++) {
    for (int col = 0; col < 17; col++) {
      if (terreno.obterAltitude(lin, col) != 0.0) algumaDiferenteDeZero = true;
    }
  }
  CHECK(algumaDiferenteDeZero);
}

TEST_CASE("Testa a cópia de um terreno") {
  Terreno original(1);
  original.definirAltitude(1, 1, 7.0);

  Terreno copia = original;
  original.definirAltitude(1, 1, 9.0);

  CHECK(copia.obterAltitude(1, 1) == 7.0);   // a cópia tem a sua própria matriz
  CHECK(original.obterAltitude(1, 1) == 9.0);
}


// o main foi implementado aqui para inicializar o gerador de números aleatórios antes dos testes.
int main(int argc, char** argv) {
  // inicializa o gerador de números aleatórios uma única vez no programa.
  // o valor é fixo para que os testes sejam reprodutíveis, ou seja, que sempre gerem os mesmos resultados.
  // isso é importante para debugar. você pode alterar o valor para gerar diferentes terrenos aleatórios.
  std::srand(100);

  doctest::Context context;
  return context.run(); 
}