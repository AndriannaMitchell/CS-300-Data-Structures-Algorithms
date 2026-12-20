# CS-300 Data Structures and Algorithms

## Project Overview

This repository holds my portfolio work from CS 300: Data Structures and Algorithms at Southern New Hampshire University. In this course, I designed and built an advising program for the Computer Science department at ABC University (ABCU). Advisors use the program to load the department's course file, print every course in alphanumeric order, and look up any single course with its prerequisites.

### Files in this repository

- **ProjectOne_RuntimeAnalysis.md**: my Project One runtime and memory analysis of the vector, hash table, and binary search tree designs, with the advantages and disadvantages of each one and my recommendation.
- **ProjectTwo.cpp**: my Project Two C++ program. It loads and validates the course file, stores the courses in a hash table, sorts and prints the full course list in alphanumeric order, and prints the title and prerequisites for any one course.

## Reflection

### 1. What was the problem I was solving?

ABCU's advisors needed a quick way to see the Computer Science courses while they talk with students. The program had to read a file of course data, check that the file was formatted correctly, and then do two things. It had to print a list of all the courses in alphanumeric order, and it had to print the title and prerequisites for any course an advisor asked about.

### 2. How did I approach the problem?

I started by designing the same program three times in pseudocode, once each for a vector, a hash table, and a binary search tree. For each design, I wrote out how the program would open the file, read and check each line, create one course object per line, and print course information. After that, I counted the cost of each line to find the Big O running time of loading the file into each structure.

This showed me why data structures matter. The same program can run in O(n²) or O(n) time depending only on where the data is stored. The vector was the simplest, but checking for duplicates and prerequisites meant scanning the whole vector for every course. The binary search tree keeps courses in order, but I noticed that the ABCU file lists courses almost in alphanumeric order already. A plain tree built from that file would end up shaped like a list and lose its speed. I chose the hash table because looking up a course is the task advisors will do most, and the hash table does that in O(1) time on average.

### 3. How did I overcome roadblocks?

My first roadblock came from instructor feedback. My early pseudocode was written inside the course template, and my instructor asked me to start a clean document with my name and only my own work. Later I was asked to add END markers to my IF and FOR blocks so the structure would stay clear even if the indentation was lost. I made both changes and kept my three designs consistent with each other.

My second roadblock came when I moved from pseudocode to real code. My design treated a blank prerequisite field as an error, but the real course file adds extra commas to the end of short lines. My program would have rejected the whole file. I changed the code so empty fields at the end of a line count as padding, while a blank field between two prerequisites is still reported as an error.

My last roadblock was getting Visual Studio to find the course file. The program looks for the file in the folder it runs from, and when I pasted a full path from File Explorer, it included quotation marks. I learned where Visual Studio runs the program from, and I updated the code to remove quotation marks around a pasted path. I also used Claude, an AI assistant, to help me talk through these problems and write the final code from my pseudocode design, and I tested every part of the program myself.

### 4. How has this project expanded my approach to designing software?

This project taught me to design before I code. Writing pseudocode for three structures and comparing their running times let me choose the right structure on purpose, before I wrote any C++. I also learned to look at the real data and not only at the theory. The fact that the course file was nearly sorted changed my recommendation, even though a binary search tree looks like the best fit on paper.

### 5. How has this project changed the way I write maintainable, readable, and adaptable programs?

My instructor told me that my comments were a strength because they explain why I made each choice and not only what the code does. I kept that habit in my final program, so someone reading it later can understand the reasoning behind each step. I also used clear names like `loadCourses`, `printCourseList`, and `knownNumbers`, and I kept each function focused on one job.

I made the program adaptable by keeping the parts separate. The hash table, file loading, sorting, and menu each live in their own section, so one part could be changed without rewriting the others. My program also checks the whole file before storing anything, so bad data never gets into the hash table. Together, these choices show how careful design, clear comments, and good error checking can make a small program easier to trust and easier to change.
