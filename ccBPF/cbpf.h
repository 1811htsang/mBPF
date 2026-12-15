/*
 * Copyright (c) 1990, 1991, 1993
 * The Regents of the University of California.  All rights reserved.
 *
 * This code is derived from the Stanford/CMU enet packet filter, (net/enet.c) distributed as part of 4.3BSD, and code contributed to Berkeley by Steven McCanne and Van Jacobson both of Lawrence Berkeley Laboratory.
 *
 * Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software must display the following acknowledgement:
 *	This product includes software developed by the University of California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors may be used to endorse or promote products derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * @(#)bpf.h	8.1 (Berkeley) 6/10/93
 *
 * @(#) $Header: bpf.h,v 1.24 91/10/27 21:22:32 mccanne Exp $ (LBL)
 */
#ifndef CBPF_H
#define CBPF_H

#include <stdint.h>
#include <stdio.h>

//SECTION The instruction encondings.

//SECTION - instruction classes

#define   BPF_CLASS(code) ((code) & 0x07) //NOTE - The instruction class is determined by the low 3 bits of the code.
#define		BPF_LD		0x00                  //NOTE - Load instructions load data from the packet or memory into the accumulator (A) or index register (X).
#define		BPF_LDX		0x01                  //NOTE - Load instructions load data from the packet or memory into the accumulator (A) or index register (X).
#define		BPF_ST		0x02                  //NOTE - Store instructions store data from the accumulator (A) or index register (X) into memory.
#define		BPF_STX		0x03                  //NOTE - Store instructions store data from the accumulator (A) or index register (X) into memory.
#define		BPF_ALU		0x04                  //NOTE - ALU instructions perform arithmetic and logical operations on the accumulator (A) or index register (X).
#define		BPF_JMP		0x05                  //NOTE - Jump instructions perform conditional or unconditional jumps based on the value of the accumulator (A) or index register (X).
#define		BPF_RET		0x06                  //NOTE - Return instructions return a value from the filter program to the kernel.
#define		BPF_MISC	0x07                  //NOTE - Miscellaneous instructions perform various operations that do not fit into the other categories.

//!SECTION

//SECTION - ld/ldx fields

#define   BPF_SIZE(code)	((code) & 0x18) //NOTE - The size of the data being loaded or stored is determined by the bits 3 and 4 of the code.
#define		BPF_W		0x00                    //NOTE - Load/store a word (4 bytes).
#define		BPF_H		0x08                    //NOTE - Load/store a half-word (2 bytes).
#define		BPF_B		0x10                    //NOTE - Load/store a byte (1 byte).
#define   BPF_MODE(code)	((code) & 0xe0) //NOTE - The addressing mode is determined by the bits 5, 6, and 7 of the code.
#define		BPF_IMM 	0x00                  //NOTE - Load an immediate value into the accumulator (A) or index register (X).
#define		BPF_ABS		0x20                  //NOTE - Load a value from the packet at an absolute offset into the accumulator (A) or index register (X).
#define		BPF_IND		0x40                  //NOTE - Load a value from the packet at an offset in the index register (X) into the accumulator (A) or index register (X).
#define		BPF_MEM		0x60                  //NOTE - Load a value from memory into the accumulator (A) or index register (X).
#define		BPF_LEN		0x80                  //NOTE - Load the length of the packet into the accumulator (A) or index register (X).
#define		BPF_MSH		0xa0                  //NOTE - Load the value of the most significant half-byte of the byte at an offset in the packet into the accumulator (A) or index register (X).

//!SECTION

//SECTION - alu/jmp fields

