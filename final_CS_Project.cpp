//COMMIT BY 2026228

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

const int MAX = 100;

struct Task
{
    string taskName; //initiallizing variables by names
    string subject;
    int Credit_Hours;
    int daysLeft;
    int taskType;
    bool completed;
};

string getTaskType(int type)
{
    if (type == 1) //declaring and intiallizing the types of tasks
        return "Assignment";
    else if (type == 2)
        return "Quiz";
    else if (type == 3)
        return "Midterm";
    else
        return "Final";
}

//from 2026271:

// Calculate priority score
double calculatePriority(Task t)
{
    return (t.Credit_Hours * 10.0) +
           (100.0 / (t.daysLeft + 1));
}
void addTask(Task tasks[], int &total)
{
    if (total >= MAX) //LIMIT OF ADDING TASKS EXSIST
    {
        cout << "\nTask limit reached!\n";
        return;
    }

    cout << "\nEnter task name: ";
    getline(cin, tasks[total].taskName);

    cout << "Enter subject name: ";
    getline(cin, tasks[total].subject);

    cout << "\nSelect task type:\n"; //IT WILL SOW USER THE TYPE OF TASKS AVAILABLE
    cout << "1. Assignment\n";
    cout << "2. Quiz\n";
    cout << "3. Midterm\n";
    cout << "4. Final\n";

    cout << "Enter your choice: "; //asking user the task type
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
        cin >> tasks[total].Credit_Hours; //ASKING ABOUT CREDIT HOURS
    }

    cout << "Enter days remaining until deadline: ";
    cin >> tasks[total].daysLeft; //ASKING ABOUT DAYS TO DEADLINE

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
//COMMIT BY 2026228
// View all tasks
void viewTasks(Task tasks[], int total)
{
    if (total == 0) // IF NO TASKS ARE STORED, SHOW THE MESSAGE AND EXIT THE FUNCTION
    {
        cout << "No tasks available."<<endl;
        return;
    }

    cout << "================ ALL TASKS ================"<<endl;
    // PRINT TABLE HEADINGS
    // LEFT ALIGNS THE TEXT, AND SETW() GIVES EACH COLUMN A FIXED WIDTH
    cout << left
         << setw(5) << "No."
         << setw(22) << "Task Name"
         << setw(17) << "Subject"
         << setw(14) << "Task Type"
         << setw(10) << "Credits"
         << setw(10) << "Days"
         << "Status\n";

    cout << string(90, '-') << endl; // PRINT A LINE OF 90 DASHES TO SEPARATE THE HEADINGS FROM THE DATA

    for (int i = 0; i < total; i++) // LOOP THROUGH ALL STORED TASKS, ONE BY ONE
    {
        /* PRINT ONE ROW: SERIAL NUMBER, NAME, SUBJECT, TYPE, CREDIT HOURS AND DAYS LEFT
         i + 1 IS USED SO THE NUMBERING STARTS FROM 1 INSTEAD OF 0
        getTaskType() CONVERTS THE STORED TYPE INTO READABLE TEXT*/
        cout << left
             << setw(5) << i + 1
             << setw(22) << tasks[i].taskName
             << setw(17) << tasks[i].subject
             << setw(14) << getTaskType(tasks[i].taskType)
             << setw(10) << tasks[i].Credit_Hours
             << setw(10) << tasks[i].daysLeft;

        if (tasks[i].completed)
            cout << "Completed"; // TASK IS DONE
        else
            cout << "Pending"; // TASK IS NOT DONE YET

        cout << endl;
    }
}

// RECURSION: keep asking until the number is within the allowed range
int readNumber(int low, int high)
{
    int value;
    if (cin >> value && value >= low && value <= high)
        return value;          // base case: valid input

    if (cin.eof())
        exit(0);               // no more input available

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input, try again: ";
    return readNumber(low, high);   // recursive call
}

