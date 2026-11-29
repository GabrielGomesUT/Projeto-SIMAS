#include "Projetil.hpp" 
#include "Jogador.hpp"  
#include <cmath>        
namespace Castelos_e_ruinas {
    namespace Entidades {

        Projetil::Projetil(const sf::Vector2f pos, const sf::Vector2f tam) :
            Entidade(pos, tam, IDs::ID::projetil), 
            dano(DANO_PROJETIL),                   
            dt(0.0f)                               
        {
            ativo = false;                         //Nasce desligado,aguardando o dragão atirar
            vel = sf::Vector2f(0.0f, 0.0f);       //Velocidade inicial zero

            /*sf::Texture* text = carregarText("../assets/projetil.png");
            corpo.setTexture(text);  */

            corpo.setFillColor(sf::Color::Red);
        }

        Projetil::~Projetil() {
            ativo = false; //Garante que a flag fique falsa ao destruir o objeto (sem ponteiros dinâmicos para deletar)
        }

        void Projetil::lancar(const sf::Vector2f posOrigem, Personagens::Jogador* pJog) {
            /*if (pJog == NULL) return;

            setPos(posOrigem); //É para pegar uma posição respectiva a boca do dragão, se ficar errado só mexer no próprio dragão pra ajustar

            sf::Vector2f posJogador = pJog->getPos();
            sf::Vector2f direcao(posJogador.x - posOrigem.x, posJogador.y - posOrigem.y); //Pega a distância do dragão até o jogador, no X e Y

            //Calcula a distancia entre o dragão e o jogador para normalizar o vetor de direção
            float modulo = std::sqrt(direcao.x * direcao.x + direcao.y * direcao.y);

            //Divide cada componente pelo módulo para obter um vetor unitário e multiplica pela velocidade
            vel.x = (direcao.x / modulo) * VELOCIDADE_PROJETIL;
            vel.y = (direcao.y / modulo) * VELOCIDADE_PROJETIL;
                
            ativo = true;      //Liga o projétil, assim executar() e o colisor podem atuar   
            relogio.restart(); //Zera o cronômetro para que o primeiro movimento não dê um salto grande, foi uma recomendação*/

            if (pJog == NULL) return;

            setPos(posOrigem);
            x = posOrigem.x; // Garante que x e y do projétil também saiam da boca do dragão
            y = posOrigem.y;

            // Pega a posição visual atualizada do jogador na tela
            sf::Vector2f posJogador = pJog->getSprite().getPosition();
            sf::Vector2f direcao(posJogador.x - posOrigem.x, posJogador.y - posOrigem.y);

            float modulo = std::sqrt(direcao.x * direcao.x + direcao.y * direcao.y);

            vel.x = (direcao.x / modulo) * VELOCIDADE_PROJETIL;
            vel.y = (direcao.y / modulo) * VELOCIDADE_PROJETIL;
                
            ativo = true;
            relogio.restart();
        }

        void Projetil::desativar() {
            ativo = false;                                 
            vel = sf::Vector2f(0.0f, 0.0f);                
        }

        void Projetil::danificar(Personagens::Jogador* pJog) {
            if (ativo && pJog != NULL) { 
                pJog->operator--();          
                desativar(); //Faz o projétil sumir imediatamente após acertar o jogador
            }
        }

        void Projetil::executar() {
            dt = relogio.getElapsedTime().asSeconds();
            relogio.restart(); 

            if (dt >= 0.03f)  //Impede travamentos do projetil
                dt = 0.03f;                           

            if (ativo) {
                //Equações do MRU para atualizar a posição do projétil, posição + velocidade * tempo
                x += vel.x * dt;        
                y += vel.y * dt;           
                setPos(sf::Vector2f(x, y));

                //Verifica se o projétil saiu dos limites máximos da fase
                if (x < -100.0f || x > LARGURA_TELA + 100.0f || y < -100.0f || y > ALTURA_TELA + 100.0f) {
                    desativar(); 
                }
            }
        }

        void Projetil::salvar() {
        }
    }
}