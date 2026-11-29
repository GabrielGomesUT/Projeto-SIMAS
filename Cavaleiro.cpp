#include "Cavaleiro.hpp"
#include "Jogador.hpp"
#include <cmath>

namespace Castelos_e_ruinas {
    namespace Entidades {
        namespace Personagens {

            Cavaleiro::Cavaleiro(const sf::Vector2f pos, const sf::Vector2f tam):
                Inimigo(pos,tam,IDs::ID::cavaleiro),raioDash(RAIO_DASH_CAVALEIRO),tempoDash(0)
            {
                sf::Texture* text = carregarText("../assets/cavaleiro.png");
                if(text != NULL)
                    corpo.setTexture(text);
                vida_max = VIDA_CAVALEIRO;
                num_vidas = VIDA_CAVALEIRO;
                nivel_maldade = NIVEL_MALDADE_CAVALEIRO;
                vel = sf::Vector2f(VELOCIDADE_CAVALEIRO_X,0.0f);
                coolDown = 60;
                inicializaBarraVida();
            }
            
            Cavaleiro::~Cavaleiro() {
            }

            void Cavaleiro::inicializa(std::ifstream& buffer){
                Inimigo::inicializa(buffer);
                buffer >> raioDash >> tempoDash;
            }

            void Cavaleiro::executar() {
                if (coolDown > 0)
                    coolDown--;

                if (jogador != NULL) {
                    if (tempoDash > 0) {
                        setVelX(VELOCIDADE_DASH_CAVALEIRO);
                        tempoDash--;
                    } else {
                        setVelX(VELOCIDADE_CAVALEIRO_X);

                        sf::Vector2f posJogador = jogador->getPos();
                        sf::Vector2f posCavaleiro = getPos();

                        float distX = std::fabs(posJogador.x - posCavaleiro.x);
                        float distY = std::fabs(posJogador.y - posCavaleiro.y);

                        if (distX <= raioDash && distY <= raioDash && (rand() % 1000 == 0)) {
                            tempoDash = 25;
                            setVelX(VELOCIDADE_DASH_CAVALEIRO);
                        }
                    }
                }
                mover();
                atualizaBarraVida();
            }

            void Cavaleiro::danificar(Jogador* pJog) {
                if((pJog != NULL) && (coolDown == 0)) {
                    for(int i = 0; i < nivel_maldade; ++i) {
                        pJog->operator--();
                    }
                    coolDown = 60;
                }
            }

            void Cavaleiro::salvar() {
                Inimigo::salvarDataBuffer();
                if(buffer != nullptr){
                    *buffer << raioDash << " " << tempoDash << "\n";
                }
            }
        }
    }
}
