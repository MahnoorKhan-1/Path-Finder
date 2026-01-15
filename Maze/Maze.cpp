/* Alyssa Deprato, Sarayu Kandru, Samuel Volcy, Mahnoor Khan
*/

// Tries to solve a maze using a recursive solution
// Shows path through the maze if one exists

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cctype>
using namespace std;

const int FILENAMESIZE = 255;
const int MAXROWS = 22;
const int MAXCOLS = 81;

// ASCII characters to use for display
const char WALL = (char)219;
const char WALLINFILE = '0';
const char START = 'S';
const char DEST = 'D';
const char EMPTY = ' ';
const char PATH = '*';
const char DEAD = 'X';

/*
 * getMaze reads a maze file, validates input,
 * loads its characters into the maze array,
 * and finds the start position.
 * startX, startY are set to the coordinates of the START character.
 */
void getMaze(char maze[][MAXCOLS], int& startX, int& startY);

/*
 * display prints the maze to the screen row by row,
 * stopping on each row at the null terminator.
 */
void display(const char maze[][MAXCOLS]);

/*
 * isValidMove determines whether a given row/col
 * is inside the maze and not a wall, path, or dead-end.
 * Returns true if movement is allowed.
 */
bool isValidMove(const char maze[][MAXCOLS], int row, int col);

/*
 * solve is the recursive maze solver function.
 * It attempts to reach DEST by exploring 4 directions.
 * Marks correct paths with PATH, failed paths with DEAD.
 * Returns true if a solution is found.
 */
bool solve(char maze[][MAXCOLS], int row, int col);

/*
 * cleanup removes leftover DEAD marks,
 * and restores START in its original location.
 */
void cleanup(char maze[][MAXCOLS], int startX, int startY);

/*
 * The main function loads the maze from a file, displays it to the user,
 * calls the recursive solver to search for a path, and then prints the
 * final maze showing either a solution or a failure.
 * It also manages user interaction such as pressing ENTER to continue.
 */

int main()
{
    char maze[MAXROWS][MAXCOLS];

    for (int r = 0; r < MAXROWS; r++)
        for (int c = 0; c < MAXCOLS; c++)
            maze[r][c] = (c == MAXCOLS - 1 ? '\0' : EMPTY);

    int startX = 0, startY = 0;

    getMaze(maze, startX, startY);

    cout << "Initial maze:\n";
    display(maze);

    cout << "\nPress ENTER to begin solving ... ";
    cin.ignore();
    cin.get();

    bool solved = solve(maze, startX, startY);

    cleanup(maze, startX, startY);

    display(maze);

    if (solved)
        cout << "\nSolution Found!\n";
    else
        cout << "\nNo solution to this maze.\n";

    return 0;
}

/*
 * isValidMove determines whether the position (row, col) is a legal place
 * for the solver to move while searching the maze.
 * Return value: True if the position is inside the maze, not a wall, not already on
 * the current path, and not marked as a dead end, otherwise false.
 */

bool isValidMove(const char maze[][MAXCOLS], int row, int col)
{
    if (row < 0 || row >= MAXROWS) return false;
    if (col < 0 || col >= MAXCOLS - 1) return false;

    char cell = maze[row][col];

    if (cell == '\0') return false;

    if (cell == WALL || cell == PATH || cell == DEAD) return false;

    return true;
}


/*
 * solve is the recursive function that searches for a path from the current
 * (row, col) position to any destination 'D' in the maze.
 * Return value:True if a destination is found from this position. False if no solution exists from this position.
 * This function marks the correct solution path with PATH ('*') and temporary
 * dead ends with DEAD ('X').
 */

bool solve(char maze[][MAXCOLS], int row, int col)
{
    if (!isValidMove(maze, row, col))
        return false;

    char& cell = maze[row][col];

    if (cell == DEST)
        return true;

    if (cell == EMPTY || cell == START)
        cell = PATH;

    if (solve(maze, row - 1, col)) return true; 
    if (solve(maze, row + 1, col)) return true; 
    if (solve(maze, row, col - 1)) return true; 
    if (solve(maze, row, col + 1)) return true; 

    if (cell == PATH)
        cell = DEAD;

    return false;
}

/*
 * display prints the maze to the screen exactly as it is stored in the array.
 * Parameter, maze - a 2D char array containing the maze, with each row ending in '\0'.
 * This function simply outputs the maze for the user to view.
 */

void display(const char maze[][MAXCOLS])
{
    // system("cls") clears the screen; only works on Windows machines
    // Comment out the next line if you are not on Windows
    system("cls");

    for (int r = 0; r < MAXROWS; r++)
    {
        int c = 0;
        while (maze[r][c] != '\0' && c < MAXCOLS)
        {
            cout << maze[r][c];
            c++;
        }
        cout << endl;
    }
}


void cleanup(char maze[][MAXCOLS], int startX, int startY)
{
    for (int r = 0; r < MAXROWS; r++)
    {
        for (int c = 0; c < MAXCOLS - 1; c++)
        {
            if (maze[r][c] == DEAD)
                maze[r][c] = EMPTY;
        }
    }

    maze[startX][startY] = START;
}

/*
 * getMaze reads a maze file entered by the user,
 * verifies that all lines are valid according to assignment rules, and loads
 * the contents into the maze array.
 * This function exits the program if the file cannot be opened, if any
 * line contains more than 80 characters, or if the file contains more than
 * 22 lines.
 */

void getMaze(char maze[][MAXCOLS], int& startX, int& startY)
{
    char filename[FILENAMESIZE];
    ifstream infile;

    cout << "Enter the maze filename (without .txt): ";
    cin >> filename;

    char fullName[FILENAMESIZE];
    int pos = 0;
    while (filename[pos] != '\0' && pos < FILENAMESIZE - 5)
    {
        fullName[pos] = filename[pos];
        pos++;
    }
    fullName[pos++] = '.';
    fullName[pos++] = 't';
    fullName[pos++] = 'x';
    fullName[pos++] = 't';
    fullName[pos] = '\0';

    infile.open(fullName);
    if (!infile)
    {
        cerr << "ERROR: Input file cannot be opened." << endl;
        exit(1);
    }

    char line[MAXCOLS + 200];
    int row = 0;
    startX = -1;
    startY = -1;

    infile.getline(line, MAXCOLS + 200);

    while (!infile.fail() || !infile.eof())
    {
        int length = 0;
        while (line[length] != '\0')
            length++;

        if (length > 80)
        {
            cerr << "ERROR: Line " << (row + 1)
                << " in input file contains more than 80 chars" << endl;
            exit(1);
        }

        if (row >= MAXROWS)
        {
            cerr << "ERROR: There are more than 22 lines in the file" << endl;
            exit(1);
        }

        int col = 0;
        while (line[col] != '\0' && col < MAXCOLS - 1)
        {
            char ch = line[col];

            if (ch == WALLINFILE)
                ch = WALL;

            maze[row][col] = ch;

            if (ch == START)
            {
                startX = row;
                startY = col;
            }

            col++;
        }

        while (col < MAXCOLS - 1)
        {
            maze[row][col] = EMPTY;
            col++;
        }

        maze[row][MAXCOLS - 1] = '\0';

        row++;

        if (infile.eof())
        {
            line[0] = '\0';      
            infile.clear();      
            infile.setstate(ios::eofbit);
            return;
        }

        infile.getline(line, MAXCOLS + 200);
    }

    infile.close();

    if (startX == -1 || startY == -1)
    {
        cerr << "ERROR: Start position not found in maze file." << endl;
        exit(1);
    }
}










