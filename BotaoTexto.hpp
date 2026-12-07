#pragma once
#include "Botao.hpp"
#include "Texto.hpp"
#define TAM_FONTE 40

namespace Castelos_e_ruinas{

    namespace Botoes{

        class BotaoTexto:public Botao{  // codigo adaptado dos videos do monitor Giovane Limas Salvi
        protected:
            Texto texto;
            sf::Color corSelecionado;
        public:
            BotaoTexto(const std::string info, const sf::Vector2f pos,const sf::Vector2f tam,sf::Color corSel);
            ~BotaoTexto();
            void executar();
        };
    }
}