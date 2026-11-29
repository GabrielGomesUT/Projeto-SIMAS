#pragma once
#include "Inimigo.hpp"

#define VIDA_CAVALEIRO 3
#define NIVEL_MALDADE_CAVALEIRO 1 
#define VELOCIDADE_CAVALEIRO_X 0.7f
#define VELOCIDADE_DASH_CAVALEIRO 10.0f
#define RAIO_DASH_CAVALEIRO 180.0f

namespace Castelos_e_ruinas {
    namespace Entidades {
        namespace Personagens {

            class Cavaleiro : public Inimigo {
            private:
                float raioDash;
                int tempoDash;
                
            public:
                Cavaleiro(sf::Vector2f pos, sf::Vector2f tam);
                ~Cavaleiro();
                void inicializa(std::ifstream& buffer);
                void danificar(Jogador* pJog);
                void executar();
                void salvar();
            };
        }
    }
}
