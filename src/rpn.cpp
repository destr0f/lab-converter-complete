#include "../include/header.hpp"

static bool isFunctionName(const string& s) {return s == "sin" || s == "cos" || s == "tg" || s == "ctg" || s == "exp";} // является ли имя функцией
static int priorityOp(char op) {if (op == '+' || op == '-') return 1; if (op == '*' || op == '/') return 2; return 0;} // приоритет оператора
static bool canBeRight(const Token& t) {return t.type == TOKEN_NUMBER || t.type == TOKEN_NAME || t.type == TOKEN_FUNCTION || t.type == TOKEN_LPAREN;} // проверка на неявное умножение справа
static bool canBeLeft(const Token& t) {return t.type == TOKEN_NUMBER || t.type == TOKEN_NAME || t.type == TOKEN_RPAREN;} // проверка на неявное умножение слева

bool tokenize(const string& expr, vector<Token>& tokens, string& errorMSG)
{
    tokens.clear(); errorMSG.clear();

    size_t i = 0;
    TokenType prevLogicalType = TOKEN_LPAREN;

    while (i < expr.size())
    {
        char c = expr[i];

        if (isspace((unsigned char)c)) {i++; continue;}
        // Число (может быть с точкой)
        if (isdigit((unsigned char)c) || c == '.')
        {
            string num; bool hasDot = (c == '.'); num.push_back(c); i++;

            while (i < expr.size())
            {
                char d = expr[i];
                if (isdigit((unsigned char)d)) {num.push_back(d); i++;}
                else if (d == '.' && !hasDot) {hasDot = true; num.push_back(d); i++;}
                else {break;}
            }

            Token t(TOKEN_NUMBER);
            t.text = num;
            t.op = 0;

            // проверка на неявное умножение
            if (!tokens.empty() && canBeLeft(tokens.back()) && canBeRight(t))
            {
                Token mult(TOKEN_OPERATOR);
                mult.op = '*';
                mult.text = "*";
                tokens.push_back(mult);
            }

            tokens.push_back(t);
            prevLogicalType = TOKEN_NUMBER;
            continue;
        }

        // Имя(буквы): функции, переменные, константы
        if (isalpha((unsigned char)c))
        {
            string name;
            while (i < expr.size() && isalpha((unsigned char)expr[i]))
            {
                name.push_back((char) tolower((unsigned char)expr[i]));
                i++;
            }

            Token t;
            if (isFunctionName(name)) {t.type = TOKEN_FUNCTION;}
            else {t.type = TOKEN_NAME;}
            t.text = name;
            t.op = 0;

            // проверка на неявное умножение
            if (!tokens.empty() && canBeLeft(tokens.back()) && canBeRight(t))
            {
                Token mult(TOKEN_OPERATOR);
                mult.op = '*';
                mult.text = "*";
                tokens.push_back(mult);
            }

            tokens.push_back(t); prevLogicalType = t.type; continue;
        }

        // Левая скобка
        if (c == '(')
        {
            Token t(TOKEN_LPAREN); t.text = "("; t.op=0;
            // проверка на неявное умножение
            if (!tokens.empty() && canBeLeft(tokens.back()) && canBeRight(t))
            {
                Token mult(TOKEN_OPERATOR);
                mult.op = '*';
                mult.text = "*";
                tokens.push_back(mult);
            }
            tokens.push_back(t); prevLogicalType = TOKEN_LPAREN; i++; continue;
        }

        // Правая скобка
        if (c == ')')
        {
            Token t(TOKEN_RPAREN); t.text = ")"; t.op = 0;
            tokens.push_back(t); prevLogicalType = TOKEN_RPAREN; i++; continue;
        }

        // Операторы + - * /
        if (c == '+' || c == '-' || c == '*' || c == '/')
        {
            if (c == '-' && (prevLogicalType == TOKEN_LPAREN || prevLogicalType == TOKEN_OPERATOR))
            {
                Token zero(TOKEN_NUMBER);
                zero.text = "0";
                zero.op = 0;

                tokens.push_back(zero);
                prevLogicalType = TOKEN_NUMBER;
            }

            Token t(TOKEN_OPERATOR);
            t.text = string(1, c);
            t.op = c;

            tokens.push_back(t); prevLogicalType = TOKEN_OPERATOR; i++; continue;
        }

        errorMSG = string("Unexpected character: '") + c + "'";
        return false;
    }

    return true;
}

bool toPostfix(const vector<Token>& infixTokens, vector<Token>& postfixTokens, string& errorMSG)
{
    postfixTokens.clear(); errorMSG.clear();
    stack<Token> ops;

    for (size_t i = 0; i < infixTokens.size(); i++)
    {
        Token t = infixTokens[i];

        if (t.type == TOKEN_NUMBER || t.type == TOKEN_NAME) {postfixTokens.push_back(t);} // числа, переменные, константы - сразу на выход
        else if (t.type == TOKEN_FUNCTION) {ops.push(t);} // функции в стек
        else if (t.type == TOKEN_OPERATOR) // операторы - отправляем более приоритетные
        {
            while (!ops.empty())
            {
                Token top = ops.top();
                if (top.type == TOKEN_OPERATOR && priorityOp(top.op) >= priorityOp(t.op))
                {
                    postfixTokens.push_back(top);
                    ops.pop();
                }
                else {break;}
            }
            ops.push(t);
        }
        else if (t.type == TOKEN_LPAREN) {ops.push(t);} // работа с двумя скобками тут и ниже
        else if (t.type == TOKEN_RPAREN)
        {
            bool foundLeft = false;
            while (!ops.empty())
            {
                Token top = ops.top(); ops.pop();
                if (top.type == TOKEN_LPAREN)
                {
                    foundLeft = true;
                    if (!ops.empty() && ops.top().type == TOKEN_FUNCTION) {postfixTokens.push_back(ops.top()); ops.pop();}
                    break;
                }
                else {postfixTokens.push_back(top);}
            }
            if (!foundLeft) {errorMSG = "Mismatched parentheses"; return false;}
        }
    }

    // отправляем остаток
    while (!ops.empty())
    {
        Token top = ops.top(); ops.pop();
        if (top.type == TOKEN_LPAREN || top.type == TOKEN_RPAREN) {errorMSG = "Mismatched parentheses"; return false;}
        postfixTokens.push_back(top);
    }

    return true;
}