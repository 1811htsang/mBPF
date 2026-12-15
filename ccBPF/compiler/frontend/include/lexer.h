#ifndef LEXER_H
#define LEXER_H

#include "mg_alloc.h"

#include "hashmap.h"

/** ANCHOR - Structure representing a tag
 * @param AND - Tag for logical AND (&&) operator.
 * @param BASIC - Tag for basic types (int, short, bool, char).
 * @param ELSE - Tag for the 'else' keyword.
 * @param AND_BIT - Tag for bitwise AND (&) operator.
 * @param OR_BIT - Tag for bitwise OR (|) operator.
 * @param LT - Tag for less than (<) operator.
 * @param GT - Tag for greater than (>) operator.
 * @param EQ - Tag for equality (==) operator.
 * @param FALSE - Tag for the 'false' keyword.
 * @param GE - Tag for greater than or equal to (>=) operator.
 * @param ID - Tag for identifiers.
 * @param IF - Tag for the 'if' keyword.
 * @param INDEX - Tag for indexing operations.
 * @param LE - Tag for less than or equal to (<=) operator.
 * @param NE - Tag for not equal (!=) operator.
 * @param NUM - Tag for numeric literals.
 * @param OR - Tag for logical OR (||) operator.
 * @param STRING - Tag for string literals.
 * @param TEMP - Tag for temporary variables.
 * @param TRUE - Tag for the 'true' keyword.
 * @param ARROW - Tag for the arrow (->) operator.
 * @param NOT - Tag for logical NOT (!) operator.
 * @param LPAREN - Tag for left parenthesis '('.
 * @param RPAREN - Tag for right parenthesis ')'.
 * @param LBRACE - Tag for left brace '{'.
 * @param RBRACE - Tag for right brace '}'.
 * @param COMMA - Tag for comma ','.
 * @param SEMICOLON - Tag for semicolon ';'.
 * @param RETURN - Tag for the 'return' keyword.
 * @param ENUM - Tag for the 'enum' keyword.
 * @param STRUCT - Tag for the 'struct' keyword.
 * @param PLUS - Tag for addition (+) operator.
 * @param MINUS - Tag for subtraction (-) operator.
 * @param STAR - Tag for multiplication (*) operator.
 * @param SLASH - Tag for division (/) operator.
 * @param MOD - Tag for modulus (%) operator.
 * @param ASSIGN - Tag for assignment (=) operator.
 * @param ADD_ASSIGN - Tag for addition assignment (+=) operator.
 * @param SUB_ASSIGN - Tag for subtraction assignment (-=) operator.
 * @param MUL_ASSIGN - Tag for multiplication assignment (*=) operator.
 * @param DIV_ASSIGN - Tag for division assignment (/=) operator.
 * @param INC - Tag for increment (++) operator.
 * @param DEC - Tag for decrement (--) operator.
 * @param DOT - Tag for member access (.) operator.
 * @param LBRACKET - Tag for left bracket '['.
 * @param RBRACKET - Tag for right bracket ']'.
 */
enum tag {
  AND = 256,
  BASIC,    
  ELSE,
  AND_BIT,  
  OR_BIT,   
  LT,      
  GT,      
  EQ,      
  FALSE,
  GE,      
  ID,
  IF,
  INDEX,
  LE,      
  NE,      
  NUM,     
  OR,      
  STRING,
  TEMP,
  TRUE,
  ARROW,
  NOT,
  LPAREN,    
  RPAREN,    
  LBRACE,    
  RBRACE,    
  COMMA,     
  SEMICOLON, 
  RETURN,    
  ENUM,      
  STRUCT, 
  PLUS,   
  MINUS,  
  STAR,   
  SLASH,  
  MOD,    
  ASSIGN, 
  ADD_ASSIGN, 
  SUB_ASSIGN, 
  MUL_ASSIGN, 
  DIV_ASSIGN, 
  INC,    
  DEC,    
  DOT,    
  LBRACKET,
  RBRACKET 
};

/** ANCHOR - Structure representing a lexer token
 * @param tag - The tag associated with the token.
 * @param line - The line number where the token was found.
 * @param int_val - The integer value of the token (if applicable).
 * @param real_val - The floating-point value of the token (if applicable).
 * @param lexeme - The string representation of the token.
 * @param ch - The character representation of the token (if applicable).
 */
struct lexer_token {
  int tag;
  int line;
  int int_val;
  float real_val;
  char *lexeme;
  char ch;
};

/** ANCHOR - Structure representing a lexer
 * @param line - The current line number being processed.
 * @param peek - The next character to be processed.
 * @param filename - The name of the source file being lexed.
 * @param words - A hashmap containing reserved words and their associated tags.
 */
struct lexer {
  int line;
  char peek;
  char *filename;    
  struct hashmap words;
};

/** ANCHOR - Initialize the compiler with specified memory regions and capacities.
 * @param region_bit - The bit size for the frontend memory region.
 * @param cap - The capacity for the long-term memory region.
 * @param string_cap - The capacity for the string memory region.
 * @param ir_cap - The capacity for the intermediate representation (IR) memory region.
 */
void compiler_init(
  uint8_t region_bit, uint32_t cap, 
  uint32_t string_cap, uint32_t ir_cap
);

/** ANCHOR - Initialize the lexer with reserved words and their associated tags.
 * @param lex - Pointer to the lexer structure to be initialized.
 */
void lexer_init(struct lexer *lex);

/** ANCHOR - Destroy the lexer and free associated resources.
 * @param lex - Pointer to the lexer structure to be destroyed.
 */
void frontend_destroy(struct lexer *lex);

/** ANCHOR - Scan the input buffer and return the next lexer token.
 * @param lex - Pointer to the lexer structure.
 * @return A pointer to the next lexer token.
 */
struct lexer_token *lexer_scan(struct lexer *lex);

/** ANCHOR - Reserve a lexeme with an associated tag in the lexer's reserved words hashmap.
 * @param lex - Pointer to the lexer structure.
 * @param lexeme - The lexeme to be reserved.
 * @param tag - The tag associated with the reserved lexeme.
 */
void lexer_reserve(struct lexer *lex, const char *lexeme, int tag);

/** ANCHOR - Set the input buffer for the lexer to process.
 * @param buf - Pointer to the input buffer containing the source code.
 * @param len - The length of the input buffer.
 */
void lexer_set_input_buffer(const char *buf, size_t len);

#endif
