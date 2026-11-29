#ifndef KEYWORDS_HPP
#define KEYWORDS_HPP

#include <flat_map>
#include <string>

#include "TokenType.hpp"

namespace Core {

const static std::flat_map<std::string, TokenType> keywords = {
    {"string", TokenType::STRINGKW}, {"float", TokenType::FLOATKW},
    {"int", TokenType::INTEGERKW},   {"array", TokenType::ARRAYKW},
    {"stack", TokenType::STACKKW},   {"if", TokenType::IF},
    {"else", TokenType::ELSE},       {"do", TokenType::DO},
    {"while", TokenType::WHILE},     {"for", TokenType::FOR}};

} // namespace Core
#endif // KEYWORDS_HPP
