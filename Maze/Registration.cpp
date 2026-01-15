// Alyssa Deprato, Sarayu Kandru, Samuel Volcy, Mahnoor Khan 
// Program to implement a class registration system

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
using namespace std;

const int STUIDSIZE = 5;        // 4 chars + null
const int COURSEIDSIZE = 9;     // 8 chars + null

const char STUFILE[] = "students.txt"; 
const char COURSEFILE[] = "courses.txt";

// Structure used to define a course registration
struct Course
{
    char id[COURSEIDSIZE];
    int section;
    int credit;
};

// Type definition to define the data type for the list data
typedef Course ListItemType;

// Node structure
struct Node
{
    ListItemType item;
    Node* next;
};

// Structure used to associate a student with the classes they are taking
struct Student
{
    char id[STUIDSIZE];
    Node* courses;
};


// Declared Functions 
int countStudents();
int binarySearch(Student* students, int left, int right, const char id[]);
int displaySchedule(const Node* head);
bool saveCourses(Student* students, int count);
bool removeNthCourse(Node*& head, int n);
bool readStudentId(char outId[]);
void loadCourses(Student* students, int count);
void deleteList(Node*& head);
void addCourseFront(Node*& head, const Course& course);
Student* loadStudents(int& studentCount);
// Extra functions so the Main can look cleaner/simpler
void handleSelectStudent(Student* students, int studentCount, int& selectedIndex);
void handleDisplaySchedule(Student* students, int selectedIndex);
void handleAddCourse(Student* students, int selectedIndex);
void handleRemoveCourse(Student* students, int selectedIndex);


/*
  Purpose: Counts how many student IDs exist in the students.txt file.
  Parameters: none
  Return: int: total number of student IDs found in the file
*/
int countStudents()
{
    ifstream infile(STUFILE);
    if (!infile)
    {
        cout << "Error: student file cannot be read.\n";
        exit(1);
    }

    int count = 0;
    char temp[STUIDSIZE] = "";

    while (infile >> temp)
        count++;

    infile.close();
    return count;
}


/*
  Purpose: Loads students from students.txt into a dynamic array.
           Uses countStudents() first to determine array size.
  Parameters: studentCount: receives the number of students loaded 
  Return: Student* pointer to dynamic array of Student structs
*/
Student* loadStudents(int& studentCount)
{
    studentCount = countStudents();

    Student* students = new Student[studentCount];

    ifstream infile(STUFILE);
    if (!infile)
    {
        cout << "Error: student file cannot be read.\n";
        delete[] students;
        exit(1);
    }

    for (int i = 0; i < studentCount; i++)
    {
        char buf[100] = "";
        infile >> buf;  

        strncpy_s(students[i].id, STUIDSIZE, buf, _TRUNCATE);

        students[i].courses = nullptr;
    }

    infile.close();
    return students;
}


/*
  Purpose: Recursive binary search for a student ID in sorted array
  Parameters:  students: dynamic array of student structs
                  left : left index of the search range
                  right: right index of the search range
                     ID:  student ID being searched for
  Return: int: index of found student, or -1 if not found
*/
int binarySearch(Student* students, int left, int right, const char id[])
{
    if (left > right)
        return -1;

    int mid = (left + right) / 2;

    int result = strcmp(id, students[mid].id);

    if (result == 0)
        return mid;
    else if (result < 0)
        return binarySearch(students, left, mid - 1, id);
    else
        return binarySearch(students, mid + 1, right, id);
}


/*
  Purpose: Adds a course to the front of a student's schedule.
  Parameters: head:   reference to the head pointer of the course list
              course: course structure to be added
  Return: none
*/
void addCourseFront(Node*& head, const Course& course)
{
    Node* n = new Node;
    n->item = course;
    n->next = head;
    head = n;
}


/*
  Purpose: Deletes all nodes in a student's course linked list.
  Parameters: head: reference to the head pointer of the list to delete
  Return:none
*/
void deleteList(Node*& head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}


