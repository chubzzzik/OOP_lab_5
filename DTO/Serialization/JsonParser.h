#pragma once

#include <map>
#include <string>
#include <vector>

struct JsonValue{
    enum class Type{Null, Boolean, Number, String, Array, Object};

    Type type = Type::Null;
    bool booleanValue = false;
    std::string text;
    std::vector<JsonValue> arrayValue;
    std::map<std::string, JsonValue> objectValue;
};

JsonValue parseJson(const std::string& input);
