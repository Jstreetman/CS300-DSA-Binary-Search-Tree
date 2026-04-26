
// File        : ProjectTwo.cpp
// Author      : ABCU Advising Program
// Student    : Jonathan Streetman
// Description : Course planner using a Binary Search Tree (BST) to store
//               course data.


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;


// Course structure to hold course information

struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// BST Node structure
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Constructor
    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Binary Search Tree class
class BinarySearchTree {

private:
    Node* root;

    // Private helper to recursively insert a node
    Node* addNode(Node* node, Course course);

    // Private helper for inorder traversal (prints sorted)
    void inOrder(Node* node);

    // Private helper to recursively search for a course
    Node* searchNode(Node* node, string courseNumber);

    // Private helper to destroy the tree and free memory
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();
    void Insert(Course course);
    void PrintCourseList();
    Course Search(string courseNumber);
    bool IsEmpty();
};


// BST Constructor

BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}


// BST Destructor - frees all allocated memory

BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}


// Recursively destroy the tree to prevent memory leaks

void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}


// Insert a course into the BST

void BinarySearchTree::Insert(Course course) {
    root = addNode(root, course);
}


// Recursively add a node to the BST in the correct position

Node* BinarySearchTree::addNode(Node* node, Course course) {
    // If this position is empty, create a new node here
    if (node == nullptr) {
        return new Node(course);
    }

    // If the course number is less, go left
    if (course.courseNumber < node->course.courseNumber) {
        node->left = addNode(node->left, course);
    }
    // If the course number is greater, go right
    else if (course.courseNumber > node->course.courseNumber) {
        node->right = addNode(node->right, course);
    }

    return node;
}


// Print all courses in alphanumeric order using inorder traversal

void BinarySearchTree::PrintCourseList() {
    inOrder(root);
}


// Inorder traversal prints nodes in sorted alophanumeric order

void BinarySearchTree::inOrder(Node* node) {
    if (node == nullptr) {
        return;
    }

    // Visit left subtree first
    inOrder(node->left);

    // Print current node
    cout << node->course.courseNumber << ", " << node->course.courseName << endl;

    // Visit right subtree
    inOrder(node->right);
}


// Search for a course by course number (case-insensitive)
Course BinarySearchTree::Search(string courseNumber) {
    Node* result = searchNode(root, courseNumber);

    if (result != nullptr) {
        return result->course;
    }

    // Return an empty course if not found
    Course emptyCourse;
    return emptyCourse;
}


// Recursively search the BST for a matching course number
 
Node* BinarySearchTree::searchNode(Node* node, string courseNumber) {
    if (node == nullptr) {
        return nullptr;
    }

    if (courseNumber == node->course.courseNumber) {
        return node;
    }

    if (courseNumber < node->course.courseNumber) {
        return searchNode(node->left, courseNumber);
    }
    else {
        return searchNode(node->right, courseNumber);
    }
}


// Check if the BST is empty

bool BinarySearchTree::IsEmpty() {
    return root == nullptr;
}


// Helper function to convert a string to uppercase for case-insensitive
// comparison when the user types a course number

string toUpper(string str) {
    for (unsigned int i = 0; i < str.length(); i++) {
        str[i] = toupper(str[i]);
    }
    return str;
}


// Helper function to trim leading and trailing whitespace from a string

string trim(string str) {
    // Find the first non-whitespace character
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    // Find the last non-whitespace character
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}


// Split a line by commdas into a vector of tokens

vector<string> splitLine(string line, char delimiter) {
    vector<string> tokens;
    stringstream ss(line);
    string token;

    while (getline(ss, token, delimiter)) {
        token = trim(token);
        if (!token.empty()) {
            tokens.push_back(token);
        }
    }

    return tokens;
}


// Load course data from a CSV file into the BST
// File format: courseNumber,courseName,prereq1,prereq2,...