#define   BPF_OP(code)	((code) & 0xf0)   //NOTE - The operation to be performed is determined by the bits 4, 5, 6, and 7 of the code.
#define		BPF_ADD		0x00                  //NOTE - Add the value in the accumulator (A) or index register (X) to the value in the other register and store the result in the accumulator (A).
#define		BPF_SUB		0x10                  //NOTE - Subtract the value in the accumulator (A) or index register (X) from the value in the other register and store the result in the accumulator (A).
#define		BPF_MUL		0x20                  //NOTE - Multiply the value in the accumulator (A) or index register (X) by the value in the other register and store the result in the accumulator (A).
#define		BPF_DIV		0x30                  //NOTE - Divide the value in the accumulator (A) or index register (X) by the value in the other register and store the result in the accumulator (A).
#define		BPF_OR		0x40                  //NOTE - Perform a bitwise OR operation between the value in the accumulator (A) or index register (X) and the value in the other register and store the result in the accumulator (A).
#define		BPF_AND		0x50                  //NOTE - Perform a bitwise AND operation between the value in the accumulator (A) or index register (X) and the value in the other register and store the result in the accumulator (A).
#define		BPF_LSH		0x60                  //NOTE - Perform a left shift operation on the value in the accumulator (A) or index register (X) by the number of bits specified in the other register and store the result in the accumulator (A).
#define		BPF_RSH		0x70                  //NOTE - Perform a right shift operation on the value in the accumulator (A) or index register (X) by the number of bits specified in the other register and store the result in the accumulator (A).
#define		BPF_NEG		0x80                  //NOTE - Negate the value in the accumulator (A) or index register (X) and store the result in the accumulator (A).
#define   BPF_MOD   0x90                  //NOTE - Calculate the remainder of the division of the value in the accumulator (A) or index register (X) by the value in the other register and store the result in the accumulator (A). A = A % (K|X)
#define		BPF_JA		0x00                  //NOTE - Jump to the instruction at the specified offset unconditionally.
#define		BPF_JEQ		0x10                  //NOTE - Jump to the instruction at the specified offset if the value in the accumulator (A) or index register (X) is equal to the value in the other register.
#define		BPF_JGT		0x20                  //NOTE - Jump to the instruction at the specified offset if the value in the accumulator (A) or index register (X) is greater than the value in the other register.
#define		BPF_JGE		0x30                  //NOTE - Jump to the instruction at the specified offset if the value in the accumulator (A) or index register (X) is greater than or equal to the value in the other register.
#define		BPF_JSET	0x40                  //NOTE - Jump to the instruction at the specified offset if the bitwise AND of the value in the accumulator (A) or index register (X) and the value in the other register is non-zero.
#define   BPF_SRC(code)	((code) & 0x08)   //NOTE - The source of the value to be used in the operation is determined by bit 3 of the code.
#define		BPF_K		0x00                    //NOTE - Use the value in the other register as the source for the operation. 
#define		BPF_X		0x08                    //NOTE - Use the value in the index register (X) as the source for the operation.

//!SECTION

//SECTION - ret - BPF_K and BPF_X also apply

#define   BPF_RVAL(code)	((code) & 0x18) //NOTE - The return value is determined by bits 3 and 4 of the code.
#define		BPF_A		0x10                    //NOTE - Return the value in the accumulator (A).

//!SECTION

//SECTION - misc

#define   BPF_MISCOP(code) ((code) & 0xf8)//NOTE - The miscellaneous operation to be performed is determined by bits 3, 4, 5, 6, and 7 of the code.
#define		BPF_TAX		0x00                  //NOTE - Transfer the value in the accumulator (A) to the index register (X).
#define		BPF_TXA		0x80                  //NOTE - Transfer the value in the index register (X) to the accumulator (A).
#define   BPF_COP   0x40                  //NOTE - Custom operation.

//!SECTION

//!SECTION

//ANCHOR - Stack size
#define CCBPF_STACK_SIZE (512)

/** ANCHOR - Status codes
 * @param CCBPF_OK - The operation completed successfully.
 * @param CCBPF_FINISHED - The program has finished executing.
 * @param CCBPF_MIGRATE - The program needs to migrate to another context.
 * @param CCBPF_ERROR - An error occurred during execution.
 */
enum ccbpf_status {
  CCBPF_OK,
  CCBPF_FINISHED,
  CCBPF_MIGRATE,
  CCBPF_ERROR
};

/** ANCHOR - Instruction data structure
 * @param code - The opcode of the instruction.
 * @param jt - The jump offset if the condition is true.
 * @param jf - The jump offset if the condition is false.
 * @param k - The immediate value or offset associated with the instruction.
 */
struct bpf_insn {
	unsigned short	code;
	unsigned char 	jt;
	unsigned char 	jf;
	long	k;
};

