#ifndef SYMBOLS_H
#define SYMBOLS_H

#include "hashmap.h"

//ANCHOR - Forward declaration of the Id structure to avoid circular dependencies.
struct Id;

/** ANCHOR - Enumeration of type tags representing different data types.
 * @param TYPE_INT - Represents the integer type.
 * @param TYPE_CHAR - Represents the character type.
 * @param TYPE_SHORT - Represents the short integer type.
 * @param TYPE_BOOL - Represents the boolean type.
 * @param TYPE_ARRAY - Represents an array type.
 * @param TYPE_FUNC - Represents a function type.
 * @param TYPE_PTR - Represents a pointer type.
 * @param TYPE_STRUCT - Represents a structure type.
 * @param TYPE_ENUM - Represents an enumeration type.
 */
enum type_tag {
  TYPE_INT,
  TYPE_CHAR,
  TYPE_SHORT,
  TYPE_BOOL,
  TYPE_ARRAY,
  TYPE_FUNC,
  TYPE_PTR,
  TYPE_STRUCT,
  TYPE_ENUM
};

/** ANCHOR - Structure representing a type in the compiler's type system.
 * @param tag - The tag indicating the specific type (from enum type_tag).
 * @param width - The width (in bytes) of the type.
 */
struct Type {
  enum type_tag tag;
  int width;
};

/** ANCHOR - Structure representing an array type in the compiler's type system.
 * @param base - The base Type structure.
 * @param of - Pointer to the Type structure representing the element type of the array.
 * @param size - The number of elements in the array.
 */
struct Array {
  struct Type base;
  struct Type *of;
  int size;
};

/** ANCHOR - Structure representing a function type in the compiler's type system.
 * @param base - The base Type structure.
 * @param ret - Pointer to the Type structure representing the return type of the function.
 * @param params - An array of pointers to Type structures representing the parameter types of the function.
 * @param param_count - The number of parameters in the function.
 */
struct FuncType {
  struct Type base;
  struct Type *ret;
  struct Type **params;
  int param_count;
};

/** ANCHOR - Structure representing a pointer type in the compiler's type system.
 * @param base - The base Type structure.
 * @param to - Pointer to the Type structure representing the type being pointed to.
 */
struct PtrType {
  struct Type base;
  struct Type *to;
};

/** ANCHOR - Structure representing a structure type in the compiler's type system.
 * @param base - The base Type structure.
 * @param fields - A hashmap containing the fields of the structure, where keys are field names and values are StructFieldInfo structures.
 */
struct StructType {
  struct Type base;
  struct hashmap fields;
};

/** ANCHOR - Structure representing information about a field in a structure type.
 * @param offset - The offset of the field within the structure.
 * @param type - Pointer to the Type structure representing the type of the field.
 */
struct StructFieldInfo {
  int offset;     
  struct Type *type; 
};

/** ANCHOR - Structure representing an enumeration type in the compiler's type system.
 * @param base - The base Type structure.
 * @param values - A hashmap containing the enumeration values, where keys are value names and values are their corresponding integer values.
 */
struct EnumType {
  struct Type base;
  struct hashmap values;
};

/** ANCHOR - Enumeration of symbol kinds representing different types of symbols in the compiler's symbol table.
 * @param SYM_VAR - Represents a variable symbol.
 * @param SYM_FUNC - Represents a function symbol.
 * @param SYM_TYPE - Represents a type symbol.
 * @param SYM_PARAM - Represents a parameter symbol.
 * @param SYM_FIELD - Represents a field symbol (for structures).
 * @param SYM_ENUM_CONST - Represents an enumeration constant symbol.
 */
enum symbol_kind {
  SYM_VAR,
  SYM_FUNC,
  SYM_TYPE,
  SYM_PARAM,
  SYM_FIELD,
  SYM_ENUM_CONST
};

