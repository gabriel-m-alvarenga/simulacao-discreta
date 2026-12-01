#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

const int CHAVE = 7;

const char LETRAS[] = {
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
    'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'
};

const char NUMEROS[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9'
};

const char SIMBOLOS[] = {
    '!', '"', '#', '$', '%', '&', '\'', '(', ')', '*', '+', ',', '-', '.', '/',
    ':', ';', '<', '=', '>', '?', '@',
    '[', '\\', ']', '^', '_', '`',
    '{', '|', '}', '~'
};

const int TAM_LETRAS = sizeof(LETRAS) / sizeof(LETRAS[0]);     
const int TAM_NUMEROS = sizeof(NUMEROS) / sizeof(NUMEROS[0]); 
const int TAM_SIMBOLOS = sizeof(SIMBOLOS) / sizeof(SIMBOLOS[0]); 

bool deslocamentoVet(const char vet[], int tamanho, char entrada, int deslocamento, char& saida) {
    int indice = -1;

    for (int i = 0; i < tamanho; i++) {
        if (vet[i] == entrada) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        return false;
    }

    int novoIndice = (indice + deslocamento) % tamanho;
    if (novoIndice < 0) {
        novoIndice = novoIndice + tamanho;
    }

    saida = vet[novoIndice];
    return true;
}

char ajustaChar(char c, int deslocamento) {
    if (c >= 0 && std::isalpha(c)) {
        bool maiuscula = std::isupper(c);
        char minuscula = std::tolower(c);
        char cifrado = minuscula;

        if (deslocamentoVet(LETRAS, TAM_LETRAS, minuscula, deslocamento, cifrado)) {
            if (maiuscula) {
                return std::toupper(cifrado);
            } else {
                return cifrado;
            }
        }
    }

    char resultado = c;

    if (deslocamentoVet(NUMEROS, TAM_NUMEROS, c, deslocamento, resultado)) {
        return resultado;
    }

    if (deslocamentoVet(SIMBOLOS, TAM_SIMBOLOS, c, deslocamento, resultado)) {
        return resultado;
    }

    return c;
}

char criptografar(char c) {
    return ajustaChar(c, CHAVE);
}

char descriptografar(char c) {
    return ajustaChar(c, -CHAVE);
}

std::string criptografar(const std::string& texto) {
    std::string resultado = "";
    int tamanho = texto.size();

    for (int i = 0; i < tamanho; i++) {
        resultado.push_back(criptografar(texto[i]));
    }

    return resultado;
}

std::string descriptografar(const std::string& texto) {
    std::string resultado = "";
    int tamanho = texto.size();

    for (int i = 0; i < tamanho; i++) {
        resultado.push_back(descriptografar(texto[i]));
    }

    return resultado;
}

bool processarDoc(const std::string& pathOrigem, const std::string& pathDestino, bool modoDescriptografar) {
    std::ifstream entrada(pathOrigem);
    if (!entrada.is_open()) {
        std::cout << "Erro ao abrir arquivo: " << pathOrigem << '\n';
        return false;
    }

    std::ofstream saida(pathDestino);
    if (!saida.is_open()) {
        std::cout << "Erro ao criar arquivo: " << pathDestino << '\n';
        return false;
    }

    char c;
    while (entrada.get(c)) {
        if (modoDescriptografar) {
            saida.put(descriptografar(c));
        } else {
            saida.put(criptografar(c));
        }
    }

    entrada.close();
    saida.close();
    return true;
}

int main(int argc, char* argv[]) {
    //usa o terminal com dois argumentos, arquivo de origem e arquivo de destino
    //ex: .\simulacao.exe .\Dados\arquivo.txt .\Dados\arquivo_criptografado.txt
    if (argc == 3) {
        std::string origem = argv[1];
        std::string destino = argv[2];

        if (processarDoc(origem, destino, false)) {
            std::cout << "Arquivo criptografado com sucesso em: " << destino << '\n';
            return 0;
        }
        return 1;
    }

    // apagar o símbolo de comentário para teste sem banco de dados
    
    /*
    std::string teste =
        "Exemplo para Criptografia\n"
        "Universidade Federal de Ouro Preto (UFOP)\n"
        "Instituto de Ciencias Exatas e Aplicadas (ICEA)\n"
        "Matematica Discreta\n";

    std::string cifrado = criptografar(teste);
    std::string restaurado = descriptografar(cifrado);

    std::cout << "Chave de criptografia - " << CHAVE << "\n\n";
    std::cout << "Original: \n" << teste << '\n';
    std::cout << "Criptografado: \n" << cifrado << '\n';
    std::cout << "Descriptografado: \n" << restaurado << '\n';

    char exemploMaiusculo = 'I';
    char exemploMinusculo = 'c';
    std::cout << "Teste char: '" << exemploMaiusculo << "' -> '" << criptografar(exemploMaiusculo)
              << "' | '" << exemploMinusculo << "' -> '" << criptografar(exemploMinusculo) << "'\n";
    */
    return 0;
}