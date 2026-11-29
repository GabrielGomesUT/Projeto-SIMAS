#pragma once
#include "Fase.hpp"

namespace Castelos_e_ruinas{

    namespace Fases{

        class Castelo:public Fase{
        private:
            const int maxDragoes;
            const int maxChamas;
            void criarInimigos();
            void criarObstaculos();
            void criarDragoes(sf::Vector2i pos);
            void criarChamas(sf::Vector2i pos);
            void criarEntidadeEspecifica(const IDs::ID ID, std::ifstream& arquivo);
        public:
            Castelo();
            Castelo(const std::string& caminhoArquivo);
            ~Castelo();
        };
    }
}