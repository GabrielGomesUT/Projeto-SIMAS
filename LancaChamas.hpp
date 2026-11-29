#pragma once
#include "Obstaculo.hpp"
#define DESACELERACAO_CHAMAS 70.0f
#define TEMPO_DANO_CHAMAS 60

namespace Castelos_e_ruinas {
    namespace Entidades {

        namespace Personagens {
            class Jogador;
        }

        namespace Obstaculos {

            class LancaChamas : public Obstaculo {
            private:
                float desaceleracao;
                int tempoDano;
                int contadorDano;
                int aleatorioChamas;

            public:
                LancaChamas(const sf::Vector2f pos, const sf::Vector2f tam);
                ~LancaChamas();
                void inicializa(std::ifstream& buffer);
                void executar();
                void salvar();
                void obstaculizar(Personagens::Jogador* p);
            };

        }
    }
}
