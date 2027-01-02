# Assembler Linker (asmld)
*"Assembler/Linker program to create RISCII binary images from assembly code"*

## Purpose

To assemble and link assembly files into a unified RISCII binary image (for hardware execution).

## Overview

- [TODO](#todo)

## Common Terms

|Term             |Description                                         |
|-----------------|----------------------------------------------------|
|asmld            |assembler/linker program                            |
|image            |binary file representing a RISCII program           |
|word (length)    |16 bits wide                                        |
|text memory      |64 KB address space for instruction storage         |
|data memory      |64 KB address space for data storage + mapping      |
|immediate (value)|constant binary value- often varies in bit width    |

## Referenced Material

|Reference Doc/Path|Reason                                           |
|------------------|-------------------------------------------------|
|PR2000            |basis for creating binary image                  |
|PR3000            |basis for translating assembly language          |

---

## TODO

general commands

- zbuild: std build, automated versining
- zbuild (ver): use manual version for build
- ztag (ver): add version tag to prior commit (vx.x.x)
- zclean: clean build
- zrun: run built exe

dev notes

- MyLog is overloaded (logging, wrn/err counting, assert), but not inclined to really change
- shell scripts are AI generated- again, not banned, just looking to write the core pieces myself

---

- Structure Strategy: Component Driven
    - Try out organizing the code by step/module/etc
    - one "common/platform" module to cover basics
        - logging
        - exiting
        - data model
    - others handle steps of the program (called by main)
        - CLI parsing
        - lexing
    - for AST steps:
        - option 1: visitor pattern (may be fun to try!)
        - option 2: each nodes handles its own stuff

- (/src)
    - main.cpp
    - common
    - cli