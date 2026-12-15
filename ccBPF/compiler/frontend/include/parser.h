#ifndef PARSER_H
#define PARSER_H

#include "inter.h"
#include "lexer.h"
#include "symbols.h"

extern struct hashmap native_decl_table; 

/** ANCHOR - Structure representing a parser
 * @param lex - Pointer to the lexer used for tokenizing the input.
 * @param look - Pointer to the current lexer token being processed.
 * @param top - Pointer to the top environment for symbol resolution.
 * @param used - An integer indicating whether the parser has been used (1) or not (0).
 */
struct Parser {
  struct lexer *lex;
  struct lexer_token *look;
  struct Env *top;
  int used;
};

/** ANCHOR - Register a native function declaration in the parser's native declaration table.
 * @param name - The name of the native function.
 * @param id - An identifier for the native function.
 * @param argc - The number of arguments the native function takes.
 */
void native_decl_register(const char *name, int id, int argc);

/** ANCHOR - Convert a lexer token to its string representation.
 * @param tok - Pointer to the lexer token to be converted.
 * @return A string representation of the lexer token.
 */
char *token_to_string(struct lexer_token *tok);

/** ANCHOR - Create a new parser instance.
 * @param lex - Pointer to the lexer to be used by the parser.
 * @return A pointer to the newly created Parser structure.
 */
struct Parser *parser_new(struct lexer *lex);

/** ANCHOR - Parse the program using the provided parser.
 * @param p - Pointer to the Parser structure.
 */
void       parser_program(struct Parser *p);

/** ANCHOR - Parse a block of statements using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Stmt structure representing the block.
 */
struct Stmt   *parser_block(struct Parser *p);

/** ANCHOR - Parse declarations using the provided parser.
 * @param p - Pointer to the Parser structure.
 */
void       parser_decls(struct Parser *p);

/** ANCHOR - Parse a type using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Type structure representing the parsed type.
 */
struct Type   *parser_type(struct Parser *p);

/** ANCHOR - Parse dimensions (array sizes) using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @param p0 - Pointer to the base Type structure for which dimensions are being parsed.
 * @return A pointer to the newly created Type structure representing the type with dimensions.
 */
struct Type   *parser_dims(struct Parser *p, struct Type *p0);

/** ANCHOR - Parse a statement using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Stmt structure representing the parsed statement.
 */
struct Stmt   *parser_stmts(struct Parser *p);

/** ANCHOR - Parse an assignment statement using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Stmt structure representing the parsed assignment statement.
 */
struct Stmt   *parser_stmt(struct Parser *p);

/** ANCHOR - Parse an assignment statement using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Stmt structure representing the parsed assignment statement.
 */
struct Stmt   *parser_assign(struct Parser *p);

/** ANCHOR - Parse an expression using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Expr structure representing the parsed expression.
 */
struct Expr   *parser_bool(struct Parser *p);

/** ANCHOR - Parse a logical AND expression using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Expr structure representing the parsed logical AND expression.
 */
struct Expr   *parser_join(struct Parser *p);

/** ANCHOR - Parse a relational expression using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Expr structure representing the parsed relational expression.
 */
struct Expr   *parser_rel(struct Parser *p);

/** ANCHOR - Parse an arithmetic expression using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Expr structure representing the parsed arithmetic expression.
 */
struct Expr   *parser_expr(struct Parser *p);

/** ANCHOR - Parse a term (multiplicative expression) using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Expr structure representing the parsed term.
 */
struct Expr   *parser_term(struct Parser *p);

/** ANCHOR - Parse a unary expression using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Expr structure representing the parsed unary expression.
 */
struct Expr   *parser_unary(struct Parser *p);

/** ANCHOR - Parse a factor (primary expression) using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @return A pointer to the newly created Expr structure representing the parsed factor.
 */
struct Expr   *parser_factor(struct Parser *p);

/** ANCHOR - Parse an offset expression using the provided parser.
 * @param p - Pointer to the Parser structure.
 * @param a - Pointer to the identifier for which the offset is being parsed.
 * @return A pointer to the newly created Access structure representing the parsed offset expression.
 */
struct Access *parser_offset(struct Parser *p, struct Id *a);

#endif
