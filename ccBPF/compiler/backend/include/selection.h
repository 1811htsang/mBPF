#ifndef SELECTION_H
#define SELECTION_H

#include "bpf_builder.h" //NOTE - Include bpf_builder.h for the definition of bpf_builder and related functions.
#include "layout.h" //NOTE - Include layout.h for the definition of backend_layout.

#include "ir.h" //NOTE - Include ir.h for the definition of the IR structure and related enums.

/** ANCHOR - Lower an IR instruction representing a move operation into BPF instructions.
 * @param l - The backend layout.
 * @param b - The BPF builder.
 * @param ir - The IR instruction.
 */
void lower_move(
  const struct backend_layout *l,
  struct bpf_builder *b, struct IR *ir
);

/** ANCHOR - Lower an IR instruction representing a binary operation into BPF instructions.
 * @param l - The backend layout.
 * @param b - The BPF builder.
 * @param ir - The IR instruction.
 */
void lower_binop(
  const struct backend_layout *l,
  struct bpf_builder *b, struct IR *ir
);

/** ANCHOR - Lower an IR instruction representing a load operation into BPF instructions.
 * @param l - The backend layout.
 * @param b - The BPF builder.
 * @param ir - The IR instruction.
 */
void lower_load(
  const struct backend_layout *l,
  struct bpf_builder *b, struct IR *ir
);

/** ANCHOR - Lower an IR instruction representing a store operation into BPF instructions.
 * @param l - The backend layout.
 * @param b - The BPF builder.
 * @param ir - The IR instruction.
 */        
void lower_store(
  const struct backend_layout *l,
  struct bpf_builder *b, struct IR *ir
);

#endif
