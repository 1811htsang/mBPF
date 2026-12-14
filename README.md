# ccbpf — A tiny eBPF-like system for MCUs

ccbpf is a minimal dynamic‑programming component designed for **MCU / RTOS / bare‑metal systems**.
 It consists of a **C‑subset compiler** and a **BPF virtual machine**, inspired by Linux eBPF but smaller, simpler, and far more portable.

Its core mission is simple:

**Bring Linux‑style runtime code loading to MCUs — without reflashing firmware.**

```mermaid
graph LR
    A["Frontend<br/><sub>Lexer · Parser · AST</sub>"] 
        --> B["IR<br/><sub>Three‑Address Code</sub>"]
        --> C["Backend<br/><sub>Lowering to Classic BPF</sub>"]
        --> D[".ccbpf Image<br/><sub>BPF · Strings · Maps</sub>"]
        --> E["BPF VM<br/><sub> Native  Hooks</sub>"]

```

# Why ccbpf?

Traditional MCU firmware is static:
 update = recompile + flash + reboot.

ccbpf provides a **simple, verifiable, extremely lightweight** runtime‑loadable mechanism for:

- Inserting hooks into **RTOS kernels**
- Filtering, monitoring, and modifying data in **protocol stacks**
- Extending behavior in **file systems / drivers**
- Distributing logic across nodes (e.g., the lttit project)

In short:
 **No reboot. No rebuild. No reflashing.**

# ccbpf vs. Linux eBPF

| Feature      | Linux eBPF      | ccbpf                      |
| ------------ | --------------- | -------------------------- |
| Runtime      | Linux kernel    | MCU / RTOS / bare‑metal    |
| Complexity   | High            | Minimal                    |
| Toolchain    | LLVM/Clang      | Built‑in C subset compiler |
| Safety       | Verifier        | Language + VM limits       |
| Program Type | Many            | Hook programs              |
| Footprint    | MB‑level        | KB‑level                   |
| Portability  | Linux‑dependent | Fully platform‑agnostic    |

**eBPF makes Linux programmable;
 ccbpf brings the same idea to MCUs.**

# Design Highlights

ccbpf is not a port of eBPF — it is a ground‑up minimal design for MCUs:

- Restricted C subset (no loops, no pointer arithmetic)
- Tiny BPF VM (a few KB)
- Loadable program format
- Pluggable hook mechanism
- Simple map interface
- Fully platform‑independent (Linux / RTOS / bare‑metal)

Design goals:

- **Simple implementation**
- **Predictable behavior**
- **Easy verification**
- **Tiny footprint**
- **Embedded‑friendly**

# Memory Usage

- Compiling ~15 C statements on a 20KB‑RAM MCU: **~8KB**
- Compiling ~100 statements → 397 BPF instructions: **<60KB peak**
- VM running <200 instructions: **1–2KB RAM**

# Getting Started

See the [Usage guide](docs/English/usage.md) for compiling programs, loading them into the VM, and registering hooks.

# Repository Layout

| Path | Purpose |
| --- | --- |
| `ccBPF/` | Core C-subset compiler (frontend, IR, backend), image format, and BPF VM. |
| `mg/` · `lib/` | Memory allocators and shared containers/utilities used by the compiler and runtime. |
| `cdb/` | Clang-based source instrumentation tool for inserting hooks. |
| `docs/` | English documentation and the system paper in `docs/papers/`. |

`gdb.py` provides a GDB structure-member watch command.

# Documentation

| Read or run | English |
| --- | --- |
| Source language, compiler APIs, VM, and hooks | [Usage](docs/English/usage.md) |
| Compiler design and source-to-execution example | [Compiler design](docs/English/compiler-design.md) |
| Virtual machine design, execution model, and hooks | [VM design](docs/English/vm-design.md) |
| Execution migration and hardware integration | [Migration guide](docs/English/execution-migration.md) |

- System paper: [ccBPF: An Embedded C Compiler and Runtime for Dynamic Extension and Execution Migration](docs/papers/ccBPF-Compiler-Runtime-and-Migration.pdf).
