// Student Task & Study Planner  (beginner-style version)
//
// Concepts used (marked in the comments below):
//   [FUNCTIONS]  every feature is its own function
//   [FILES]      tasks and study sessions are saved to / loaded from text files
//   [SWITCH]     main menu, edit menu and priority names use switch-case
//   [RECURSION]  sorting, printing, counting and summing are done recursively
//   [POINTERS]   pointer parameters, pointer arithmetic, returning pointers
//   [ARRAYS]     fixed-size arrays of structs and plain arrays
//   [IF/ELSE]    validation and decisions throughout
//
// Build:  g++ -std=c++17 -Wall -Wextra -o planner student_planner_basic.cpp
// Run:    ./planner

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// ---------------------------------------------------------------- constants
const int MAX_TASKS = 100;
const int MAX_SESSIONS = 200;
const int MAX_SUBJECTS = 50;
const char TASK_FILE[] = "tasks.txt";
const char SESSION_FILE[] = "sessions.txt";

// ----------------------------------------------------------------- [ARRAYS]
// Structs that will be stored in fixed-size arrays.
struct Task {
    int id;
    char title[50];
    char subject[30];
    int year, month, day;   // due date
    int priority;           // 1 = Low, 2 = Medium, 3 = High
    int done;               // 0 = pending, 1 = completed
};

struct Session {
    char subject[30];
    int minutes;
    int year, month, day;
};

// --------------------------------------------------------- function prototypes
// helpers
void readLine(const char* prompt, char* dest, int size);
int readInt(const char* prompt, int lo, int hi);
const char* priorityName(int p);
bool isLeapYear(int y);
bool validDate(int y, int m, int d);
void readDate(int* y, int* m, int* d);
void getToday(int* y, int* m, int* d);
int daysUntil(int y, int m, int d);
int dateKey(const Task* t);
void copyText(char* dest, const char* src, int size);

// recursion
void sortTasks(Task* arr, int n);
void printTasksRecursive(const Task* t, int n, int mode, int* shown);
int countPending(const Task* t, int n);
int totalMinutes(const Session* s, int n);
double sumDoubles(const double* a, int n);
int sumInts(const int* a, int n);
void printBar(int n);

// tasks
Task* findTask(Task* arr, int count, int id);
void addTask(Task* tasks, int* count, int* nextId);
void showTasks(Task* tasks, int count, int mode);
void completeTask(Task* tasks, int count);
void editTask(Task* tasks, int count);
void deleteTask(Task* tasks, int* count);

// study sessions and plan
void logSession(Session* sessions, int* count);
void studyReport(const Session* sessions, int count);
void generatePlan(const Task* tasks, int count);
void showSummary(const Task* tasks, int count);

// files
void saveData(const Task* tasks, int taskCount, const Session* sessions, int sessionCount);
void loadData(Task* tasks, int* taskCount, int* nextId, Session* sessions, int* sessionCount);
int splitLine(const string& line, string fields[], int maxFields);

// ============================================================ [FUNCTIONS] main
int main() {
    Task tasks[MAX_TASKS];           // [ARRAYS]
    Session sessions[MAX_SESSIONS];  // [ARRAYS]
    int taskCount = 0;
    int sessionCount = 0;
    int nextId = 1;
    int choice;

    loadData(tasks, &taskCount, &nextId, sessions, &sessionCount);  // [FILES][POINTERS]
    cout << "Welcome to the Student Task & Study Planner!\n";
    showSummary(tasks, taskCount);

    do {
        cout << "\n========== MENU ==========\n"
             << " 1. Add task\n"
             << " 2. Show pending tasks\n"
             << " 3. Show all tasks\n"
             << " 4. Show overdue tasks\n"
             << " 5. Show tasks due in next 7 days\n"
             << " 6. Mark task complete\n"
             << " 7. Edit task\n"
             << " 8. Delete task\n"
             << " 9. Log study session\n"
             << "10. Study report\n"
             << "11. Today's study plan\n"
             << " 0. Exit\n";
        choice = readInt("Your choice: ", 0, 11);

        // [SWITCH]
        switch (choice) {
            case 1:  addTask(tasks, &taskCount, &nextId); break;
            case 2:  showTasks(tasks, taskCount, 1); break;
            case 3:  showTasks(tasks, taskCount, 2); break;
            case 4:  showTasks(tasks, taskCount, 3); break;
            case 5:  showTasks(tasks, taskCount, 4); break;
            case 6:  completeTask(tasks, taskCount); break;
            case 7:  editTask(tasks, taskCount); break;
            case 8:  deleteTask(tasks, &taskCount); break;
            case 9:  logSession(sessions, &sessionCount); break;
            case 10: studyReport(sessions, sessionCount); break;
            case 11: generatePlan(tasks, taskCount); break;
            case 0:  cout << "Data saved. Good luck with your studies!\n"; break;
            default: cout << "Invalid choice.\n";
        }

        saveData(tasks, taskCount, sessions, sessionCount);  // [FILES]
    } while (choice != 0);

    return 0;
}

