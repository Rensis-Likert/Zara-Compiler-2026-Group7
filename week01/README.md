## Week 2: Lexical Analysis

### Overview
Implemented a regular-expression-driven lexical analyzer (`<regex>`) for the Zara programming language in C++26, expanding token coverage across all language constructs and adding structured lexical error detection with line and column tracking.

### Key Implementations
* **Complete Token & Keyword Coverage (`TokenType.hpp`, `Keywords.hpp`):** Added support for all Zara data types (`int`, `float`, `string`, `array`, `stack`), control flow (`if`, `else`, `do`, `while`, `for`), subprograms (`function`, `return`), OOP keywords (`class`, `new`, `extends`, `this`), operators (`=`, `==`, `*`, `/`, `-`, `+`, `>`), and delimiters (`.`, `,`, `;`, `()`, `{}`, `[]`).
* **Regex-Based Scanner (`Lexer.hpp`, `Lexer.cpp`):** Replaced manual character-by-character scanning with anchored `std::regex_search` (`match_continuous`) rules ordered by maximal munch priority, along with single-line (`//`) and multi-line (`/* ... */`) comment skipping.
* **Source Location Metadata (`Token.hpp`):** Added `line` and `column` tracking to every emitted token to support accurate diagnostics and downstream parsing.
* **Lexical Error Detection & Recovery:** Implemented single-pass error reporting for unclosed string literals, unclosed multi-line comments, malformed floating-point literals (e.g., `12.34.56`), digit-prefixed identifiers (e.g., `99invalidVar`), and illegal characters (`@`, `#`).
* **Sample Programs (`demos/`):** Added `valid_tokens.zara` and `lexical_errors.zara` to verify token recognition, symbol table population, and error recovery.