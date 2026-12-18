void addTask(Task tasks[], int &total)
{
    if (total>=MAX)
    {
        cout << "The limit of entering task has been reached."<<endl;
        return;
    }

    cout << "Enter the name of your task: "<<endl;
    getline(cin, tasks[total].taskName);

    cout << "Enter the name of your course: ";
    getline(cin, tasks[total].Course);

    cout << "Select task type:"<<endl;
    cout << "1. Assignments"<<endl;
    cout << "2. Quiz"<<endl;
    cout << "3. Mid_term Examination"<<endl;
    cout << "4. Final Examination"<<endl;

    cout << "Enter your choice: ";
    cin >> tasks[total].taskType;

    while (tasks[total].taskType < 1 || tasks[total].taskType > 4)
    {
        cout << "Enter your choice between 1-4: ";
        cin >> tasks[total].taskType;
    }

    cout << "Enter credit_hours of your selected course (1-4): ";
    cin >> tasks[total].Credit_Hours;

    while (tasks[total].Credit_Hours < 1 ||
           tasks[total].Credit_Hours >= 4)
    {
        cout << "Enter credit_hours of your selected course between 1 and 4: ";
        cin >> tasks[total].Credit_Hours;
    }

    cout << "Enter the number of days left to deadline: ";
    cin >> tasks[total].daysLeft;

    while (tasks[total].daysLeft < 0)
    {
        cout << "Enter a valid number of days: ";
        cin >> tasks[total].daysLeft;
    }

    tasks[total].completed = false;
    total++;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Task added successfully in the list!"<<endl;
}
void searchTask(Task tasks[], int total)
{
    if (total == 0)
    {
        cout << "\nNo tasks available.\n";
        return;
    }

    string searchCourse;
    bool found = false;

    cout << "\nEnter Course name: ";
    getline(cin, searchCourse);

    for (int i = 0; i < total; i++)
    {
        if (tasks[i].Course == searchCourse)
        {
            cout << "\nTask Name: " << tasks[i].taskName;
            cout << "\nTask Type: " << getTaskType(tasks[i].taskType);
            cout << "\nCredit Hours: " << tasks[i].Credit_Hours;
            cout << "\nDays Left: " << tasks[i].daysLeft;
            cout << "\nStatus: ";

            if (tasks[i].completed)
                cout << "Completed"<<endl;
            else
                cout << "Pending"<<endl;

            found = true;
        }
    }

    if (!found)
        cout << "No tasks found for this Course."<<endl;
}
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

    cout << "----------STUDY SUMMARY----------"<<endl;

    cout << "No of Tasks: " << total << endl;
    cout << "Completed Tasks: " << completed << endl;
    cout << "Remaining Tasks: " << pending << endl;

}