// POINTERS: tasks points to the first element, total points to the count in main
void addTask(Task *tasks, int *total)
{
    if (*total >= MAX)
    {
        cout << "\nTask limit reached!\n";
        return;
    }

    Task *t = tasks + *total;   // pointer to the next empty slot

    cout << "\nEnter task name: ";
    getline(cin, t->taskName);

    cout << "Enter subject name: ";
    getline(cin, t->subject);

    cout << "\nSelect task type:\n";
    cout << "1. Assignment\n";
    cout << "2. Quiz\n";
    cout << "3. Midterm\n";
    cout << "4. Final\n";

    cout << "Enter your choice: ";
    t->taskType = readNumber(1, 4);

    cout << "Enter credit hours (1-6): ";
    t->Credit_Hours = readNumber(1, 6);

    cout << "Enter days remaining until deadline: ";
    t->daysLeft = readNumber(0, numeric_limits<int>::max() - 1);

    t->completed = false;
    (*total)++;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nTask added successfully!\n";
}
// RECURSION: print one row, then print the remaining rows //recursion using its base case is being called over here
void printRows(ostream &out, const Task *t, const Task *end, int number) //variables and pointers are being called over here
{
    if (t == end)              //base case of our recursion
        return;                //if and when  base case is true

    out << left                //jumps to the recursive case
         << setw(5) << number                //allignment of our output on the screen
         << setw(22) << t->taskName        //allignment of our output on the screen
         << setw(17) << t->subject            //allignment of our output on the screen
         << setw(14) << getTaskType(t->taskType)    //allignment of our output on the screen
         << setw(10) << t->Credit_Hours            //allignment of our output on the screen
         << setw(10) << t->daysLeft            //allignment of our output on the screen
         << (t->completed ? "Completed" : "Pending") << endl;         //allignment of our output on the screen

    printRows(out, t + 1, end, number + 1); //printing out on screen
}

// writes the table to the screen (cout) or to a file
void writeTable(ostream &out, const Task *tasks, int total)
{
    out << "================ ALL TASKS ================"<<endl; //output table

    out << left   //working on the allignment of the text
         << setw(5) << "No." //no of tasks
         << setw(22) << "Task Name" //name if the task user have entered
         << setw(17) << "Subject"  //subject of the student
         << setw(14) << "Task Type"  //type of the task
         << setw(10) << "Credits"   //no of credit hours
         << setw(10) << "Days"    //days left to deadline
         << "Status\n";     //status

    out << string(90, '-') << endl;  //output

    printRows(out, tasks, tasks + total, 1);  //row printing
}
//date: 18-dec-2026

// function to filter and display pending tasks in order of priority

void viewPriority(Task tasks[], int total)
{
    Task pending[MAX]; // arrays to store only incompeleted tasks
    int count = 0; // counter for pending tasks

    // loop through all tasks and copy only the ones that are not completed yet 

    for (int i = 0; i < total; i++)
    {
        if (!tasks[i].completed)
        {
            pending[count] = tasks[i];
            count++;
        }
    }

    // check if there are any pending tasks to display

    if (count == 0)
    {
        cout <<"No pending tasks available."<<endl;
        return;
    }

    
    //sort the pending tasks based on priority score and task type using bubble sort algorithm
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            bool swapTask = false; //flag to indicate if a swap is needed

            // first compare task types, if the current task has a lower type than the next task, then swap them
            if (pending[j].taskType < pending[j + 1].taskType)
            {
                swapTask = true;
            }

            // If both tasks have the same type, compare their priority scores and swap if needed
    
            else if (pending[j].taskType == pending[j + 1].taskType)
            {
                // higher priority tasks should come first
                if (calculatePriority(pending[j]) <
                    calculatePriority(pending[j + 1]))
                {
                    swapTask = true;
                }
            }

            // Swap the two task if they are in the wrong order based on the above comparisonsG
            if (swapTask)
            {
                Task temp = pending[j];
                pending[j] = pending[j + 1];
                pending[j + 1] = temp;
            }
        }
    }

    cout << "============= PRIORITY TASK LIST ============="<<endl; //it will display the priorty task list 

    cout << left
         << setw(7) << "Rank"
         << setw(22) << "Task Name"
         << setw(17) << "Subject"
         << setw(13) << "Type"
         << setw(9) << "Credits"
         << setw(8) << "Days"
         << "Score";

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
void searchTask(Task tasks[], int total)
{
    if (total == 0) //no task is listed
    {
        cout << "\nNo tasks available.\n";
        return;
    }

    string searchSubject;
    bool found = false;

    cout << "\nEnter subject name: ";
    getline(cin, searchSubject); //user input the subject name to search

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

    if (!found) //searching tasks
        cout << "\nNo tasks found for this subject.\n";
}

