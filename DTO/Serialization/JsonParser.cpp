#include "JsonParser.h"

#include <cctype>
#include <cstdint>
#include <stdexcept>

namespace{
class JsonParser{
    private:
    const std::string& input_;
    std::size_t position_ = 0;

    [[noreturn]] void fail(const std::string& message) const{
        throw std::runtime_error("JSON parse error at position "
            + std::to_string(position_) + ": " + message);
    }

    void skipWhitespace(){
        while(position_ < input_.size()){
            const char character = input_[position_];
            if(character != ' ' && character != '\t' && character != '\n' && character != '\r'){
                break;
            }
            position_++;
        }
    }

    bool consume(char expected){
        if(position_ < input_.size() && input_[position_] == expected){
            position_++;
            return true;
        }
        return false;
    }

    void expect(char expected){
        if(!consume(expected)){
            fail(std::string("Expected '") + expected + "'");
        }
    }

    std::uint16_t parseHex4(){
        if(position_ + 4 > input_.size()){
            fail("Incomplete Unicode escape");
        }

        std::uint16_t value = 0;
        for(int index = 0; index < 4; index++){
            const unsigned char character = input_[position_++];
            value = static_cast<std::uint16_t>(value << 4);
            if(character >= '0' && character <= '9'){
                value = static_cast<std::uint16_t>(value + character - '0');
            }
            else if(character >= 'a' && character <= 'f'){
                value = static_cast<std::uint16_t>(value + character - 'a' + 10);
            }
            else if(character >= 'A' && character <= 'F'){
                value = static_cast<std::uint16_t>(value + character - 'A' + 10);
            }
            else{
                fail("Invalid Unicode escape");
            }
        }
        return value;
    }

