#ifndef INTER_H
#define INTER_H

#include <stddef.h>

#include "lexer.h"
#include "symbols.h"

#include "ir.h"

//ANCHOR - Initialize constant singletons for true and false values.
void init_constant_singletons(void);

//ANCHOR - Initialize statement singletons for null and enclosing statements. 
void init_stmt_singletons(void);

/** ANCHOR - Duplicate a string into the long-term memory region.
 * @param s - The string to duplicate.
 * @return A pointer to the duplicated string in the long-term memory region.
 */
char *region_strdup(const char *s);

//ANCHOR - Print statistics about the string pool, including the count of strings.
void string_count_stats();

/** ANCHOR - The tag for each type of node in the abstract syntax tree.
 * @param TAG_NODE - Base tag for all nodes.
 * @param TAG_ID - Tag for identifier nodes.
 * @param TAG_CONSTANT - Tag for constant nodes.
 * @param TAG_ACCESS - Tag for access nodes (e.g., array access).
 * @param TAG_ARITH - Tag for arithmetic operation nodes.
 * @param TAG_UNARY - Tag for unary operation nodes.
 * @param TAG_REL - Tag for relational operation nodes.
 * @param TAG_STRING - Tag for string literal nodes.
 * @param TAG_LOGICAL - Tag for logical operation nodes.
 * @param TAG_RETURN - Tag for return statement nodes.
 * @param TAG_CTX - Tag for context expression nodes.
 * @param TAG_CTX_PTR - Tag for context pointer expression nodes.
 * @param TAG_BUILTIN_CALL - Tag for built-in function call nodes.
 * @param TAG_SET - Tag for set statement nodes.
 * @param TAG_SETELEM - Tag for set element statement nodes.
 * @param TAG_IF - Tag for if statement nodes.
 * @param TAG_ELSE - Tag for else statement nodes.
 * @param TAG_SEQ - Tag for sequence statement nodes.
 */
enum NodeTag {
  TAG_NODE = 0,
  TAG_ID,
  TAG_CONSTANT,
  TAG_ACCESS,
  TAG_ARITH,
  TAG_UNARY,
  TAG_REL,
  TAG_STRING,
  TAG_LOGICAL,
  TAG_RETURN,
  TAG_CTX,
  TAG_CTX_PTR,
  TAG_BUILTIN_CALL,
  TAG_SET,
  TAG_SETELEM,
  TAG_IF,
  TAG_ELSE,
  TAG_SEQ,
};

/** ANCHOR - Structure representing a node in the abstract syntax tree (AST).
 * @param lexline - The line number in the source code where the node was found.
 * @param tag - The type of the node, as defined by the NodeTag enum.
 * @param gen - Function pointer for generating intermediate representation (IR) code for this node.
 * @param jumping - Function pointer for generating conditional jump code for this node.
 * @param tostring - Function pointer for converting this node to a string representation.
 */
struct Node {
  int  lexline;
  enum NodeTag tag;
  void (*gen)(struct Node *self, int b, int a);
  void (*jumping)(struct Node *self, int t, int f);
  char *(*tostring)(struct Node *self);
};

/** ANCHOR - Create a new node in the abstract syntax tree (AST).
 * @return A pointer to the newly created Node structure.
 */
struct Node *node_new(void);

/** ANCHOR - Generate an error message related to a specific node in the AST.
 * @param self - Pointer to the Node structure where the error occurred.
 * @param msg - The error message to be displayed.
 */
void node_error(struct Node *self, const char *msg);

/** ANCHOR - Generate a new unique label for use in intermediate representation (IR) code.
 * @return An integer representing the new label.
 */
int      node_newlabel(void);

/** ANCHOR - Emit a label in the intermediate representation (IR) code.
 * @param i - The label number to be emitted.
 */
void     node_emitlabel(int i);

/** ANCHOR - Emit formatted output for debugging purposes.
 * @param fmt - The format string, similar to printf.
 * @param ... - Additional arguments to be formatted according to fmt.
 */
void     node_emit(const char *fmt, ...);

/** ANCHOR - Structure representing an expression in the abstract syntax tree (AST).
 * @param base - The base Node structure.
 * @param op - Pointer to the lexer token representing the operation or operator.
 * @param type - Pointer to the Type structure representing the type of the expression.
 * @param temp_no - Temporary variable number for code generation purposes.
 */
