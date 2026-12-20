//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Andrianna Mitchell
// Course      : CS 300, Southern New Hampshire University
// Description : Advising program for ABCU. It loads the course file into a
//               hash table, prints all courses in alphanumeric order, and
//               prints one course with its prerequisites.
//============================================================================

#include <cctype>
#include <fstream>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

// Each Course holds the data from one line of the file.
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// I remove spaces from both ends of each field. This also removes the "\r"
// that a file saved on Windows leaves at the end of every line.
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// I store every course number in uppercase so "csci100" matches "CSCI100".
string toUpper(string text) {
    for (char& letter : text) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    return text;
}

// My hash table uses chaining, so courses that land in the same bucket are
// kept together in a list.
class CourseHashTable {
public:
    void insertCourse(const Course& course) {
        buckets[hash(course.courseNumber)].push_back(course);
    }

    // I return nullptr when the course is not in the table.
    const Course* findCourse(const string& courseNumber) const {
        for (const Course& course : buckets[hash(courseNumber)]) {
            if (course.courseNumber == courseNumber) {
                return &course;
            }
        }
        return nullptr;
    }

    // A hash table keeps no order, so I copy the courses into a vector
    // that can be sorted before printing.
    vector<Course> getAllCourses() const {
        vector<Course> courses;
        for (const list<Course>& bucket : buckets) {
            for (const Course& course : bucket) {
                courses.push_back(course);
            }
        }
        return courses;
    }

    void clear() {
        for (list<Course>& bucket : buckets) {
            bucket.clear();
        }
    }

private:
    // I use a prime number of buckets because it spreads the keys more evenly.
    vector<list<Course>> buckets = vector<list<Course>>(101);

    // I use every character of the course number to choose a bucket.
    size_t hash(const string& courseNumber) const {
        size_t index = 0;
        for (char letter : courseNumber) {
            index = (index * 31 + static_cast<unsigned char>(letter)) % buckets.size();
        }
        return index;
    }
};

// I read and check the whole file before storing anything. If any line has
// a problem, I report it and load nothing, so the table never holds bad data.
bool loadCourses(const string& fileName, CourseHashTable& courses) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: could not open file \"" << fileName << "\"." << endl;
        return false;
    }

    vector<Course> pendingCourses;
    unordered_set<string> knownNumbers;
    bool hasErrors = false;
    int lineNumber = 0;
    string line;

    while (getline(file, line)) {
        lineNumber++;

        // A blank line does not hold a course, so I skip it.
        if (trim(line).empty()) {
            continue;
        }

        // I split the line at each comma and trim every field.
        vector<string> fields;
        stringstream lineStream(line);
        string field;
        while (getline(lineStream, field, ',')) {
            fields.push_back(trim(field));
        }

        // The file adds extra commas to short lines, so I drop the empty
        // fields at the end before checking anything else.
        while (fields.size() > 2 && fields.back().empty()) {
            fields.pop_back();
        }

        // Every course needs a number and a title.
        if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
            cout << "Line " << lineNumber << ": missing course number or title." << endl;
            hasErrors = true;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(fields[0]);
        course.courseTitle = fields[1];

        // I check for duplicates because each course number has to be unique.
        if (knownNumbers.count(course.courseNumber) > 0) {
            cout << "Line " << lineNumber << ": duplicate course number "
                 << course.courseNumber << "." << endl;
            hasErrors = true;
            continue;
        }

        // Any fields after the title are prerequisite course numbers.
        for (size_t i = 2; i < fields.size(); i++) {
            if (fields[i].empty()) {
                cout << "Line " << lineNumber << ": blank prerequisite field." << endl;
                hasErrors = true;
            } else {
                course.prerequisites.push_back(toUpper(fields[i]));
            }
        }

        pendingCourses.push_back(course);
        knownNumbers.insert(course.courseNumber);
    }
    file.close();

    // I wait until the whole file is read before checking prerequisites,
    // because a prerequisite might appear later in the file.
    for (const Course& course : pendingCourses) {
        for (const string& prerequisite : course.prerequisites) {
            if (knownNumbers.count(prerequisite) == 0) {
                cout << course.courseNumber << " lists prerequisite " << prerequisite
                     << ", which is not in the file." << endl;
                hasErrors = true;
            }
        }
    }

    if (hasErrors || pendingCourses.empty()) {
        cout << "No courses were loaded. Please fix the file and try again." << endl;
        return false;
    }

    // The file passed every check, so now I store the courses.
    for (const Course& course : pendingCourses) {
        courses.insertCourse(course);
    }
    cout << pendingCourses.size() << " courses loaded." << endl;
    return true;
}

