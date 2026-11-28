#include "LancaChamas.hpp"
#include "Jogador.hpp"
#include <cstdlib>


namespace Castelos_e_ruinas {
    namespace Entidades {
        namespace Obstaculos {

            LancaChamas::LancaChamas(const sf::Vector2f pos, const sf::Vector2f tam):
                Obstaculo(pos, tam, IDs::ID::lancaChamas),
                desaceleracao(DESACELERACAO_CHAMAS),
                tempoDano(TEMPO_DANO_CHAMAS),
                contadorDano(TEMPO_DANO_CHAMAS)
            {
                sf::Texture* text = carregarText("../assets/lancaChamas.png");
                //text->setRepeated(true);
                corpo.setTexture(text);
                //corpo.setTextureRect(sf::IntRect(0, 0, static_cast<int>(tam.x), text->getSize().y));
                danoso = true;
                aleatorioChamas = 0;
            }

            LancaChamas::~LancaChamas() {
            }

            void LancaChamas::executar() {
                gravidade();
                antigravidade();
                aleatorioChamas = rand() % 10;

                if (contadorDano < tempoDano) {
                    contadorDano++;
                }
            }

            void LancaChamas::salvar() {
            }

            void LancaChamas::obstaculizar(Personagens::Jogador* p) {
                if (p != NULL) {
                    //Aplica dano apenas enquanto permanecer sobre o fogo (com um intervalo)
                    if (contadorDano >= tempoDano) {
                        p->operator--();
                        
                        //Chance de causar dano extra
                        if (aleatorioChamas > 8) {
                                p->operator--();
                        }

                        contadorDano = 0;
                    }
                    
                    //Aplica lentidão enquanto estiver encima
                    p->desaceleracao(desaceleracao);
                }
            }

        }
    }
}