struct Expr {
  struct Node     base;
  struct lexer_token *op;
  struct Type     *type;
  int temp_no;
};

/** ANCHOR - Create a new expression node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the operation or operator.
 * @param type - Pointer to the Type structure representing the type of the expression.
 * @return A pointer to the newly created Expr structure.
 */
struct Expr *expr_new(struct lexer_token *tok, struct Type *type);

/** ANCHOR - Structure representing a context expression in the abstract syntax tree (AST).
 * @param base - The base Expr structure.
 * @param offset - The offset within the context for this expression.
 */
struct CtxExpr {
  struct Expr base;
  int offset;
};

/** ANCHOR - Create a new context expression node in the abstract syntax tree (AST).
 * @param offset - The offset within the context for this expression.
 * @return A pointer to the newly created CtxExpr structure.
 */
struct Expr *ctx_load_expr_new(int offset);

/** ANCHOR - Structure representing a built-in function call in the abstract syntax tree (AST).
 * @param base - The base Expr structure.
 * @param name - The name of the built-in function being called.
 * @param native_id - An identifier for the native implementation of the built-in function.
 * @param argc - The number of arguments passed to the built-in function.
 * @param args - An array of pointers to Expr structures representing the arguments.
 */
struct BuiltinCall {
  struct Expr base;
  const char *name;  
  int native_id;
  int argc;
  struct Expr *args[4];
};

/** ANCHOR - Create a new built-in function call node in the abstract syntax tree (AST).
 * @param name - The name of the built-in function being called.
 * @param native_id - An identifier for the native implementation of the built-in function.
 * @param argc - The number of arguments passed to the built-in function.
 * @param args - An array of pointers to Expr structures representing the arguments.
 * @return A pointer to the newly created BuiltinCall structure.
 */
struct BuiltinCall *builtin_call_new(
  const char *name, int native_id,
  int argc, struct Expr **args
);

/** ANCHOR - Structure representing a statement in the abstract syntax tree (AST).
 * @param base - The base Node structure.
 * @param after - An integer used for control flow analysis, indicating the next statement to execute after this one.
 */
struct Stmt {
  struct Node base;
  int after;
};

extern struct Stmt *Stmt_Null;
extern struct Stmt *Stmt_Enclosing;

/** ANCHOR - Create a new statement node in the abstract syntax tree (AST).
 * @return A pointer to the newly created Stmt structure.
 */
struct Stmt *stmt_new(void);

/** ANCHOR - Structure representing a context pointer expression in the abstract syntax tree (AST).
 * @param base - The base Expr structure.
 * @param base_offset - The offset within the context for this pointer expression.
 * @param st - Pointer to the StructType structure representing the type of the structure being pointed to.
 */
struct CtxPtrExpr {
  struct Expr base;
  int base_offset;
  struct StructType *st;
};

/** ANCHOR - Create a new context pointer expression node in the abstract syntax tree (AST).
 * @param base_offset - The offset within the context for this pointer expression.
 * @param ty - Pointer to the Type structure representing the type of the structure being pointed to.
 * @return A pointer to the newly created CtxPtrExpr structure.
 */
struct CtxPtrExpr *ctx_ptr_new(int base_offset, struct Type *ty);

/** ANCHOR - Structure representing a return statement in the abstract syntax tree (AST).
 * @param base - The base Stmt structure.
 * @param expr - A pointer to the expression being returned.
 */
struct Return {
  struct Stmt base;
  struct Expr *expr;
};

/** ANCHOR - Create a new return statement node in the abstract syntax tree (AST).
 * @param expr - A pointer to the expression being returned.
 * @return A pointer to the newly created Return structure.
 */
struct Return *return_new(struct Expr *expr);

/** ANCHOR - Structure representing a logical operation in the abstract syntax tree (AST).
 * @param base - The base Expr structure.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 */
struct Op {
  struct Expr base;
};

/** ANCHOR - Create a new operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the operation or operator.
 * @param type - Pointer to the Type structure representing the type of the expression.
 * @return A pointer to the newly created Op structure.
 */
struct Op *op_new(struct lexer_token *tok, struct Type *type);

