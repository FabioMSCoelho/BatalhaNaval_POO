#include "InterfaceTerminal.h"
#include "../util/Cores.h"
#include "../configuracao/PosicionamentoAutomatico.h"

#include <iostream>
#include <limits>
#include <utility>
#include <thread>
#include <chrono>
#include <iomanip>

#include "../navios/Cruzador.h"
#include "../navios/Destroyer.h"
#include "../navios/Submarino.h"
#include "../navios/Encouracado.h"
#include "../navios/PortaAvioes.h"

InterfaceTerminal::InterfaceTerminal(Jogador& jogador1, Jogador& jogador2, Partida& partida)
:jogador1(jogador1), jogador2(jogador2), partida(partida){}



void InterfaceTerminal::exibirEstadoFrota(
    const Jogador& jogador, int coluna
)
{
    auto posicionarCursor = [&]()
    {
        std::cout << "\033[" << coluna << "G";
    };

    posicionarCursor();

    std::cout << Cores::Negrito
              << "ESTADO DA FROTA"
              << Cores::Reset << "\n\n";

    for (const Navio* navio : jogador.listarNavios())
    {
        // Posiciona cada linha do painel na coluna 47
        posicionarCursor();

        int tamanho = navio->getTamanho();
        int atingidas = navio->getPartesAtingidas();

        std::cout << std::left
                  << std::setw(16)
                  << navio->getNome();

        for (int i = 0; i < tamanho; i++)
        {
            if (i < atingidas)
            {
                std::cout << Cores::Vermelho
                          << "[X]" << Cores::Reset;
            }
            else
            {
                std::cout << Cores::Ciano
                          << "[N]" << Cores::Reset;
            }
        }

        std::cout << "  ";

        if (navio->estaAfundado())
        {
            std::cout << Cores::Vermelho
                      << "Afundado";
        }
        else if (atingidas > 0)
        {
            std::cout << Cores::Amarelo
                      << "Danificado";
        }
        else
        {
            std::cout << Cores::Verde
                      << "Intacto";
        }

        std::cout << Cores::Reset << '\n';
    }

    std::cout << std::right;
}


void InterfaceTerminal::exibirTituloCentralizado(
    const std::string& titulo,
    bool negrito )
{
    constexpr int larguraTabuleiro = 42;

    int espacos = (
        larguraTabuleiro - static_cast<int>(titulo.size())
    ) / 2;

    if (espacos < 0)
        espacos = 0;

    std::cout << std::string(espacos, ' ');

    if (negrito)
        std::cout << Cores::Negrito;

    std::cout << titulo << Cores::Reset << "\n";
}


void InterfaceTerminal::limparTela()
{
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
}

void InterfaceTerminal::mostrarErroTemporario(
    const std::string& mensagem
)
{
    // Volta para a linha anterior e apaga seu conteudo
    std::cout << "\033[1A\r\033[2K";

    // Mostra a mensagem em vermelho
    std::cout << Cores::Vermelho
              << mensagem
              << Cores::Reset
              << std::flush;

    // Aguarda para permitir a leitura
    std::this_thread::sleep_for(
        std::chrono::seconds(2)
    );

    // Apaga somente a mensagem de erro
    std::cout << "\r\033[2K" << std::flush;
}


bool InterfaceTerminal::trocarJogador()
{
    std::string entrada;

    limparTela();

    std::cout << "Passe o computador para o seu oponente\n";

    std::cout << "Pressione ENTER quando estiver pronto...";

    if (!std::getline(std::cin, entrada))
        return false;

    // Limpa novamente antes de mostrar os tabuleiros
    limparTela();

    return true;
}

bool InterfaceTerminal::lerInteiro(const std::string& mensagem, int& valor)
{
    while(true){
        std::cout << mensagem;

        if (std::cin >> valor)
        {
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            return true;
        }

        if(std::cin.eof())
            return false;

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        mostrarErroTemporario("Digite um numero inteiro!");
    }
}