/** ANCHOR - Structure representing an environment (scope) in the compiler's symbol table.
 * @param vars - A hashmap containing variable symbols, where keys are variable names and values are pointers to Id structures.
 * @param types - A hashmap containing type symbols, where keys are type names and values are pointers to Type structures.
 * @param prev - Pointer to the previous (enclosing) environment.
 * @param level - The nesting level of the environment (0 for global scope).
 */
struct Env {
  struct hashmap vars;
  struct hashmap types;
  struct Env *prev;
  int level;
};

/** ANCHOR - Create a new type with the specified tag and width.
 * @param tag - The tag indicating the specific type (from enum type_tag).
 * @param width - The width (in bytes) of the type.
 * @return A pointer to the newly created Type structure.
 */
struct Type *type_new(enum type_tag tag, int width);

/** ANCHOR - Create a new array type with the specified element type and size.
 * @param of - Pointer to the Type structure representing the element type of the array.
 * @param size - The number of elements in the array.
 * @return A pointer to the newly created Array structure.
 */
struct Array *array_new(struct Type *of, int size);

/** ANCHOR - Create a new function type with the specified return type and parameters.
 * @param ret - Pointer to the Type structure representing the return type of the function.
 * @param params - An array of pointers to Type structures representing the parameter types of the function.
 * @param count - The number of parameters in the function.
 * @return A pointer to the newly created FuncType structure.
 */
struct FuncType *func_new(struct Type *ret, struct Type **params, int count);

/** ANCHOR - Create a new pointer type pointing to the specified type.
 * @param to - Pointer to the Type structure representing the type being pointed to.
 * @return A pointer to the newly created PtrType structure.
 */
struct PtrType *ptr_new(struct Type *to);

/** ANCHOR - Create a new structure type.
 * @return A pointer to the newly created StructType structure.
 */
struct StructType *struct_new(void);

/** ANCHOR - Create a new enumeration type.
 * @return A pointer to the newly created EnumType structure.
 */
struct EnumType *enum_new(void);

/** ANCHOR - Create a new environment (scope) with an optional previous environment.
 * @param prev - Pointer to the previous (enclosing) environment, or NULL for global scope.
 * @return A pointer to the newly created Env structure.
 */
struct Env *env_new(struct Env *prev);

/** ANCHOR - Add a variable symbol to the specified environment.
 * @param env - Pointer to the Env structure representing the environment.
 * @param name - The name of the variable.
 * @param id - Pointer to the Id structure representing the variable symbol.
 */
void env_put_var(struct Env *env, const char *name, struct Id *id);

/** ANCHOR - Add a type symbol to the specified environment.
 * @param env - Pointer to the Env structure representing the environment.
 * @param name - The name of the type.
 * @param type - Pointer to the Type structure representing the type symbol.
 */
void env_put_type(struct Env *env, const char *name, struct Type *type);

/** ANCHOR - Retrieve a variable symbol from the specified environment.
 * @param env - Pointer to the Env structure representing the environment.
 * @param name - The name of the variable to retrieve.
 * @return A pointer to the Id structure representing the variable symbol, or NULL if not found.
 */
struct Id *env_get_var(struct Env *env, const char *name);

/** ANCHOR - Retrieve a type symbol from the specified environment.
 * @param env - Pointer to the Env structure representing the environment.
 * @param name - The name of the type to retrieve.
 * @return A pointer to the Type structure representing the type symbol, or NULL if not found.
 */
struct Type *env_get_type(struct Env *env, const char *name);

/** ANCHOR - Compare two types for equality.
 * @param a - Pointer to the first Type structure.
 * @param b - Pointer to the second Type structure.
 * @return 1 if the types are equal, 0 otherwise.
 */
int type_equal(struct Type *a, struct Type *b);

/** ANCHOR - Destroy all tracked hashmaps and free associated resources.
 * This function should be called when the compiler is done using the symbol table to prevent memory leaks.
 */
void symbol_destroy(void);

#endif
