#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_TASKS 100

/* Structure to store task information */
struct Task
{
    int id;
    char subject[30];
    char task[100];
    int priority; /* 1 = High, 2 = Medium, 3 = Low */
    int estimatedMinutes;
    int completed;
};

struct Task tasks[MAX_TASKS];
int taskCount = 0;

/* Function declarations */
void loadTasks();
void saveTasks();
void addTask();
void viewTasks();
void todaysPlan();
void markCompleted();
void deleteTask();
void focusTimer();
void progressDashboard();
void progressBar(int percent);
void clearInput();
const char *priorityName(int priority);

/* Main program */
int main()
{
    int choice;

    loadTasks();

    do
    {
        printf("\n");
        printf("=========================================\n");
        printf("             STUDY PLANNER               \n");
        printf("=========================================\n");
        printf("1. Add Task\n");
        printf("2. View All Tasks\n");
        printf("3. Today's Study Plan\n");
        printf("4. Mark Task Complete\n");
        printf("5. Delete Task\n");
        printf("6. Focus / Pomodoro Timer\n");
        printf("7. Progress Dashboard\n");
        printf("0. Exit\n");
        printf("=========================================\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
        case 1:
            addTask();
            break;

        case 2:
            viewTasks();
            break;

        case 3:
            todaysPlan();
            break;

        case 4:
            markCompleted();
            break;

        case 5:
            deleteTask();
            break;

        case 6:
            focusTimer();
            break;

        case 7:
            progressDashboard();
            break;

        case 0:
            saveTasks();
            printf("\nTasks saved successfully.\n");
            printf("Good luck with your studies!\n");
            break;

        default:
            printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

/* Remove extra characters from input buffer */
void clearInput()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

/* Convert priority number to text */
const char *priorityName(int priority)
{
    if (priority == 1)
        return "HIGH";

    if (priority == 2)
        return "MEDIUM";

    return "LOW";
}

/* Add a new study task */
void addTask()
{
    if (taskCount >= MAX_TASKS)
    {
        printf("\nTask list is full.\n");
        return;
    }

    struct Task *t = &tasks[taskCount];

    t->id = taskCount + 1;

    printf("\n========== ADD TASK ==========\n");

    printf("Subject: ");
    fgets(t->subject, sizeof(t->subject), stdin);
    t->subject[strcspn(t->subject, "\n")] = '\0';

    printf("Task: ");
    fgets(t->task, sizeof(t->task), stdin);
    t->task[strcspn(t->task, "\n")] = '\0';

    printf("\nPriority\n");
    printf("1. High\n");
    printf("2. Medium\n");
    printf("3. Low\n");
    printf("Enter priority: ");
    scanf("%d", &t->priority);

    if (t->priority < 1 || t->priority > 3)
        t->priority = 3;

    printf("Estimated study time (minutes): ");
    scanf("%d", &t->estimatedMinutes);

    clearInput();

    t->completed = 0;

    taskCount++;

    saveTasks();

    printf("\nTask added successfully!\n");
}

/* Display all tasks */
void viewTasks()
{
    if (taskCount == 0)
    {
        printf("\nNo tasks available.\n");
        return;
    }

    printf("\n");
    printf("==========================================================================\n");
    printf("                           ALL STUDY TASKS                                \n");
    printf("==========================================================================\n");
    printf("%-4s %-15s %-25s %-10s %-8s %-10s\n",
           "ID", "SUBJECT", "TASK", "PRIORITY", "TIME", "STATUS");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < taskCount; i++)
    {
        printf("%-4d %-15s %-25s %-10s %-8d %-10s\n",
               tasks[i].id,
               tasks[i].subject,
               tasks[i].task,
               priorityName(tasks[i].priority),
               tasks[i].estimatedMinutes,
               tasks[i].completed ? "DONE" : "PENDING");
    }

    printf("==========================================================================\n");
}

/* Recommend tasks according to priority */
void todaysPlan()
{
    if (taskCount == 0)
    {
        printf("\nNo tasks available.\n");
        return;
    }

    printf("\n========== TODAY'S STUDY PLAN ==========\n");

    int number = 1;
    int found = 0;

    /* Display High, then Medium, then Low */
    for (int priority = 1; priority <= 3; priority++)
    {
        for (int i = 0; i < taskCount; i++)
        {
            if (!tasks[i].completed &&
                tasks[i].priority == priority)
            {
                printf("\n%d. %s - %s\n",
                       number,
                       tasks[i].subject,
                       tasks[i].task);

                printf("   Priority: %s\n",
                       priorityName(tasks[i].priority));

                printf("   Estimated Time: %d minutes\n",
                       tasks[i].estimatedMinutes);

                number++;
                found = 1;
            }
        }
    }

    if (!found)
    {
        printf("\nAll tasks are completed!\n");
    }

    printf("\n========================================\n");
}

/* Mark task as completed */
void markCompleted()
{
    int id;

    if (taskCount == 0)
    {
        printf("\nNo tasks available.\n");
        return;
    }

    viewTasks();

    printf("\nEnter Task ID to mark complete: ");
    scanf("%d", &id);
    clearInput();

    for (int i = 0; i < taskCount; i++)
    {
        if (tasks[i].id == id)
        {
            if (tasks[i].completed)
            {
                printf("\nTask is already completed.\n");
            }
            else
            {
                tasks[i].completed = 1;
                saveTasks();

                printf("\nTask completed! Well done.\n");
            }

            return;
        }
    }

    printf("\nTask not found.\n");
}

/* Delete a task */
void deleteTask()
{
    int id;
    int found = -1;

    if (taskCount == 0)
    {
        printf("\nNo tasks available.\n");
        return;
    }

    viewTasks();

    printf("\nEnter Task ID to delete: ");
    scanf("%d", &id);
    clearInput();

    for (int i = 0; i < taskCount; i++)
    {
        if (tasks[i].id == id)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("\nTask not found.\n");
        return;
    }

    for (int i = found; i < taskCount - 1; i++)
    {
        tasks[i] = tasks[i + 1];
    }

    taskCount--;

    /* Reset IDs */
    for (int i = 0; i < taskCount; i++)
    {
        tasks[i].id = i + 1;
    }

    saveTasks();

    printf("\nTask deleted successfully.\n");
}

/* Simple terminal progress bar */
void progressBar(int percent)
{
    int width = 20;
    int filled = (percent * width) / 100;

    printf("[");

    for (int i = 0; i < width; i++)
    {
        if (i < filled)
            printf("#");
        else
            printf("-");
    }

    printf("] %3d%%", percent);
}

/* Focus / Pomodoro timer */
void focusTimer()
{
    int choice;
    int minutes;
    int totalSeconds;
    int remaining;

    printf("\n========== FOCUS TIMER ==========\n");
    printf("1. Pomodoro (25 minutes)\n");
    printf("2. Short Focus (10 minutes)\n");
    printf("3. Custom Timer\n");
    printf("4. Demo Mode (10 seconds)\n");

    printf("\nChoose mode: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        minutes = 25;
        totalSeconds = minutes * 60;
    }
    else if (choice == 2)
    {
        minutes = 10;
        totalSeconds = minutes * 60;
    }
    else if (choice == 3)
    {
        printf("Enter minutes: ");
        scanf("%d", &minutes);

        if (minutes <= 0)
        {
            printf("\nInvalid time.\n");
            clearInput();
            return;
        }

        totalSeconds = minutes * 60;
    }
    else if (choice == 4)
    {
        totalSeconds = 10;
    }
    else
    {
        printf("\nInvalid choice.\n");
        clearInput();
        return;
    }

    clearInput();

    printf("\nFocus session started!\n\n");

    remaining = totalSeconds;

    while (remaining >= 0)
    {
        int mins = remaining / 60;
        int secs = remaining % 60;

        int percent =
            ((totalSeconds - remaining) * 100) / totalSeconds;

        printf("\rTime Left: %02d:%02d  ",
               mins, secs);

        progressBar(percent);

        fflush(stdout);

        if (remaining == 0)
            break;

        sleep(1);

        remaining--;
    }

    printf("\n\n=================================\n");
    printf("       FOCUS SESSION COMPLETE!   \n");
    printf("=================================\n");
    printf("Great work! Take a short break.\n");
}

/* Display progress information */
void progressDashboard()
{
    int completed = 0;
    int pending = 0;
    int totalMinutes = 0;
    int completedMinutes = 0;

    for (int i = 0; i < taskCount; i++)
    {
        totalMinutes += tasks[i].estimatedMinutes;

        if (tasks[i].completed)
        {
            completed++;
            completedMinutes += tasks[i].estimatedMinutes;
        }
        else
        {
            pending++;
        }
    }

    printf("\n========== PROGRESS DASHBOARD ==========\n");

    printf("\nTotal Tasks     : %d\n", taskCount);
    printf("Completed Tasks : %d\n", completed);
    printf("Pending Tasks   : %d\n", pending);

    if (taskCount > 0)
    {
        int percent = (completed * 100) / taskCount;

        printf("\nTask Progress    : ");
        progressBar(percent);
        printf("\n");
    }

    printf("\nPlanned Study Time   : %d minutes\n",
           totalMinutes);

    printf("Completed Study Work : %d minutes\n",
           completedMinutes);

    printf("\n========================================\n");
}

/* Save tasks to file */
void saveTasks()
{
    FILE *file = fopen("tasks.dat", "wb");

    if (file == NULL)
    {
        printf("\nError saving tasks.\n");
        return;
    }

    fwrite(&taskCount, sizeof(int), 1, file);

    fwrite(tasks,
           sizeof(struct Task),
           taskCount,
           file);

    fclose(file);
}

/* Load saved tasks */
void loadTasks()
{
    FILE *file = fopen("tasks.dat", "rb");

    if (file == NULL)
    {
        return;
    }

    fread(&taskCount, sizeof(int), 1, file);

    if (taskCount < 0 || taskCount > MAX_TASKS)
    {
        taskCount = 0;
        fclose(file);
        return;
    }

    fread(tasks,
          sizeof(struct Task),
          taskCount,
          file);

    fclose(file);
}