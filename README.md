# 🌀 Push_swap

Push_swap is a 42 school project that implements a sorting algorithm under strict constraints.  
The program receives a list of integers as arguments and outputs a sequence of stack operations that sorts them in ascending order.

---

## 📋 Project Overview

- **Goal:** Sort a stack of integers using two stacks (`a` and `b`) and a limited set of operations.
- **Constraints:** 
  - Only allowed operations: `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`.
  - Must minimize the number of instructions.
  - Norminette compliance (≤25 lines per function, ≤5 functions per file, ≤4 arguments per function).

---

## 📂 Project Structure

```
push_swap/
├── Makefile
├── include/
│   └── push_swap.h
├── src/
│   ├── main.c
│   ├── input_parsing.c
│   ├── error_handling.c
│   ├── stack_swap.c
│   ├── stack_push.c
│   ├── stack_rotate.c
│   ├── stack_rotate_utils.c
│   ├── sort_small.c
│   ├── sort_chunked.c
│   ├── sort_chunked_utils.c
│   ├── sort_radix.c
│   └── output.c
├── libft/
└── tests/
```

## Compilation
`make`

## Usage
`./push_swap 4 67 3 87 23`

## Example Output
`pb`
`pb`
`sa`
`ra`
`pa`
`pa`
