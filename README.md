# Lock-Free Single Producer Single Consumer Circular Buffer (C++)

This repository provides a simple, lock-free circular buffer implementation for a **single-producer, single-consumer** scenario in C++.

## Features
- Lock-free (no mutexes)
- Thread-safe for one producer and one consumer
- Fixed-capacity buffer using atomics
- Example with producer and consumer threads

## Build

```bash
make
./spsc_buffer_demo
```

## Files
- `SpscCircularBuffer.hpp`: Header-only circular buffer
- `main.cpp`: Example usage
- `Makefile`: For easy build

## License
MIT License
