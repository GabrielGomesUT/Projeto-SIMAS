#include "EstadoJogar.hpp"
#include "CidadeMedieval.hpp"
#include "Castelo.hpp"
// codigo adaptado dos videos do monitor Giovane Limas Salvi

namespace Castelos_e_ruinas{

    namespace Estados{

        EstadoJogar::EstadoJogar(IDs::ID ID):
        Estado(ID),pFase(NULL){

        }

        EstadoJogar::~EstadoJogar(){
            if(pFase != NULL){
                delete pFase;
                pFase = NULL;
            }
        }

        void EstadoJogar::criarFase(){
            if(this->getID() == IDs::ID::cidadeMedieval){
                if(pFase != NULL){
                    delete pFase;
                }
                pFase = new Fases::Cidade_Medieval();
            }
            else if (this->getID() == IDs::ID::castelo){
                if(pFase != NULL){
                    delete pFase;
                }
                pFase = new Fases::Castelo();
            }
        }

        void EstadoJogar::criarFase(const std::string& caminhoArquivo){
            if(this->getID() == IDs::ID::cidadeMedieval){
                if(pFase != NULL){
                    delete pFase;
                }
                pFase = new Fases::Cidade_Medieval(caminhoArquivo);
            }
            else if (this->getID() == IDs::ID::castelo){
                if(pFase != NULL){
                    delete pFase;
                }
                pFase = new Fases::Castelo(caminhoArquivo);
            }
        }

        void EstadoJogar::setJogadores(Entidades::Personagens::Jogador* pJ,Entidades::Personagens::Jogador* pJ2){
            pFase->incluirJogador(pJ,pJ2);
        }

        Entidades::Personagens::Jogador* EstadoJogar::getJogador1(){
            return pFase->getJogador1();
        }

        Entidades::Personagens::Jogador* EstadoJogar::getJogador2(){
            return pFase->getJogador2();
        }

        Fases::Fase* EstadoJogar::getFase(){
            return pFase;
        }

        void EstadoJogar::executar(){
            pFase->executar();

            if(pFase->getConclusao()){
                IDs::ID IDatual = this->getID();
                if((IDatual == IDs::ID::cidadeMedieval) && ((pFase->getJogador1()->getAtivo()) || (pFase->getJogador2()->getAtivo()))){
                    pGEstado->setTransicao(true);
                    pGEstado->trocarEstado(IDs::ID::castelo);
                }
                else{
                    pGEstado->trocarEstado(IDs::ID::menuFim);
                }
            }
        }
    }
}