/** ANCHOR - Context data structure
 * @param A - The accumulator.
 * @param X - The index register.
 * @param pc - The program counter.
 * @param ret - The return value.
 * @param mem - The stack memory.
 */
struct ccbpf_ctx {
  uint32_t A;
  uint32_t X;
  uint32_t pc;
  uint32_t ret;
  uint8_t  mem[CCBPF_STACK_SIZE];
};

/** ANCHOR - Program data structure
 * @param insns - The array of instructions.
 * @param insn_count - The number of instructions.
 * @param data - The data section (read-only or read-write).
 * @param data_size - The size of the data section.
 * @param entry - The entry point of the program.
 * @param string_count - The number of strings in the program.
 * @param strings - The array of strings.
 * @param ctx - The context associated with the program.
 */
struct ccbpf_program {
  struct bpf_insn *insns;
  size_t insn_count;
  uint8_t *data;
  size_t data_size;      
  uint32_t entry;
  int string_count; 
  char **strings;
  void *ctx;
};

//SECTION - Instruction macros

#define BPF_STMT(code, k) { (unsigned short)(code), 0, 0, k }
#define BPF_JUMP(code, k, jt, jf) { (unsigned short)(code), jt, jf, k }

//!SECTION

//ANCHOR - Number of scratch memory words (for BPF_LD|BPF_MEM and BPF_ST).
#define BPF_MEMWORDS 64

/** ANCHOR - Pack the context into a buffer.
 * @param ctx - The context to be packed.
 * @param out_buf - Pointer to the output buffer.
 * @param out_len - Pointer to the length of the output buffer.
 */
int ccbpf_ctx_pack(struct ccbpf_ctx *ctx, uint8_t **out_buf, size_t *out_len);

/** ANCHOR - Unpack the context from a buffer.
 * @param ctx - The context to be unpacked.
 * @param buf - Pointer to the input buffer.
 * @param len - Length of the input buffer.
 */
int ccbpf_ctx_unpack(struct ccbpf_ctx *ctx, const uint8_t *buf, size_t len);

/** ANCHOR - Migrate the program to another context.
 * @param p - The program to be migrated.
 * @param a0 - The first argument for migration.
 * @param a1 - The second argument for migration.
 * @param a2 - The third argument for migration.
 * @param a3 - The fourth argument for migration.
 */
uint32_t native_migrate(
  struct ccbpf_program *p, 
  uint32_t a0, uint32_t a1, 
  uint32_t a2, uint32_t a3
);

/** ANCHOR - Execute a single instruction in the virtual machine.
 * @param ctx - The context of the virtual machine.
 * @param prog - The program to be executed.
 * @param p - Pointer to the input data.
 * @param wirelen - Length of the input data.
 * @param buflen - Length of the output buffer.
 * @param max_insn - Maximum number of instructions to execute.
 */
enum ccbpf_status ccbpf_vm_step(
  struct ccbpf_ctx *ctx, 
  struct ccbpf_program *prog, 
  unsigned char *p, unsigned int wirelen, 
  unsigned int buflen, int max_insn
);

/** ANCHOR - Run the virtual machine until completion or an error occurs.
 * @param ctx - The context of the virtual machine.
 * @param prog - The program to be executed.
 * @param p - Pointer to the input data.
 * @param wirelen - Length of the input data.
 * @param buflen - Length of the output buffer.
 */
enum ccbpf_status ccbpf_vm_run(
  struct ccbpf_ctx *ctx,
  struct ccbpf_program *prog,
  unsigned char *p,
  unsigned int wirelen,
  unsigned int buflen
);

/** ANCHOR - Execute the program in the virtual machine.
 * @param prog - The program to be executed.
 * @param p - Pointer to the input data.
 * @param wirelen - Length of the input data.
 * @param buflen - Length of the output buffer.
 */
unsigned int ccbpf_vm_exec_ctx(
  struct ccbpf_program *prog,
  unsigned char *p,
  unsigned int wirelen,
  unsigned int buflen
);

/** ANCHOR - Validate the program.
 * @param f - Pointer to the array of instructions.
 * @param len - Length of the instruction array.
 */
int bpf_validate(struct bpf_insn *f, int len);

#endif
