# 📘 Árvore Binária de Expressão a partir de Notação Pós-fixa (RPN)

Este projeto implementa uma árvore binária de expressão construída a partir de uma expressão em notação polonesa reversa (ou pós-fixa).
Exemplo: 
    1 2 + 3 *
é equivalente à expressão (1 + 2) * 3.

## 🚀 Funcionamento

A expressão é recebida em pós-fixa.

Uma pilha é usada como estrutura auxiliar:

Se o token for um número, cria-se um nó folha e empilha.

Se o token for um operador (+, -, *, /):

Remove-se dois nós do topo da pilha.

Cria-se um novo nó com o operador como raiz.

Define os dois nós retirados como filhos (esquerda e direita).

Empilha novamente o nó criado.

Ao final, o topo da pilha conterá a raiz da árvore de expressão.

## 📂 Estrutura do Código

Node: Estrutura de nó da árvore, que armazena um valor (operador ou número) e ponteiros para filhos esquerdo e direito.

tokenize: Separa a expressão em tokens.

is_operation: Verifica se o token é um operador aritmético.

buildExpression: Constrói a árvore a partir da expressão em RPN.

inOrder: Percorre a árvore em ordem (gera a forma infixa da expressão).

operation: Avalia a árvore e calcula o resultado da expressão.

## 🖥️ Exemplo de Uso

Entrada no código (main.cpp):
    std::string rpn_expression = "1 2 + 3 *";
    A expressao: 1 2 + 3 *
    A expressao infixa correspondente: 
    1
    +
    2
    *
    3

    O resultado da expressao eh: 9

## ⚠️ Observações

O programa trata divisão por zero, exibindo uma mensagem de erro.

A árvore é desalocada corretamente no final (delete root).

É possível modificar a string rpn_expression para testar outras expressões em RPN.

## ✅ Exemplos de Teste

    10 2 / → Resultado: 5

    3 4 + 5 * → Resultado: 35

    7 2 - 3 * → Resultado: 15