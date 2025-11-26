#ifndef LAB_CONVERTER_HEADER_HPP
#define LAB_CONVERTER_HEADER_HPP

#include <string>
#include <vector>
#include <stack>
#include <cctype>
#include <iostream>
using namespace std;

// тип токена
enum TokenType
{
    TOKEN_NUMBER,
    TOKEN_NAME,
    TOKEN_FUNCTION,
    TOKEN_OPERATOR,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
};

// структура токена
struct Token
{
    TokenType type;
    string text;
    char op;

    Token(TokenType t = TOKEN_NUMBER) : type(t), text(), op(0) {}
};

// разобрать выражение в токены
// true - всё отлично , false - вывод errorMSG
bool tokenize(const string& expr, vector<Token>& tokens, string& errorMSG);

// перевод токенов в постфиксную форму
// true - всё отлично , false - вывод errorMSG
bool toPostfix(const vector<Token>& infixTokens, vector<Token>& postfixTokens, string& errorMSG);

#endif //LAB_CONVERTER_HEADER_HPP