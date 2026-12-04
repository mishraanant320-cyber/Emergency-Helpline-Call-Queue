# P257 – Emergency Helpline Call Queue

## Overview
A C++17 console application that manages incoming emergency calls using a dynamically allocated circular queue. Calls are answered in First In, First Out (FIFO) order.

## Features
- Register emergency calls with an ID, caller name, emergency type and arrival time.
- Answer the oldest pending call.
- Calculate simulated waiting time: answer time minus arrival time.
- Display pending calls and circular queue front/rear indexes.
- Handle queue overflow and underflow with exceptions.
- Release dynamic memory in the queue destructor.
- Validate user input and invalid time values.

## Concepts demonstrated
Classes and objects, constructors, templates, dynamic memory allocation, circular queues, FIFO, exception handling, destructors and Git version control.

## Project structure
```text
include/   Call.h, CallQueue.h, Helpline.h
src/       main.cpp
tests/     queue_tests.cpp
docs/      architecture.md
```

## Requirements
- MinGW-w64 G++ or another C++17-compatible compiler
- Git (for version control)

Check compiler:
```bash
g++ --version
```

## Build and run (VS Code terminal / PowerShell)
From the project root:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp -o helpline.exe
.\helpline.exe
```

## Build and run tests
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude tests/queue_tests.cpp -o queue_tests.exe
.\queue_tests.exe
```

## Waiting-time model
Arrival and answer times are simulated integer minutes measured from a common starting point. For example, a call arriving at minute 12 and answered at minute 19 has a waiting time of 7 minutes.

## Circular queue logic
The next rear position is:
`rear = (rear + 1) % capacity`

The next front position is:
`front = (front + 1) % capacity`

The modulo operation wraps an index back to zero when it reaches the end of the array.

## Memory management
`CallQueue<T>` allocates its backing array using `new[]` and releases it using `delete[]` in its destructor. Copy construction and copy assignment are disabled to avoid shallow-copy ownership errors.

## Author
Anant Mishra