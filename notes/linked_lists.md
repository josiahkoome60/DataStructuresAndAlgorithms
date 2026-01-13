# Linked List Data Structure

## What a linked list is

A **linked list** is a **dynamic linear data structure** made of **nodes**, where:

* Each node stores **data**
* Each node stores a **pointer (link)** to the next node
* Nodes are **not stored contiguously in memory**

```text
[ data | next ] → [ data | next ] → [ data | NULL ]
```

---

## Why linked lists exist

Linked lists solve problems that arrays do not:

| Problem                 | Arrays     | Linked Lists          |
| ----------------------- | ---------- | --------------------- |
| Dynamic size            | ❌ Fixed    | ✅ Dynamic             |
| Insert/delete in middle | ❌ O(n)     | ✅ O(1) (with pointer) |
| Memory relocation       | ❌ Required | ✅ Not needed          |

Trade-off:

* Arrays → fast random access
* Lists → fast structural changes

---

## Node structure (C)

```c
struct Node {
    int data;
    struct Node *next;
};
```

Key fact:

> A pointer does **not** create memory — it only **references** it.

---

## Memory layout (important)

Nodes live in **heap memory**:

```c
struct Node *n = malloc(sizeof *n);
```

Example memory:

```text
0x1000 → [ 10 | 0x2450 ]
0x2450 → [ 20 | 0x9A30 ]
0x9A30 → [ 30 | NULL ]
```

Nodes may be **anywhere** in memory.

---

## Creating a list

### Create first node

```c
struct Node *head = malloc(sizeof *head);
head->data = 10;
head->next = NULL;
```

---

## Insertion operations

### Insert at head (O(1))

```c
void push_front(struct Node **head, int value) {
    struct Node *n = malloc(sizeof *n);
    n->data = value;
    n->next = *head;
    *head = n;
}
```

---

### Insert at tail (O(n))

```c
void push_back(struct Node **head, int value) {
    struct Node *n = malloc(sizeof *n);
    n->data = value;
    n->next = NULL;

    if (!*head) {
        *head = n;
        return;
    }

    struct Node *cur = *head;
    while (cur->next)
        cur = cur->next;

    cur->next = n;
}
```

---

### Insert after a node (O(1))

```c
void insert_after(struct Node *pos, int value) {
    struct Node *n = malloc(sizeof *n);
    n->data = value;
    n->next = pos->next;
    pos->next = n;
}
```

---

## Deletion

### Delete head

```c
void pop_front(struct Node **head) {
    if (!*head) return;

    struct Node *tmp = *head;
    *head = tmp->next;
    free(tmp);
}
```

---

### Delete after node

```c
void delete_after(struct Node *pos) {
    if (!pos || !pos->next) return;

    struct Node *tmp = pos->next;
    pos->next = tmp->next;
    free(tmp);
}
```

---

## Traversal

```c
void print_list(struct Node *head) {
    while (head) {
        printf("%d → ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}
```

Traversal is **O(n)**.

---

## Searching

```c
struct Node *find(struct Node *head, int key) {
    while (head) {
        if (head->data == key)
            return head;
        head = head->next;
    }
    return NULL;
}
```

---

## Time complexity summary

| Operation         | Time            |
| ----------------- | --------------- |
| Insert at head    | O(1)            |
| Insert at tail    | O(n)            |
| Insert after node | O(1)            |
| Delete            | O(1)            |
| Search            | O(n)            |
| Random access     | ❌ Not supported |

---

## Variations

### Singly linked list

* One pointer (`next`)
* Minimal memory

### Doubly linked list

```c
struct Node {
    int data;
    struct Node *prev, *next;
};
```

* Bidirectional traversal
* More memory overhead

### Circular linked list

* Last node points to head
* No NULL pointers

---

## Common mistakes (VERY important)

❌ Using uninitialized pointers
❌ Forgetting to allocate memory
❌ Losing the head pointer
❌ Memory leaks (missing `free`)
❌ Using stack-allocated nodes in long-lived lists

---

## Key mental model

> **A linked list is nothing but a chain of pointers to heap objects.**

No magic. No automatic nodes. No hidden allocation.

---

## When NOT to use linked lists

* You need fast random access
* Memory locality matters (cache performance)
* You know the size in advance

Arrays or vectors are often better.

---

## Why linked lists still matter

