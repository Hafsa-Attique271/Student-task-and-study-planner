#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

const int MAX = 100;

struct Task
{
    string taskName;
    string subject;
    int Credit_Hours;
    int daysLeft;
    int taskType;
    bool completed;
};

// Return task type as a name
string getTaskType(int type)
{
    if (type == 1)
        return "Assignment";
    else if (type == 2)
        return "Quiz";
    else if (type == 3)
        return "Midterm";
    else
        return "Final";
}

// Calculate priority score
double calculatePriority(Task t)
{
    return (t.Credit_Hours * 10.0) +
           (100.0 / (t.daysLeft + 1));
}

// Add a new task
void addTask(Task tasks[], int &total)
{
    if (total >= MAX)
    {
        cout << "\nTask limit reached!\n";
        return;
    }

    cout << "\nEnter task name: ";
    getline(cin, tasks[total].taskName);

    cout << "Enter subject name: ";
    getline(cin, tasks[total].subject);

    cout << "\nSelect task type:\n";
    cout << "1. Assignment\n";
    cout << "2. Quiz\n";
    cout << "3. Midterm\n";
    cout << "4. Final\n";

    cout << "Enter your choice: ";
    cin >> tasks[total].taskType;

    while (tasks[total].taskType < 1 ||
           tasks[total].taskType > 4)
    {
        cout << "Enter a number between 1 and 4: ";
        cin >> tasks[total].taskType;
    }

    cout << "Enter credit hours (1-6): ";
    cin >> tasks[total].Credit_Hours;

    while (tasks[total].Credit_Hours < 1 ||
           tasks[total].Credit_Hours > 6)
    {
        cout << "Enter credit hours between 1 and 6: ";
        cin >> tasks[total].Credit_Hours;
    }

    cout << "Enter days remaining until deadline: ";
    cin >> tasks[total].daysLeft;

    while (tasks[total].daysLeft < 0)
    {
        cout << "Enter a valid number of days: ";
        cin >> tasks[total].daysLeft;
    }

    tasks[total].completed = false;
    total++;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nTask added successfully!\n";
}

// View all tasks
void viewTasks(Task tasks[], int total)
{
    if (total == 0)
    {
        cout << "\nNo tasks available.\n";
        return;
    }

    cout << "\n================ ALL TASKS ================\n";

    cout << left
         << setw(5) << "No."
         << setw(22) << "Task Name"
         << setw(17) << "Subject"
         << setw(14) << "Task Type"
         << setw(10) << "Credits"
         << setw(10) << "Days"
         << "Status\n";

    cout << string(90, '-') << endl;

    for (int i = 0; i < total; i++)
    {
        cout << left
             << setw(5) << i + 1
             << setw(22) << tasks[i].taskName
             << setw(17) << tasks[i].subject
             << setw(14) << getTaskType(tasks[i].taskType)
             << setw(10) << tasks[i].Credit_Hours
             << setw(10) << tasks[i].daysLeft;

        if (tasks[i].completed)
            cout << "Completed";
        else
            cout << "Pending";

        cout << endl;
    }
}

// Display tasks according to priority
void viewPriority(Task tasks[], int total)
{
    Task pending[MAX];
    int count = 0;

    // Copy only pending tasks
    for (int i = 0; i < total; i++)
    {
        if (tasks[i].completed == false)
        {
            pending[count] = tasks[i];
            count++;
        }
    }

    if (count == 0)
    {
        cout << "\nNo pending tasks available.\n";
        return;
    }

    // Sort tasks using bubble sort
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            bool swapTask = false;

            // Task type gets the highest priority
            if (pending[j].taskType < pending[j + 1].taskType)
            {
                swapTask = true;
            }

            // If task types are equal, compare priority scores
            else if (pending[j].taskType == pending[j + 1].taskType)
            {
                if (calculatePriority(pending[j]) <
                    calculatePriority(pending[j + 1]))
                {
                    swapTask = true;
                }
            }

            // Swap tasks if needed
            if (swapTask)
            {
                Task temp = pending[j];
                pending[j] = pending[j + 1];
                pending[j + 1] = temp;
            }
        }
    }

    cout << "\n============= PRIORITY TASK LIST =============\n";

    cout << left
         << setw(7) << "Rank"
         << setw(22) << "Task Name"
         << setw(17) << "Subject"
         << setw(13) << "Type"
         << setw(9) << "Credits"
         << setw(8) << "Days"
         << "Score\n";

    cout << string(90, '-') << endl;

    for (int i = 0; i < count; i++)
    {
        cout << left
             << setw(7) << i + 1
             << setw(22) << pending[i].taskName
             << setw(17) << pending[i].subject
             << setw(13) << getTaskType(pending[i].taskType)
             << setw(9) << pending[i].Credit_Hours
             << setw(8) << pending[i].daysLeft
             << fixed << setprecision(2)
             << calculatePriority(pending[i])
             << endl;
    }
}

