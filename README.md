# push_swap

A fast, memory‑safe stack‑sorting program written in C for the 42 curriculum.  
The goal is to sort a list of integers using only a limited set of stack operations,  
outputting the shortest possible sequence of valid moves.

This implementation focuses on:

- strict and robust input validation  
- clean stack architecture  
- optimal small‑sort logic (≤ 5 elements)  
- efficient radix sort for large inputs  
- leak‑free memory management  
- full Norm compliance  

---

## 📌 Table of Contents

- [Overview](#overview)
- [Allowed Operations](#allowed-operations)
- [Program Flow](#program-flow)
- [Directory Structure](#directory-structure)
- [Compilation](#compilation)
- [Usage](#usage)
- [Input Validation](#input-validation)
- [Sorting Algorithms](#sorting-algorithms)
- [File Responsibilities](#file-responsibilities)
- [Testing](#testing)
- [Author](#author)

---

## ## Overview

`push_swap` receives a list of integers and outputs a sequence of stack operations  
that sorts them in ascending order.  
The program itself must not print anything except valid operations.

---

## ## Allowed Operations

- **Swap**
  - `sa`  `sb`  `ss`

- **Push**
  - `pa`  `pb`

- **Rotate**
  - `ra`  `rb`  `rr`

- **Reverse Rotate**
  - `rra` `rrb` `rrr`



Each operation must be printed exactly once per line.

---

## ## Program Flow
```
Start
|
Parse & Validate Input
|   - split arguments
|   - reject empty tokens ("", " ")
|   - validate integer strings
|   - check overflow
|   - build stack A
|   - check duplicates
|
Already Sorted?
|   Yes → Exit (no output)
|
No
|
sort_stack(a, b)
|-- size == 2  → sort_two()
|-- size == 3  → sort_three()
|-- size <= 5 → sort_five()
|-- size > 5  → sort_radix()
|
Operations printed by stack ops
|
End
```


---

## ## Directory Structure

```
push_swap/
│
├── Makefile
├── push_swap.h
│
├── libft/
│   └── ... (libft sources + libft.a)
│
├── src/
│   ├── main.c
│   ├── sort_stack.c
│   │
│   ├── input_parsing.c
│   ├── input_parsing_utils.c
│   ├── error_handling.c
│   │
│   ├── stack_swap.c
│   ├── stack_push.c
│   ├── stack_rotate.c
│   ├── stack_reverse_rotate.c
│   ├── stack_utils.c
│   │
│   ├── sort_small.c
│   ├── sort_radix.c
│   │
│   └── output.c
│
└── tests/
├── test_input.sh
└── test_cases.txt
```

---

## ## Compilation


Run:

```bash
make
```

Clean object files:

```bash
make clean
```

Full clean:

```bash
make fclean
```

Rebuild:

```bash
make re
```

...

## ## Usage

./push_swap <numbers>

```bash
./push_swap 3 2 5
sa
```

Example:

```bash
./push_swap 3 2 5
sa
```

Using a quoted argument:

```bash
./push_swap "3 2 5"
sa
```


---

## ## Input Validation

The program rejects:

- non‑numeric characters  
- empty strings (`""`)  
- whitespace‑only strings (`"   "`)  
- overflows (`2147483648`, `-2147483649`)  
- invalid signs (`+--5`)  
- duplicates (`1 2 3 2`)  

On error:

`Error`


---

## ## Sorting Algorithms

### **Small Sort (≤ 5 elements)**

- `sort_two()`  
- `sort_three()`  
- `sort_five()` (extract min values using pb/pa)

### **Large Sort (> 5 elements)**

- Radix sort on normalized indices  
- O(n * log n) complexity  
- Very efficient for 100–500 numbers  

---

## ## File Responsibilities

### **push_swap.h**
- struct definitions  
- function prototypes  

### **main.c**
- initializes stacks  
- calls `parse_input`  
- calls `sort_stack`  
- frees memory  

### **sort_stack.c**
- chooses the correct sorting algorithm  

### **input_parsing.c / input_parsing_utils.c**
- splitting  
- validation  
- overflow checking  
- building the stack  

### **stack_*.c**
- all stack operations  
- each prints its own instruction  

### **sort_small.c**
- optimal logic for ≤ 5 elements  

### **sort_radix.c**
- index normalization  
- bitwise radix passes  

### **output.c**
- printing helpers  

### **error_handling.c**
- `print_error()`  
- `free_stack()`  

---

## ## Testing

Run the included test script:

`./tests/test_input.sh`


Or manually:

`ARG="3 2 1"; ./push_swap $ARG | wc -l`


Check correctness with a checker:

`./push_swap $ARG | ./checker $ARG`

```
ARG=$(seq 1 100 | shuf)
./push_swap $ARG | tee ops.txt | wc -l
./push_swap $ARG | ./checker $ARG
```

---

## ## Author

- **Edmond Ina**  
- 42Vienna — push_swap project  
- Full‑stack developer  
