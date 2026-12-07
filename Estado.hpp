#pragma once
#include "Ente.hpp"
#include "GerenciadorEstados.hpp"

namespace Castelos_e_ruinas{

    namespace Estados{

        class Estado:public Ente{   // codigo adaptado dos videos do monitor Giovane Limas Salvi
        protected:
            static Gerenciadores::Gerenciador_Estados* pGEstado;
        public:
            Estado(const IDs::ID ID);
            virtual ~Estado();
            virtual void executar() = 0;
        };
    }
}