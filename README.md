# Malloc

A simple program to visualize the usage of malloc and free in C language.

## Project structure

```
malloc_in_c/
├── malloc.c                  # coontains malloc and free functions
├── malloc.h                  # contains the data types and constant variables used in the program
└── main.c                    # entry point to the program
```

## Requirements

- [GNU C Ccompiler](https://gcc.gnu.org/) (provides `gcc`)

## Building and Running

**1. Getting Started**
Clone the repo to your local machine

```bash
git clone https://github.com/ChamalInd/malloc_in_c.git
cd malloc_in_c
```

**2. Build the executable**

```bash
gcc main.c malloc.c -o malloc
```

**3. Run**

```bash
./malloc
```