bool InterfaceTerminal::lerCoordenada(
    const Tabuleiro& tabuleiro,
    Coordenada& coordenada,
    const std::string& contexto
){
    int linha,coluna;

    while(true){
        if (!lerInteiro("Linha " + contexto + ": ", linha))
            return false;

        if(tabuleiro.coordenadaValida({linha,0})){
            break;
        }

        mostrarErroTemporario("Linha invalida! Tente novamente.");
    }

    while(true){
        if (!lerInteiro("Coluna " + contexto + ": ", coluna))
            return false;

        if(tabuleiro.coordenadaValida({linha,coluna})){
            break;
        }

        mostrarErroTemporario("Coluna invalida! Tente novamente.");
    }

    // Armazena os valores validados
    coordenada = {linha, coluna};

    return true;
}

bool InterfaceTerminal::posicionarFrotaManual(Jogador& jogador, int numeroJogador){
    for(TipoNavio tipo : configuracao.getTipos()){
        while(true){
            auto navio = configuracao.criarNavio(tipo);

            if (!navio)
            {
                std::cout << "Erro ao criar navio!\n";
                return false;
            }

            limparTela();

            exibirTituloCentralizado( "POSICIONAMENTO DO JOGADOR "
            + std::to_string(numeroJogador), true);

            exibirTituloCentralizado(
            "Posicionando: " + navio->getNome() +
            " (tamanho: " + std::to_string(navio->getTamanho()) + ")");

            std::cout << "\n";
            jogador.getFrota().exibir();
            std::cout << "\n";

            Coordenada inicio{};

            if (!lerCoordenada(
                jogador.getFrota(),
                inicio,
                "inicial"
            ))
            {
                return false;
            }

            int orientacao = 1;

            if(navio->getTamanho() > 1){
                std::cout << "\nOrientacao:\n";
                std::cout << "1 - Horizontal\n";
                std::cout << "2 - Vertical\n\n";

                while(true){
                    if(!lerInteiro("Escolha: ", orientacao))
                        return false;

                    if(orientacao != 1 && orientacao != 2){
                        mostrarErroTemporario(
                        "Orientacao invalida!");

                        continue;
                    }
                    break;
                }
            }

            bool horizontal = (orientacao == 1);

            bool posicionou = jogador.adicionarNavio(
            std::move(navio),
            inicio,
            horizontal
            );

            if (posicionou)
            {
                break;
            }

            std::cout << "Posicionamento invalido! "
            << "Tente novamente. \n";

            std::this_thread::sleep_for(std::chrono::seconds(3));
        }
    }

    return true;
}

bool InterfaceTerminal::posicionarFrota(Jogador& jogador, int numeroJogador){
    limparTela();
    exibirTituloCentralizado("POSICIONAMENTO DO JOGADOR "
                            + std::to_string(numeroJogador), true);
    std::cout << "\n1 - Posicionamento manual\n"
              << "2 - Posicionamento automatico\n\n";

    int opcao;
    while (true)
    {
        if (!lerInteiro("Escolha: ", opcao))
            return false;
        if (opcao == 1 || opcao == 2)
            break;
        mostrarErroTemporario("Opcao invalida!");
    }

    if (opcao == 1)
    {
        if (!posicionarFrotaManual(jogador, numeroJogador))
            return false;
    }
    else
    {
        while (true)
        {
            Jogador candidato(jogador.getNome());
            if (!PosicionamentoAutomatico::posicionar(candidato, configuracao))
            {
                std::cout << "Nao foi possivel posicionar a frota automaticamente.\n";
                return false;
            }

            limparTela();
            exibirTituloCentralizado("FROTA SORTEADA DO JOGADOR "
                                    + std::to_string(numeroJogador), true);
            std::cout << '\n';
            candidato.getFrota().exibir();
            std::cout << "\n1 - Confirmar frota\n"
                      << "2 - Gerar outra frota\n\n";

            int escolha;
            while (true)
            {
                if (!lerInteiro("Escolha: ", escolha))
                    return false;
                if (escolha == 1 || escolha == 2)
                    break;
                mostrarErroTemporario("Opcao invalida!");
            }

            if (escolha == 1)
            {
                jogador = std::move(candidato);
                break;
            }
        }
    }

    limparTela();

    exibirTituloCentralizado( "POSICIONAMENTO DO JOGADOR "
                + std::to_string(numeroJogador), true);
    std::cout << "\n\n";

    jogador.getFrota().exibir();

    std::cout << "\nEnviando embarcaçoes...\n";
    std::this_thread::sleep_for(
    std::chrono::seconds(3));

    if (!trocarJogador())
        return false;

    return true;
}