// I use the middle course as the pivot. The file is almost in order already,
// and a pivot from the end would make quicksort slow on nearly sorted data.
int partition(vector<Course>& courses, int low, int high) {
    swap(courses[low + (high - low) / 2], courses[high]);
    string pivot = courses[high].courseNumber;

    int smallerEnd = low - 1;
    for (int i = low; i < high; i++) {
        if (courses[i].courseNumber < pivot) {
            smallerEnd++;
            swap(courses[smallerEnd], courses[i]);
        }
    }
    // I place the pivot right after every course that is smaller than it.
    swap(courses[smallerEnd + 1], courses[high]);
    return smallerEnd + 1;
}

void quickSort(vector<Course>& courses, int low, int high) {
    // A section with one course or none is already sorted.
    if (low < high) {
        int pivotIndex = partition(courses, low, high);
        quickSort(courses, low, pivotIndex - 1);
        quickSort(courses, pivotIndex + 1, high);
    }
}

// Option 2: I sort the courses by course number and print each one.
void printCourseList(const CourseHashTable& courses) {
    vector<Course> sortedCourses = courses.getAllCourses();
    quickSort(sortedCourses, 0, static_cast<int>(sortedCourses.size()) - 1);

    cout << "Here is a sample schedule:" << endl << endl;
    for (const Course& course : sortedCourses) {
        cout << course.courseNumber << ", " << course.courseTitle << endl;
    }
}

// Option 3: I print one course and the number and title of each prerequisite.
void printCourse(const CourseHashTable& courses, const string& input) {
    // I trim and uppercase the input the same way I did when loading,
    // so extra spaces or lowercase letters still find the course.
    string courseNumber = toUpper(trim(input));

    const Course* course = courses.findCourse(courseNumber);
    if (course == nullptr) {
        cout << "Course \"" << courseNumber << "\" was not found." << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->courseTitle << endl;
    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    // The file only stores prerequisite numbers, so I look each one up
    // to print its title too.
    cout << "Prerequisites:" << endl;
    for (const string& number : course->prerequisites) {
        cout << "    " << number << ", " << courses.findCourse(number)->courseTitle << endl;
    }
}

// I read the whole line and accept only digits. This way, letters or a blank
// entry show an error message instead of breaking the menu loop.
int readMenuChoice() {
    string input;
    if (!getline(cin, input)) {
        return 9;   // I exit if the input ends
    }
    input = trim(input);
    if (input.empty() || input.size() > 3) {
        return -1;
    }
    for (char letter : input) {
        if (!isdigit(static_cast<unsigned char>(letter))) {
            return -1;
        }
    }
    return stoi(input);
}

int main() {
    CourseHashTable courses;
    bool dataLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        cout << endl;
        cout << "  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  9. Exit" << endl << endl;
        cout << "What would you like to do? ";
        choice = readMenuChoice();

        if (choice == 1) {
            cout << "Enter the course file name: ";
            string fileName;
            getline(cin, fileName);
            fileName = trim(fileName);
            // Windows "Copy as path" puts quotes around the path, so I remove them.
            if (fileName.size() >= 2 && fileName.front() == '"' && fileName.back() == '"') {
                fileName = fileName.substr(1, fileName.size() - 2);
            }
            // I clear the table first so loading twice does not add duplicates.
            courses.clear();
            dataLoaded = loadCourses(fileName, courses);
        } else if (choice == 2 || choice == 3) {
            // Nothing can print until a file has been loaded.
            if (!dataLoaded) {
                cout << "Please load the course data first (option 1)." << endl;
            } else if (choice == 2) {
                printCourseList(courses);
            } else {
                cout << "What course do you want to know about? ";
                string input;
                getline(cin, input);
                printCourse(courses, input);
            }
        } else if (choice == 9) {
            cout << "Thank you for using the course planner!" << endl;
        } else if (choice == -1) {
            cout << "Please enter 1, 2, 3, or 9." << endl;
        } else {
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}
