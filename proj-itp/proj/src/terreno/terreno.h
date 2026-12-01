#pragma once
#include <string>

/**
 * Representa um terreno por meio de um mapa de altitudes: uma matriz de números reais, onde cada
 * célula é a altitude de um ponto. A matriz é guardada em um único array alocado dinamicamente,
 * linha por linha: a célula (lin, col) fica na posição lin * largura + col.
 * Os terrenos gerados são quadrados, com 2^N + 1 linhas e colunas (exceto N = 0, que tem 1 célula).
 */
class Terreno {
public:
  /**
   * Cria um terreno quadrado com todas as altitudes iguais a 0.0.
   * @param n: define o tamanho da matriz, que terá 2^n + 1 linhas e colunas. Para n = 0, a matriz
   * tem uma única célula. O valor padrão é 0.
   */
  Terreno(int n = 0);

  /**
   * Cria um terreno como cópia de outro, com sua própria matriz de altitudes.
   * @param outro: terreno a ser copiado.
   */
  Terreno(const Terreno& outro);

  /**
   * Destrutor: libera a memória da matriz de altitudes.
   */
  ~Terreno();

  /**
   * Retorna a largura do terreno (quantidade de colunas da matriz).
   * @return quantidade de colunas.
   */
  int obterLargura() const;

  /**
   * Retorna a profundidade do terreno (quantidade de linhas da matriz).
   * @return quantidade de linhas.
   */
  int obterProfundidade() const;

  /**
   * Retorna a altitude do ponto na linha e coluna indicadas.
   * @param lin: linha do ponto.
   * @param col: coluna do ponto.
   * @return altitude do ponto. Se a coordenada for inválida, retorna 0.0.
   */
  double obterAltitude(int lin, int col) const;

  /**
   * Define a altitude do ponto na linha e coluna indicadas. Se a coordenada for inválida, nada
   * acontece.
   * @param lin: linha do ponto.
   * @param col: coluna do ponto.
   * @param altitude: nova altitude do ponto.
   */
  void definirAltitude(int lin, int col, double altitude);

  /**
   * Gera um mapa de altitudes aleatório com o algoritmo Diamond-Square. A matriz anterior é
   * descartada e uma nova, de tamanho 2^n + 1, é criada. As altitudes dos quatro cantos são
   * sorteadas e as demais são calculadas.
   * @param n: define o tamanho da matriz (2^n + 1 linhas e colunas).
   * @param rugosidade: fator que reduz o deslocamento aleatório a cada iteração (ex: 0.5). Com
   * 0.0 não há deslocamento algum.
   */
  void gerar(int n, double rugosidade);

  /**
   * Executa o algoritmo Diamond-Square a partir das altitudes dos quatro cantos já definidas,
   * calculando todas as demais. Só funciona em matrizes quadradas de tamanho 2^n + 1; em outras,
   * nada acontece.
   * @param rugosidade: fator que reduz o deslocamento aleatório a cada iteração (ex: 0.5).
   */
  void diamondSquare(double rugosidade);

  /**
   * Salva o mapa de altitudes em um arquivo de texto. A primeira linha tem a largura e a
   * profundidade, e as linhas seguintes têm as altitudes, uma linha da matriz por linha do arquivo.
   * @param nomeArquivo: nome do arquivo a ser criado.
   * @return true se o arquivo foi salvo, false caso contrário.
   */
  bool salvar(const std::string& nomeArquivo) const;

  /**
   * Lê um mapa de altitudes de um arquivo no mesmo formato do método salvar. A matriz atual é
   * descartada e uma nova, com as dimensões do arquivo, é criada.
   * @param nomeArquivo: nome do arquivo a ser lido.
   * @return true se o arquivo foi lido, false caso contrário.
   */
  bool ler(const std::string& nomeArquivo);

private:
  int largura;        // quantidade de colunas
  int profundidade;   // quantidade de linhas
  double* altitudes;  // array com largura * profundidade altitudes, linha por linha

  // descarta a matriz atual e cria outra com as dimensões indicadas, com altitudes 0.0
  void alocar(int largura, int profundidade);

  // etapa Diamond: calcula o ponto central de cada quadrado a partir dos 4 cantos
  void diamond(int passo, double amplitude);

  // etapa Square: calcula o ponto do meio de cada lado a partir dos vizinhos ortogonais
  void square(int passo, double amplitude);
};