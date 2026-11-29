#include "BolaDeFogo.hpp" 
#include "Jogador.hpp"  
#include <cmath>        
namespace Castelos_e_ruinas {
    namespace Entidades {

        BolaDeFogo::BolaDeFogo(const sf::Vector2f pos, const sf::Vector2f tam) :
            Entidade(pos, tam, IDs::ID::BolaDeFogo), dano(DANO_PROJETIL)                               
        {
            ativo = false;                         
            vel = sf::Vector2f(0.0f, 0.0f);    

            sf::Texture* text = carregarText("../assets/BolaDeFogo.png");
            corpo.setTexture(text);

        }

        BolaDeFogo::~BolaDeFogo() {
            //ativo = false;
        }

        void BolaDeFogo::inicializa(std::ifstream& buffer) {
            Entidade::inicializa(buffer);
            buffer >> dano;
        }

        void BolaDeFogo::lancar(const sf::Vector2f posOrigem, Personagens::Jogador* pJog) {
            if (pJog == NULL) 
                return;
            setPos(posOrigem);
            sf::Vector2f posJogador(pJog->getPos().x + pJog->getTam().x / 2.0f,pJog->getPos().y + pJog->getTam().y / 2.0f);
            sf::Vector2f direcao(posJogador.x - x, posJogador.y - y);
            float modulo = std::sqrt(direcao.x * direcao.x + direcao.y * direcao.y);
            if (modulo > 0.0f) {
                vel.x = (direcao.x / modulo) * VELOCIDADE_PROJETIL;
                vel.y = (direcao.y / modulo) * VELOCIDADE_PROJETIL;
            } else {
                vel.x = -VELOCIDADE_PROJETIL;
                vel.y = 0.0f;
            }
            ativo = true;
        }
        void BolaDeFogo::desativar() {
            ativo = false;                                 
            vel = sf::Vector2f(0.0f, 0.0f);                
        }

        void BolaDeFogo::danificar(Personagens::Jogador* pJog) {
            if (ativo && pJog != NULL) { 
                pJog->operator--();          
                desativar();
            }
        }

        void BolaDeFogo::executar() {
            if(1 > rand() % 10000)
                desativar();
            if (ativo) {
                x += vel.x;        
                y += vel.y;           
                setPos(sf::Vector2f(x, y));
            }
        }

        void BolaDeFogo::salvar() {
            Entidade::salvarDataBuffer();
            if (buffer != nullptr) {
                *buffer << dano << "\n";
            }
        }
    }
}