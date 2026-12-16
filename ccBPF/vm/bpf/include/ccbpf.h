#ifndef CCBPF_H
#define CCBPF_H

#include <stdint.h>

#include "cbpf.h"

#include "hashmap.h"

extern struct hashmap native_table;

/** ANCHOR - Structure representing a native function entry in the ccBPF system.
 * @param p - Pointer to the ccBPF program context.
 * @param a0 - The first argument to the native function.
 * @param a1 - The second argument to the native function.
 * @param a2 - The third argument to the native function.
 * @param a3 - The fourth argument to the native function.
 */
typedef uint32_t (*native_fn_t)(
  struct ccbpf_program *p,
  uint32_t a0, uint32_t a1,
  uint32_t a2, uint32_t a3
);

/** ANCHOR - Structure representing a native entry in the ccBPF system.
 * @param func_id - The unique identifier for the native function.
 * @param argc - The number of arguments the native function takes.
 * @param fn - A pointer to the native function implementation.
 */
struct native_entry {
  int func_id;
  int argc;
  native_fn_t fn;
};

//ANCHOR - Initialize the ccBPF system, setting up necessary data structures and state.
void ccbpf_system_init(void);

/** ANCHOR - Register a hook with the ccBPF system.
 * @param name - The name of the hook to register.
 */
void hook_register(const char *name);

/** ANCHOR - Register a native function with the ccBPF system.
 * @param func_id - The unique identifier for the native function.
 * @param argc - The number of arguments the native function takes.
 * @param fn - A pointer to the native function implementation.
 */
void native_register(int func_id, int argc, native_fn_t fn);

/** ANCHOR - Run a ccBPF program on a given frame of data.
 * @param p - Pointer to the ccBPF program to run.
 * @param frame - Pointer to the data frame to process.
 * @param frame_size - The size of the data frame in bytes.
 * @return The result of executing the ccBPF program on the data frame.
 */
uint32_t ccbpf_run_frame(
  struct ccbpf_program *p,
  void *frame, size_t frame_size
);

/** ANCHOR - Load a ccBPF program from a file.
 * @param path - The file path to the ccBPF program.
 * @return A pointer to the loaded ccBPF program, or NULL on failure.
 */
struct ccbpf_program *ccbpf_load(const char *path);

/** ANCHOR - Load a ccBPF program from memory.
 * @param image - Pointer to the memory containing the ccBPF program.
 * @param len - The length of the memory image in bytes.
 * @return A pointer to the loaded ccBPF program, or NULL on failure.
 */
int hook_attach(const char *hook_name, uint8_t *image, size_t len);

/** ANCHOR - Detach a hook from the ccBPF system.
 * @param hook_name - The name of the hook to detach.
 * @return 0 on success, or -1 if the hook was not found.
 */
int hook_detach(const char *hook_name);

/** ANCHOR - Run a hook with the ccBPF system.
 * @param hook_name - The name of the hook to run.
 * @param frame - Pointer to the data frame to process.
 * @param frame_size - The size of the data frame in bytes.
 * @return The result of executing the hook on the data frame.
 */
uint32_t hook_run(const char *hook_name, uint8_t *frame, size_t frame_size);

/** ANCHOR - Load a ccBPF program from memory.
 * @param image - Pointer to the memory containing the ccBPF program.
 * @param len - The length of the memory image in bytes.
 * @return A pointer to the loaded ccBPF program, or NULL on failure.
 */
struct ccbpf_program *ccbpf_load_from_memory(const uint8_t *image, size_t len);

/** ANCHOR - Unload a ccBPF program, freeing associated resources.
 * @param p - Pointer to the ccBPF program to unload.
 */
void ccbpf_unload(struct ccbpf_program *p);

/** ANCHOR - Run a ccBPF program.
 * @param p - Pointer to the ccBPF program to run.
 * @return The result of executing the ccBPF program.
 */
uint32_t ccbpf_run(struct ccbpf_program *p);

#endif
