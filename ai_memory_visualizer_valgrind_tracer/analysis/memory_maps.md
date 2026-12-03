# AI Memory Visualizer — Memory Maps

## 1. Introduction

This report explains memory behavior in C programs using step-by-step memory maps.

The analysis focuses on stack frames, heap allocations, pointer aliasing, object lifetimes, and unsafe memory access.

The programs analyzed are:

- `stack_example`
- `heap_example`
- `aliasing_example`
- `crash_example`

## 2. Stack Memory vs. Heap Memory

Stack memory is used for function calls and local variables. Each function call has its own stack frame. Local objects normally stop existing when their function returns.

Heap memory is used for dynamic memory allocation with `malloc`. A heap allocation remains alive until it is released using `free`.

A pointer variable can be stored on the stack while pointing to memory allocated on the heap.

## 3. Stack Example

### Step 1: Function Entry

When `main` calls a recursive function, a new stack frame is created.

### Step 2: Recursive Calls

Each recursive call creates its own local variables.

```text
STACK
+--------------------+
| Recursive call 3   |
+--------------------+
| Recursive call 2   |
+--------------------+
| Recursive call 1   |
+--------------------+
| Main function      |
+--------------------+
```

### Step 3: Function Return

When each function returns, its local objects reach the end of their lifetimes.

The previous stack frame remains active until its function also returns.

No heap allocation is required in this example.

## 4. Heap Example

### Step 1: Memory Allocation

The program allocates memory dynamically using `malloc`.

```text
STACK                   HEAP
+-------------+         +------------------+
| pointer ----|-------->| Allocated object |
+-------------+         +------------------+
```

The pointer variable and the heap object have different lifetimes.

### Step 2: Memory Deallocation

When `free` is called on a valid allocation, the lifetime of the allocated object ends.

However, calling `free` does not automatically change other pointers that reference the same allocation.

### Step 3: Memory Leak

If the program loses access to a dynamically allocated object without freeing it, the allocation may become unreachable.

This creates a memory leak.

## 5. Pointer Aliasing Example

### Step 1: Allocation

An integer array is allocated on the heap.

### Step 2: Pointer Assignment

Consider the following statements:

```c
int *a;
int *b;

a = malloc(5 * sizeof(int));
b = a;
```

Both pointers reference the same allocation.

```text
STACK                      HEAP
+-------------+
| a ----------|----+
| b ----------|----+-----> [ int array ]
+-------------+
```

The statement `b = a` copies the pointer value. It does not create another array.

### Step 3: Freeing Memory

After:

```c
free(a);
```

The lifetime of the shared heap allocation ends.

```text
STACK                      HEAP
+-------------+
| a = old ptr |            [ FREED ]
| b = old ptr |
+-------------+
```

Both pointers retain values associated with the former allocation, but neither can safely access that freed object.

### Step 4: Invalid Access

An operation such as:

```c
b[2] = 100;
```

would be a use-after-free error.

The behavior is undefined, even if the program appears to work during a particular execution.

## 6. NULL Pointer Example

Consider:

```c
int *nums = NULL;
nums[0] = 42;
```

Memory map:

```text
STACK
+-------------------+
| nums = NULL       |
+-------------------+

HEAP
No allocated object
```

The pointer does not refer to a valid integer array.

Writing through `nums` produces undefined behavior and commonly causes a segmentation fault.

## 7. AI Explanation Review and Correction

### Initial AI Explanation — Incorrect Example

"After freeing pointer a, pointer b remains valid because only a was freed."

### Why This Explanation Is Wrong

This explanation confuses a pointer variable with the allocation it references.

The assignment `b = a` creates an alias. Both pointers reference the same heap allocation.

Calling `free(a)` releases the shared allocation, not merely the variable `a`.

### Corrected Explanation

After `free(a)`, the lifetime of the allocated object has ended.

Neither `a` nor `b` can safely dereference the former allocation.

This example illustrates why AI-generated memory explanations must be reviewed against actual pointer assignments and allocation lifetimes.

## 8. Comparison of the Programs

| Program | Main Memory Concept | Important Observation |
|---|---|---|
| stack_example | Stack frames | Local variables have limited lifetimes |
| heap_example | Dynamic allocation | Allocated objects must be freed correctly |
| aliasing_example | Pointer aliasing | Two pointers may reference one allocation |
| crash_example | Invalid access | Dereferencing NULL causes undefined behavior |

## 9. Conclusion

Memory safety in C requires understanding more than pointer values.

A correct analysis must identify:

- Where variables and allocated objects are stored.
- When each object begins and ends its lifetime.
- Whether multiple pointers reference the same object.
- When memory is allocated and released.
- Whether a pointer is still valid before dereferencing it.

AI-generated memory maps can help visualize program behavior, but their explanations should always be validated against the actual C source code and observed program execution.
