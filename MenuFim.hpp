#pragma once
#include "Menu.hpp"
#include <fstream>
#include "Fase.hpp"

namespace Castelos_e_ruinas{

    namespace Entidades{

        namespace Personagens{

            class Jogador;
        }
    }

    namespace Botoes{

        class Texto;
    }

    namespace Menus{

        class MenuFim:public Menu{
        private:
            Botoes::Texto titulo;
            std::ofstream arquivoEntrada;
            Botoes::Texto textoDigite;
            Botoes::Texto nomeExibido;
            Botoes::Texto pontuacao;
            void criarBotoes();
            void criarFundo();
        public:
            MenuFim();
            ~MenuFim();
            void salvarColocacao(); // codigo adaptado dos videos do monitor Giovane Limas Salvi
            void digitar(char caracter);
            void setPontos(Entidades::Personagens::Jogador* pJ1,Entidades::Personagens::Jogador* pJ2);
            void selecionar();
            void executar();
        };
    }
}