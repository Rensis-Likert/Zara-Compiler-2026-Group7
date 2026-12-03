#include <algorithm>
#include <cctype>
#include <format>
#include <print>

#include "Keywords.hpp"
#include "Lexer.hpp"

Lexer::Lexer(const std::string_view &sourceCode) : sourceCode_(sourceCode) {}

bool Lexer::isAtEnd() { return current_ >= sourceCode_.size(); }

char Lexer::current() { return sourceCode_[current_]; }

std::optional<char> Lexer::next() {
  if (current_ + 1 >= sourceCode_.size()) {
    return std::nullopt;
  }
  return sourceCode_[current_ + 1];
}

void Lexer::advance() {
  if (!isAtEnd()) {
    if (sourceCode_[current_] == '\n') {
      line_++;
      column_ = 1;
    } else {
      column_++;
    }
    current_++;
  }
}

void Lexer::logError(const std::string &errorMessage) {
  hasError_ = true;
  std::println(stderr, "[Line {}, Col {}] Lexical Error: {}", line_,
               tokenStartColumn_, errorMessage);
}

void Lexer::addToken(TokenType type, std::string str) {
  Token tok;
  const auto index = result_.symTable.add(str);

  tok.index = index;
  tok.type = type;
  tok.line = line_;
  tok.column = tokenStartColumn_;
  result_.tokens.push_back(tok);
}

void Lexer::addToken(TokenType type) {
  Token tok;
  if (auto iter =
          std::ranges::find(LST::shouldAddLexemesToSymbolTable.begin(),
                            LST::shouldAddLexemesToSymbolTable.end(), type);
      iter != LST::shouldAddLexemesToSymbolTable.end()) {
    auto str = substring();
    const size_t index = result_.symTable.add(str);
    tok.index = index;
    tok.type = type;
  } else {
    tok.type = type;
    tok.index = std::nullopt;
  }
  tok.line = line_;
  tok.column = tokenStartColumn_;
  result_.tokens.push_back(tok);
}

std::string Lexer::substring() {
  return std::string(sourceCode_.substr(start_, current_ - start_));
}

std::optional<LexerResult> Lexer::lex() {
  while (!isAtEnd()) {
    start_ = current_;
    tokenStartColumn_ = column_;

    switch (current()) {
    case '=': {
      if (next() == '=') {
        advance();
        addToken(TokenType::EQUALITY);
      } else {
        addToken(TokenType::ASSIGNMENT);
      }
      break;
    }
    case '*':
      addToken(TokenType::MULTIPLICATION);
      break;
    case '/': {
      if (next() == '/') {
        while (!isAtEnd() && current() != '\n') {
          advance();
        }
        continue;
      } else {
        addToken(TokenType::DIVISION);
      }
      break;
    }
    case '-':
      addToken(TokenType::SUBTRACTION);
      break;
    case '+':
      addToken(TokenType::ADDITION);
      break;
    case '>':
      addToken(TokenType::GREATERTHAN);
      break;
    case ';':
      addToken(TokenType::SEMICOLON);
      break;
    case ',':
      addToken(TokenType::COMMA);
      break;
    case '.':
      addToken(TokenType::DOT);
      break;
    case '(':
      addToken(TokenType::LEFTPAREN);
      break;
    case ')':
      addToken(TokenType::RIGHTPAREN);
      break;
    case '{':
      addToken(TokenType::LEFTBRACE);
      break;
    case '}':
      addToken(TokenType::RIGHTBRACE);
      break;
    case '[':
      addToken(TokenType::LEFTBRACKET);
      break;
    case ']':
      addToken(TokenType::RIGHTBRACKET);
      break;
    case '"': {
      advance(); // Consume opening '"'
      std::string stringlit{};
      while (!isAtEnd() && current() != '"' && current() != '\n') {
        if (current() == '\\') {
          advance();
          if (isAtEnd()) {
            break;
          }
          if (current() == '\\' || current() == '"') {
            stringlit += current();
            advance();
          } else {
            logError(
                std::format("Unsupported escape sequence: \\{}", current()));
            advance();
          }
        } else {
          stringlit += current();
          advance();
        }
      }
      if (isAtEnd() || current() != '"') {
        logError("Unclosed string literal");
        continue;
      }
      advance(); // Consume closing '"'
      addToken(TokenType::STRINGLIT, stringlit);
      continue;
    }
    default:
      if (std::isspace(static_cast<unsigned char>(current()))) {
        advance();
        continue;
      } else if (std::isdigit(static_cast<unsigned char>(current()))) {
        bool dotSeen = false;
        while (!isAtEnd() &&
               (std::isdigit(static_cast<unsigned char>(current())) ||
                current() == '.')) {
          if (current() == '.' && !dotSeen) {
            dotSeen = true;
          } else if (current() == '.' && dotSeen) {
            auto number = substring();
            logError(std::format("Extraneous '.' used in definition of the "
                                 "floating point number: {}",
                                 number));
          }
          advance();
        }
        auto iden = substring();
        if (iden.contains('.')) {
          addToken(TokenType::FLOATLIT);
        } else {
          addToken(TokenType::INTEGERLIT);
        }
        continue;
      } else if (std::isalpha(static_cast<unsigned char>(current())) ||
                 current() == '_') {
        while (!isAtEnd() &&
               (std::isalnum(static_cast<unsigned char>(current())) ||
                current() == '_')) {
          advance();
        }
        auto iden = substring();
        if (Core::keywords.contains(iden)) {
          addToken(Core::keywords.at(iden));
        } else {
          addToken(TokenType::IDENTIFIER);
        }
        continue;
      } else {
        logError(std::format("Unsupported character: {}", current()));
      }
    }

    advance();
  }

  tokenStartColumn_ = column_;
  addToken(TokenType::ENDOFFILE);

  if (hasError_) {
    return std::nullopt;
  }
  return result_;
}