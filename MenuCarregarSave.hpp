#pragma once
#include "Menu.hpp"
#include <list>

namespace Castelos_e_ruinas{

    namespace Botoes{
        class BotaoTexto;
    }

    namespace Menus{

        class MenuCarregarSave : public Menu{
        private:
            Botoes::BotaoTexto* slot;
            sf::RectangleShape barraSlot;
            void criarBotoes();
            void criarSlots();
            void criarFundo();
            void desenharSlots();
            void carregarSave();
            void apagarSave();
        public:
            MenuCarregarSave();
            ~MenuCarregarSave();
            void selecionar();
            void executar();
        };
    }
}