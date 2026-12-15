#ifndef CONTROLFLOW_H
#define CONTROLFLOW_H

#include "bpf_builder.h" //NOTE - Include bpf_builder.h for the definition of bpf_builder and related functions.
#include "layout.h" //NOTE - Include layout.h for the definition of backend_layout.

/** ANCHOR - Structure to represent a pending jump instruction.
 * @param insn - The index of the instruction in the instruction array.
 * @param label - The label associated with the jump instruction.
 * @param is_cond - Flag indicating if the jump is conditional (1) or unconditional (0).
 * @param true_branch - Flag indicating if the jump is for the true branch (1) or false branch (0).
 */
struct pending {
  int insn;
  int label;
  int is_cond;
  int true_branch;
};

//ANCHOR - Maximum number of pending jumps that can be tracked.
#define MAX_PENDING_JUMPS  128

/** ANCHOR - Lower an IR instruction representing a conditional jump (if false) into BPF instructions.
 * @param l - The backend layout.
 * @param b - The BPF builder.
 * @param ir - The IR instruction.
 * @param pj - Pointer to the array of pending jumps.
 * @param pj_count - Pointer to the count of pending jumps.
 */
void lower_if_false(
  const struct backend_layout *l, struct bpf_builder *b,
  struct IR *ir, struct pending **pj, int *pj_count
);

/** ANCHOR - Lower an IR instruction representing an unconditional jump (goto) into BPF instructions.
 * @param b - The BPF builder.
 * @param ir - The IR instruction.
 * @param pj - Pointer to the array of pending jumps.
 * @param pj_count - Pointer to the count of pending jumps.
 */
void lower_goto(
  struct bpf_builder *b, struct IR *ir,
  struct pending **pj, int *pj_count
);

/** ANCHOR - Lower an IR instruction representing a label into BPF instructions.
 * @param label_pc - Array mapping labels to their corresponding program counters.
 * @param b - The BPF builder.
 * @param ir - The IR instruction.
 */
void lower_label(int *label_pc, struct bpf_builder *b, struct IR *ir);

/** ANCHOR - Patch the pending jumps in the BPF instruction array based on the resolved label program counters.
 * @param b - The BPF builder.
 * @param pj - Array of pending jumps.
 * @param pj_count - Count of pending jumps.
 * @param label_pc - Array mapping labels to their corresponding program counters.
 */
void patch_jumps(
  struct bpf_builder *b, struct pending *pj, 
  int pj_count, int *label_pc
);

#endif
