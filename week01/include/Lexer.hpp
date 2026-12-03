#ifndef LEXER_HPP
#define LEXER_HPP

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "SymbolTable.hpp"
#include "Token.hpp"

struct LexerResult {
  std::vector<Token> tokens;
  SymbolTable symTable;
};

class Lexer {
private:
  std::string_view sourceCode_;

  size_t current_{};
  size_t line_{1};
  size_t column_{1};
  size_t tokenStartColumn_{1};
  bool hasError_ = false;

  LexerResult result_{};

private:
  [[nodiscard]] bool isAtEnd() const;
  void advance(size_t count = 1);

  void logError(const std::string &errorMessage);
  void addToken(TokenType type, std::string_view lexeme);

public:
  explicit Lexer(std::string_view sourceCode);
  [[nodiscard]] std::optional<LexerResult> lex();
};

#endif // LEXER_HPPs