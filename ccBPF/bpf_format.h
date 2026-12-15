#ifndef _BPF_FORMAT_H
#define _BPF_FORMAT_H

#include <stdint.h>

//ANCHOR - Magic number for identifying the packed BPF program format.
#define CCBPF_MAGIC 0x43434250  /* 'C' 'C' 'B' 'P' */

/** ANCHOR - Header structure for the packed BPF program.
 * @param magic - Magic number to identify the format.
 * @param version - Version of the format.
 * @param flags - Flags for future use.
 * @param code_offset - Offset to the code section from the start of the header.
 * @param code_size - Size of the code section in bytes.
 * @param data_offset - Offset to the data section from the start of the header.
 * @param data_size - Size of the data section in bytes.
 * @param entry - Entry point of the program (index of the first instruction).
 */
struct CCBPF_Header {
  uint32_t magic;
  uint16_t version;
  uint16_t flags;
  uint32_t code_offset;
  uint32_t code_size;
  uint32_t data_offset;
  uint32_t data_size;
  uint32_t entry;
};

#endif

