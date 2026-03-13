#include <stdio.h>

#define MAX 10

typedef struct {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int turnaround;
    int waiting;
} Process;

int main() {

    Process p[MAX] = {
        {1,0,45,45},
        {2,1,30,30},
        {3,2,60,60},
        {4,3,25,25},
        {5,4,50,50},
        {6,5,35,35},
        {7,6,40,40},
        {8,7,55,55},
        {9,8,20,20},
        {10,9,65,65}
    };

    int n = 10;
    int tq = 20;
    int time = 0;
    int completed = 0;

    while(completed < n)
    {
        for(int i=0;i<n;i++)
        {
            if(p[i].remaining > 0 && p[i].arrival <= time)
            {
                int exec = (p[i].remaining < tq) ? p[i].remaining : tq;

                time += exec;
                p[i].remaining -= exec;

                if(p[i].remaining == 0)
                {
                    p[i].completion = time;
                    completed++;
                }
            }
        }
    }

    float avg_wt = 0;
    float avg_tat = 0;

    printf("PID AT BT CT TAT WT\n");

    for(int i=0;i<n;i++)
    {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;

        avg_wt += p[i].waiting;
        avg_tat += p[i].turnaround;

        printf("%d %d %d %d %d %d\n",
               p[i].pid,
               p[i].arrival,
               p[i].burst,
               p[i].completion,
               p[i].turnaround,
               p[i].waiting);
    }

    printf("\nAverage WT: %.2f", avg_wt/n);
    printf("\nAverage TAT: %.2f\n", avg_tat/n);
}
