#include "include/header.hpp"

int main()
{
    cout << "Infix to Postfix (RPN) converter" << endl;
    cout << "Support: '*' '-' '*' '/' , parentheses () , 'sin' 'cos' 'tg' 'ctg' 'exp' , variable 'x'/'X', constants 'e' 'pi' ; " << endl;
    cout << "Angles for sin/cos/th/ctg in radians ; " << endl;
    cout << "Fractions after the decimal point, for example 3.14 ." << endl;

    cout<<endl;

    cout<<"Enter an expression: ";
    string expr;
    getline(cin, expr);

    vector<Token> tokens;
    vector<Token> postfix;
    string errorMSG;

    // 1) разбираем выражение в токены
    if (!tokenize(expr, tokens, errorMSG))
    {
        cout << "Error: " <<errorMSG<< endl;
        return 1;
    }

    // 2) переводим в постфикс
    if (!toPostfix(tokens, postfix, errorMSG))
    {
        cout << "Error: " <<errorMSG<< endl;
        return 1;
    }

    // 3) выводим выражение в постфиксной форме
    cout << "Postfix (RPN) converted: \n";
    for (size_t i = 0; i < postfix.size(); i++)
    {
        cout << postfix[i].text;
        if (i+1 < postfix.size()) cout << ' ';
    }
    cout << endl;

    return 0;
}