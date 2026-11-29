#pragma once
#include "Inimigo.hpp"
#define VIDA_DRAGAO 7
#define NIVEL_MALDADE_DRAGAO 10
#define VELOCIDADE_DRAGAO_X 1.0f
#define INTERVALO_DISPARO 150

namespace Castelos_e_ruinas {
    namespace Entidades {

        class Projetil; 

        namespace Personagens {

            class Dragao : public Inimigo {
            private:
                Projetil* pProjetil; 
                int tempo_disparo; //Pra controlar o intervalo entre tiros

                void atirar();

            public:
                Dragao(const sf::Vector2f pos, const sf::Vector2f tam, Jogador* pJog = NULL);
                ~Dragao();
                void inicializa(std::ifstream& buffer);
                //void setProjetil(Projetil* pProj);

                void mover();
                void danificar(Jogador* pJog);
                void executar();
                void salvar();
            };

        }
    }
}