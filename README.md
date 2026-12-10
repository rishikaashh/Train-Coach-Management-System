# Train Coach Management System

## Student Details
- **Name:** Rishika Shekhawat
- **Roll No:** 25EACCS262
- **Section:** D
- **Branch:** CSE

## Project Overview
The Train Coach Management System is a console-based DSA project developed in C.

It manages train coaches using a **Doubly Linked List** with **Circular Linked List** connections. Each coach stores its coach number, coach type, previous pointer, and next pointer.

## DSA Concepts Used

### 1. Doubly Linked List
Each coach node contains:
- `prev` pointer to the previous coach
- `next` pointer to the next coach

This allows traversal in both forward and backward directions.

### 2. Circular Linked List
The last coach points back to the first coach and the first coach points back to the last coach:

`tail->next = head`

`head->prev = tail`

Therefore, the train can be traversed circularly.

## Features
1. Add coach at beginning
2. Add coach at end
3. Add coach at a particular position
4. Delete a coach by coach number
5. Display train forward
6. Display train backward
7. Search for a coach
8. Count total coaches
9. Perform circular traversal
10. Exit

## How to Compile

Using GCC:

```bash
gcc train_coach.c -o train_coach
```

## How to Run

Windows:

```bash
train_coach.exe
```

or:

```bash
.\train_coach.exe
```

## Example Structure

```text
Coach 101 <-> Coach 102 <-> Coach 103
    ^                              |
    |______________________________|
```

The last coach connects back to the first coach, making the structure circular.

## Important Functions

- `createCoach()` - creates a new node
- `addAtBeginning()` - inserts a coach at the beginning
- `addAtEnd()` - inserts a coach at the end
- `addAtPosition()` - inserts a coach at a specified position
- `deleteCoach()` - deletes a coach by number
- `displayForward()` - traverses from head to tail
- `displayBackward()` - traverses from tail to head
- `searchCoach()` - searches for a coach
- `countCoaches()` - counts all coaches
- `circularTraversal()` - demonstrates circular traversal
- `freeTrain()` - releases allocated memory

## Time Complexity

| Operation | Time Complexity |
|---|---|
| Add at beginning | O(1) |
| Add at end | O(1), excluding duplicate-number checking |
| Add at position | O(n) |
| Delete by coach number | O(n) |
| Search | O(n) |
| Forward traversal | O(n) |
| Backward traversal | O(n) |
| Count coaches | O(n) |

## Requirements
- Console-based
- No GUI
- Written in C
- Uses Doubly Linked List
- Uses Circular Linked List

## Author
Rishika Shekhawat
