#include <stdio.h>
#include <limits.h>
struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int turnaround;
    int waiting;
};
int main() {
    FILE *fp;
    fp = fopen("processes.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open input file!\n");
        return 1;
    }
    int n;
    fscanf(fp, "%d", &n);
    struct Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        fscanf(fp, "%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].completion = p[i].turnaround = p[i].waiting = 0;
    }
    fclose(fp);
    int time = 0, completed = 0;
    while (completed < n) {
        int idx = -1, min_remaining = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].remaining < min_remaining) {
                min_remaining = p[i].remaining;
                idx = i;
            }
        }
       if (idx == -1) {
            time++; 
            continue;
        }
        p[idx].remaining--;
        time++;
        if (p[idx].remaining == 0) {
            p[idx].completion = time;
            p[idx].turnaround = p[idx].completion - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            completed++;
        }
    }
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst,
               p[i].completion, p[i].turnaround, p[i].waiting);
    }

    return 0;
}