// Search tasks by subject
void searchTask(Task tasks[], int total)
{
    if (total == 0)
    {
        cout << "\nNo tasks available.\n";
        return;
    }

    string searchSubject;
    bool found = false;

    cout << "\nEnter subject name: ";
    getline(cin, searchSubject);

    for (int i = 0; i < total; i++)
    {
        if (tasks[i].subject == searchSubject)
        {
            cout << "\nTask Name: " << tasks[i].taskName;
            cout << "\nTask Type: " << getTaskType(tasks[i].taskType);
            cout << "\nCredit Hours: " << tasks[i].Credit_Hours;
            cout << "\nDays Left: " << tasks[i].daysLeft;
            cout << "\nStatus: ";

            if (tasks[i].completed)
                cout << "Completed\n";
            else
                cout << "Pending\n";

            found = true;
        }
    }

    if (!found)
        cout << "\nNo tasks found for this subject.\n";
}

// Mark a task as completed
void completeTask(Task tasks[], int total)
{
    if (total == 0)
    {
        cout << "\nNo tasks available.\n";
        return;
    }

    viewTasks(tasks, total);

    int num;

    cout << "\nEnter task number to complete: ";
    cin >> num;

    if (num >= 1 && num <= total)
    {
        if (tasks[num - 1].completed == false)
        {
            tasks[num - 1].completed = true;
            cout << "\nTask marked as completed!\n";
        }
        else
        {
            cout << "\nThis task is already completed.\n";
        }
    }
    else
    {
        cout << "\nInvalid task number.\n";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Delete a task
void deleteTask(Task tasks[], int &total)
{
    if (total == 0)
    {
        cout << "\nNo tasks available.\n";
        return;
    }

    viewTasks(tasks, total);

    int num;

    cout << "\nEnter task number to delete: ";
    cin >> num;

    if (num >= 1 && num <= total)
    {
        for (int i = num - 1; i < total - 1; i++)
        {
            tasks[i] = tasks[i + 1];
        }

        total--;

        cout << "\nTask deleted successfully!\n";
    }
    else
    {
        cout << "\nInvalid task number.\n";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Display study summary
void studySummary(Task tasks[], int total)
{
    int completed = 0;
    int pending = 0;

    for (int i = 0; i < total; i++)
    {
        if (tasks[i].completed)
            completed++;
        else
            pending++;
    }

    cout << "\n============= STUDY SUMMARY =============\n";

    cout << "Total Tasks: " << total << endl;
    cout << "Completed Tasks: " << completed << endl;
    cout << "Pending Tasks: " << pending << endl;
}

// Main function
int main()
{
    Task tasks[MAX];

    int total = 0;
    int choice;

    do
    {
        cout << "\n========================================\n";
        cout << "        STUDY MANAGEMENT SYSTEM\n";
        cout << "========================================\n";

        cout << "1. Add a New Task\n";
        cout << "2. View All Tasks\n";
        cout << "3. View Tasks According to Priority\n";
        cout << "4. Search Tasks by Subject\n";
        cout << "5. Mark Task as Completed\n";
        cout << "6. Delete a Task\n";
        cout << "7. View Study Summary\n";
        cout << "8. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cout << "\nInvalid input! Enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
                addTask(tasks, total);
                break;

            case 2:
                viewTasks(tasks, total);
                break;

            case 3:
                viewPriority(tasks, total);
                break;

            case 4:
                searchTask(tasks, total);
                break;

            case 5:
                completeTask(tasks, total);
                break;

            case 6:
                deleteTask(tasks, total);
                break;

            case 7:
                studySummary(tasks, total);
                break;

            case 8:
                cout << "\nThank you for using Study Management System!\n";
                cout << "Stay organized and keep studying!\n";
                break;

            default:
                cout << "\nInvalid choice! Select from 1 to 8.\n";
        }

    } while (choice != 8);

    return 0;
}