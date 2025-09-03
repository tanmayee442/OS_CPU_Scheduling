#include <stdio.h>

typedef struct {
    int pid, bursts[10], count, cur;
    int start[10], end[10];
} Proc;

int main() {
    int n, time = 0, done = 0;
    Proc p[5];

    printf("Processes: ");
    scanf("%d", &n);

    
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        p[i].cur = 0;
        printf("Bursts count (odd) P%d: ", i + 1);
        scanf("%d", &p[i].count);

        for (int j = 0; j < p[i].count; j++) {
            scanf("%d", &p[i].bursts[j]);
        }
    }

    
    while (done < n) {
        for (int i = 0; i < n; i++) {
            if (p[i].cur >= p[i].count) continue;

            int b = p[i].cur;
            p[i].start[b] = time;
            time += p[i].bursts[b];
            p[i].end[b] = time;
            p[i].cur++;

            if (p[i].cur >= p[i].count) done++;
        }
    }

    
    printf("\nP\tBurst#\tType\tStart\tEnd\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < p[i].count; j++) {
            printf("P%d\t%d\t%s\t%d\t%d\n", 
                   p[i].pid, j + 1, 
                   j % 2 == 0 ? "CPU" : "I/O", 
                   p[i].start[j], p[i].end[j]);
        }
    }

    printf("Total time: %d\n", time);
    return 0;
}
