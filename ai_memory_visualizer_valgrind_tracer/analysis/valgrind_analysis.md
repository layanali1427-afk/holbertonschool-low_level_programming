# Valgrind & AI Memory Tracer

## 1. Introduction

This report analyzes memory behavior in four C programs using Valgrind and manual examination of the source code. The goal is to explain each memory warning through object lifetimes, allocation, deallocation, and pointer usage.

The programs are `stack_example`, `heap_example`, `aliasing_example`, and `crash_example`.

## 2. Stack Example

**Memory behavior:** The program uses recursive function calls and local variables. Each call creates a separate stack frame.

The `dump_frame` function declares `local_int`, `local_buf`, and `p_local`. The pointer `p_local` refers to `local_int` in the same active function call.

**Expected Valgrind finding:** No invalid memory access or heap memory leak is evident in the source code.

**Explanation:** All accessed local variables are initialized before use. Their lifetimes end when their function calls return. The program does not return or dereference pointers to expired local objects.

## 3. Heap Example

**Memory behavior:** The program allocates separate `Person` structures and name buffers for Alice and Bob.

Bob's name buffer and structure are both freed correctly.

However, the function `person_free_partial(alice)` frees only Alice's structure, leaving Alice's separately allocated name buffer unfreed.

**Expected Valgrind finding:** Definitely lost memory.

**Memory object:** The heap allocation containing the string `"Alice"`.

**Explanation:** When Alice's structure is freed, the pointer stored in `alice->name` is lost. The name allocation remains allocated but is no longer reachable through the program's normal pointers.

This is a memory leak caused by incomplete deallocation and lost ownership, not a use-after-free.

## 4. Pointer Aliasing Example

**Memory behavior:** The program allocates an array of five integers and stores its address in `a`.

The assignment `b = a` creates an alias. Both pointers reference the same allocation.

**Before deallocation:**

```text
STACK                     HEAP
a -----------+
             +----------> [0, 11, 22, 33, 44]
b -----------+
```

After `free(a)`, the array's lifetime ends, but the program continues using `b`.

**Expected Valgrind findings:**

- Invalid read from `b[2]`.
- Invalid write to `b[3]`.
- Another invalid read when `b[3]` is printed.

**Memory object:** The previously allocated five-integer heap array.

**Explanation:** These are use-after-free errors. The fact that `b` is a different pointer variable does not give it separate ownership of the array.

The memory has been released, so reading or writing through `b` is undefined behavior.

## 5. Crash Example

**Memory behavior:** The program initializes `n` to zero and requests an allocation using `allocate_numbers(n)`.

Because the requested size is zero, the function returns `NULL`.

The program then attempts:

```c
nums[0] = 42;
```

**Expected Valgrind finding:** Invalid write through a NULL pointer, possibly followed by a segmentation fault.

**Memory object:** No valid integer array exists. The pointer `nums` is `NULL`, so the attempted write does not target an allocated object.

**Explanation:** The program dereferences a null pointer. This is undefined behavior.

This error is different from use-after-free because no array allocation was created or released in this execution path.

## 6. Uninitialized Memory

The inspected source code initializes the local variables and array elements used in the relevant execution paths.

Therefore, an uninitialized-value warning is not expected from these examples.

However, the actual Valgrind logs must be checked before confirming that no such warning was reported.

## 7. AI Explanation Review and Correction

**Misleading AI explanation considered:**

"Valgrind reports invalid memory access in the aliasing example because pointer b was never initialized."

**Why this is incorrect:**

The code explicitly assigns `b = a` before freeing the allocation.

Therefore, `b` was initialized with the address of a valid heap array.

The problem is not an uninitialized pointer. It is that the array was subsequently released using `free(a)`.

**Corrected explanation:**

Both pointers referenced the same allocated array. When `free(a)` ended the array's lifetime, any later access through `b` became use-after-free.

This correction was made by checking the pointer assignment, the call to `free`, and the subsequent memory accesses in the source code.

## 8. Summary

| Program | Expected finding | Cause |
|---|---|---|
| stack_example | No memory error expected | Valid stack variable lifetimes |
| heap_example | Definitely lost memory | Alice's name buffer is not freed |
| aliasing_example | Invalid reads and write | Use-after-free through alias `b` |
| crash_example | Invalid write | NULL pointer dereference |

## 9. Runtime Verification

The programs should be compiled using their provided Makefile and executed under Valgrind with full leak checking and origin tracking enabled.

The exact warning counts, allocation sizes, addresses, and source line numbers must be checked against the saved Valgrind logs.

The explanations above describe the behavior supported by the inspected source code. They should not be treated as a substitute for the actual runtime reports.

## 10. Conclusion

Valgrind warnings are connected to specific memory operations.

Memory leaks arise when dynamically allocated objects are not released and ownership is lost.

Use-after-free occurs when an object is accessed after its lifetime ends.

NULL pointer dereferencing attempts to access an object that does not exist at the referenced address.

AI explanations can be useful, but they must be independently verified against source code, memory maps, and Valgrind evidence.
