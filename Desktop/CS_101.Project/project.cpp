#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

const int MAX_ITEMS = 50;

// Parallel arrays store task information.
// The same index in each array belongs to the same task.
int taskIds[MAX_ITEMS];
string taskNames[MAX_ITEMS];
string taskSubjects[MAX_ITEMS];
string taskDueDates[MAX_ITEMS];
string taskPriorities[MAX_ITEMS];
string taskStatuses[MAX_ITEMS];
int taskCount = 0;

// Parallel arrays store study-session information.
string sessionSubjects[MAX_ITEMS];
string sessionDates[MAX_ITEMS];
int sessionDurations[MAX_ITEMS];
int sessionCount = 0;

// Function declarations
int readInteger(string prompt);
int findTaskPosition(int id);
void addTask(int* count);
void viewTasks();
void searchTask();
void updateTask();
void deleteTask();
void addStudySession(int* count);
void viewStudySessions();
void viewTasksRecursively(int index);
void viewTasksByPriority();
void saveData();
void loadData();

int main() {
    // Load saved tasks and sessions when the program starts.
    loadData();

    int choice;

    // Keep showing the menu until the user chooses Exit.
    do {
        cout << "\n===== Student Task and Study Planner =====\n";
        cout << "1. Add a task\n";
        cout << "2. View all tasks\n";
        cout << "3. Search for a task\n";
        cout << "4. Update task status\n";
        cout << "5. Delete a task\n";
        cout << "6. Add a study session\n";
        cout << "7. View study sessions\n";
        cout << "8. View tasks using recursion\n";
        cout << "9. View tasks grouped by priority\n";
        cout << "10. Save and exit\n";

        choice = readInteger("Choose an option: ");

        // The switch statement selects an action from the menu.
        switch (choice) {
            case 1:
                addTask(&taskCount);
                break;
            case 2:
                viewTasks();
                break;
            case 3:
                searchTask();
                break;
            case 4:
                updateTask();
                break;
            case 5:
                deleteTask();
                break;
            case 6:
                addStudySession(&sessionCount);
                break;
            case 7:
                viewStudySessions();
                break;
            case 8:
                if (taskCount == 0) {
                    cout << "There are no tasks to display.\n";
                } else {
                    viewTasksRecursively(0);
                }
                break;
            case 9:
                viewTasksByPriority();
                break;
            case 10:
                saveData();
                cout << "Data saved. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Enter a number from 1 to 10.\n";
        }

    } while (choice != 10);

    return 0;
}

