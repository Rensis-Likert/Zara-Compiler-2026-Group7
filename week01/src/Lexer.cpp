#include <algorithm>
#include <format>
#include <print>
#include <regex>
#include <utility>
#include <vector>

#include "Keywords.hpp"
#include "Lexer.hpp"

namespace {
using sv_match = std::match_results<std::string_view::const_iterator>;

struct TokenRule {
  TokenType type;
  std::regex pattern;
};

struct ErrorRule {
  std::string message;
  std::regex pattern;
};

// Whitespace and comments (single-line // and multi-line /* ... */)
const std::regex kSkipPattern(R"((?:[ \t\r\n]+|//[^\n]*|/\*[\s\S]*?\*/)+)");

// Lexical error patterns checked BEFORE valid literals/identifiers
const std::vector<ErrorRule> kErrorRules = {
    {"Unclosed multi-line comment", std::regex(R"(/\*[\s\S]*)")},
    {"Malformed floating-point literal (multiple decimal points)",
     std::regex(R"([0-9]+\.[0-9]+\.[0-9.]*)")},
    {"Invalid identifier starting with a digit",
     std::regex(R"([0-9]+[a-zA-Z_][a-zA-Z0-9_]*)")},
    {"Unclosed string literal", std::regex(R"("([^"\\\n]|\\.)*(?=\n|$))")}};

// Valid Zara token regex rules ordered by priority (maximal munch)
const std::vector<TokenRule> kTokenRules = {
    {TokenType::FLOATLIT, std::regex(R"([0-9]+\.[0-9]+)")},
    {TokenType::INTEGERLIT, std::regex(R"([0-9]+)")},
    {TokenType::STRINGLIT, std::regex(R"("([^"\\\n]|\\.)*")")},
    {TokenType::IDENTIFIER, std::regex(R"([a-zA-Z_][a-zA-Z0-9_]*)")},
    {TokenType::EQUALITY, std::regex(R"(==)")},
    {TokenType::ASSIGNMENT, std::regex(R"(=)")},
    {TokenType::MULTIPLICATION, std::regex(R"(\*)")},
    {TokenType::DIVISION, std::regex(R"(/)")},
    {TokenType::SUBTRACTION, std::regex(R"(-)")},
    {TokenType::ADDITION, std::regex(R"(\+)")},
    {TokenType::GREATERTHAN, std::regex(R"(>)")},
    {TokenType::SEMICOLON, std::regex(R"(;)")},
    {TokenType::COMMA, std::regex(R"(,)")},
    {TokenType::DOT, std::regex(R"(\.)")},
    {TokenType::LEFTPAREN, std::regex(R"(\()")},
    {TokenType::RIGHTPAREN, std::regex(R"(\))")},
    {TokenType::LEFTBRACE, std::regex(R"(\{)")},
    {TokenType::RIGHTBRACE, std::regex(R"(\})")},
    {TokenType::LEFTBRACKET, std::regex(R"(\[)")},
    {TokenType::RIGHTBRACKET, std::regex(R"(\])")}};

// Strip surrounding quotes and process escaped quotes/backslashes for symbol table storage
std::string unescapeStringLiteral(std::string_view raw) {
  std::string result;
  if (raw.size() < 2) {
    return result;
  }
  result.reserve(raw.size() - 2);
  for (size_t i = 1; i + 1 < raw.size(); ++i) {
    if (raw[i] == '\\' && i + 2 < raw.size()) {
      ++i;
      switch (raw[i]) {
      case 'n':
        result += '\n';
        break;
      case 't':
        result += '\t';
        break;
      case '\\':
        result += '\\';
        break;
      case '"':
        result += '"';
        break;
      default:
        result += raw[i];
        break;
      }
    } else {
      result += raw[i];
    }
  }
  return result;
}
} // namespace

Lexer::Lexer(std::string_view sourceCode) : sourceCode_(sourceCode) {}

bool Lexer::isAtEnd() const { return current_ >= sourceCode_.size(); }

void Lexer::advance(size_t count) {
  for (size_t i = 0; i < count && !isAtEnd(); ++i) {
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

void Lexer::addToken(TokenType type, std::string_view lexeme) {
  Token tok;
  tok.type = type;
  tok.line = line_;
  tok.column = tokenStartColumn_;

  if (std::ranges::find(LST::shouldAddLexemesToSymbolTable.begin(),
                        LST::shouldAddLexemesToSymbolTable.end(),
                        type) != LST::shouldAddLexemesToSymbolTable.end()) {
    std::string storedValue = (type == TokenType::STRINGLIT)
                                  ? unescapeStringLiteral(lexeme)
                                  : std::string(lexeme);
    tok.index = result_.symTable.add(storedValue);
  } else {
    tok.index = std::nullopt;
  }

  result_.tokens.push_back(tok);
}

std::optional<LexerResult> Lexer::lex() {
  constexpr auto flags = std::regex_constants::match_continuous;

  while (!isAtEnd()) {
    auto beginIt = sourceCode_.begin() + static_cast<std::ptrdiff_t>(current_);
    auto endIt = sourceCode_.end();
    sv_match match;

    // 1. Skip whitespace and comments
    if (std::regex_search(beginIt, endIt, match, kSkipPattern, flags)) {
      advance(static_cast<size_t>(match.length()));
      continue;
    }

    tokenStartColumn_ = column_;

    // 2. Check specific lexical error patterns first
    bool matchedError = false;
    for (const auto &errRule : kErrorRules) {
      if (std::regex_search(beginIt, endIt, match, errRule.pattern, flags)) {
        std::string_view badLexeme =
            sourceCode_.substr(current_, static_cast<size_t>(match.length()));
        logError(std::format("{}: '{}'", errRule.message, badLexeme));
        advance(static_cast<size_t>(match.length()));
        matchedError = true;
        break;
      }
    }
    if (matchedError) {
      continue;
    }

    // 3. Match valid Zara token rules
    bool matchedToken = false;
    for (const auto &rule : kTokenRules) {
      if (std::regex_search(beginIt, endIt, match, rule.pattern, flags)) {
        std::string_view lexeme =
            sourceCode_.substr(current_, static_cast<size_t>(match.length()));
        TokenType resolvedType = rule.type;

        if (resolvedType == TokenType::IDENTIFIER) {
          std::string key(lexeme);
          if (Core::keywords.contains(key)) {
            resolvedType = Core::keywords.at(key);
          }
        }

        addToken(resolvedType, lexeme);
        advance(static_cast<size_t>(match.length()));
        matchedToken = true;
        break;
      }
    }
    if (matchedToken) {
      continue;
    }

    // 4. Fallback recovery for any unrecognized single character
    logError(std::format("Unexpected character: '{}'", sourceCode_[current_]));
    advance(1);
  }

  tokenStartColumn_ = column_;
  addToken(TokenType::ENDOFFILE, "");

  if (hasError_) {
    return std::nullopt;
  }
  return result_;
}