#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

enum TokenType{
    VALUE_OF,
    CHAAPO,
    AGAR,
    JAB_TAK,

    IDENTIFIER,
    NUMBER,

    EQUAL,
    SEMICOLON,

    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    MODULO,

    GT,
    LT,
    GE,
    LE,
    EQEQ,
    NEQ,

    LBRACE,
    RBRACE
};

struct Token{
    TokenType type;
    string value;
};

unordered_map<string,int> variables;

/* ---------------- LEXER ---------------- */

vector<Token> tokenize(string code){

    vector<Token> tokens;
    int i = 0;

    while(i < code.size()){

        if(isspace(code[i])){
            i++;
            continue;
        }

        // words
        if(isalpha(code[i]) || code[i]=='_'){

            string word = "";

            while(i < code.size() &&
                 (isalnum(code[i]) || code[i]=='_')){

                word += code[i];
                i++;
            }

            if(word == "value_of")
                tokens.push_back({VALUE_OF,word});

            else if(word == "chaapo")
                tokens.push_back({CHAAPO,word});

            else if(word == "agar")
                tokens.push_back({AGAR,word});

            else if(word == "jab_tak")
                tokens.push_back({JAB_TAK,word});

            else
                tokens.push_back({IDENTIFIER,word});

            continue;
        }

        // numbers
        if(isdigit(code[i])){

            string num="";

            while(i < code.size() && isdigit(code[i])){
                num += code[i];
                i++;
            }

            tokens.push_back({NUMBER,num});
            continue;
        }

        // operators
        if(code[i]=='+') tokens.push_back({PLUS,"+"});
        else if(code[i]=='-') tokens.push_back({MINUS,"-"});
        else if(code[i]=='*') tokens.push_back({MULTIPLY,"*"});
        else if(code[i]=='/') tokens.push_back({DIVIDE,"/"});
        else if(code[i]=='%') tokens.push_back({MODULO,"%"});

        else if(code[i]=='='){
            if(i+1<code.size() && code[i+1]=='='){
                tokens.push_back({EQEQ,"=="});
                i++;
            } else tokens.push_back({EQUAL,"="});
        }

        else if(code[i]=='>'){
            if(i+1<code.size() && code[i+1]=='='){
                tokens.push_back({GE,">="}); i++;
            } else tokens.push_back({GT,">"});
        }

        else if(code[i]=='<'){
            if(i+1<code.size() && code[i+1]=='='){
                tokens.push_back({LE,"<="}); i++;
            } else tokens.push_back({LT,"<"});
        }

        else if(code[i]=='!'){
            if(i+1<code.size() && code[i+1]=='='){
                tokens.push_back({NEQ,"!="}); i++;
            }
        }

        else if(code[i]==';') tokens.push_back({SEMICOLON,";"});
        else if(code[i]=='{') tokens.push_back({LBRACE,"{"});
        else if(code[i]=='}') tokens.push_back({RBRACE,"}"});

        i++;
    }

    return tokens;
}

/* ---------------- CONDITION CHECK ---------------- */

bool evaluate(string l, TokenType op, string r){

    int a = variables[l];
    int b = variables[r];

    if(op == GT) return a > b;
    if(op == LT) return a < b;
    if(op == GE) return a >= b;
    if(op == LE) return a <= b;
    if(op == EQEQ) return a == b;
    if(op == NEQ) return a != b;

    return false;
}

/* ---------------- INTERPRETER ---------------- */

