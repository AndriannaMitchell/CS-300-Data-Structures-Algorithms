# Project One: Runtime and Memory Analysis

**Andrianna Mitchell**
CS 300, Southern New Hampshire University

These charts cover reading the course file and creating course objects (`loadCourses`) for each data structure. They do not include the menu, the search, or the printing. Here, *n* is the number of courses in the file. A simple line costs 1, and a line that calls a function costs that function's running time. Each course has only a few prerequisites (no more than two in ABCU's file), so the lines that run once per prerequisite run about *n* times in total.

## Vector

| Code | Line Cost | # Times Executes | Total Cost |
|---|:---:|:---:|:---:|
| `Open fileName for reading` | 1 | 1 | 1 |
| `WHILE another line is available in the file` | 1 | n | n |
| `Read the next line` | 1 | n | n |
| `Split the line at each comma; trim each field` | 1 | n | n |
| `IF there are fewer than two fields` | 1 | n | n |
| `IF the course number or course title is empty` | 1 | n | n |
| `FOR EACH existingCourse in courses` | 1 | n² | n² |
| `IF existingCourse.courseNumber matches` | 1 | n² | n² |
| `Create a new Course object named course` | 1 | n | n |
| `FOR EACH remaining field` | 1 | n | n |
| `Add it to course.prerequisites` | 1 | n | n |
| `Add course to the courses vector` | 1 | n | n |
| `FOR EACH course in courses` | 1 | n | n |
| `FOR EACH prerequisiteNumber in course.prerequisites` | 1 | n | n |
| `FOR EACH otherCourse in courses` | 1 | n² | n² |
| `IF otherCourse.courseNumber equals prerequisiteNumber` | 1 | n² | n² |
| `Close the file` | 1 | 1 | 1 |
| **Total Cost** | | | **4n² + 11n + 2** |
| **Runtime** | | | **O(n²)** |

The duplicate check and the prerequisite check each scan the whole vector once for every course, which gives the n² terms.

## Hash Table

| Code | Line Cost | # Times Executes | Total Cost |
|---|:---:|:---:|:---:|
| `Open fileName for reading` | 1 | 1 | 1 |
| `FOR EACH line in the file` | 1 | n | n |
| `Split the line at each comma and trim each field` | 1 | n | n |
| `IF there are fewer than two fields` | 1 | n | n |
| `IF the first field is blank OR the second is blank` | 1 | n | n |
| `SET number to the first field in uppercase` | 1 | n | n |
| `IF knownNumbers contains number` | 1 | n | n |
| `Create a Course with number and title` | 1 | n | n |
| `FOR EACH remaining field, in order` | 1 | n | n |
| `Add the field in uppercase to course.prerequisites` | 1 | n | n |
| `Add the course to pendingCourses and knownNumbers` | 1 | n | n |
| `Close the file` | 1 | 1 | 1 |
| `FOR EACH course in pendingCourses` | 1 | n | n |
| `FOR EACH number in course.prerequisites` | 1 | n | n |
| `IF knownNumbers does not contain number` | 1 | n | n |
| `FOR EACH course in pendingCourses` | 1 | n | n |
| `Call insertCourse(courses, course)` | 1 (average) | n | n |
| **Total Cost** | | | **15n + 2** |
| **Runtime (average)** | | | **O(n)** |
| **Runtime (worst case)** | | | **O(n²)** |

`knownNumbers` is a hash set, so checking or adding a number costs 1 on average. `insertCourse` costs 1 on average because each bucket holds only a few courses. If every course number landed in the same bucket, `insertCourse` would cost n and the total would become O(n²).

## Binary Search Tree

| Code | Line Cost | # Times Executes | Total Cost |
|---|:---:|:---:|:---:|
| `Open fileName for reading` | 1 | 1 | 1 |
| `FOR EACH line in the file` | 1 | n | n |
| `Split the line at each comma and trim each field` | 1 | n | n |
| `IF there are fewer than two fields` | 1 | n | n |
| `IF the first field is blank OR the second is blank` | 1 | n | n |
| `SET number to the first field in uppercase` | 1 | n | n |
| `IF knownNumbers contains number` | 1 | n | n |
| `Create a Course with number and title` | 1 | n | n |
| `FOR EACH remaining field, in order` | 1 | n | n |
| `Add the field in uppercase to course.prerequisites` | 1 | n | n |
| `Add the course to pendingCourses and knownNumbers` | 1 | n | n |
| `Close the file` | 1 | 1 | 1 |
| `FOR EACH course in pendingCourses` | 1 | n | n |
| `FOR EACH number in course.prerequisites` | 1 | n | n |
| `IF knownNumbers does not contain number` | 1 | n | n |
| `FOR EACH course in pendingCourses` | 1 | n | n |
| `Call insertCourse(tree, course)` | n (worst case) | n | n² |
| **Total Cost** | | | **n² + 14n + 2** |
| **Runtime (worst case)** | | | **O(n²)** |
| **Runtime (balanced tree)** | | | **O(n log n)** |

`insertCourse` costs the height of the tree. A balanced tree has a height of about log n. ABCU's file lists courses almost in alphanumeric order, though, so inserting them in file order gives every node only one child, and the height becomes n.

## Summary for the Advisors' Requirements

| Structure | Load the file | Find one course | Print sorted list | Extra memory |
|---|---|---|---|---|
| **Vector** | O(n²) | O(n) | O(n log n) | None beyond the courses |
| **Hash table** | O(n) average, O(n²) worst | O(1) average, O(n) worst | O(n log n), plus a temporary list | Bucket array and one link per course |
| **Binary search tree** | O(n log n) balanced, O(n²) worst | O(log n) balanced, O(n) worst | O(n) | Two links per course |

## Evaluation

### Vector

The vector is the simplest structure to code and test. It stores the courses side by side with no extra links, so it uses the least memory of the three. Its weakness is searching. Finding one course means checking the courses one at a time, which is O(n). The load is O(n²) because the duplicate check and the prerequisite check each scan the vector for every course. The vector also keeps the file's order, so option 2 has to sort it first, which costs O(n log n).

### Hash Table

The hash table is the fastest for the work the advisors will do most. Loading the file is O(n) on average, and finding one course, or looking up each of its prerequisites, is O(1) on average. Its main disadvantage is that it keeps no order. To print the sorted list, the program must copy every course into a separate list and sort it, which costs O(n log n) time and extra memory. The bucket array also takes up space even when buckets are empty. Its speed depends on a hash function that spreads course numbers across the buckets. If many numbers collide, searching one bucket can slow to O(n).

### Binary Search Tree

The binary search tree keeps the courses in order as they are inserted. Option 2 is just an in-order traversal, which is O(n) with no sorting. When the tree is balanced, both searching and inserting are O(log n). Each node needs two links, so it uses more memory than the vector. The bigger concern is balance. A plain binary search tree does not rebalance itself, and ABCU's file is already close to alphanumeric order. Loading it in file order builds a tree shaped like a list, so search drops to O(n) and the load rises to O(n²).

## Recommendation

I recommend the hash table for ABCU's advising program. The advisors will mostly look up single courses and their prerequisites, and the hash table does that in O(1) time on average. It also has the fastest load, at O(n) on average. Its one weak point is option 2, which must sort a copy of the courses in O(n log n) time. A department's course list is small, and the list is printed far less often than courses are looked up, so that cost is easy to accept. The tree's advantage of built-in sorted order does not hold up with this file. Because the file is nearly sorted, a plain tree would become as slow as a list unless I added balancing. The vector's O(n²) load and O(n) search make it the slowest choice as the course list grows.
