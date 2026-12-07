#pragma once
#include "Menu.hpp"

namespace Castelos_e_ruinas{

    namespace Menus{

        class MenuPrincipal : public Menu{  // codigo adaptado dos videos do monitor Giovane Limas Salvi
        private:
            sf::RectangleShape titulo;
            void criarBotoes();
            void criarFundo();
        public:
            MenuPrincipal();
            ~MenuPrincipal();
            void selecionar();
            void executar();
        };
    }
}