//COMMIT BY 2026228
// Marking a task as completed
void completeTask(Task tasks[],int total)
{
    if (total==0) //IF NO TASKS ARE STORED, SHOW A MESSAGE AND EXIT THE FUNCTION
    {
        cout <<"No tasks available."<<endl;
        return;
    }

    viewTasks(tasks, total); //SHOW ALL TASKS FIRST SO THE USER CAN SEE THE TASK NUMBERS

    int num; //STORES THE TASK NUMBER ENTERED BY THE USER

    cout << "Enter task number to complete: "<<endl;
    cin >> num;

    if (num >= 1 && num <= total) //CHECK THAT THE NUMBER IS WITHIN THE VALID RANGE (1 TO TOTAL)
    {
        /*num - 1 IS USED BECAUSE ARRAY INDEXES START FROM 0, BUT THE USER SEES NUMBERS FROM 1
        CHECK IF THE TASK IS NOT ALREADY COMPLETED*/
        if (tasks[num - 1].completed==false)
        {
            tasks[num - 1].completed=true; //CHANGE THE STATUS TO COMPLETED
            cout << "Task marked as completed!"<<endl;
        }
        else
        {
            cout << "This task is already completed."<<endl; //TASK WAS ALREADY MARKED COMPLETED EARLIER
        }
    }
    else
    {
        cout << "Invalid task number."<<endl; //NUMBER IS LESS THAN 1 OR GREATER THAN TOTAL
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); //REMOVE THE LEFTOVER ENTER KEY FROM THE INPUT BUFFER AFTER READING THE NUMBER
}


//date: 19-dec-2026

