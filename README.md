

# Custom Memory Allocator in C
A low-level, deterministic memory management system implementing standalone smalloc and sfree functions. This project simulates a byte-addressable heap using a static memory buffer, demonstrating core operating system concepts such as metadata tracking, boundary verification, and block fragmentation mitigation without relying on the C standard library allocation mechanisms.

## Architecture Overview
The allocator manages memory by interleaving control structures and user payloads within a contiguous 1024-byte block. The design is structured around a sequence of metadata headers (Block) and data regions:

```text
+-----------------------+----------------------+-----------------------+
|  Block (Metadata)     |  User Payload Space  |  Block (Metadata)     |
|  size: N | free: 0/1  |       N Bytes        |  size: M | free: 0/1  |
+-----------------------+----------------------+-----------------------+
^                                              ^
|-- current                                    |-- new_block (via split)
```

## Core Mechanisms
- Metadata Headers: Every allocated or free segment is preceded by a Block structure containing the payload size and an allocation flag. - The control headers remain completely transparent to the end-user.
- Pointer Arithmetic and Type Casting: Boundary conditions and segment traversal utilize precise uint8_t* casting to evaluate addresses at a single-byte resolution, preventing memory corruption during validation loops.
- Block Splitting: To optimize utilization and limit internal fragmentation, chunks exceeding the requested size by more than the threshold of sizeof(Block) are dynamically bisected into a configured occupied block and a new, distinct free block.
- Metadata Restoration: The sfree operation applies negative pointer offsetting to safely recede from the user data pointer back to the block control structure, restoring the node state to available.

## Project Structure
The repository adheres to a standard C project layout separating interface specifications from executable logic:

```
├── Makefile             # Automation script for compilation and cleanup
├── include
│   └── allocator.h      # Structure definitions and public API declarations
└── src
    ├── allocator.c      # Core allocation logic (smalloc, sfree, splitting)
    └── main.c           # Driver program demonstrating allocation lifecycles
```
## API Specification

```c
#include "allocator.h"
```
```c
void *smalloc(size_t n)
```
Allocates n bytes of continuous memory.

Returns: A type-generic void* pointer pointing exactly to the beginning of the usable data payload (offset past the control header). Returns NULL if no suitable block is available or if boundaries are breached.

```c
void sfree(void *ptr)
```
Deallocates a previously allocated memory block.

Arguments: Accepts the generic void* pointer originally provided by smalloc. If a NULL pointer is passed, the operation aborts safely without execution.

## Author

Jordan Willian Marques Pereira

Contact: jordan.willian.mp@gmail.com