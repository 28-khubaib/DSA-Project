# University Library Management System (ULMS)
A console-based Library Management System written in C++ as a Data Structures
and Algorithms project. Users add books, search, borrow and return them, and
explore category relationships through an interactive menu.
## Features
- **Book storage:** vector plus hash table for fast lookup by BookID
- **Searching:** hashing (BookID) and binary search (title, author)
- **Borrow requests:** FIFO queue per book, with automatic issue on return
- **Borrowing history:** singly linked list
- **Category graph:** prerequisite reading links with BFS and DFS traversal
- **Sorting:** QuickSort (year), MergeSort (title), HeapSort (author)
- **Huffman coding:** encode and decode the borrowing history, with compression ratio

## Project Structure
Book.h, Search.h, RequestQueue.h, History.h, Graph.h, Sorting.h, Huffman.h, main.cpp
Sample books and category links are preloaded at startup for easy testing.