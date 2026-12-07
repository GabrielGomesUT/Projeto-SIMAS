#include "Fase.hpp"
#include "Cavaleiro.hpp"
#include "Jogador.hpp"
#include "Piso.hpp"
#include "Plataforma.hpp"
 // implementacao do tilemap adaptado dos videos do monitor Giovane Limas Salvi

namespace Castelos_e_ruinas{
    namespace Fases{

        Fase::Fase(IDs::ID ID):
        Ente(sf::Vector2f(0.0f,0.0f),sf::Vector2f(LARGURA_TELA,ALTURA_TELA),ID),lista_entes(),GC(),pJog1(NULL),pJog2(NULL),maxCavaleiros(10),maxPlataformas(6),concluida(false)
        {

        }

        Fase::~Fase(){
            if (pJog1 != NULL) {
                lista_entes.removerEntidades(static_cast<Entidades::Entidade*>(pJog1)); 
                pJog1 = NULL;
            }
            if (pJog2 != NULL) {
                lista_entes.removerEntidades(static_cast<Entidades::Entidade*>(pJog2));
                pJog2 = NULL;
            }
        }

        void Fase::criarCavaleiros(sf::Vector2i pos){
            Entidades::Personagens::Cavaleiro* pCav = new Entidades::Personagens::Cavaleiro(sf::Vector2f(pos.x * TAM_TILE, pos.y * TAM_TILE), sf::Vector2f(50.0f, 70.0f));
            lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pCav));
        }

        void Fase::criarPlataformas(sf::Vector2i pos){
            Entidades::Obstaculos::Plataforma* pPlat = new Entidades::Obstaculos::Plataforma(sf::Vector2f(pos.x * TAM_TILE, pos.y * TAM_TILE),sf::Vector2f(2 * TAM_TILE,65.0f));
            lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pPlat));
        }

        void Fase::criarPiso(sf::Vector2i pos){
            Entidades::Piso* pPiso = new Entidades::Piso(sf::Vector2f(pos.x * TAM_TILE, pos.y * TAM_TILE),sf::Vector2f(TAM_TILE, 2 * TAM_TILE));
            lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pPiso));
        }

        void Fase::criarCenario(){
            criarInimigos();
            criarObstaculos();
        }

        void Fase::carregarJogada(const std::string& caminhoArquivo){
            std::ifstream arquivo;
            arquivo.open(caminhoArquivo);
            if (!arquivo.is_open()) 
                return;
            int idFase = 0;
            int idEnt = 0;
            arquivo >> idFase;
            bool eh_jogador1 = true;
            while (arquivo >> idEnt) {
                IDs::ID id = static_cast<IDs::ID>(idEnt);

                if (id == IDs::ID::jogador) {
                    if ((pJog1 != NULL) && (eh_jogador1))  {
                        pJog1->inicializa(arquivo);
                        eh_jogador1 = false;
                    }
                    else{
                        pJog2->inicializa(arquivo);
                    }
                }
                else if (id == IDs::ID::cavaleiro) {
                    Entidades::Personagens::Cavaleiro* pCav = new Entidades::Personagens::Cavaleiro(sf::Vector2f(0.0f, 0.0f), sf::Vector2f(50.0f, 70.0f));
                    pCav->inicializa(arquivo);
                    lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pCav));
                }
                else if (id == IDs::ID::plataforma) {
                    Entidades::Obstaculos::Plataforma* pPlat = new Entidades::Obstaculos::Plataforma(sf::Vector2f(0.0f, 0.0f), sf::Vector2f(2 * TAM_TILE, 65.0f));
                    pPlat->inicializa(arquivo);
                    lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pPlat));
                }
                else if (id == IDs::ID::piso) {
                    Entidades::Piso* pPiso = new Entidades::Piso(sf::Vector2f(0.0f, 0.0f), sf::Vector2f(TAM_TILE,2 * TAM_TILE));
                    pPiso->inicializa(arquivo);
                    lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pPiso));
                }
                else {
                    criarEntEspec(id, arquivo);
                }

                if (pJog1 != NULL && pJog1->getAtivo())
                    lista_entes.setJogEnt(pJog1);
                else if (pJog2 != NULL && pJog2->getAtivo())
                    lista_entes.setJogEnt(pJog2);
            }

            arquivo.close();
        }

        void Fase::incluirJogador(Entidades::Personagens::Jogador* pJ,Entidades::Personagens::Jogador* pJ2){
            if(pJog1 == NULL)
                pJog1 = pJ;
            if(pJog2 == NULL)
                pJog2 = pJ2;
            pJog1->setPos(sf::Vector2f(0.0f, ALTURA_TELA - 145.0f));
            pJog2->setPos(sf::Vector2f(60.0f, ALTURA_TELA - 145.0f));
            lista_entes.setJogEnt(pJog1);
            if (pJog2 != NULL && pJog2->getAtivo()){
                lista_entes.setJogEnt(pJog2);
            }
            lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pJog1));
            lista_entes.incluirEntidades(static_cast<Entidades::Entidade*>(pJog2));
        }

        Entidades::Personagens::Jogador* Fase::getJogador1(){
            return pJog1;
        }

        Entidades::Personagens::Jogador* Fase::getJogador2(){
            return pJog2;
        }

        void Fase::desenharEntidades(){
            desenhar();
            lista_entes.desenhar();
        }

        void Fase::salvarJogada(){
            std::ofstream arquivo;
            arquivo.open("../arquivo/save.txt",std::ios::out | std::ios::trunc);
            if(!arquivo.is_open()){
                cerr<<"Erro ao abrir arquivo"<<endl;
                return;
            }
            arquivo << static_cast<int>(this->id) << "\n";
            Entidades::Entidade::setBuffer(&arquivo);
            for(int i = 0; i < lista_entes.getTam(); i++){
                Entidades::Entidade* pEnt = lista_entes[i];
                if(pEnt != nullptr){
                    pEnt->salvar();
                }
            }
            Entidades::Entidade::setBuffer(NULL);
            arquivo.close();
        }

        void Fase::conectaEntidadesGC(){
            GC.conectaEntidades(&lista_entes);
        }

        void Fase::verificaConclusao(){
            if((lista_entes.getInimigosAtivos() == 0) || (!pJog1->getAtivo() && !pJog2->getAtivo()))
                concluida = true;
        }

        bool Fase::getConclusao(){
            return concluida;
        }

        void Fase::executar(){
            desenharEntidades();
            lista_entes.percorrer();
            GC.executar();
            lista_entes.verificarMortos();
            verificaConclusao();
        }
    }
}