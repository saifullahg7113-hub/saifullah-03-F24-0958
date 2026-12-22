# DSA Assignment 3 — Library Book Request System

**Student:** Saifullah  
**Roll Number:** F240958  
**University:** University of Haripur  
**Course:** Data Structures and Algorithms

## Personalized values
- RR = 58 (last two digits of F240958)
- T = 5 (tens digit)
- U = 8 (units digit)
- Assigned system: Library Book Request System (U = 8)
- N = 8 + (58 mod 5) = 11 records
- VIP ID = 5899
- Existing search ID = 58 followed by ((58 mod 11)+1) = 5804
- Missing search ID = 5800

## Project
A console-based library request simulation demonstrating a FIFO linked-list queue, stable priority queue, doubly linked deque, and linear/binary search.

## Compile and run
```bash
g++ -std=c++11 Source_Code/Assignment3.cpp -o assignment3
./assignment3
```
On Windows MinGW:
```bash
g++ -std=c++11 Source_Code/Assignment3.cpp -o assignment3.exe
assignment3.exe
```

## Implemented structures
- Singly linked FIFO queue: enqueue, dequeue, front, empty check, display.
- Sorted singly linked priority queue; equal priorities preserve arrival order.
- Doubly linked deque: insert/delete at both ends.
- Linear search and bubble sort followed by binary search, with comparison counts.

## Evidence still to add
Capture genuine full-screen screenshots of your editor and running program, with taskbar/date/time visible. Add your hand-drawn priority queue diagram (first four inserted records) and report. Do not submit fabricated screenshots.