void loadCourses(string filePath, BinarySearchTree* bst) {
    ifstream file(filePath);

    // Check if the file opened successfully
    if (!file.is_open()) {
        cout << "Error: Could not open file " << filePath << endl;
        return;
    }

    // First pass: read all lines and collect valid course numbers
    vector<string> allLines;
    vector<string> validCourseNumbers;
    string line;

    while (getline(file, line)) {
        // Skip empty lines
        if (trim(line).empty()) {
            continue;
        }
        allLines.push_back(line);
    }

    file.close();

    // Collect all valid course numbers from the file
    for (unsigned int i = 0; i < allLines.size(); i++) {
        vector<string> tokens = splitLine(allLines[i], ',');

        // Each line must have at least a course number and course name
        if (tokens.size() < 2) {
            cout << "Error: Line " << (i + 1) << " does not have enough data, skipping." << endl;
            continue;
        }

        validCourseNumbers.push_back(tokens[0]);
    }

    // Second pass create course objects and insert into BST
    for (unsigned int i = 0; i < allLines.size(); i++) {
        vector<string> tokens = splitLine(allLines[i], ',');

        // Skip lines that don't have enough data
        if (tokens.size() < 2) {
            continue;
        }

        // Create a new course object
        Course course;
        course.courseNumber = tokens[0];
        course.courseName = tokens[1];

        // Add any prerequisites (tokens after the first two)
        for (unsigned int j = 2; j < tokens.size(); j++) {
            course.prerequisites.push_back(tokens[j]);
        }

        // Validate that each prerequisite exists in the file
        for (unsigned int j = 0; j < course.prerequisites.size(); j++) {
            bool found = false;

            for (unsigned int k = 0; k < validCourseNumbers.size(); k++) {
                if (validCourseNumbers[k] == course.prerequisites[j]) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Warning: Prerequisite " << course.prerequisites[j]
                     << " for course " << course.courseNumber
                     << " was not found in the file." << endl;
            }
        }

        // Insert the course into the BST
        bst->Insert(course);
    }

    cout << "Data loaded successfully." << endl;
}


// Display the menu options

void displayMenu() {
    cout << endl;
    cout << "  1. Load Data Structure." << endl;
    cout << "  2. Print Course List." << endl;
    cout << "  3. Print Course." << endl;
    cout << "  9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}


// Main function - entry point for the ABCU Course Planner

int main() {

    // Create the BST to hold course objects
    BinarySearchTree* bst = new BinarySearchTree();
    bool dataLoaded = false;

    string choice;
    string fileName;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    // Main program loop
    while (true) {
        displayMenu();
        getline(cin, choice);

        // Trim whitespace from user input
        choice = trim(choice);

        if (choice == "1") {
            // Option 1: Load data from file
            cout << "Enter the file name: ";
            getline(cin, fileName);
            fileName = trim(fileName);

            // If user just presses enter, use default file name
            if (fileName.empty()) {
                fileName = "course_data.csv";
            }

            // Create a fresh BST (in case data was loaded before)
            delete bst;
            bst = new BinarySearchTree();
            dataLoaded = false;

            loadCourses(fileName, bst);

            // Check if data was actually loaded
            if (!bst->IsEmpty()) {
                dataLoaded = true;
            }
        }
        else if (choice == "2") {
            // Option 2: Print all courses in alphanumeric order
            if (!dataLoaded) {
                cout << "No data loaded. Please select option 1 first." << endl;
            }
            else {
                cout << "Here is a sample schedule:" << endl;
                cout << endl;
                bst->PrintCourseList();
            }
        }
        else if (choice == "3") {
            // Option 3: Print individual course info and prerequisites
            if (!dataLoaded) {
                cout << "No data loaded. Please select option 1 first." << endl;
            }
            else {
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);
                courseNumber = trim(courseNumber);

                // Convert to uppercase so search is case-insensitive
                courseNumber = toUpper(courseNumber);

                Course course = bst->Search(courseNumber);

                if (course.courseNumber.empty()) {
                    cout << "Course " << courseNumber << " not found." << endl;
                }
                else {
                    // Print course number and name
                    cout << course.courseNumber << ", " << course.courseName << endl;

                    // Print prerequisites with course numbers and titles
                    if (!course.prerequisites.empty()) {
                        cout << "Prerequisites: " << endl;
                        for (unsigned int i = 0; i < course.prerequisites.size(); i++) {
                            // Look up each prerequisite in the BST to get its title
                            Course prereqCourse = bst->Search(course.prerequisites[i]);
                            if (!prereqCourse.courseNumber.empty()) {
                                cout << "  " << prereqCourse.courseNumber << ", " << prereqCourse.courseName << endl;
                            }
                            else {
                                // If prerequisite not found in tree, just print the number
                                cout << "  " << course.prerequisites[i] << endl;
                            }
                        }
                    }
                }
            }
        }
        else if (choice == "9") {
            // Option 9: Exit the program
            cout << "Thank you for using the course planner!" << endl;
            break;
        }
        else {
            // Invalid input - display error message
            cout << choice << " is not a valid option." << endl;
        }
    }

    // Clean up memory
    delete bst;

    return 0;
}