void InterfaceTerminal::exibirTelaTurno(Jogador& jogador, int turno){
    limparTela();

    exibirTituloCentralizado("TURNO DO JOGADOR " + std::to_string(turno),true);
    std::cout << "\n";

    exibirTituloCentralizado("Sua frota:");

    std::cout << "\n";
    jogador.getFrota().exibir();
    
    // Salva a posicao abaixo do tabuleiro
    std::cout << "\033[s";

    // Retorna ao inicio do tabuleiro
    std::cout << "\033[14A";

    // Exibe o painel a direita
    exibirEstadoFrota(jogador, 47);

    // Retorna para baixo do tabuleiro
    std::cout << "\033[u";
    
    std::cout << "\n";

    exibirTituloCentralizado("Seu radar:");
    std::cout << "\n"; 

    jogador.getRadar().exibir();
    std::cout << "\n";

}

void InterfaceTerminal::iniciar(){

    if(!exibirMenuInicial())
        return;

    if(!posicionarFrota(jogador1, 1))
        return;

    if(!posicionarFrota(jogador2, 2))
        return;

    while(!partida.estaEncerrada()){

        int turno = partida.getTurnoAtual();

        Jogador& jogadorAtual = (turno == 1)
        ? jogador1
        : jogador2;

        exibirTelaTurno(jogadorAtual, turno);

        Coordenada tiro{};

        if (!lerCoordenada(
            jogadorAtual.getRadar(),
            tiro,
            "do ataque"
        ))
        {
            return;
        }

        ResultadoTurnoDetalhado resultado = partida.executarTurno(tiro);

        exibirTelaTurno(jogadorAtual, turno);

        switch (resultado.tipo)
        {
            case ResultadoTurno::Acerto:
            std::cout << Cores::Vermelho
                << "Jogador " << turno
                << " acertou!"
                << Cores::Reset << '\n';
            break;

            case ResultadoTurno::Erro:
            std::cout << Cores::Amarelo
                << "Jogador " << turno
                << " errou!"
                << Cores::Reset << '\n';
            break;

            case ResultadoTurno::CoordenadaInvalida:
                std::cout << "Coordenada invalida!\n";
                break;

            case ResultadoTurno::AtaqueRepetido:
                std::cout << "Coordenada ja atacada!\n";
                break;

            case ResultadoTurno::Vitoria:
            std::cout << Cores::Verde
                << "Jogador " << turno
                << " acertou e venceu!"
                << Cores::Reset << '\n';
            break;

            case ResultadoTurno::PartidaEncerrada:
                std::cout << "Partida ja encerrada!\n";
                break;
        }

        if (!resultado.nomeNavioAfundado.empty())
        {
            std::cout << Cores::Vermelho
                    << Cores::Negrito
                    << "NAVIO AFUNDADO: "
                    << resultado.nomeNavioAfundado
                    << Cores::Reset
                    << '\n';
        }

        std::this_thread::sleep_for(std::chrono::seconds(3));

        // Verifica se a partida terminou com uma vitoria
        if (resultado.tipo == ResultadoTurno::Vitoria)
        {
            exibirTelaVitoria(turno);
            return;
        }

        // Troca de jogador somente apos um erro
        if (!partida.estaEncerrada() &&
            resultado.tipo == ResultadoTurno::Erro)
        {
            if (!trocarJogador())
                return;
        }
    }
}

    void InterfaceTerminal::exibirLogoMenu(){
        struct LinhaLogo{
            const char* ciano;
            const char* vermelho;
        };

        const LinhaLogo logo[] = {
        {R"(      __________         __    __  .__         )", R"(  _________.__    .__        )"},
        {R"(      \______   \_____ _/  |__/  |_|  |   ____ )", R"( /   _____/|  |__ |__|_____  )"},
        {R"(       |    |  _/\__  \\   __\   __\  | _/ __ \)", R"( \_____  \ |  |  \|  \  __ \ )"},
        {R"(       |    |   \ / __ \|  |  |  | |  |_\  ___/)", R"( /        \|   Y  \  |  |_| >)"},
        {R"(       |______  /(____  /__|  |__| |____/\___ \)", R"(/_______  /|___|  /__|   __/)"},
        {R"(              \/      \/                     \/)", R"(        \/      \/   |__|   )"}
    };

        for (const auto& linha : logo){
            std::cout << Cores::Ciano
                  << linha.ciano
                  << Cores::Vermelho
                  << linha.vermelho
                  << Cores::Reset
                  << '\n';
        }
    }

    void InterfaceTerminal::exibirNavioMenu(){
        const char* navio[] = {
            R"(                                       |__)",
            R"(     [1] Comecar novo jogo             |\/)",
            R"(     [2] Instrucoes                    ---)",
            R"(     [3] Configuracoes                 / | [)",
            R"(     [4] Sair                   !      | |||)",
            R"(                              _/|     _/|-++')",
            R"(                          +  +--|    |--|--|_ |-)",
            R"(                       { /|__|  |/\__|  |--- |||__/)",
            R"(                      +---------------___[}-_===_.'____                 /\)",
            R"(                  ____`-' ||___-{]_| _[}-  |     |_[___\==--            \/   _)",
            R"(    __..._____--==/___]_|__|_____________________________[___\==--____,------' .7)",
            R"(   |                                                                     BB-61/)",
            R"(    \_________________________________________________________________________|)",
            R"(   ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~)"
        };

        for (const char* linha : navio)
        {
            std::cout << linha << '\n';
        }
    }

        bool InterfaceTerminal::exibirMenuInicial()
    {
        while (true)
        {
            limparTela();

            std::cout << '\n';

            exibirLogoMenu();

            std::cout << "\n\n\n";

            exibirNavioMenu();

            std::cout << "\n";

            int opcao{};

            if (!lerInteiro("   Escolha uma opcao: ", opcao))
            return false;

            switch (opcao)
            {
                case 1:
                return true;

                case 2:
                exibirInstrucoes();
                break;

                case 3:
                {
                    if (!configurarFrota())
                        return false;
                    break;
                }

                case 4:
                    limparTela();
                    std::cout << "Saindo do jogo...\n";
                    return false;

                    default:
                    mostrarErroTemporario(
                    "Opcao invalida! Tente novamente."
                    );
                    break;
            }
        }
    }