    void appendUtf8(std::string& output, std::uint32_t codePoint){
        if(codePoint <= 0x7F){
            output.push_back(static_cast<char>(codePoint));
        }
        else if(codePoint <= 0x7FF){
            output.push_back(static_cast<char>(0xC0 | (codePoint >> 6)));
            output.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
        }
        else if(codePoint <= 0xFFFF){
            output.push_back(static_cast<char>(0xE0 | (codePoint >> 12)));
            output.push_back(static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)));
            output.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
        }
        else if(codePoint <= 0x10FFFF){
            output.push_back(static_cast<char>(0xF0 | (codePoint >> 18)));
            output.push_back(static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F)));
            output.push_back(static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)));
            output.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
        }
        else{
            fail("Invalid Unicode code point");
        }
    }

    std::string parseString(){
        expect('"');
        std::string output;
        while(position_ < input_.size()){
            const unsigned char character = input_[position_++];
            if(character == '"'){
                return output;
            }
            if(character < 0x20){
                fail("Unescaped control character in string");
            }
            if(character != '\\'){
                output.push_back(static_cast<char>(character));
                continue;
            }

            if(position_ >= input_.size()){
                fail("Incomplete string escape");
            }
            const char escape = input_[position_++];
            switch(escape){
                case '"': output.push_back('"'); break;
                case '\\': output.push_back('\\'); break;
                case '/': output.push_back('/'); break;
                case 'b': output.push_back('\b'); break;
                case 'f': output.push_back('\f'); break;
                case 'n': output.push_back('\n'); break;
                case 'r': output.push_back('\r'); break;
                case 't': output.push_back('\t'); break;
                case 'u':{
                    std::uint32_t codePoint = parseHex4();
                    if(codePoint >= 0xD800 && codePoint <= 0xDBFF){
                        if(position_ + 2 > input_.size() || input_[position_] != '\\' ||
                            input_[position_ + 1] != 'u'){
                            fail("Missing low Unicode surrogate");
                        }
                        position_ += 2;
                        const std::uint32_t lowSurrogate = parseHex4();
                        if(lowSurrogate < 0xDC00 || lowSurrogate > 0xDFFF){
                            fail("Invalid low Unicode surrogate");
                        }
                        codePoint = 0x10000 + ((codePoint - 0xD800) << 10)
                            + (lowSurrogate - 0xDC00);
                    }
                    else if(codePoint >= 0xDC00 && codePoint <= 0xDFFF){
                        fail("Unexpected low Unicode surrogate");
                    }
                    appendUtf8(output, codePoint);
                    break;
                }
                default:
                    fail("Invalid string escape");
            }
        }
        fail("Unterminated string");
    }

    JsonValue parseNumber(){
        const std::size_t start = position_;
        consume('-');

        if(position_ >= input_.size()){
            fail("Incomplete number");
        }
        if(consume('0')){
            if(position_ < input_.size() &&
                std::isdigit(static_cast<unsigned char>(input_[position_])) != 0){
                fail("Leading zero in number");
            }
        }
        else{
            if(!std::isdigit(static_cast<unsigned char>(input_[position_]))){
                fail("Expected digit");
            }
            while(position_ < input_.size() &&
                std::isdigit(static_cast<unsigned char>(input_[position_])) != 0){
                position_++;
            }
        }

        if(consume('.')){
            if(position_ >= input_.size() ||
                !std::isdigit(static_cast<unsigned char>(input_[position_]))){
                fail("Expected digit after decimal point");
            }
            while(position_ < input_.size() &&
                std::isdigit(static_cast<unsigned char>(input_[position_])) != 0){
                position_++;
            }
        }

        if(position_ < input_.size() &&
            (input_[position_] == 'e' || input_[position_] == 'E')){
            position_++;
            if(position_ < input_.size() &&
                (input_[position_] == '+' || input_[position_] == '-')){
                position_++;
            }
            if(position_ >= input_.size() ||
                !std::isdigit(static_cast<unsigned char>(input_[position_]))){
                fail("Expected exponent digit");
            }
            while(position_ < input_.size() &&
                std::isdigit(static_cast<unsigned char>(input_[position_])) != 0){
                position_++;
            }
        }

        JsonValue result;
        result.type = JsonValue::Type::Number;
        result.text = input_.substr(start, position_ - start);
        return result;
    }

    JsonValue parseArray(int depth){
        expect('[');
        JsonValue result;
        result.type = JsonValue::Type::Array;
        skipWhitespace();
        if(consume(']')){
            return result;
        }

        while(true){
            result.arrayValue.push_back(parseValue(depth + 1));
            skipWhitespace();
            if(consume(']')){
                return result;
            }
            expect(',');
            skipWhitespace();
        }
    }

    JsonValue parseObject(int depth){
        expect('{');
        JsonValue result;
        result.type = JsonValue::Type::Object;
        skipWhitespace();
        if(consume('}')){
            return result;
        }

        while(true){
            if(position_ >= input_.size() || input_[position_] != '"'){
                fail("Expected object key");
            }
            std::string key = parseString();
            skipWhitespace();
            expect(':');
            JsonValue value = parseValue(depth + 1);
            if(!result.objectValue.emplace(key, value).second){
                fail("Duplicate object key");
            }
            skipWhitespace();
            if(consume('}')){
                return result;
            }
            expect(',');
            skipWhitespace();
        }
    }

    JsonValue parseLiteral(const std::string& literal, JsonValue::Type type, bool booleanValue = false){
        if(input_.compare(position_, literal.size(), literal) != 0){
            fail("Invalid literal");
        }
        position_ += literal.size();
        JsonValue result;
        result.type = type;
        result.booleanValue = booleanValue;
        return result;
    }

    public:
    explicit JsonParser(const std::string& input):input_(input){}

    JsonValue parseValue(int depth = 0){
        if(depth > 128){
            fail("JSON nesting is too deep");
        }
        skipWhitespace();
        if(position_ >= input_.size()){
            fail("Expected value");
        }

        switch(input_[position_]){
            case '{': return parseObject(depth);
            case '[': return parseArray(depth);
            case '"':{
                JsonValue result;
                result.type = JsonValue::Type::String;
                result.text = parseString();
                return result;
            }
            case 't': return parseLiteral("true", JsonValue::Type::Boolean, true);
            case 'f': return parseLiteral("false", JsonValue::Type::Boolean, false);
            case 'n': return parseLiteral("null", JsonValue::Type::Null);
            default: return parseNumber();
        }
    }

    JsonValue parse(){
        JsonValue result = parseValue();
        skipWhitespace();
        if(position_ != input_.size()){
            fail("Unexpected characters after JSON value");
        }
        return result;
    }
};
}

JsonValue parseJson(const std::string& input){
    return JsonParser(input).parse();
}
