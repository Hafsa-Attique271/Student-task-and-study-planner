
// Calculate priority score
double calculatePriority(Task t)
{
    return (t.Credit_Hours * 10.0) +
           (100.0 / (t.daysLeft + 1));
}

//date: 18-dec-2026

// function to filter and display pending tasks in order of priority

void viewPriority(Task tasks[], int total)
{
    Task pending[MAX] // arrays to store only incompeleted tasks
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

    cout << "============= PRIORITY TASK LIST =============";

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
