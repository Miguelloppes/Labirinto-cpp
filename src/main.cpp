#include <iostream>
#include "gerador.hpp"
#include "resolver.hpp"
#include <unistd.h>

using namespace std;

#define LINHAS 10
#define COLUNAS 10

int main(){ 
    srand(time(nullptr));
    Gerador gerador;
    Resolver resolver;
    vector<vector<int>> lab = gerador.criarLab(LINHAS, COLUNAS);
    resolver.set_operador_position({gerador.get_position_start(), 0});
    vector<int> fim = {gerador.get_position_final(), COLUNAS - 1};

    while (resolver.get_operador_position() != fim){
        gerador.printLab(lab, resolver.get_operador_position());
        if (!resolver.passo(lab)){
            cout << "Sem saida :(" << endl;
            return 1;
        }
        sleep(1);
    }
    gerador.printLab(lab, resolver.get_operador_position());
    cout << "Chego" << endl;
    return 0;
}
