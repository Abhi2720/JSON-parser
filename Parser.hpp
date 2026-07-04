#pragma once
#include "Lexer.hpp"

using namespace std;

class Parser{
    vector<token> tokens;
    size_t pos = 0;

public:
    explicit Parser (vector<token> t) : tokens(move(t)){}

    Value parse() {
        Value result = parseValue();
        if ( current().type != tokenType ::  End){
            throw runtime_error("Unexpected token after valid JSON");
        }
        return result;
    }

private:
    const token& current() const{
        return tokens[pos];
    }
    token& advance(){
        return tokens[pos++];
    }
    void expect( tokenType type){
        if(current().type != type){
            throw runtime_error("Unexpected token");
        }
        pos++;
    }
    Value parseValue(){
        switch( current().type){
            case tokenType::String : return parseString();
            case tokenType::Number : return parseNumber();
            case tokenType::True : advance();
             return Value(true);
            case tokenType::False : advance();
            return Value(false);
            case tokenType::Null : return Value(nullptr);
            case tokenType::LeftBrace : return parseObject();
            case tokenType::LeftBracket : return parseArray();
            default:
            throw runtime_error("Expected value");
        }
    }
    Value parseString(){
        token tok = advance();
        string_view view = tok.text;
        string result(view.substr(1, view.size() - 2));

        return Value(result);
    }

    Value parseNumber(){
        token tok = advance();
        double val = stod(string (tok.text));
        return Value(val);
    }

    Value parseArray(){
        advance();
        Array arr;
        if(current().type == tokenType:: RightBracket){
            advance();
            return Value(move(arr));
        }

        while(true){
            arr.push_back(parseValue());

            if(current().type == tokenType::RightBracket){
                advance();
                break;
            }
            expect(tokenType::Comma);
        }
        return Value( move(arr));
    }

    Value parseObject(){
        advance();
        Object obj;

        if(current().type == tokenType::RightBrace){
            advance();
            return Value(move(obj));

        }
        while(true){
            if(current().type != tokenType :: String){
                throw runtime_error("Expected string Key");

            }

            string key = get<string>(parseString().data);
            expect(tokenType::Colon);
            Value val = parseValue();
            obj.emplace(move(key),move(val));

            if(current().type == tokenType:: RightBrace){
                advance();
                break;
            }
            expect(tokenType:: Comma);
        }
        return Value(move(obj));
    }
};