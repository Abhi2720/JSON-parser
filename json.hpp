#pragma once
#include "parser.hpp"

using namespace std;
inline Value parseJSON(string_view json){
    Lexer lexer(json);
    auto tokens = lexer.tokenize();
    Parser parser(move(tokens));
    return parser.parse();
}