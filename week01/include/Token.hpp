#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <optional>

#include "./TokenType.hpp"

struct Token {
  TokenType type;
  std::optional<size_t> index;
  size_t line{1};     // NEW
  size_t column{1};   // NEW
};

#endif // TOKEN_HPP
