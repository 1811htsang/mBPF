#ifndef LAYOUT_H
#define LAYOUT_H

/** ANCHOR - Structure to represent the layout of the backend.
 * @param temp_base - The base index for temporary registers.
 * @param temp_count - The number of temporary registers available.
 * @param mem_a - The index for the accumulator register (A).
 * @param mem_b - The index for the index register (X).
 * @param mem_c - The index for a temporary register (C).
 * @param mem_arr_base - An array of indices representing the base addresses of arrays in memory.
 */
struct backend_layout {
  int temp_base;
  int temp_count;
  int mem_a;
  int mem_b;
  int mem_c;
  int mem_arr_base[4];
};

/** ANCHOR - Get the default backend layout for BPF.
 * @return A backend_layout structure initialized with default values.
 */
struct backend_layout default_bpf_layout(void);

/** ANCHOR - Get the index of a temporary register based on its offset.
 * @param l - The backend layout.
 * @param t - The offset of the temporary register.
 * @return The index of the temporary register in the backend layout.
 */
int temp_slot(const struct backend_layout *l, int t);

/** ANCHOR - Get the index of a memory register based on its type.
 * @param l - The backend layout.
 * @param mem_type - The type of memory register (e.g., MEM_A, MEM_B, MEM_C).
 * @return The index of the memory register in the backend layout.
 */
int map_array_base(const struct backend_layout *l, int base);

#endif