/*
  Purpose: Displays a student's schedule and returns number of courses.
  Parameters: head: pointer to the head of the course linked list
  Return: number of courses displayed
*/
int displaySchedule(const Node* head)
{
    if (head == nullptr)
    {
        cout << "Student is not registered for any courses.\n";
        return 0;
    }

    int line = 1;
    const Node* cur = head;
    while (cur != nullptr)
    {
        cout << line << ". " << cur->item.id << "\n";
        cout << "   Sect: " << cur->item.section << "  Credit: " << cur->item.credit << "\n";
        cur = cur->next;
        line++;
    }
    return line - 1;
}


/*
  Purpose: Removes the Nth course from the list.
  Parameters: head: reference to the head pointer of the list
              n:   1-based position of the course to remove
  Return: bool:  true if removed, false if invalid
*/
bool removeNthCourse(Node*& head, int n)
{
    if (n <= 0 || head == nullptr)
        return false;

    if (n == 1)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    Node* prev = head;
    int pos = 1;

    while (prev != nullptr && pos < n - 1)
    {
        prev = prev->next;
        pos++;
    }

    if (prev == nullptr || prev->next == nullptr)
        return false;

    Node* victim = prev->next;
    prev->next = victim->next;
    delete victim;
    return true;
}


/*
  Purpose: Reads a student ID wihtout buffer issues.
           Validates that it is exactly 4 characters.
  Parameters: outId: character array that receives the validated student ID
  Return: bool: true if valid, false if invalid 
*/
bool readStudentId(char outId[])
{
    char buf[100] = "";
    cout << "Enter student ID: ";
    cin.getline(buf, 100);

    if (strlen(buf) != 4)
    {
        cout << "Incorrect ID.\n";
        return false;
    }

    strncpy_s(outId, STUIDSIZE, buf, _TRUNCATE);
    return true;
}


/*
  Purpose: Loads all course linked lists from courses.txt using END markers.
           If the file cannot be opened, the program continues.
  Parameters: students: dynamic array of Student structs
              count:    number of students in the array  
  Return: none
*/
void loadCourses(Student* students, int count)
{
    ifstream infile(COURSEFILE);
    if (!infile)
    {
        cout << "Warning: There's an error restoring the course file.\n";
        cout << "(Continuing without restored course data.)\n";
        return;
    }

    char line[100] = "";

    for (int i = 0; i < count; i++)
    {
        if (!infile.getline(line, 100))
            break;

        if (strcmp(line, "END") == 0)
            continue;

        while (true)
        {
            Course c = {};
            strncpy_s(c.id, COURSEIDSIZE, line, _TRUNCATE);

            if (!infile.getline(line, 100))
                break;
            c.section = atoi(line);

            if (!infile.getline(line, 100))
                break;
            c.credit = atoi(line);

            addCourseFront(students[i].courses, c);

            if (!infile.getline(line, 100))
                break;

            if (strcmp(line, "END") == 0)
                break;
        }
    }

    infile.close();
}


/*
  Purpose: Saves all students course linked lists to courses.txt using END markers.
  Parameters: students: dynamic array of Student structs
              count:    number of students in the array
  Return: bool: true if saved successfully, false otherwise
*/
bool saveCourses(Student* students, int count)
{
    ofstream out(COURSEFILE);
    if (!out) return false;

    for (int i = 0; i < count; i++)
    {
        Node* cur = students[i].courses;
        while (cur != nullptr)
        {
            out << cur->item.id << "\n";
            out << cur->item.section << "\n";
            out << cur->item.credit << "\n";
            cur = cur->next;
        }
        out << "END\n";
    }

    out.close();
    return true;
}

