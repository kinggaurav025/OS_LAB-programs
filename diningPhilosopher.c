#include <stdio.h>

int main() {
    int n, i, t, hyper = 1;
    int bt[10], period[10], rem[10];
    printf("Enter number of processes: ");
    scanf("%d", &n);
    for(i = 0; i < n; i++) {
        printf("Burst Time and Period for P%d: ", i + 1);
        scanf("%d %d", &bt[i], &period[i]);
        rem[i] = 0;
        if(i == 0)
            hyper = period[i];
        else {
            int a = hyper, b = period[i], temp;
            while(b) {
                temp = a % b;
                a = b;
                b = temp;
            }
            hyper = (hyper * period[i]) / a;
        }
    }
    printf("\nExecution Order till LCM (%d):\n\n", hyper);
    for(t = 0; t < hyper; t++) {
        for(i = 0; i < n; i++) {
            if(t % period[i] == 0)
                rem[i] = bt[i];
        }
        int p = -1, min = 999;
        for(i = 0; i < n; i++) {
            if(rem[i] > 0 && period[i] < min) {
                min = period[i];
                p = i;
            }
        }
        if(p != -1) {
            printf("Time %d to %d : P%d\n", t, t + 1, p + 1);
            rem[p]--;
        }
        else
            printf("Time %d to %d : Idle\n", t, t + 1);
    }
    return 0;
}