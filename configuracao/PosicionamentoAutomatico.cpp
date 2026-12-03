#include "PosicionamentoAutomatico.h"

#include <algorithm>
#include <random>
#include <utility>
#include <vector>

namespace
{
struct Posicao
{
    Coordenada inicio;
    bool horizontal;
};

bool planejar(const std::vector<std::unique_ptr<Navio>>& navios,
              std::size_t indice, const TabuleiroFrota& tabuleiro,
              std::vector<Posicao>& posicoes, std::mt19937& gerador)
{
    if (indice == navios.size())
        return true;

    std::vector<Posicao> candidatas;
    for (int linha = 0; tabuleiro.coordenadaValida({linha, 0}); ++linha)
    {
        for (int coluna = 0; tabuleiro.coordenadaValida({linha, coluna}); ++coluna)
        {
            candidatas.push_back({{linha, coluna}, true});
            if (navios[indice]->getTamanho() > 1)
                candidatas.push_back({{linha, coluna}, false});
        }
    }
    std::shuffle(candidatas.begin(), candidatas.end(), gerador);

    for (const Posicao& candidata : candidatas)
    {
        // A copia serve apenas para planejar; os navios continuam vivos no vetor.
        TabuleiroFrota tentativa = tabuleiro;
        if (!tentativa.posicionarNavio(*navios[indice], candidata.inicio, candidata.horizontal))
            continue;

        posicoes.push_back(candidata);
        if (planejar(navios, indice + 1, tentativa, posicoes, gerador))
            return true;
        posicoes.pop_back();
    }
    return false;
}
}

bool PosicionamentoAutomatico::posicionar(Jogador& jogador,
                                         const ConfiguracaoFrota& configuracao)
{
    std::vector<std::unique_ptr<Navio>> navios;
    for (TipoNavio tipo : configuracao.getTipos())
    {
        auto navio = configuracao.criarNavio(tipo);
        if (!navio)
            return false;
        navios.push_back(std::move(navio));
    }

    std::mt19937 gerador(std::random_device{}());
    std::vector<Posicao> posicoes;
    if (!planejar(navios, 0, jogador.getFrota(), posicoes, gerador))
        return false;

    for (std::size_t i = 0; i < navios.size(); ++i)
    {
        if (!jogador.adicionarNavio(std::move(navios[i]), posicoes[i].inicio,
                                   posicoes[i].horizontal))
            return false;
    }
    return true;
}