/** ANCHOR - Structure representing a logical operation in the abstract syntax tree (AST).
 * @param base - The base Expr structure.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 * @param temp_no - Temporary variable number for code generation purposes.
 */
struct Logical {
  struct Expr base;
  struct Expr *e1;
  struct Expr *e2;
  int temp_no;
};

/** ANCHOR - Create a new logical operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the logical operator.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 * @return A pointer to the newly created Logical structure.
 */
struct Logical *logical_new(struct lexer_token *tok, struct Expr *e1, struct Expr *e2);

/** ANCHOR - Structure representing an access operation (e.g., array access) in the abstract syntax tree (AST).
 * @param base - The base Op structure.
 * @param array - A pointer to the expression representing the array being accessed.
 * @param index - A pointer to the expression representing the index of the access.
 * @param slot - The slot number for code generation purposes.
 * @param width - The width of the accessed element for code generation purposes.
 */
struct Access {
  struct Op  base;
  struct Expr *array;
  struct Expr *index;
  int slot;
  int width;
};

/** ANCHOR - Create a new access operation node in the abstract syntax tree (AST).
 * @param array - A pointer to the expression representing the array being accessed.
 * @param index - A pointer to the expression representing the index of the access.
 * @param type - Pointer to the Type structure representing the type of the accessed element.
 * @return A pointer to the newly created Access structure.
 */
struct Access *access_new(struct Expr *array, struct Expr *index, struct Type *type);

/** ANCHOR - Structure representing a logical AND operation in the abstract syntax tree (AST).
 * @param base - The base Op structure.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 */
struct And {
  struct Logical base;
};

/** ANCHOR - Create a new logical AND operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the logical AND operator.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 * @return A pointer to the newly created And structure.
 */
struct And *and_new(struct lexer_token *tok, struct Expr *e1, struct Expr *e2);

/** ANCHOR - Structure representing an arithmetic operation in the abstract syntax tree (AST).
 * @param base - The base Op structure.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 */
struct Arith {
  struct Op  base;
  struct Expr *e1;
  struct Expr *e2;
};

/** ANCHOR - Create a new arithmetic operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the arithmetic operator.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 * @return A pointer to the newly created Arith structure.
 */
struct Arith *arith_new(struct lexer_token *tok, struct Expr *e1, struct Expr *e2);

/** ANCHOR - Structure representing a logical bitwise AND operation in the abstract syntax tree (AST).
 * @param base - The base Op structure.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 */
struct BitAnd {
  struct Op base;
  struct Expr *e1;
  struct Expr *e2;
};

/** ANCHOR - Create a new logical bitwise AND operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the logical bitwise AND operator.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 * @return A pointer to the newly created BitAnd structure.
 */
struct BitAnd *bitand_new(struct lexer_token *tok, struct Expr *e1, struct Expr *e2);

/** ANCHOR - Structure representing a logical bitwise OR operation in the abstract syntax tree (AST).
 * @param base - The base Op structure.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 */
struct BitOr {
  struct Op base;
  struct Expr *e1;
  struct Expr *e2;
};

/** ANCHOR - Create a new logical bitwise OR operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the logical bitwise OR operator.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 * @return A pointer to the newly created BitOr structure.
 */
struct BitOr *bitor_new(struct lexer_token *tok, struct Expr *e1, struct Expr *e2);

/** ANCHOR - Structure representing a constant operation in the abstract syntax tree (AST).
 * @param base - The base Expr structure.
 * @param int_val - The integer value of the constant.
 */
struct Constant {
  struct Expr base;
  int int_val;
};

/** ANCHOR - Create a new constant operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the constant.
 * @param type - Pointer to the Type structure representing the type of the constant.
 * @return A pointer to the newly created Constant structure.
 */
struct Constant *constant_new(struct lexer_token *tok, struct Type *type);

/** ANCHOR - Create a new integer constant operation node in the abstract syntax tree (AST).
 * @param value - The integer value of the constant.
 * @return A pointer to the newly created Constant structure representing the integer constant.
 */
struct Constant *constant_int(int value);

extern struct Constant *Constant_true;
extern struct Constant *Constant_false;

