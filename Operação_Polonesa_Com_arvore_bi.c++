#include <iostream>
#include <sstream>
#include <stack>
#include <string>
#include <vector>

struct Node{
    std::string data;
    Node *left;
    Node *right;

    Node(std::string val) : data(val), left(nullptr), right(nullptr) {};

    ~Node(){
        delete left;
        delete right;
    }   
};

Node *insert(Node* root, std::string val){
    if(root == nullptr){
        return new Node(val);
    }
    if(val < root->data){
        root->left = insert(root->left, val);
    }else {
        root->right = insert(root->right, val);
    }
    return root;
}

void inOrder(Node* root){
    if(root == nullptr) return;
    inOrder(root->left);
    std::cout<<root->data<<"\n";
    inOrder(root->right);
}

bool is_operation(const std::string& token){
    return token=="+" ||token=="-" ||token=="*" ||token=="/";    
}

std::vector<std::string> tokenize(const std::string& t) {
    std::stringstream tt(t);
    std::string token;
    std::vector<std::string> tokens;
    while (tt >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

Node* buildExpression(const std::string& expression){
    
    std::stack<Node*> nodeStack;
    std::vector<std::string> tokens = tokenize(expression);

    for(const auto& token : tokens){
        if(!is_operation(token)){
            nodeStack.push(new Node(token));
        }
        else{
            Node* opNode = new Node(token);
            opNode->right = nodeStack.top();
            nodeStack.pop();

            opNode->left = nodeStack.top();
            nodeStack.pop();

            nodeStack.push(opNode);
        }
    }

    if(nodeStack.empty()){
        return nullptr;
    }
     return nodeStack.top();
}

auto operation(Node* root){
    if(root == nullptr){
        return 0;
    }
    if(!is_operation(root->data)){
        return std::stoi(root->data);
    }
    auto left = operation(root->left);
    auto right = operation(root->right);

    if(root->data == "+"){
        return left + right;
    }
    if(root->data == "-"){
        return left - right;
    }
    if(root->data == "*"){
        return left * right;
    }
    if(root->data == "/"){
        if(right == 0){
            std::cerr<<"Erro pois n existe divisao por 0\n";
            return 0;
        }
        return left / right;
    }
    return 0;
}

int main(){
    
    std::string rpn_expression = "1 2 + 3 *";
    
    Node* root = buildExpression(rpn_expression);
    
    if (root == nullptr) {
        std::cout << "Expressao invalida." << std::endl;
        return 1;
    }

    std::cout << "A expressao: " << rpn_expression << "\n";
    std::cout << "A expressao infixa correspondente: \n";
    inOrder(root);
    std::cout << "\n";
    
    double result = operation(root);
    std::cout << "O resultado da expressao eh: " << result << std::endl;
    delete root;

    return 0;
}

