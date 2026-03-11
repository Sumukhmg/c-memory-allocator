# Custom Memory Allocator in C

A **Linux-style heap memory allocator** implemented in C that provides custom implementations of:

* `malloc`
* `free`
* `calloc`
* `realloc`

The allocator uses **mmap-backed memory management**, maintains heap metadata, reuses freed blocks, performs block coalescing, and includes **fragmentation metrics and performance benchmarking**.

This project demonstrates **low-level memory management concepts used in operating systems and runtime libraries**.

---

# Features

## 1. Custom Heap Allocator

Implements user-space versions of:

```
my_malloc()
my_free()
my_calloc()
my_realloc()
```

These behave similarly to standard C library functions.

---

## 2. mmap-backed Memory Management

Memory is requested from the operating system using:

```
mmap()
```

instead of relying on the system `malloc`.

Advantages:

* Direct OS memory interaction
* Page-level allocation
* Avoids heap interference with the system allocator

---

## 3. Block Metadata Layout

Each allocated block contains a header:

```
+------------------+-------------------+
| Block Metadata   | User Data         |
+------------------+-------------------+
```

Metadata structure:

```c
typedef struct block {
    size_t size;
    int free;
    struct block* next;
    struct block* prev;
} block_t;
```

This metadata allows:

* free block tracking
* block reuse
* block coalescing

---

## 4. Free Block Reuse

When memory is freed:

```
my_free(ptr)
```

The allocator marks the block as reusable instead of immediately releasing memory back to the OS.

Future allocations can reuse these blocks.

---

## 5. Block Coalescing

Adjacent free blocks are merged together to reduce fragmentation.

Example:

Before coalescing:

```
[free 64B] [free 64B]
```

After coalescing:

```
[free 128B]
```

This improves memory utilization.

---

## 6. Fragmentation Metrics

The allocator tracks:

* requested memory
* actual allocated memory

Fragmentation is computed as:

```
fragmentation = (allocated - requested) / allocated
```

Example output:

```
===== FRAGMENTATION =====
requested: 1280080 bytes
allocated: 1280120 bytes
fragmentation: 0.00%
```

---

## 7. Stress Testing

The allocator includes a stress test that performs thousands of allocations and frees to verify stability.

Example:

```
===== STRESS TEST =====
```

Allocates and frees **20,000 memory blocks**.

---

## 8. Performance Benchmark

A benchmark measures allocation performance:

```
===== BENCHMARK =====
alloc/free 30000 ops time: 15.94 sec
```

This evaluates allocator throughput.

---

# Project Structure

```
malloc_allocator/
│
├── allocator.h      # allocator API
├── allocator.c      # allocator implementation
├── test.c           # test + benchmark
├── Makefile
└── README.md
```

---

# Build Instructions (Fedora / Linux)

Install required tools:

```
sudo dnf install gcc valgrind make
```

Compile:

```
make
```

or manually:

```
gcc allocator.c test.c -O2 -o allocator
```

Run:

```
./allocator
```

---

# Example Output

```
===== BASIC TEST =====
0 1 2 3 4 5 6 7 8 9

===== CALLOC TEST =====
0 0 0 0 0

===== REALLOC TEST =====
10 20 30 40 50 60

===== STRESS TEST =====

===== FRAGMENTATION =====
requested: 1280080 bytes
allocated: 1280120 bytes
fragmentation: 0.00%

===== BENCHMARK =====
alloc/free 30000 ops time: 15.9493 sec
```

---

# Memory Safety Verification

Run with Valgrind:

```
valgrind ./allocator
```

Expected result:

```
ERROR SUMMARY: 0 errors
```

This verifies that the allocator does not perform invalid memory accesses.

---

# Concepts Used


* Heap memory management
* Pointer arithmetic
* Metadata-based allocation
* Memory reuse
* Fragmentation control
* OS memory interaction (`mmap`)
* Performance benchmarking



# Future Improvements

Possible enhancements:

* segregated free lists
* block splitting
* fastbins for small allocations
* page-sized heap expansion
* thread-safe allocator
* cache-aware allocation strategies

---