/** ANCHOR - Structure representing an ELSE operation in the abstract syntax tree (AST).
 * @param base - The base Stmt structure.
 * @param expr - A pointer to the expression being evaluated in the ELSE statement.
 * @param stmt1 - A pointer to the first statement to execute if the expression evaluates to true.
 * @param stmt2 - A pointer to the second statement to execute if the expression evaluates to false.
 */
struct Else {
  struct Stmt base;
  struct Expr *expr;
  struct Stmt *stmt1;
  struct Stmt *stmt2;
};

/** ANCHOR - Create a new ELSE operation node in the abstract syntax tree (AST).
 * @param expr - A pointer to the expression being evaluated in the ELSE statement.
 * @param stmt1 - A pointer to the first statement to execute if the expression evaluates to true.
 * @param stmt2 - A pointer to the second statement to execute if the expression evaluates to false.
 * @return A pointer to the newly created Else structure.
 */
struct Else *else_new(struct Expr *expr, struct Stmt *stmt1, struct Stmt *stmt2);

/** ANCHOR - Structure representing an identifier in the abstract syntax tree (AST).
 * @param base - The base Expr structure.
 * @param offset - The offset of the identifier in memory.
 * @param base_offset - The base offset of the identifier in memory.
 * @param st - Pointer to the StructType structure representing the type of the structure being accessed.
 * @param is_ctx_ptr - A flag indicating whether the identifier is a context pointer.
 */
struct Id {
  struct Expr base;
  int     offset;
  int     base_offset;
  struct StructType *st;
  int is_ctx_ptr;
};

/** ANCHOR - Create a new identifier node in the abstract syntax tree (AST).
 * @param word - Pointer to the lexer token representing the identifier.
 * @param type - Pointer to the Type structure representing the type of the identifier.
 * @param offset - The offset of the identifier in memory.
 * @return A pointer to the newly created Id structure.
 */
struct Id *id_new(struct lexer_token *word, struct Type *type, int offset);

/** ANCHOR - Create a new identifier node in the abstract syntax tree (AST) from a name.
 * @param name - The name of the identifier.
 * @param ty - Pointer to the Type structure representing the type of the identifier.
 * @param offset - The offset of the identifier in memory.
 * @return A pointer to the newly created Id structure.
 */
struct Id *id_new_from_name(const char *name, struct Type *ty, int offset);

/** ANCHOR - Structure representing an IF operation in the abstract syntax tree (AST).
 * @param base - The base Stmt structure.
 * @param expr - A pointer to the expression being evaluated in the IF statement.
 * @param stmt - A pointer to the statement to execute if the expression evaluates to true.
 */
struct If {
  struct Stmt base;
  struct Expr *expr;
  struct Stmt *stmt;
};

/** ANCHOR - Create a new IF operation node in the abstract syntax tree (AST).
 * @param expr - A pointer to the expression being evaluated in the IF statement.
 * @param stmt - A pointer to the statement to execute if the expression evaluates to true.
 * @return A pointer to the newly created If structure.
 */
struct If *if_new(struct Expr *expr, struct Stmt *stmt);

/** ANCHOR - Structure representing a NOT operation in the abstract syntax tree (AST).
 * @param base - The base Logical structure.
 */
struct Not {
  struct Logical base;
};

/** ANCHOR - Create a new NOT operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the NOT operator.
 * @param x2 - A pointer to the expression being negated.
 * @return A pointer to the newly created Not structure.
 */
struct Not *not_new(struct lexer_token *tok, struct Expr *x2);

/** ANCHOR - Structure representing an OR operation in the abstract syntax tree (AST).
 * @param base - The base Logical structure.
 */
struct Or {
  struct Logical base;
};

/** ANCHOR - Create a new OR operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the OR operator.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 * @return A pointer to the newly created Or structure.
 */
struct Or *or_new(struct lexer_token *tok, struct Expr *x1, struct Expr *x2);

/** ANCHOR - Structure representing a relational operation in the abstract syntax tree (AST).
 * @param AST_LT - Less than operator.
 * @param AST_LE - Less than or equal to operator.
 * @param AST_GT - Greater than operator.
 * @param AST_GE - Greater than or equal to operator.
 * @param AST_EQ - Equal to operator.
 * @param AST_NE - Not equal to operator.
 */
