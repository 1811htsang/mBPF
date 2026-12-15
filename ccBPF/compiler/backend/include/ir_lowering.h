#ifndef IR_LOWERING_H
#define IR_LOWERING_H

#include "cbpf.h"
#include "bpf_builder.h" //NOTE - Include bpf_builder.h for the definition of bpf_builder and related functions.

#include "ir.h" //NOTE - Include ir.h for the definition of the IR structure and related enums.

//SECTION - Memory layout for IR lowering

#define MEM_A    0    //NOTE - MEM_A represents the accumulator register in the BPF virtual machine.
#define MEM_B    1    //NOTE - MEM_B represents the index register in the BPF virtual machine.
#define MEM_C    2    //NOTE - MEM_C represents a temporary register in the BPF virtual machine.
#define MEM_ARR0   3  //NOTE - MEM_ARR0 represents the base address of an array in the BPF virtual machine.
#define MEM_ARR1   4  //NOTE - MEM_ARR1 represents the index of an array in the BPF virtual machine.
#define MEM_ARR2   5  //NOTE - MEM_ARR2 represents the width of an array in the BPF virtual machine.
#define MEM_ARR3   6  //NOTE - MEM_ARR3 represents an additional temporary register for array operations in the BPF virtual machine.

//!SECTION

/** ANCHOR - Lower the IR program into BPF instructions.
 * @param head - Pointer to the head of the IR linked list.
 * @param label_count - The number of labels in the IR program.
 * @param b - Pointer to the BPF builder where the generated instructions will be stored.
 */
void ir_lower_program(struct IR *head, int label_count, struct bpf_builder *b);

//ANCHOR - Free the resources allocated for IR lowering.
void ir_free();

#endif