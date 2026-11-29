#pragma once
#include "Entidade.hpp"
#define VELOCIDADE_PROJETIL 1.0f
#define DANO_PROJETIL 5

namespace Castelos_e_ruinas {
    namespace Entidades {

        namespace Personagens {
            class Jogador;
        }

        class BolaDeFogo : public Entidade {
        private:
            int dano;

        public:
            BolaDeFogo(const sf::Vector2f pos = sf::Vector2f(0.0f, 0.0f), const sf::Vector2f tam = sf::Vector2f(20.0f, 20.0f));
            ~BolaDeFogo();
            void inicializa(std::ifstream& buffer);
            void lancar(const sf::Vector2f posOrigem, Personagens::Jogador* pJog);
            void desativar();
            void danificar(Personagens::Jogador* pJog);
            void executar();
            void salvar();
        };

    }
}