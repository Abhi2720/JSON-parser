#include "json.hpp"
#include <string>

int main() {
    
    std::string json1 = R"({"name": "Alice", "age": 30})";
    
    try {
        Value v = parseJSON(json1);
        
        std::cout << "=== Test 1: Simple Object ===\n";
        std::cout << "Name: " << v.asObject().at("name").asString() << "\n";
        std::cout << "Age: " << v.asObject().at("age").asNumber() << "\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error in test 1: " << e.what() << "\n";
    }

    std::string json2 = R"({
        "user": {
            "name": "Bob",
            "scores": [85, 92, 78]
        },
        "active": true
    })";
    
    try {
        Value v = parseJSON(json2);
        
        std::cout << "\n=== Test 2: Nested Object + Array ===\n";
        auto& user = v.asObject().at("user").asObject();
        std::cout << "User name: " << user.at("name").asString() << "\n";
        
        auto& scores = user.at("scores").asArray();
        std::cout << "Scores: ";
        for (const auto& s : scores) {
            std::cout << s.asNumber() << " ";
        }
        std::cout << "\n";
        
        std::cout << "Active: " << (v.asObject().at("active").asBool() ? "true" : "false") << "\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error in test 2: " << e.what() << "\n";
    }

    std::string json3 = R"([
        {"id": 1, "item": "apple"},
        {"id": 2, "item": "banana"}
    ])";
    
    try {
        Value v = parseJSON(json3);
        
        std::cout << "\n=== Test 3: Array of Objects ===\n";
        auto& arr = v.asArray();
        for (const auto& obj : arr) {
            std::cout << "ID: " << obj.asObject().at("id").asNumber() 
                      << ", Item: " << obj.asObject().at("item").asString() << "\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error in test 3: " << e.what() << "\n";
    }

    std::string json4 = R"({"data": null, "flag": false})";
    
    try {
        Value v = parseJSON(json4);
        
        std::cout << "\n=== Test 4: Null and Boolean ===\n";
        std::cout << "data is null: " << (v.asObject().at("data").isNull() ? "yes" : "no") << "\n";
        std::cout << "flag: " << (v.asObject().at("flag").asBool() ? "true" : "false") << "\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error in test 4: " << e.what() << "\n";
    }

    std::cout << "\nAll tests completed!\n";
    return 0;
}