void interpret(vector<Token>& tokens){

    int i = 0;

    while(i < tokens.size()){

        /* ---------------- VALUE_OF ---------------- */
        if(tokens[i].type == VALUE_OF){

            string var = tokens[i+1].value;

            if(tokens[i+3].type == NUMBER){
                variables[var] = stoi(tokens[i+3].value);
                i += 5;
            }
            else{
                string l = tokens[i+3].value;
                string r = tokens[i+5].value;

                int ans = 0;

                if(tokens[i+4].type == PLUS) ans = variables[l] + variables[r];
                else if(tokens[i+4].type == MINUS) ans = variables[l] - variables[r];
                else if(tokens[i+4].type == MULTIPLY) ans = variables[l] * variables[r];
                else if(tokens[i+4].type == DIVIDE) ans = variables[l] / variables[r];
                else if(tokens[i+4].type == MODULO) ans = variables[l] % variables[r];

                variables[var] = ans;
                i += 7;
            }
        }

        /* ---------------- CHAAPO ---------------- */
        else if(tokens[i].type == CHAAPO){

            if(tokens[i+2].type != SEMICOLON){

                string l = tokens[i+1].value;
                string r = tokens[i+3].value;

                int a = variables[l];
                int b = variables[r];

                if(tokens[i+2].type == PLUS) cout << a+b << endl;
                else if(tokens[i+2].type == MINUS) cout << a-b << endl;
                else if(tokens[i+2].type == MULTIPLY) cout << a*b << endl;
                else if(tokens[i+2].type == DIVIDE) cout << a/b << endl;
                else if(tokens[i+2].type == MODULO) cout << a%b << endl;

                i += 5;
            }
            else{
                cout << variables[tokens[i+1].value] << endl;
                i += 3;
            }
        }

        /* ---------------- AGAR (IF) ---------------- */
        else if(tokens[i].type == AGAR){

            string l = tokens[i+1].value;
            TokenType op = tokens[i+2].type;
            string r = tokens[i+3].value;

            bool cond = evaluate(l, op, r);

            int j = i;
            while(tokens[j].type != LBRACE) j++;
            j++;

            if(cond){
                if(tokens[j].type == CHAAPO){
                    cout << variables[tokens[j+1].value] << endl;
                }
            }

            while(tokens[i].type != RBRACE) i++;
        }

        /* ---------------- JAB_TAK (WHILE LOOP) ---------------- */
        else if(tokens[i].type == JAB_TAK){

            int loopStart = i;

            string l = tokens[i+1].value;
            TokenType op = tokens[i+2].type;
            string r = tokens[i+3].value;

            while(evaluate(l, op, r)){

                int j = loopStart;

                while(tokens[j].type != LBRACE) j++;
                j++;

                int temp = j;

                while(tokens[temp].type != RBRACE){

                    if(tokens[temp].type == CHAAPO){
                        string var = tokens[temp+1].value;
                        cout << variables[var] << endl;
                    }

                    else if(tokens[temp].type == IDENTIFIER &&
                            tokens[temp+1].type == EQUAL){

                        string target = tokens[temp].value;
                        string left = tokens[temp+2].value;
                        string right = tokens[temp+4].value;

                        int ans = 0;

                        if(tokens[temp+3].type == PLUS)
                            ans = variables[left] + variables[right];
                        else if(tokens[temp+3].type == MINUS)
                            ans = variables[left] - variables[right];
                        else if(tokens[temp+3].type == MULTIPLY)
                            ans = variables[left] * variables[right];
                        else if(tokens[temp+3].type == DIVIDE)
                            ans = variables[left] / variables[right];
                        else if(tokens[temp+3].type == MODULO)
                            ans = variables[left] % variables[right];

                        variables[target] = ans;
                    }

                    temp++;
                }

                // re-evaluate condition
                l = tokens[i+1].value;
                r = tokens[i+3].value;
            }

            while(tokens[i].type != RBRACE) i++;
        }

        else{
            i++;
        }
    }
}

/* ---------------- MAIN ---------------- */

int main(){

    string line;

    cout << "ShivLang REPL v1 (type 'exit' to quit)\n";

    while(true){

        cout << "> ";
        getline(cin, line);

        if(line == "exit") break;

        vector<Token> tokens = tokenize(line);

        interpret(tokens);
    }

    return 0;
}