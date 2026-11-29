#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <optional>

#include "./TokenType.hpp"

struct Token {
  TokenType type;
  std::optional<size_t> index;
};

#endif // TOKEN_HPP
