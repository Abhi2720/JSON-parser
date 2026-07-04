#pragma once
#include <iostream>
#include <vector>
#include <map>
#include <variant>
#include <memory>

using namespace std;

struct Value;

using Array = vector<Value>;
using Object = map<string, Value>;

struct Value{
    using Data = variant<
    nullptr_t,
    bool,
    double,
    string,
    Array,
    Object
    >;

    Data data;
    Value() : data(nullptr){}
    Value(nullptr_t) : data(nullptr){}
    Value(bool b) : data(b){}
    Value(double n) : data(n){}
    Value(string s) : data(s){}
    Value (char* s) : data(string(s)){}
    Value (Array a) : data( move(a)){}
    Value (Object o) : data( move(o)){}

    bool isNull() const {
        return holds_alternative<nullptr_t>(data);
    }
    bool isBool() const{
        return holds_alternative<bool>(data);
    }
    bool isNumber() const{
        return holds_alternative<double>(data);
    }
    bool isString() const{
        return holds_alternative<string>(data);
    }
    bool isArray() const{
        return holds_alternative<Array>(data);
    }
    bool isObject() const{
        return holds_alternative<Object>(data);
    }

    bool& asBool(){
        return get<bool>(data);
    }
    double& asNumber(){
        return get<double>(data);
    }
    string& asString(){
        return get<string>(data);
    }
    Array& asArray(){
        return get<Array>(data);
    }
    Object& asObject(){
        return get<Object>(data);
    }

    const bool& asBool() const{
        return get<bool>(data);
    }
    const double& asNumber() const{
        return get<double>(data);
    }
    const string& asString() const{
        return get<string>(data);
    }
    const Array& asArray() const{
        return get<Array>(data);
    }
    const Object& asObject() const{
        return get<Object>(data);
    }
};

