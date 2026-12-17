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

//Code For Returning task type as a Name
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