bool InterfaceTerminal::configurarFrota()
{
    const TipoNavio tipos[] = {
        TipoNavio::PortaAvioes, TipoNavio::Encouracado, TipoNavio::Cruzador,
        TipoNavio::Destroyer, TipoNavio::Submarino
    };

    while (true)
    {
        limparTela();
        exibirTituloCentralizado("CONFIGURACOES DA FROTA", true);
        std::cout << "\nA mesma frota sera usada pelos dois jogadores.\n"
                  << "Escolha de 1 a " << ConfiguracaoFrota::MAX_NAVIOS
                  << " navios no total.\n\n";

        for (int i = 0; i < 5; ++i)
        {
            auto navio = configuracao.criarNavio(tipos[i]);
            std::cout << "[" << i + 1 << "] " << navio->getNome()
                      << " (tamanho " << navio->getTamanho() << "): "
                      << configuracao.getQuantidade(tipos[i]) << '\n';
        }
        std::cout << "[0] Voltar ao menu\n\n";

        int opcao;
        if (!lerInteiro("Escolha o tipo de navio: ", opcao))
            return false;
        if (opcao == 0)
            return true;
        if (opcao < 1 || opcao > 5)
        {
            mostrarErroTemporario("Opcao invalida!");
            continue;
        }

        int quantidade;
        if (!lerInteiro("Nova quantidade (0 a 10): ", quantidade))
            return false;
        if (!configuracao.definirQuantidade(tipos[opcao - 1], quantidade))
            mostrarErroTemporario("Quantidade invalida: mantenha de 1 a 10 navios no total.");
    }
}


