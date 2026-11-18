#include "resolver.hpp"

using namespace std;

// 0 - livre
// 1 - bloqueio
// 2 - chegada
// 3 - ja passei
// 5 - inicio

//  ██████╗ ███████╗████████╗    ███████╗    ███████╗███████╗████████╗
// ██╔════╝ ██╔════╝╚══██╔══╝    ██╔════╝    ██╔════╝██╔════╝╚══██╔══╝
// ██║  ███╗█████╗     ██║       █████╗      ███████╗█████╗     ██║   
// ██║   ██║██╔══╝     ██║       ██╔══╝      ╚════██║██╔══╝     ██║   
// ╚██████╔╝███████╗   ██║       ███████╗    ███████║███████╗   ██║   
//  ╚═════╝ ╚══════╝   ╚═╝       ╚══════╝    ╚══════╝╚══════╝   ╚═╝   
                                                                   
void Resolver::set_operador_position(vector<int> value){
    operador = value;
    inicio = value;
}
vector<int> Resolver::get_operador_position(){
    return operador;
}

// ███████╗██╗   ██╗███╗   ██╗ ██████╗ ██████╗ ███████╗███████╗    
// ██╔════╝██║   ██║████╗  ██║██╔════╝██╔═══██╗██╔════╝██╔════╝    
// █████╗  ██║   ██║██╔██╗ ██║██║     ██║   ██║█████╗  ███████╗    
// ██╔══╝  ██║   ██║██║╚██╗██║██║     ██║   ██║██╔══╝  ╚════██║    
// ██║     ╚██████╔╝██║ ╚████║╚██████╗╚██████╔╝███████╗███████║    
// ╚═╝      ╚═════╝ ╚═╝  ╚═══╝ ╚═════╝ ╚═════╝ ╚══════╝╚══════╝    

//                        cima direita baixo esquerda
static const int DI[4] = {-1,    0,     1,     0};
static const int DJ[4] = { 0,    1,     0,    -1};

bool Resolver::livre(const vector<vector<int>>& lab, int i, int j){
    if (i < 0 || j < 0 || i >= (int)lab.size() || j >= (int)lab[0].size()){
        return false;
    }
    return lab[i][j] != 1;
}

// mao na parede (direita): tenta virar a direita, depois frente,
// depois esquerda e por ultimo volta -- sempre relativo a direcao atual
bool Resolver::passo(vector<vector<int>>& lab){
    int i = operador[0];
    int j = operador[1];
    int ordem[4] = {(dir + 1) % 4, dir, (dir + 3) % 4, (dir + 2) % 4};

    for (int d : ordem){
        int ni = i + DI[d];
        int nj = j + DJ[d];
        if (livre(lab, ni, nj)){
            dir = d;
            if (lab[ni][nj] == 0){
                lab[ni][nj] = 3;
            }
            operador = {ni, nj};
            // voltou pra entrada => percorreu tudo que alcanca e nao achou saida
            return operador != inicio;
        }
    }
    return false; // preso, sem nenhum vizinho livre
}