* Kernel data structures
* Memory allocators
* Filesystems
* Low-level systems code
* Teaching pointer discipline

---

## ✅ One-sentence takeaway

> **Linked lists trade memory locality for structural flexibility.**

---

Perfect! Let’s build a **diagram-heavy, visual explanation** of linked lists — step by step. I’ll walk you through **memory layout, pointers, and operations** with ASCII-style diagrams you can actually draw or imagine.

---

# Singly Linked List: The Basics

Each **node** contains:

1. **Data** → the value stored
2. **Next pointer** → points to the next node or `NULL`

```c
struct Node {
    int data;
    struct Node *next;
};
```

### Diagram of a 3-node list

```text
Head
 |
 v
+------+------++------+------++------+------+
| 10   | next |->| 20   | next |->| 30   | NULL |
+------+------++------+------++------+------+
```

* `10` → first node data
* `next` → pointer to the next node
* Last node’s `next` → `NULL`

---

# Memory Layout in Heap

When using `malloc()`:

```c
struct Node *n = malloc(sizeof *n);
```

Memory may look like this:

```text
Address 0x1000: [ data: 10 | next: 0x1050 ]
Address 0x1050: [ data: 20 | next: 0x1090 ]
Address 0x1090: [ data: 30 | next: NULL ]
```

* Nodes are **not contiguous**
* `next` holds the **memory address** of the next node
* This is why linked lists can grow dynamically

---

# Traversal

Starting from `head`, you follow the `next` pointers until `NULL`.

```
head -> 0x1000 -> 0x1050 -> 0x1090 -> NULL
```

Algorithm in C:

```c
struct Node *cur = head;
while (cur != NULL) {
    printf("%d ", cur->data);
    cur = cur->next;
}
```

---

# Insertion at Head

**Steps:**

1. Allocate a new node
2. Point its `next` to the current head
3. Update `head` to the new node

Diagram:

```text
New node: 5

Before:
head -> 10 -> 20 -> 30 -> NULL

After inserting at head:
head -> 5 -> 10 -> 20 -> 30 -> NULL
```

C code:

```c
struct Node *n = malloc(sizeof *n);
n->data = 5;
n->next = head;
head = n;
```

---

# Insertion at Tail

**Steps:**

1. Allocate new node
2. Traverse to the last node
3. Set last node’s `next` to the new node
4. New node’s `next` → `NULL`

Diagram:

```text
Insert 40 at tail

Before:
10 -> 20 -> 30 -> NULL

After:
10 -> 20 -> 30 -> 40 -> NULL
```

---

# Deletion

### Deleting the head

1. Save pointer to current head
2. Move `head` to `head->next`
3. Free old head

Diagram:

```text
Delete head (10):

Before: 10 -> 20 -> 30 -> NULL
After:  20 -> 30 -> NULL
```

### Deleting after a node

```c
Node *tmp = node->next;
node->next = tmp->next;
free(tmp);
```

Diagram:

```text
Delete 20 after node 10

Before: 10 -> 20 -> 30 -> NULL
After:  10 -> 30 -> NULL
```

---

# Searching

Follow `next` pointers and compare `data`:

```c
Node *find(Node *head, int value) {
    Node *cur = head;
    while (cur) {
        if (cur->data == value) return cur;
        cur = cur->next;
    }
    return NULL;
}
```

Diagram (search 20):

```text
head -> 10 -> 20 -> 30 -> NULL
      check 10 -> not match
      check 20 -> match!
```

---

# Doubly Linked List

Each node has **prev** and **next**:

```c
struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};
```

Diagram:

```text
NULL <- 10 <-> 20 <-> 30 -> NULL
```

* `prev` → points to previous node

* `next` → points to next node

* Allows **backward traversal**

---

# Circular Linked List

* Last node points back to head
* Useful for **round-robin scheduling**

```text
10 -> 20 -> 30 -> (back to 10)
```

---

# Key Insights

1. Linked list nodes are **heap-allocated**
2. `next` stores **pointer to next node**
3. Operations like insert/delete are **O(1)** if position known
4. Traversal/search is **O(n)**
5. Variants: singly, doubly, circular

---

# Visual Summary Table