void InterfaceTerminal::exibirInstrucoes()
{
    limparTela();


    exibirTituloCentralizado("               INSTRUCOES", true);

    std::cout << "\n";
    std::cout << "O objetivo do jogo e destruir todos os navios "
    << "do seu oponente.\n\n";

    std::cout << "No inicio da partida, o campo inimigo estara "
    << "totalmente oculto.\n";
    std::cout << "Voce nao sabera onde os navios do adversario "
    << "estao posicionados.\n\n";

    std::cout << "Para atacar, informe a LINHA e a COLUNA "
    << "do local desejado.\n\n";

    std::cout << "Se voce acertar um navio, a posicao sera "
    << "marcada com ";
    std::cout << Cores::Vermelho << "X"
    << Cores::Reset
    << " e voce podera jogar novamente.\n\n";

    std::cout << "Se voce errar o ataque, a posicao sera "
    << "marcada com ";
    std::cout << Cores::Amarelo << "*"
    << Cores::Reset
    << " e a vez passara para o adversario.\n\n";

    std::cout << "O jogo termina quando um jogador destruir "
    << "todos os navios do oponente.\n\n";

    std::cout << "Pressione ENTER para voltar ao menu...";

    std::string entrada;
    std::getline(std::cin, entrada);
}

void InterfaceTerminal::exibirTelaVitoria(int numeroJogador){
    limparTela();

    Jogador& vencedor = numeroJogador == 1 ? jogador1 : jogador2;
    int acertos = 0;
    int erros = 0;
    const TabuleiroRadar& radar = vencedor.getRadar();
    for (int linha = 0; radar.coordenadaValida({linha, 0}); ++linha)
    {
        for (int coluna = 0; radar.coordenadaValida({linha, coluna}); ++coluna)
        {
            TipoCelula celula = radar.getCelula({linha, coluna});
            if (celula == TipoCelula::Acerto)
                ++acertos;
            else if (celula == TipoCelula::Erro)
                ++erros;
        }
    }

    int naviosRestantes = 0;
    for (const Navio* navio : vencedor.listarNavios())
    {
        if (!navio->estaAfundado())
            ++naviosRestantes;
    }

    constexpr int largura = 52;
    auto borda = []()
    {
        std::cout << "  " << Cores::Ciano << '+'
                  << std::string(largura, '=') << '+' << Cores::Reset << '\n';
    };
    auto linha = [](const std::string& texto, const char* cor = Cores::Reset)
    {
        int esquerda = (largura - static_cast<int>(texto.size())) / 2;
        int direita = largura - static_cast<int>(texto.size()) - esquerda;
        std::cout << "  " << Cores::Ciano << '|' << Cores::Reset
                  << std::string(esquerda, ' ') << cor << texto << Cores::Reset
                  << std::string(direita, ' ') << Cores::Ciano << '|'
                  << Cores::Reset << '\n';
    };

    std::cout << "\n\n";
    borda();
    linha("");
    linha("*  FIM DE JOGO  *", Cores::Amarelo);
    linha("");
    linha("      |__", Cores::Ciano);
    linha("      |\\/", Cores::Ciano);
    linha("  ____|___", Cores::Ciano);
    linha("  \\_______/", Cores::Ciano);
    linha("~~~~~~~~~~~~~~~~~", Cores::Azul);
    linha("");
    linha("JOGADOR " + std::to_string(numeroJogador) + " VENCEU!", Cores::Verde);
    linha("Toda a frota adversaria foi afundada.");
    linha("");
    linha("--- RESUMO DA BATALHA ---", Cores::Amarelo);
    linha("Tiros: " + std::to_string(acertos + erros)
          + "   |   Acertos: " + std::to_string(acertos));
    linha("Navios restantes: " + std::to_string(naviosRestantes));
    linha("");
    borda();
    std::cout << "\n  Pressione ENTER para encerrar..." << std::flush;

    std::string entrada;
    std::getline(std::cin, entrada);
}
