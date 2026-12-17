
// Calculate priority score
double calculatePriority(Task t)
{
    return (t.Credit_Hours * 10.0) +
           (100.0 / (t.daysLeft + 1));
}