enum AST_RelOp {
  AST_LT,
  AST_LE,
  AST_GT,
  AST_GE,
  AST_EQ,
  AST_NE,
};

/** ANCHOR - Structure representing a relational operation in the abstract syntax tree (AST).
 * @param base - The base Logical structure.
 * @param relop - The specific relational operator being used, as defined by the AST_RelOp enum.
 */
struct Rel {
  struct Logical base;
  enum AST_RelOp relop;
};

/** ANCHOR - Create a new relational operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the relational operator.
 * @param e1 - A pointer to the first operand expression.
 * @param e2 - A pointer to the second operand expression.
 * @return A pointer to the newly created Rel structure.
 */
struct Rel *rel_new(struct lexer_token *tok, struct Expr *x1, struct Expr *x2);

/** ANCHOR - Structure representing a string literal in the abstract syntax tree (AST).
 * @param base - The base Expr structure.
 * @param str_id - An identifier for the string literal, used for interning and memory management.
 */
struct StringLiteral {
  struct Expr base;
  int str_id;
};

/** ANCHOR - Create a new string literal node in the abstract syntax tree (AST).
 * @param s - The string literal to be represented.
 * @return A pointer to the newly created StringLiteral structure.
 */
struct Expr *string_literal_new(const char *s);

/** ANCHOR - Structure representing a sequence of statements in the abstract syntax tree (AST).
 * @param base - The base Stmt structure.
 * @param s1 - A pointer to the first statement in the sequence.
 * @param s2 - A pointer to the second statement in the sequence.
 */
struct Seq {
  struct Stmt base;
  struct Stmt *s1;
  struct Stmt *s2;
};

/** ANCHOR - Create a new sequence of statements node in the abstract syntax tree (AST).
 * @param s1 - A pointer to the first statement in the sequence.
 * @param s2 - A pointer to the second statement in the sequence.
 * @return A pointer to the newly created Seq structure.
 */

struct Seq *seq_new(struct Stmt *s1, struct Stmt *s2);

/** ANCHOR - Structure representing a set statement in the abstract syntax tree (AST).
 * @param base - The base Stmt structure.
 * @param id - A pointer to the identifier being assigned to.
 * @param expr - A pointer to the expression being assigned.
 */
struct Set {
  struct Stmt base;
  struct Id   *id;
  struct Expr *expr;
};

/** ANCHOR - Create a new set statement node in the abstract syntax tree (AST).
 * @param id - A pointer to the identifier being assigned to.
 * @param expr - A pointer to the expression being assigned.
 * @return A pointer to the newly created Set structure.
 */
struct Set *set_new(struct Id *id, struct Expr *expr);

/** ANCHOR - Structure representing a set element statement in the abstract syntax tree (AST).
 * @param base - The base Stmt structure.
 * @param array - A pointer to the identifier representing the array being assigned to.
 * @param index - A pointer to the expression representing the index of the assignment.
 * @param expr - A pointer to the expression being assigned.
 * @param slot - The slot number for code generation purposes.
 * @param width - The width of the assigned element for code generation purposes.
 */
struct SetElem {
  struct Stmt base;
  struct Id   *array;
  struct Expr *index;
  struct Expr *expr;
  int slot;
  int width;
};

/** ANCHOR - Create a new set element statement node in the abstract syntax tree (AST).
 * @param x - A pointer to the Access structure representing the array access.
 * @param y - A pointer to the expression being assigned.
 * @return A pointer to the newly created SetElem structure.
 */
struct SetElem *setelem_new(struct Access *x, struct Expr *y);

/** ANCHOR - Structure representing a unary operation in the abstract syntax tree (AST).
 * @param base - The base Op structure.
 * @param expr - A pointer to the expression being operated on.
 */
struct Unary {
  struct Op  base;
  struct Expr *expr;
};

/** ANCHOR - Create a new unary operation node in the abstract syntax tree (AST).
 * @param tok - Pointer to the lexer token representing the unary operator.
 * @param expr - A pointer to the expression being operated on.
 * @return A pointer to the newly created Unary structure.
 */
struct Unary *unary_new(struct lexer_token *tok, struct Expr *expr);

extern struct Type *Type_Int;
extern struct Type *Type_Bool;

#endif