// Read an integer. The while loop repeats if the input is invalid.
int readInteger(string prompt) {
    int value;

    cout << prompt;

    while (!(cin >> value)) {
        cout << "Please enter a valid number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Remove the leftover newline so getline() can read input correctly.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return value;
}

// Find a task by ID. Return -1 if it is not found.
int findTaskPosition(int id) {
    for (int i = 0; i < taskCount; i++) {
        if (taskIds[i] == id) {
            return i;
        }
    }

    return -1;
}

// Add a new task. The pointer updates the original task count.
void addTask(int* count) {
    if (*count >= MAX_ITEMS) {
        cout << "The task list is full.\n";
        return;
    }

    int position = *count;

    taskIds[position] = position + 1;

    cout << "Task name: ";
    getline(cin, taskNames[position]);

    cout << "Subject: ";
    getline(cin, taskSubjects[position]);

    cout << "Due date: ";
    getline(cin, taskDueDates[position]);

    cout << "Priority (Low, Medium, or High): ";
    getline(cin, taskPriorities[position]);

    taskStatuses[position] = "Pending";

    // Increase the original count using the pointer.
    (*count)++;

    cout << "Task added with ID " << taskIds[position] << ".\n";
}

// Display all tasks using a for loop.
void viewTasks() {
    if (taskCount == 0) {
        cout << "There are no tasks.\n";
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        cout << "\nTask ID: " << taskIds[i] << "\n";
        cout << "Name: " << taskNames[i] << "\n";
        cout << "Subject: " << taskSubjects[i] << "\n";
        cout << "Due date: " << taskDueDates[i] << "\n";
        cout << "Priority: " << taskPriorities[i] << "\n";
        cout << "Status: " << taskStatuses[i] << "\n";
    }
}

// Search for a task and display its information.
void searchTask() {
    int id = readInteger("Enter the task ID to search: ");
    int position = findTaskPosition(id);

    if (position == -1) {
        cout << "Task not found.\n";
    } else {
        cout << "Name: " << taskNames[position] << "\n";
        cout << "Subject: " << taskSubjects[position] << "\n";
        cout << "Due date: " << taskDueDates[position] << "\n";
        cout << "Priority: " << taskPriorities[position] << "\n";
        cout << "Status: " << taskStatuses[position] << "\n";
    }
}

// Update the status of a task.
void updateTask() {
    int id = readInteger("Enter the task ID to update: ");
    int position = findTaskPosition(id);

    if (position == -1) {
        cout << "Task not found.\n";
    } else {
        cout << "Enter new status (Pending or Completed): ";
        getline(cin, taskStatuses[position]);
        cout << "Task status updated.\n";
    }
}

// Delete a task and shift later tasks to fill its position.
void deleteTask() {
    int id = readInteger("Enter the task ID to delete: ");
    int position = findTaskPosition(id);

    if (position == -1) {
        cout << "Task not found.\n";
        return;
    }

    for (int i = position; i < taskCount - 1; i++) {
        taskIds[i] = taskIds[i + 1];
        taskNames[i] = taskNames[i + 1];
        taskSubjects[i] = taskSubjects[i + 1];
        taskDueDates[i] = taskDueDates[i + 1];
        taskPriorities[i] = taskPriorities[i + 1];
        taskStatuses[i] = taskStatuses[i + 1];
    }

    taskCount--;

    // Give the remaining tasks IDs in order again.
    for (int i = 0; i < taskCount; i++) {
        taskIds[i] = i + 1;
    }

    cout << "Task deleted.\n";
}

// Add a study session. The pointer updates the original session count.
void addStudySession(int* count) {
    if (*count >= MAX_ITEMS) {
        cout << "The study-session list is full.\n";
        return;
    }

    cout << "Subject: ";
    getline(cin, sessionSubjects[*count]);

    cout << "Study date: ";
    getline(cin, sessionDates[*count]);

    sessionDurations[*count] =
        readInteger("Duration in minutes: ");

    (*count)++;

    cout << "Study session added.\n";
}

// Display all study sessions.
void viewStudySessions() {
    cout << "There are no study sessions.\n";
    cout << sessionCount << " study sessions found.\n";
    if (sessionCount == 0) {
        cout << "There are no study sessions.\n";
        return;
    }

    for (int i = 0; i < sessionCount; i++) {
        cout << "\nSession " << i + 1 << "\n";
        cout << "Subject: " << sessionSubjects[i] << "\n";
        cout << "Date: " << sessionDates[i] << "\n";
        cout << "Duration: " << sessionDurations[i] << " minutes\n";
    }
}

// Display tasks with recursion instead of a loop.
void viewTasksRecursively(int index) {
    // Base case: stop when all tasks have been displayed.
    if (index >= taskCount) {
        return;
    }

    cout << "\nTask ID: " << taskIds[index] << "\n";
    cout << "Name: " << taskNames[index] << "\n";
    cout << "Subject: " << taskSubjects[index] << "\n";
    cout << "Due date: " << taskDueDates[index] << "\n";
    cout << "Priority: " << taskPriorities[index] << "\n";
    cout << "Status: " << taskStatuses[index] << "\n";

    // Call the same function for the next task.
    viewTasksRecursively(index + 1);
}

// Show tasks grouped by priority.
// The outer loop selects a priority; the inner loop checks every task.
// These two loops are an example of nested loops.
void viewTasksByPriority() {
    if (taskCount == 0) {
        cout << "There are no tasks.\n";
        return;
    }

    string priorityOptions[3] = {"Low", "Medium", "High"};

    for (int p = 0; p < 3; p++) {
        cout << "\n--- " << priorityOptions[p] << " Priority Tasks ---\n";

        bool found = false;

        for (int i = 0; i < taskCount; i++) {
            if (taskPriorities[i] == priorityOptions[p]) {
                cout << "ID: " << taskIds[i]
                     << " | " << taskNames[i]
                     << " | " << taskSubjects[i]
                     << " | " << taskStatuses[i] << "\n";
                found = true;
            }
        }

        if (found == false) {
            cout << "No tasks in this priority group.\n";
        }
    }
}

// Save all task and study-session information in text files.
void saveData() {
    ofstream taskFile("tasks.txt");
    ofstream sessionFile("sessions.txt");

    if (!taskFile || !sessionFile) {
        cout << "Error: Could not open a file for saving.\n";
        return;
    }

    // Save each task as six separate lines.
    for (int i = 0; i < taskCount; i++) {
        taskFile << taskIds[i] << "\n";
        taskFile << taskNames[i] << "\n";
        taskFile << taskSubjects[i] << "\n";
        taskFile << taskDueDates[i] << "\n";
        taskFile << taskPriorities[i] << "\n";
        taskFile << taskStatuses[i] << "\n";
    }

    // Save each study session as three separate lines.
    for (int i = 0; i < sessionCount; i++) {
        sessionFile << sessionSubjects[i] << "\n";
        sessionFile << sessionDates[i] << "\n";
        sessionFile << sessionDurations[i] << "\n";
    }

    cout << "Tasks and study sessions saved to files.\n";
}

// Load saved tasks and sessions when the program starts.
void loadData() {
    ifstream taskFile("tasks.txt");

    // Read task records until the file ends or the array is full.
    while (taskCount < MAX_ITEMS && taskFile >> taskIds[taskCount]) {
        taskFile.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(taskFile, taskNames[taskCount]);
        getline(taskFile, taskSubjects[taskCount]);
        getline(taskFile, taskDueDates[taskCount]);
        getline(taskFile, taskPriorities[taskCount]);
        getline(taskFile, taskStatuses[taskCount]);

        taskCount++;
    }

    ifstream sessionFile("sessions.txt");

    // Read study sessions until the file ends or the array is full.
    while (sessionCount < MAX_ITEMS &&
           getline(sessionFile, sessionSubjects[sessionCount])) {

        if (!getline(sessionFile, sessionDates[sessionCount])) {
            break;
        }

        if (!(sessionFile >> sessionDurations[sessionCount])) {
            break;
        }

        sessionFile.ignore(numeric_limits<streamsize>::max(), '\n');
        sessionCount++;
    }
}