// function to delete a task from the list based on its index
void deleteTask(Task tasks[], int &total)
{
    //check if there are any tasks to delete
    if (total == 0)
    {
        cout << "No tasks available."<<endl ;
        return;
    }

    // show all tasks to the user before asking for the task number to delete

    viewTasks(tasks, total);

    int num;

    cout << "\nEnter task number to delete: ";
    cin >> num;
 
    //check if the user entered a valid task number and delete the task if it is valid, otherwise display an error message
    if (num >= 1 && num <= total)
    {
        // shift all tasks after the deleted task one position to the left to fill the gap
        for (int i = num - 1; i < total - 1; i++)
        {
            tasks[i] = tasks[i + 1];
        }
        //decrease the tatal task count by 1 

        total--;

        cout << "Task deleted successfully!"<<endl;
    }else
    {
        cout << "You entered the invalid task number."<<endl;
    }

    // clear leftover newline from input buffer 
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


void studySummary(Task tasks[], int total)
{
    int completed = 0;
    int pending = 0;

    for (int i = 0; i < total; i++)
    {
        if (tasks[i].completed)
            completed++; //increment to the number of tasks completed
        else
            pending++; //else it will increment to the pending tasks list
    }

    cout << "\n============= STUDY SUMMARY =============\n";

    cout << "Total Tasks: " << total << endl; //SHOWS THE TOTAL TASK SCEDULED
    cout << "Completed Tasks: " << completed << endl; //SHOWS THE NUMBER OF TASKS COMPLETED
    cout << "Pending Tasks: " << pending << endl; //SHOWS THE NUMBER OF TASK COMPLETED
}
//Commit by 2026228
// Save all tasks to a text file
void saveTasks(Task tasks[], int total)
{
    ofstream file("tasks.txt");
    if (!file.is_open())
    {
        cout << "Could not save tasks.\n";
        return;
    }

    for (int i = 0; i < total; i++)
    {
        file << quoted(tasks[i].taskName) << ' '
             << quoted(tasks[i].subject) << ' '
             << tasks[i].Credit_Hours << ' '
             << tasks[i].daysLeft << ' '
             << tasks[i].taskType << ' '
             << tasks[i].completed << '\n';
    }
    file.close();
    if (!file)
        cout << "Error while saving tasks.\n";
}

// Load saved tasks when the program starts
void loadTasks(Task tasks[], int &total)
{
    ifstream file("tasks.txt");
    if (!file.is_open())
        return;  // First run, or no saved file yet

    Task task;
    while (total < MAX &&
           (file >> quoted(task.taskName) >> quoted(task.subject)
                 >> task.Credit_Hours >> task.daysLeft
                 >> task.taskType >> task.completed))
    {
        if (task.Credit_Hours < 1 || task.Credit_Hours > 6 ||
            task.daysLeft < 0 || task.taskType < 1 || task.taskType > 4)
        {
            cout << "Invalid saved task; loading stopped.\n";
            break;
        }
        tasks[total] = task;
        total++;
    }
    file.close();
}


//COMMIT BY 2026228
// Main function
int main()
{
    Task tasks[MAX];

    int total = 0; //TOTAL TASKS STORED
    int choice; //STORES USERS CHOICE

    //FOR SHOWING MENU ATLEAST ONCE 
    do
    {
        cout << "========================================"<<endl;
        cout << "        Student Task And Study Planner"<<endl;
        cout << "========================================"<<endl;
        
        cout << "1. Add a New Task"<<endl;
        cout << "2. View All Tasks"<<endl;
        cout << "3. View Tasks According to Priority"<<endl;
        cout << "4. Search Tasks by Subject"<<endl;
        cout << "5. Mark Task as Completed"<<endl;
        cout << "6. Delete a Task"<<endl;
        cout << "7. View Study Summary"<<endl;
        cout << "8. Exit"<<endl;

        cout << "Enter your choice: "<<endl; 
        
        //IF USER TYPES A NON-NUMBER
        if (!(cin >> choice))
        {
            cout << "Invalid input! Enter a number."<<endl; //INVALID FOR ANY NON NUMBER ENTERED

            cin.clear(); // RESET CIN ERROR STATE FOR IT TO BE USED AGAIN
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // DISCARD THE INPUT LEFT IN BUFFER

            continue; //SKIP REST OF LOOP AND SHOW MENU AGAIN
        }
        //SKIP THE LEFTOVER ENTER KEY AND GET THE REAL INPUT
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        //CALL FUNCTOION ACCORDING TO THE CHOICE OF USER
        switch (choice)
        {
            case 1:
                addTask(tasks, total); //ADD A TASK
                break;

            case 2:
                viewTasks(tasks, total); //VIEW ALL TASKS ENTERED
                break;

            case 3:
                viewPriority(tasks, total); //VIEW ALL TASKS ACCORDING TO PRIORITY
                break;

            case 4:
                searchTask(tasks, total); //FIND TASK BY SUBJECT NAME
                break;

            case 5:
                completeTask(tasks, total); //MARK COMPLETED TASK
                break;

            case 6:
                deleteTask(tasks, total); //DELETE A TASK
                break;

            case 7:
                studySummary(tasks, total); //SHOW ALL PROGRESS
                break;

            case 8:
                cout << "Thank you for using Study Management System!"<<endl;
                cout << "Stay organized and keep studying!"<<endl; //EXIT MESSAGE
                break;

            default:
                cout << "Invalid choice! Select from 1 to 8."<<endl; //IF THE INPUT IS NOT FROM SPECIFIED NUMBERS
        }

    } while (choice != 8); //REPEAT MENU UNTIL USER ENTERS 8

    return 0;
}