// ================================================================== helpers
void copyText(char* dest, const char* src, int size) {
    strncpy(dest, src, size - 1);
    dest[size - 1] = '\0';
}

// Reads a line of text into dest. Refuses empty input and removes '|'
// (the '|' character is used as a separator in the data files).
void readLine(const char* prompt, char* dest, int size) {
    char buffer[200];
    while (true) {
        cout << prompt;
        if (!cin.getline(buffer, sizeof(buffer))) {
            if (cin.eof()) {
                cout << "\nInput closed. Goodbye!\n";
                exit(0);
            }
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        for (char* p = buffer; *p != '\0'; p++) {   // [POINTERS] walk the string
            if (*p == '|') *p = '/';
        }
        if (strlen(buffer) == 0) {
            cout << "  This cannot be empty.\n";
        } else {
            copyText(dest, buffer, size);
            return;
        }
    }
}

// Reads an integer between lo and hi (inclusive).
int readInt(const char* prompt, int lo, int hi) {
    char buffer[100];
    while (true) {
        cout << prompt;
        if (!cin.getline(buffer, sizeof(buffer))) {
            if (cin.eof()) {
                cout << "\nInput closed. Goodbye!\n";
                exit(0);
            }
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        char* end;
        long value = strtol(buffer, &end, 10);   // [POINTERS] end points past the number
        if (end != buffer && *end == '\0' && value >= lo && value <= hi) {
            return (int)value;
        }
        cout << "  Enter a whole number from " << lo << " to " << hi << ".\n";
    }
}

// [SWITCH]
const char* priorityName(int p) {
    switch (p) {
        case 1:  return "Low";
        case 2:  return "Medium";
        case 3:  return "High";
        default: return "?";
    }
}

bool isLeapYear(int y) {
    if (y % 400 == 0) return true;
    else if (y % 100 == 0) return false;
    else if (y % 4 == 0) return true;
    else return false;
}

bool validDate(int y, int m, int d) {
    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};  // [ARRAYS]
    if (m < 1 || m > 12 || d < 1) return false;
    int limit = daysInMonth[m - 1];
    if (m == 2 && isLeapYear(y)) limit = 29;
    return d <= limit;
}

// Asks for a valid date and stores it through the pointers. [POINTERS]
void readDate(int* y, int* m, int* d) {
    while (true) {
        *y = readInt("  Due year  (e.g. 2026): ", 2000, 2100);
        *m = readInt("  Due month (1-12): ", 1, 12);
        *d = readInt("  Due day   (1-31): ", 1, 31);
        if (validDate(*y, *m, *d)) return;
        cout << "  That date does not exist. Try again.\n";
    }
}

void getToday(int* y, int* m, int* d) {
    time_t now = time(NULL);
    tm* lt = localtime(&now);
    *y = lt->tm_year + 1900;
    *m = lt->tm_mon + 1;
    *d = lt->tm_mday;
}

// Number of days from today until the given date (negative = in the past).
int daysUntil(int y, int m, int d) {
    int ty, tm_, td;
    getToday(&ty, &tm_, &td);

    tm a = {};
    a.tm_year = ty - 1900; a.tm_mon = tm_ - 1; a.tm_mday = td; a.tm_hour = 12;
    tm b = {};
    b.tm_year = y - 1900;  b.tm_mon = m - 1;   b.tm_mday = d;  b.tm_hour = 12;

    double seconds = difftime(mktime(&b), mktime(&a));
    double days = seconds / 86400.0;
    if (days >= 0) return (int)(days + 0.5);
    else return (int)(days - 0.5);
}

int dateKey(const Task* t) {
    return t->year * 10000 + t->month * 100 + t->day;
}

// ============================================================= [RECURSION]
// Returns true if task a should be listed before task b.
bool comesBefore(const Task* a, const Task* b) {
    if (a->done != b->done) return a->done < b->done;            // pending first
    if (dateKey(a) != dateKey(b)) return dateKey(a) < dateKey(b); // earlier due first
    return a->priority > b->priority;                              // higher priority first
}

// Recursive selection sort. Each call puts the best task at the front of the
// sub-array, then sorts the rest using pointer arithmetic (arr + 1).
void sortTasks(Task* arr, int n) {
    if (n <= 1) return;                       // base case

    int best = 0;
    for (int i = 1; i < n; i++) {
        if (comesBefore(&arr[i], &arr[best])) best = i;
    }
    if (best != 0) {
        Task temp = arr[0];
        arr[0] = arr[best];
        arr[best] = temp;
    }
    sortTasks(arr + 1, n - 1);                // recursive call on the remainder
}

// Prints matching tasks recursively, one per call.
// mode: 1 pending, 2 all, 3 overdue, 4 due within 7 days
void printTasksRecursive(const Task* t, int n, int mode, int* shown) {
    if (n == 0) return;                       // base case

    int d = daysUntil(t->year, t->month, t->day);
    bool show;
    if (mode == 1) show = (t->done == 0);
    else if (mode == 2) show = true;
    else if (mode == 3) show = (t->done == 0 && d < 0);
    else show = (t->done == 0 && d >= 0 && d <= 7);

    if (show) {
        string status;
        if (t->done) status = "Done";
        else if (d < 0) status = "OVERDUE by " + to_string(-d) + "d";
        else if (d == 0) status = "Due today";
        else status = "In " + to_string(d) + " days";

        char dateText[16];
        snprintf(dateText, sizeof(dateText), "%04d-%02d-%02d", t->year, t->month, t->day);

        cout << left << setw(5) << t->id
             << setw(26) << t->title
             << setw(14) << t->subject
             << setw(12) << dateText
             << setw(9) << priorityName(t->priority)
             << status << "\n";
        (*shown)++;
    }
    printTasksRecursive(t + 1, n - 1, mode, shown);
}

int countPending(const Task* t, int n) {
    if (n == 0) return 0;
    int mine = (t->done == 0) ? 1 : 0;
    return mine + countPending(t + 1, n - 1);
}

int totalMinutes(const Session* s, int n) {
    if (n == 0) return 0;
    return s->minutes + totalMinutes(s + 1, n - 1);
}

double sumDoubles(const double* a, int n) {
    if (n == 0) return 0.0;
    return *a + sumDoubles(a + 1, n - 1);
}

int sumInts(const int* a, int n) {
    if (n == 0) return 0;
    return *a + sumInts(a + 1, n - 1);
}

void printBar(int n) {
    if (n <= 0) return;
    cout << '#';
    printBar(n - 1);
}

// ================================================================== tasks
// Returns a pointer to the task with this id, or NULL if none. [POINTERS]
Task* findTask(Task* arr, int count, int id) {
    for (Task* p = arr; p < arr + count; p++) {
        if (p->id == id) return p;
    }
    return NULL;
}

void addTask(Task* tasks, int* count, int* nextId) {
    if (*count >= MAX_TASKS) {
        cout << "Task list is full (" << MAX_TASKS << " tasks).\n";
        return;
    }
    Task* t = &tasks[*count];       // pointer to the next free slot
    t->id = *nextId;
    readLine("Title: ", t->title, sizeof(t->title));
    readLine("Subject: ", t->subject, sizeof(t->subject));
    cout << "Due date:\n";
    readDate(&t->year, &t->month, &t->day);
    t->priority = readInt("Priority (1=Low, 2=Medium, 3=High): ", 1, 3);
    t->done = 0;

    (*nextId)++;
    (*count)++;
    cout << "Task #" << t->id << " added.\n";
}

// mode: 1 pending, 2 all, 3 overdue, 4 due soon
void showTasks(Task* tasks, int count, int mode) {
    if (count == 0) {
        cout << "No tasks yet.\n";
        return;
    }
    sortTasks(tasks, count);
    cout << "\n" << left << setw(5) << "ID" << setw(26) << "Title" << setw(14) << "Subject"
         << setw(12) << "Due" << setw(9) << "Priority" << "Status\n"
         << string(78, '-') << "\n";
    int shown = 0;
    printTasksRecursive(tasks, count, mode, &shown);
    if (shown == 0) cout << "(nothing to show)\n";
}

void completeTask(Task* tasks, int count) {
    if (count == 0) { cout << "No tasks yet.\n"; return; }
    int id = readInt("Task ID to complete: ", 1, 100000);
    Task* t = findTask(tasks, count, id);
    if (t == NULL) {
        cout << "No task with that ID.\n";
    } else if (t->done) {
        cout << "That task is already completed.\n";
    } else {
        t->done = 1;
        cout << "Well done! \"" << t->title << "\" is completed.\n";
    }
}

void editTask(Task* tasks, int count) {
    if (count == 0) { cout << "No tasks yet.\n"; return; }
    int id = readInt("Task ID to edit: ", 1, 100000);
    Task* t = findTask(tasks, count, id);
    if (t == NULL) {
        cout << "No task with that ID.\n";
        return;
    }
    cout << "What do you want to change?\n"
         << " 1. Title\n 2. Subject\n 3. Due date\n 4. Priority\n";
    int field = readInt("Choice: ", 1, 4);

    // [SWITCH]
    switch (field) {
        case 1: readLine("New title: ", t->title, sizeof(t->title)); break;
        case 2: readLine("New subject: ", t->subject, sizeof(t->subject)); break;
        case 3: readDate(&t->year, &t->month, &t->day); break;
        case 4: t->priority = readInt("New priority (1-3): ", 1, 3); break;
    }
    cout << "Task updated.\n";
}

void deleteTask(Task* tasks, int* count) {
    if (*count == 0) { cout << "No tasks yet.\n"; return; }
    int id = readInt("Task ID to delete: ", 1, 100000);
    Task* t = findTask(tasks, *count, id);
    if (t == NULL) {
        cout << "No task with that ID.\n";
        return;
    }
    // shift every later task one place to the left using pointers
    for (Task* p = t; p < tasks + *count - 1; p++) {
        *p = *(p + 1);
    }
    (*count)--;
    cout << "Task deleted.\n";
}

// ====================================================== study sessions / plan
void logSession(Session* sessions, int* count) {
    if (*count >= MAX_SESSIONS) {
        cout << "Session log is full.\n";
        return;
    }
    Session* s = &sessions[*count];
    readLine("Subject studied: ", s->subject, sizeof(s->subject));
    s->minutes = readInt("Minutes studied (1-1440): ", 1, 1440);

    int useToday = readInt("Date: 1 = today, 2 = another date: ", 1, 2);
    if (useToday == 1) {
        getToday(&s->year, &s->month, &s->day);
    } else {
        readDate(&s->year, &s->month, &s->day);
    }
    (*count)++;
    cout << "Logged " << s->minutes << " minutes of " << s->subject << ".\n";
}

void studyReport(const Session* sessions, int count) {
    if (count == 0) {
        cout << "No study sessions logged yet.\n";
        return;
    }
    char subjects[MAX_SUBJECTS][30];   // 2-D array of names
    int minutes[MAX_SUBJECTS] = {0};
    int subjectCount = 0;

    for (int i = 0; i < count; i++) {
        int found = -1;
        for (int j = 0; j < subjectCount; j++) {
            if (strcmp(subjects[j], sessions[i].subject) == 0) { found = j; break; }
        }
        if (found == -1) {
            if (subjectCount < MAX_SUBJECTS) {
                found = subjectCount++;
                copyText(subjects[found], sessions[i].subject, 30);
                minutes[found] = 0;
            } else {
                continue;
            }
        }
        minutes[found] += sessions[i].minutes;
    }

    int total = totalMinutes(sessions, count);   // recursion
    cout << "\n=== Study time by subject ===\n";
    for (int i = 0; i < subjectCount; i++) {
        cout << left << setw(18) << subjects[i]
             << setw(6) << minutes[i] << "min  ";
        printBar(minutes[i] * 30 / total);       // recursion
        cout << "\n";
    }
    cout << "Total: " << total / 60 << "h " << total % 60 << "m over "
         << count << " sessions\n";
}

// Splits the available minutes among pending tasks. A task gets a bigger
// share when its priority is high and its deadline is close.
void generatePlan(const Task* tasks, int count) {
    int index[MAX_TASKS];      // positions of pending tasks
    double weight[MAX_TASKS];
    int alloc[MAX_TASKS];
    int n = 0;

    for (int i = 0; i < count; i++) {
        if (tasks[i].done == 0) {
            int d = daysUntil(tasks[i].year, tasks[i].month, tasks[i].day);
            index[n] = i;
            if (d < 0) weight[n] = tasks[i].priority * 1.5;          // overdue boost
            else weight[n] = tasks[i].priority / (d + 1.0);
            n++;
        }
    }
    if (n == 0) {
        cout << "No pending tasks - enjoy your free time!\n";
        return;
    }

    int available = readInt("How many minutes can you study today (10-720)? ", 10, 720);
    double totalWeight = sumDoubles(weight, n);   // recursion

    int mostUrgent = 0;
    for (int i = 0; i < n; i++) {
        alloc[i] = (int)(available * weight[i] / totalWeight);
        if (weight[i] > weight[mostUrgent]) mostUrgent = i;
    }
    int leftover = available - sumInts(alloc, n); // recursion
    alloc[mostUrgent] += leftover;                // most urgent task gets the rest

    int y, m, d;
    getToday(&y, &m, &d);
    cout << "\n=== Study plan for " << y << "-" << setfill('0') << setw(2) << m << "-"
         << setw(2) << d << setfill(' ') << " (" << available << " min) ===\n";
    int start = 0;
    for (int i = 0; i < n; i++) {
        if (alloc[i] <= 0) continue;
        const Task* t = &tasks[index[i]];
        int left = daysUntil(t->year, t->month, t->day);
        cout << "  minute " << setw(3) << start << " | " << setw(3) << alloc[i] << " min | "
             << t->subject << " - " << t->title << " (" << priorityName(t->priority) << ", ";
        if (left < 0) cout << "overdue";
        else if (left == 0) cout << "due today";
        else cout << "due in " << left << "d";
        cout << ")\n";
        start += alloc[i];
    }
    cout << "Tip: study in 25-50 minute blocks with short breaks.\n";
}

void showSummary(const Task* tasks, int count) {
    int pending = countPending(tasks, count);   // recursion
    int overdue = 0;
    for (int i = 0; i < count; i++) {
        if (tasks[i].done == 0 && daysUntil(tasks[i].year, tasks[i].month, tasks[i].day) < 0) {
            overdue++;
        }
    }
    cout << "Tasks: " << count << " total, " << pending << " pending, "
         << overdue << " overdue.\n";
}

// ================================================================ [FILES]
// Split "a|b|c" into fields. Returns how many fields were found.
int splitLine(const string& line, string fields[], int maxFields) {
    int n = 0;
    string current;
    for (size_t i = 0; i <= line.size(); i++) {
        if (i == line.size() || line[i] == '|') {
            if (n < maxFields) fields[n++] = current;
            current = "";
        } else {
            current += line[i];
        }
    }
    return n;
}

void saveData(const Task* tasks, int taskCount, const Session* sessions, int sessionCount) {
    ofstream tf(TASK_FILE);
    if (!tf.is_open()) {
        cout << "Warning: could not write " << TASK_FILE << "\n";
    } else {
        for (int i = 0; i < taskCount; i++) {
            const Task* t = &tasks[i];
            tf << t->id << '|' << t->title << '|' << t->subject << '|'
               << t->year << '|' << t->month << '|' << t->day << '|'
               << t->priority << '|' << t->done << '\n';
        }
        tf.close();
    }

    ofstream sf(SESSION_FILE);
    if (!sf.is_open()) {
        cout << "Warning: could not write " << SESSION_FILE << "\n";
    } else {
        for (int i = 0; i < sessionCount; i++) {
            const Session* s = &sessions[i];
            sf << s->subject << '|' << s->minutes << '|'
               << s->year << '|' << s->month << '|' << s->day << '\n';
        }
        sf.close();
    }
}

void loadData(Task* tasks, int* taskCount, int* nextId, Session* sessions, int* sessionCount) {
    string line;
    string f[8];

    ifstream tf(TASK_FILE);
    if (tf.is_open()) {                        // first run: file does not exist yet
        while (getline(tf, line) && *taskCount < MAX_TASKS) {
            if (splitLine(line, f, 8) != 8) continue;
            Task* t = &tasks[*taskCount];
            t->id = atoi(f[0].c_str());
            copyText(t->title, f[1].c_str(), sizeof(t->title));
            copyText(t->subject, f[2].c_str(), sizeof(t->subject));
            t->year = atoi(f[3].c_str());
            t->month = atoi(f[4].c_str());
            t->day = atoi(f[5].c_str());
            t->priority = atoi(f[6].c_str());
            t->done = atoi(f[7].c_str());

            if (t->id > 0 && validDate(t->year, t->month, t->day) &&
                t->priority >= 1 && t->priority <= 3) {
                if (t->id >= *nextId) *nextId = t->id + 1;
                (*taskCount)++;
            }
        }
        tf.close();
    }

    ifstream sf(SESSION_FILE);
    if (sf.is_open()) {
        while (getline(sf, line) && *sessionCount < MAX_SESSIONS) {
            if (splitLine(line, f, 8) != 5) continue;
            Session* s = &sessions[*sessionCount];
            copyText(s->subject, f[0].c_str(), sizeof(s->subject));
            s->minutes = atoi(f[1].c_str());
            s->year = atoi(f[2].c_str());
            s->month = atoi(f[3].c_str());
            s->day = atoi(f[4].c_str());
            if (s->minutes > 0 && validDate(s->year, s->month, s->day)) {
                (*sessionCount)++;
            }
        }
        sf.close();
    }
}