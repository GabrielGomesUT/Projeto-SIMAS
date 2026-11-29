#pragma once
#include "Entidade.hpp"
#define VELOCIDADE_PROJETIL 150.0f
#define DANO_PROJETIL 1
#define LARGURA_TELA 1920.0f
#define ALTURA_TELA 1080.0f

namespace Castelos_e_ruinas {
    namespace Entidades {

        namespace Personagens {
            class Jogador;
        }

        class Projetil : public Entidade {
        private:
            int dano;
            sf::Vector2f vel;
            sf::Clock relogio;
            float dt;

        public:
            Projetil(const sf::Vector2f pos = sf::Vector2f(0.0f, 0.0f), const sf::Vector2f tam = sf::Vector2f(20.0f, 20.0f));
            ~Projetil();

            void lancar(const sf::Vector2f posOrigem, Personagens::Jogador* pJog);
            void desativar();
            void danificar(Personagens::Jogador* pJog);

            void executar();
            void salvar();
        };

    }
}