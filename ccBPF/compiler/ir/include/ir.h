#ifndef IR_H
#define IR_H

#include <stdarg.h>

/** ANCHOR - Intermediate Representation (IR) for the compiler.
 * @note structure defines the operations and operands used in the IR.
 * It includes various operations such as arithmetic, logical, control flow,
 * and memory access operations.
 * @param IR_NOP - No operation.
 * @param IR_MOVE - Move operation.
 * @param IR_ADD - Addition operation.
 * @param IR_SUB - Subtraction operation.
 * @param IR_MUL - Multiplication operation.
 * @param IR_DIV - Division operation.
 * @param IR_MOD - Modulus operation.
 * @param IR_AND - Bitwise AND operation.
 * @param IR_OR - Bitwise OR operation.
 * @param IR_RET - Return operation.
 * @param IR_LOAD_CTX - Load context operation.
 * @param IR_LOAD - Load from memory operation.
 * @param IR_RELOP - Relational operation.
 * @param IR_NEG - Negation operation.
 * @param IR_NOT - Logical NOT operation.
 * @param IR_STORE - Store to memory operation.
 * @param IR_IF_FALSE - Conditional branch operation.
 * @param IR_GOTO - Unconditional branch operation.
 * @param IR_LABEL - Label operation.
 * @param IR_NATIVE_CALL - Native function call operation.
 */
enum IR_Op {
  IR_NOP = 0,
  IR_MOVE,
  IR_ADD,
  IR_SUB,
  IR_MUL,
  IR_DIV,
  IR_MOD,
  IR_AND,
  IR_OR,
  IR_RET,
  IR_LOAD_CTX,  
  IR_LOAD,
  IR_RELOP, 
  IR_NEG, 
  IR_NOT, 
  IR_STORE,
  IR_IF_FALSE,
  IR_GOTO,
  IR_LABEL,
  IR_NATIVE_CALL,
};

/** ANCHOR - Relational operations for the IR.
 * @param IR_GT - Greater than operation.
 * @param IR_GE - Greater than or equal to operation.
 * @param IR_EQ - Equal to operation.
 * @param IR_NE - Not equal to operation.
 */
enum IR_RelOp {
  IR_GT,  
  IR_GE, 
  IR_EQ,
  IR_NE,  
};

/** ANCHOR - Structure representing an IR instruction.
 * @param op - The operation code of the instruction.
 * @param dst - The destination register or temporary variable.
 * @param src1 - The first source register or temporary variable.
 * @param src2 - The second source register or temporary variable.
 * @param array_base - The base index for array access in memory.
 * @param array_index - The index for array access in memory.
 * @param array_width - The width of the array element being accessed.
 * @param relop - The relational operation for conditional branches.
 * @param label - The label associated with the instruction (for branches).
 * @param native_id - The identifier for native function calls.
 * @param arg_width - The width of the arguments for native calls.
 * @param argc - The count of arguments for native calls.
 * @param args - An array of argument temporary numbers for native calls.
 * @param next - Pointer to the next IR instruction in the linked list.
 */
struct IR {
  enum IR_Op op;
  int dst;   
  int src1;   
  int src2;  
  int array_base;   
  int array_index; 
  int array_width;  
  enum IR_RelOp relop;
  int label;
  int native_id;
  int arg_width;
  int argc;  //arg count 
  int args[4]; //arg temp_no 
  struct IR *next;
};

/** ANCHOR - Structure representing a collection of IR instructions.
 * @param label_count - The count of labels used in the IR.
 * @param ir_head - Pointer to the head of the linked list of IR instructions.
 */
struct ir_mes {
  int label_count;
  struct IR *ir_head;
};

//ANCHOR - Initialize the IR system.
void ir_init(void);

/** ANCHOR - Get the current IR message structure.
 * @param im - Pointer to the IR message structure to be filled with current IR data.
 */
void ir_mes_get(struct ir_mes *im);

/** ANCHOR - Emit an IR instruction.
 * @param ir - The IR instruction to be emitted.
 */
void ir_emit(struct IR ir);

/** ANCHOR - Parse and emit IR instructions based on a formatted string.
 * @param fmt - The format string specifying the IR instruction.
 * @param ap - The variable argument list containing the operands for the instruction.
 */
void ir_parse_and_emit(const char *fmt, va_list ap);

#endif
