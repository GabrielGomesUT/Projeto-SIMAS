#pragma once
#include "Menu.hpp"


namespace Castelos_e_ruinas{

    namespace Menus{

        class MenuJogador : public Menu{
        private:
            IDs::ID ID_Fase;
            void criarBotoes();
            void criarFundo();
        public:
            MenuJogador();
            ~MenuJogador();
            void setIDFase(IDs::ID ID);
            void selecionar();
            void executar();
        };
    }
}