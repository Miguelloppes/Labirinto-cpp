#ifndef RESOLVER_HPP
#define RESOLVER_HPP

#include <iostream>
#include <vector>

using namespace std;

class Resolver{
    public: 
        // anda uma casa seguindo a regra da mao direita
        // retorna false se nao tem saida (preso ou voltou pra entrada)
        bool passo(vector<vector<int>>& lab);
        void set_operador_position(vector<int> value);
        vector<int> get_operador_position();

    private: 
        vector<int> operador;
        vector<int> inicio;
        int dir = 1; // 0 = cima, 1 = direita, 2 = baixo, 3 = esquerda

        bool livre(const vector<vector<int>>& lab, int i, int j);
};


#endif
