#pragma once
#include "AST.hpp"
#include <iostream>
#include <vector>
#include <cctype>
#include <stdexcept>

using namespace std;

enum class tokenType{
    LeftBrace,
    RightBrace,
    LeftBracket,
    RightBracket,
    Colon,
    Comma,
    String,
    Number,
    True,
    False,
    Null,
    End
};

struct token{
    tokenType type;
    string_view text;
};

class Lexer{
    string_view source;
    size_t pos = 0;

public:
    explicit Lexer(string_view s) : source(s){}
    vector<token> tokenize(){
        vector<token> tokens;
        while (pos < source.size()){
            skipWhitespace();
            if(pos >= source.size()) break;

            tokens.push_back(nextToken());
        }
        tokens.push_back({tokenType:: End, ""});
        return tokens;
    }
private:
    void skipWhitespace(){
        while(pos < source.size() && isspace(source[pos])) pos++;
    }

    token nextToken(){
        char c = source[pos];
        size_t start = pos;

        switch(c) {
            case '{' : 
            pos++; 
            return {tokenType:: LeftBrace, source.substr(start,1)};
            
            case '}' :
            pos++; 
            return {tokenType:: RightBrace, source.substr(start,1)};
            
            case '[' : 
            pos++; 
            return {tokenType:: LeftBracket, source.substr(start,1)};
            
            case ']' :
            pos++; 
            return {tokenType:: RightBracket, source.substr(start,1)};
            
            case ':' : 
            pos++; 
            return {tokenType:: Colon, source.substr(start,1)};
            
            case ',' :
            pos++; 
            return {tokenType:: Comma, source.substr(start,1)};
            
            case '"' :
            return parseString();

            default:
                if(isdigit(c) || c == '-') return parseNumber();
                
                if(isalpha(c)) return parseKeyword();
                throw runtime_error("Unexpected character");
        }

    }

    token parseString(){
        size_t start = pos;

        pos++;

        while(pos < source.size() && source[pos] != '"'){
            if( source[pos] == '\\'){
                pos += 2;
            }else{
                pos++;
            }
        }
        if( pos >= source.size()){
            throw runtime_error("Unterminated string");
            
        }
        pos++;
        return { tokenType:: String, source.substr(start, pos - start)};
    }

    token parseNumber() {
        size_t start = pos;
        if(source[pos] == '-') pos++;

        while(pos < source.size() && isdigit(source[pos])) pos++;

        if(pos < source.size() && source[pos] == '.'){
            pos++;
            while(pos < source.size() && isdigit(source[pos])) pos++;
        }

        return {tokenType:: Number, source.substr(start,pos - start)};
    }

    token parseKeyword(){
        size_t start = pos;
        while(pos < source.size() && isalpha(source[pos])) pos++;

        string_view word = source.substr(start, pos - start);

        if(word == "true") return {tokenType :: True, word};
        if(word == "false") return {tokenType :: False, word};
        if(word == "null") return {tokenType :: Null, word};

        throw runtime_error("Unknown Keyword");
    }
    
};
