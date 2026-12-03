enum class TokenType {
  INTEGERLIT,
  FLOATLIT,
  STRINGLIT,
  STRINGKW,
  FLOATKW,
  INTEGERKW,
  ARRAYKW,
  STACKKW,

  ASSIGNMENT,
  EQUALITY,
  MULTIPLICATION,
  DIVISION,
  SUBTRACTION,
  ADDITION,       // NEW: +
  GREATERTHAN,
  SEMICOLON,
  COMMA,
  DOT,            // NEW: .
  LEFTPAREN,      // NEW: (
  RIGHTPAREN,     // NEW: )
  LEFTBRACE,
  RIGHTBRACE,
  LEFTBRACKET,    // NEW: [
  RIGHTBRACKET,   // NEW: ]

  IDENTIFIER,

  IF,
  ELSE,
  DO,
  WHILE,
  FOR,
  FUNCTION,       // NEW: function
  RETURN,         // NEW: return
  CLASS,          // NEW: class
  NEW,            // NEW: new
  EXTENDS,        // NEW: extends
  THIS,           // NEW: this

  ENDOFFILE,
};