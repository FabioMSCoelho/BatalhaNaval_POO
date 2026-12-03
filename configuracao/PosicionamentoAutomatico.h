#ifndef POSICIONAMENTO_AUTOMATICO_H
#define POSICIONAMENTO_AUTOMATICO_H

#include "ConfiguracaoFrota.h"
#include "../jogadores/Jogador.h"

class PosicionamentoAutomatico
{
public:
    static bool posicionar(Jogador& jogador, const ConfiguracaoFrota& configuracao);
};

#endif
