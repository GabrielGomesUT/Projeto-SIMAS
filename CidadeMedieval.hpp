#pragma once
#include "Fase.hpp"

namespace Castelos_e_ruinas{

    namespace Fases{

        class Cidade_Medieval:public Fase{
        private:
            const int maxZumbis;
            const int maxLamas;
            void criarInimigos();
            void criarObstaculos();
            void criarZumbis(sf::Vector2i pos);
            void criarLamas(sf::Vector2i pos);
            void criarEntidadeEspecifica(const IDs::ID ID, std::ifstream& arquivo);
        public:
            Cidade_Medieval();
            Cidade_Medieval(const std::string& caminhoArquivo);
            ~Cidade_Medieval();
        };
    }
}