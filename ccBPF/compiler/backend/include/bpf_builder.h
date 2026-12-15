#ifndef BPF_BUILDER_H
#define BPF_BUILDER_H

#include <stddef.h>

#include "cbpf.h"
#include "bpf_format.h"

#include "mg_alloc.h"

// ANCHOR - Region declarations for memory management

extern mg_region_handle backend_region;
extern mg_region_handle string_region;
extern mg_region_handle pack_region;

/** ANCHOR - BPF builder structure
 * @param insns - Pointer to the array of BPF instructions.
 * @param count - The number of instructions currently in the builder.
 * @param capacity - The maximum number of instructions the builder can hold before needing to grow.
 */
struct bpf_builder {
  struct bpf_insn *insns;
  int count;
  int capacity;
};
  
/** ANCHOR - Initialize the BPF builder.
 * @param b - Pointer to the BPF builder.
 * @param cap - Initial capacity of the builder.
 */
void bpf_builder_init(struct bpf_builder *b, uint32_t cap);

/** ANCHOR - Free the resources associated with the BPF builder.
 * @param b - Pointer to the BPF builder.
 */
void bpf_builder_free(struct bpf_builder *b);

/** ANCHOR - Reset the BPF builder, clearing all instructions.
 * @param b - Pointer to the BPF builder.
 */
void bpf_builder_reset(struct bpf_builder *b);

/** ANCHOR - Pack the BPF instructions into a memory buffer.
 * @param insns - Pointer to the array of BPF instructions.
 * @param cap - Capacity of the instruction array.
 * @param insn_count - Number of instructions to pack.
 * @param out_len - Pointer to store the length of the output buffer.
 * @return Pointer to the packed memory buffer, or NULL on failure.
 */
uint8_t *ccbpf_pack_memory(
  struct bpf_insn *insns, size_t cap,
  size_t insn_count, size_t *out_len
);

/** ANCHOR - Emit a BPF instruction into the builder.
 * @param b - Pointer to the BPF builder.
 * @param insn - The BPF instruction to emit.
 * @return 0 on success, -1 on failure.
 */
int bpf_builder_emit(struct bpf_builder *b, struct bpf_insn insn);

/** ANCHOR - Get the current count of instructions in the builder.
 * @param b - Pointer to the BPF builder.
 * @return The number of instructions currently in the builder.
 */
struct bpf_insn *bpf_builder_data(struct bpf_builder *b);

/** ANCHOR - Get the current count of instructions in the builder.
 * @param b - Pointer to the BPF builder.
 * @return The number of instructions currently in the builder.
 */
int bpf_builder_count(struct bpf_builder *b);

#endif
