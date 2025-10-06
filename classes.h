#ifndef _CLASSES_H // Previne múltiplas inclusões do cabeçalho
#define _CLASSES_H

#include <iostream>
#include <string>

using namespace std;

// Classe que representa um cliente de banco
class Cliente {
private:
    string cpf;
    string nome;

public:
    // Construtor
    Cliente(string numcpf, string nomecliente);

    // Métodos getter
    string obterCpf();
    string obterNome();
};

// Inicializa os atributos cpf e nome
Cliente::Cliente(string numcpf, string nomecliente)
    : cpf(numcpf), nome(nomecliente) {}

// Retorna o CPF do cliente
string Cliente::obterCpf() {
    return cpf;
}

// Retorna o nome do cliente
string Cliente::obterNome() {
    return nome;
}

// Classe que representa uma conta bancária
class ContaBancaria {
private:
    int numero;
    double saldo;
    Cliente titular;

public:
    // Construtor. Saldo inicial opicional.
    ContaBancaria(int nconta, Cliente titularconta, double sconta = 0);

    // Operações
    double adicionarSaldo(double valor);
    double retirarSaldo(double valor);
    void enviarPara(double valor, ContaBancaria &destino1);
    void enviarPara(double valor, ContaBancaria &destino1, ContaBancaria &destino2);
    int obterNumero();
    void mostrarSaldo();
    void mostrarResumo();
};

// Inicializa os dados da conta bancária
ContaBancaria::ContaBancaria(int nconta, Cliente titularconta, double sconta)
    : numero(nconta), saldo(sconta), titular(titularconta) {}

// Exibe o saldo atual da conta
void ContaBancaria::mostrarSaldo() {
    cout << "O saldo atual da conta " << numero << ": R$ " << saldo << endl;
}

// Exibe as informações do titular e os dados da conta
void ContaBancaria::mostrarResumo() {
    cout << "Titular: " << titular.obterNome() << ", CPF: " << titular.obterCpf() << "\n"
              << "Número da Conta: " << numero << ", Saldo: R$ " << saldo << "\n"
              << endl;
}

// Retorna o número da conta
int ContaBancaria::obterNumero() {
    return numero;
}

// Realiza depósito
double ContaBancaria::adicionarSaldo(double valor) {
    if (valor <= 0) {
        return -1;
    }
    saldo += valor;
    return saldo;
}

// Realiza saque
double ContaBancaria::retirarSaldo(double valor) {
    if (saldo < valor) {
        cout << "Não será possível realizar a operação \n";
        return -1;
    }
    cout << "Valor sacado. \n";
    saldo -= valor;
    return valor;
}

// Realiza transferência para uma conta de destino
void ContaBancaria::enviarPara(double valor, ContaBancaria &destino1) {
    if (saldo < valor) {
        cout << "Saldo insuficiente para transferência.\n";
        return;
    }
    saldo -= valor;
    destino1.adicionarSaldo(valor);
    cout << "Transferido: R$ " << valor << " da conta " << numero
              << " para a conta " << destino1.obterNumero() << "\n";
}

// Realiza transferência dividida igualmente entre duas contas de destino
void ContaBancaria::enviarPara(double valor, ContaBancaria &destino1, ContaBancaria &destino2) {
    if (saldo < valor) {
        cout << "Saldo insuficiente para transferência.\n";
        return;
    }
    saldo -= valor;
    destino1.adicionarSaldo(valor / 2);
    destino2.adicionarSaldo(valor / 2);
    cout << "Transferido: R$ " << (valor / 2) << " para cada conta "
              << "(" << destino1.obterNumero() << " e " << destino2.obterNumero() << ")"
              << " da conta " << numero << "\n";
}

#endif // Fim da definição de _CLASSES_H