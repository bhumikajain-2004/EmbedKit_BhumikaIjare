# EmbedKit_BhumikaIjare

## Name

Bhumika Dipak Ijare

## Assignment

Embedded Developer Assessment – Ring Buffer Implementation

## Description

This project implements a circular buffer (ring buffer) with a fixed size of 8 bytes using C programming.

The implementation supports:

* Buffer initialization
* Writing one byte into the buffer
* Reading one byte from the buffer
* Checking whether the buffer is full
* Checking whether the buffer is empty
* Getting the current number of stored bytes

The program also demonstrates buffer wrap-around, buffer full condition, and buffer empty condition as required in the assessment.

## Module Description

### ringbuf.c

Implements an 8-byte circular buffer supporting:

* Data write operation
* Data read operation
* Buffer full check
* Buffer empty check
* Byte count operation

The main() function demonstrates all required test cases specified in the assignment.

## Files

### ringbuf.c

Contains the complete implementation of the ring buffer and a demonstration of all required operations.

### README.md

Contains project information and build instructions.

## Build Instructions

Compile the program using:

```bash
gcc -Wall -std=c99 ringbuf.c -o ringbuf
```

## Run Instructions

### Windows

```bash
ringbuf.exe
```

### Linux

```bash
./ringbuf
```

## Bonus Optimization

The implementation uses:

```c
head = (head + 1) & (BUFFER_SIZE - 1);
tail = (tail + 1) & (BUFFER_SIZE - 1);
```

instead of the modulo (%) operator.

This optimization is faster on many microcontrollers because bitwise AND operations are more efficient than division operations. It works correctly because the buffer size (8) is a power of 2.

## Author

Bhumika Dipak Ijare