/*
  Purpose: Asks the user to enter a student ID and selects the student
           by searching the student array using a recursive binary search.
           If the ID is found, the selectedIndex is updated.
  Parameters: students:      dynamic array of Student structs
              studentCount:  number of students in the array
              selectedIndex: (in/out) index of the selected student, or -1 if not found
  Return: none
*/
void handleSelectStudent(Student* students, int studentCount, int& selectedIndex)
{
    char id[STUIDSIZE] = "";

    if (!readStudentId(id))
        return;

    selectedIndex = binarySearch(students, 0, studentCount - 1, id);

    if (selectedIndex >= 0)
        cout << "Student selected\n";
    else
        cout << "Student ID not found.\n";
}


/*
  Purpose: Displays the course schedule for the currently selected student.
  Parameters: students:       dynamic array of Student structs
              selectedIndex:  index of the currently selected student
  Return: none
*/
void handleDisplaySchedule(Student* students, int selectedIndex)
{
    if (selectedIndex < 0)
    {
        cout << "No student has been selected.\n";
        return;
    }

    cout << "Schedule for " << students[selectedIndex].id << ":\n";
    displaySchedule(students[selectedIndex].courses);
}


/*
  Purpose: Prompts the user to enter course information and adds the course
           to the selected student's schedule.
  Parameters: students:      dynamic array of Student structs
              selectedIndex: index of the currently selected student
  Return: none
*/
void handleAddCourse(Student* students, int selectedIndex)
{
    if (selectedIndex < 0)
    {
        cout << "No student has been selected.\n";
        return;
    }

    Course c = {};
    char buf[100] = "";

    cout << "Enter course ID: ";
    cin.getline(buf, 100);
    strncpy_s(c.id, COURSEIDSIZE, buf, _TRUNCATE);

    cout << "Enter section number: ";
    cin.getline(buf, 100);
    c.section = atoi(buf);

    cout << "Enter credit hours: ";
    cin.getline(buf, 100);
    c.credit = atoi(buf);

    addCourseFront(students[selectedIndex].courses, c);
    cout << "Course added\n";
}


/*
  Purpose: Displays the selected student's schedule and removes a course
           chosen by the user based on its line number.
  Parameters: students:      dynamic array of Student structs
              selectedIndex: index of the currently selected student
  Return: none
*/
void handleRemoveCourse(Student* students, int selectedIndex)
{
    if (selectedIndex < 0)
    {
        cout << "No student has been selected.\n";
        return;
    }

    cout << "Schedule for " << students[selectedIndex].id << ":\n";
    int total = displaySchedule(students[selectedIndex].courses);

    if (total > 0)
    {
        cout << "Choose course to remove: ";
        int n;
        cin >> n;
        cin.ignore(10000, '\n');

        if (removeNthCourse(students[selectedIndex].courses, n))
            cout << "Course removed\n";
    }
}


int main()
{
    int studentCount = 0;
    Student* students = loadStudents(studentCount);

    loadCourses(students, studentCount);

    int selectedIndex = -1;
    int choice;

    do
    {
        cout << "1. Select Student by ID\n";
        cout << "2. Display Selected Student's Schedule\n";
        cout << "3. Add a Course to Student's Schedule\n";
        cout << "4. Remove a Course from Student's Schedule\n";
        cout << "5. Exit\n";
        cout << endl;
        cout << "Select: ";

        if (!(cin >> choice))
        {
            cin.clear();                 
            cin.ignore(10000, '\n');     
            cout << "Invalid selection. Please enter a number 1-5.\n\n";
            continue;                   
        }
        cin.ignore(10000, '\n');        

        if (choice < 1 || choice > 5)
        {
            cout << "Invalid selection. Please enter a number 1-5.\n\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            handleSelectStudent(students, studentCount, selectedIndex);
            break;
        case 2:
            handleDisplaySchedule(students, selectedIndex);
            break;
        case 3:
            handleAddCourse(students, selectedIndex);
            break;
        case 4:
            handleRemoveCourse(students, selectedIndex);
            break;
        }

        cout << endl;

    } while (choice != 5);

    if (!saveCourses(students, studentCount))
        cout << "Warning: Unable to save course file.\n";

 
    for (int i = 0; i < studentCount; i++)
        deleteList(students[i].courses);

    delete[] students;

    return 0;
}

