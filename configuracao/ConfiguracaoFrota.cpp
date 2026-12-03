#include "ConfiguracaoFrota.h"
#include <algorithm>
#include <iterator>
#include <utility>

#include "../navios/Cruzador.h"
#include "../navios/Destroyer.h"
#include "../navios/Submarino.h"
#include "../navios/Encouracado.h"
#include "../navios/PortaAvioes.h"

ConfiguracaoFrota::ConfiguracaoFrota()
    : tipos{
        TipoNavio::PortaAvioes,
        TipoNavio::Encouracado,
        TipoNavio::Cruzador,
        TipoNavio::Destroyer,
        TipoNavio::Submarino
    }
{}

const std::vector<TipoNavio>& ConfiguracaoFrota::getTipos() const{
    return tipos;
}

int ConfiguracaoFrota::getQuantidade(TipoNavio tipo) const{
    return static_cast<int>(std::count(tipos.begin(), tipos.end(), tipo));
}

bool ConfiguracaoFrota::definirQuantidade(TipoNavio tipo, int quantidade){
    const TipoNavio tiposDisponiveis[] = {
        TipoNavio::PortaAvioes, TipoNavio::Encouracado, TipoNavio::Cruzador,
        TipoNavio::Destroyer, TipoNavio::Submarino
    };

    if (std::find(std::begin(tiposDisponiveis), std::end(tiposDisponiveis), tipo)
            == std::end(tiposDisponiveis) || quantidade < 0 || quantidade > MAX_NAVIOS){
        return false;
    }

    int total = static_cast<int>(tipos.size()) - getQuantidade(tipo) + quantidade;
    if (total < 1 || total > MAX_NAVIOS){
        return false;
    }

    std::vector<TipoNavio> novaFrota;
    for (TipoNavio disponivel : tiposDisponiveis){
        int quantidadeAtual = disponivel == tipo ? quantidade : getQuantidade(disponivel);
        novaFrota.insert(novaFrota.end(), quantidadeAtual, disponivel);
    }
    tipos = std::move(novaFrota);
    return true;
}

std::unique_ptr<Navio> ConfiguracaoFrota::criarNavio(TipoNavio tipo) const{
    switch (tipo)
    {
        case TipoNavio::PortaAvioes:
            return std::make_unique<PortaAvioes>();

        case TipoNavio::Encouracado:
            return std::make_unique<Encouracado>();

        case TipoNavio::Cruzador:
            return std::make_unique<Cruzador>();

        case TipoNavio::Destroyer:
            return std::make_unique<Destroyer>();

        case TipoNavio::Submarino:
            return std::make_unique<Submarino>();

        default:
            return nullptr;
    }
}
