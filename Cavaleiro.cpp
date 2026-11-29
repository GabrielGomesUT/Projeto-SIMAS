#include "Cavaleiro.hpp"
#include "Jogador.hpp"
#include <cmath>

namespace Castelos_e_ruinas {
    namespace Entidades {
        namespace Personagens {

            Cavaleiro::Cavaleiro(const sf::Vector2f pos, const sf::Vector2f tam):
                Inimigo(pos,tam,IDs::ID::cavaleiro),
                raioDash(RAIO_DASH_CAVALEIRO),
                folego(1)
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
                buffer >> raioDash >> folego;
            }

            void Cavaleiro::executar() {
                if(coolDown > 0)
                    coolDown--; 

                if (jogador != NULL) {
                sf::Vector2f posJogador = jogador->getPos();
                sf::Vector2f posCavaleiro = getPos();

                float distX = std::fabs(posJogador.x - posCavaleiro.x);
                float distY = std::fabs(posJogador.y - posCavaleiro.y);

                if (distX <= raioDash && distY <= raioDash && folego == 1) {
                    //Impulso do dash e consome o fôlego para não repetir
                    setVelX(VELOCIDADE_DASH_CAVALEIRO);
                    folego = 2;
                }
                else if (folego >= 2) {
                    folego++;
                if (folego > 20) { //Pra fazer o dash durar alguns frames, depois para sozinho
                        setVelX(VELOCIDADE_CAVALEIRO_X);                            
                        folego = 0; //Esgota e não recupera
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
                Personagem::salvarDataBuffer();
                if(buffer != nullptr){
                    *buffer << raioDash << " " << folego << " " << "\n";
                }
            }
        }
    }
}
