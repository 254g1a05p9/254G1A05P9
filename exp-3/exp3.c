#include <stdio.h>

struct Process {
    int id, bt, pr, wt, tat, rt;
};

void printResult(struct Process p[], int n) {
    float awt = 0, atat = 0;
    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", p[i].id, p[i].bt, p[i].wt, p[i].tat);
        awt += p[i].wt;
        atat += p[i].tat;
    }
    printf("Average Waiting Time = %.2f\n", awt / n);
    printf("Average Turnaround Time = %.2f\n", atat / n);
}

void fcfs(struct Process p[], int n) {
    p[0].wt = 0;
    for (int i = 1; i < n; i++)
        p[i].wt = p[i-1].wt + p[i-1].bt;
    for (int i = 0; i < n; i++)
        p[i].tat = p[i].wt + p[i].bt;
    printf("\n--- FCFS Scheduling ---\n");
    printResult(p, n);
}

void sortBy(struct Process p[], int n, int choice) {
    struct Process temp;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++) {
            int a = (choice == 2) ? p[j].bt : p[j].pr;
            int b = (choice == 2) ? p[j+1].bt : p[j+1].pr;
            if (a > b) {
                temp = p[j]; p[j] = p[j+1]; p[j+1] = temp;
            }
        }
}

void sjfOrPriority(struct Process p[], int n, int choice) {
    sortBy(p, n, choice);
    p[0].wt = 0;
    for (int i = 1; i < n; i++)
        p[i].wt = p[i-1].wt + p[i-1].bt;
    for (int i = 0; i < n; i++)
        p[i].tat = p[i].wt + p[i].bt;
    printf(choice == 2 ? "\n--- SJF Scheduling ---\n" : "\n--- Priority Scheduling ---\n");
    printResult(p, n);
}

void roundRobin(struct Process p[], int n) {
    int quantum, time = 0, done = 0;
    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);
    for (int i = 0; i < n; i++) p[i].rt = p[i].bt;
    while (done < n) {
        for (int i = 0; i < n; i++) {
            if (p[i].rt > 0) {
                if (p[i].rt > quantum) {
                    time += quantum;
                    p[i].rt -= quantum;
                } else {
                    time += p[i].rt;
                    p[i].wt = time - p[i].bt;
                    p[i].tat = time;
                    p[i].rt = 0;
                    done++;
                }
            }
        }
    }
    printf("\n--- Round Robin Scheduling ---\n");
    printResult(p, n);
}

int main() {
    int n, choice;
    struct Process p[20];
    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("Enter Burst Time and Priority for P%d: ", i + 1);
        scanf("%d %d", &p[i].bt, &p[i].pr);
    }
    printf("\n1. FCFS\n2. SJF\n3. Priority\n4. Round Robin\nEnter choice: ");
    scanf("%d", &choice);
    if (choice == 1) fcfs(p, n);
    else if (choice == 2 || choice == 3) sjfOrPriority(p, n, choice);
    else if (choice == 4) roundRobin(p, n);
    else printf("Invalid choice\n");
    return 0;
}