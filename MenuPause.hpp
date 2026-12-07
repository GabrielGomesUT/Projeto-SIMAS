#pragma once
#include "Menu.hpp"
#include "Fase.hpp"

namespace Castelos_e_ruinas{

    namespace Menus{

        class MenuPause:public Menu{    // codigo adaptado dos videos do monitor Giovane Limas Salvi
        private:
            Fases::Fase* pFase;
            void criarBotoes();
            void criarFundo();
        public:
            MenuPause(Fases::Fase* pF);
            ~MenuPause();
            void setFase(Fases::Fase* pFa);
            Fases::Fase* getFase();
            void selecionar();
            void executar();
        };
    }
}