| Operation         | Diagram             | Complexity |
| ----------------- | ------------------- | ---------- |
| Insert at head    | new -> head -> ...  | O(1)       |
| Insert at tail    | ... -> last -> new  | O(n)       |
| Delete head       | head -> next        | O(1)       |
| Delete after node | node -> skip -> ... | O(1)       |
| Search            | traverse each       | O(n)       |
| Traverse          | head -> ... -> NULL | O(n)       |

---

Perfect — let’s go **all-in visual**. I’ll make a **step-by-step “pointer + memory address + arrows” style diagram-heavy explanation** of a linked list. Think of it like a textbook animation frozen on paper.

We’ll go from **empty list → insert at head → insert at tail → delete → traverse**.

---

# Start: Empty List

```c
struct Node {
    int data;
    struct Node *next;
};
```

Memory: nothing allocated yet.

```
head -> NULL
```

* `head` points to nothing
* List is empty

---

# Insert 10 at head

```c
struct Node *n = malloc(sizeof *n);
n->data = 10;
n->next = head;
head = n;
```

### Memory diagram

```
head
  |
  v
+------+------+
| 10   | NULL |
+------+------+
Address: 0x1000
```

* New node allocated at `0x1000`
* `next` points to `NULL` because list was empty

---

# Insert 20 at head

```c
struct Node *n2 = malloc(sizeof *n2);
n2->data = 20;
n2->next = head;
head = n2;
```

### Memory diagram

```
head
  |
  v
+------+------+
| 20   | 0x1000 |  <-- new head
+------+------+
Address: 0x1050

0x1000 -> +------+------+
         | 10   | NULL |
         +------+------+
```

* `head` now points to `20`
* `20->next` points to old head (`10`)

---

# Insert 30 at tail

```c
struct Node *n3 = malloc(sizeof *n3);
n3->data = 30;
n3->next = NULL;

struct Node *cur = head;
while(cur->next != NULL) cur = cur->next;
cur->next = n3;
```

### Memory diagram

```
head
  |
  v
+------+------+
| 20   | 0x1000 |  <-- head
+------+------+
       |
       v
    +------+------+
    | 10   | 0x1090 |
    +------+------+
           |
           v
        +------+------+
        | 30   | NULL |
        +------+------+
Address: 0x1090
```

* Traverse `20 -> 10`
* `10->next` now points to `30`

---

# Traversal (printing)

```c
struct Node *cur = head;
while (cur) {
    printf("%d ", cur->data);
    cur = cur->next;
}
```

Step-by-step:

```
cur -> 20   print 20
cur -> 10   print 10
cur -> 30   print 30
cur -> NULL stop
```

Output:

```
20 10 30
```

---

# Delete the head (20)

```c
struct Node *tmp = head;
head = head->next;
free(tmp);
```

### Memory diagram after deletion

```
head
  |
  v
+------+------+
| 10   | 0x1090 |
+------+------+
       |
       v
    +------+------+
    | 30   | NULL |
    +------+------+
```

* Node `20` is freed
* Head updated to `10`

---

#  Delete node after 10 (delete 30)

```c
struct Node *tmp = head->next;
head->next = tmp->next;
free(tmp);
```

### Memory diagram after deletion

```
head
  |
  v
+------+------+
| 10   | NULL |
+------+------+
```

* Only one node left (`10`)
* Memory for `30` freed

---

# 8️⃣ Doubly Linked List Example

```c
struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};
```

```
NULL <- 10 <-> 20 <-> 30 -> NULL
```

Memory addresses (example):

```
0x1000: [10 | prev=NULL | next=0x1050]
0x1050: [20 | prev=0x1000 | next=0x1090]
0x1090: [30 | prev=0x1050 | next=NULL]
```

* `prev` allows **backward traversal**
* Still dynamic in memory

---

# Circular Linked List

* Last node points back to head
* Traversal must check for **loop**

```
10 -> 20 -> 30 -+
^----------------+
```

* Perfect for round-robin scheduling

---

# Heavy pointers + addresses table

| Node | Address | Data | Next   | Prev   |
| ---- | ------- | ---- | ------ | ------ |
| head | 0x1050  | 20   | 0x1000 | NULL   |
| 1    | 0x1000  | 10   | 0x1090 | 0x1050 |
| 2    | 0x1090  | 30   | NULL   | 0x1000 |

* Shows how memory maps to structure fields
* Essential for debugging pointer bugs

---

