#include <stdio.h>

int main()
{
    int n;
    int at[100], bt[100], pid[100];
    int st[100], ct[100], tat[100], wt[100], rt[100];

    float sum1 = 0, sum2 = 0;
    float avg1, avg2;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Read Arrival Time and Burst Time
    for(int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        printf("Enter Arrival Time and Burst Time of P%d: ", pid[i]);
        scanf("%d %d", &at[i], &bt[i]);
    }

    // Sort processes according to Arrival Time
    // Bubble sort (stable when arrival times are equal)
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(at[j] > at[j + 1])
            {
                int temp;

                temp = at[j];
                at[j] = at[j + 1];
                at[j + 1] = temp;

                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                temp = pid[j];
                pid[j] = pid[j + 1];
                pid[j + 1] = temp;
            }
        }
    }

    // Calculate Start Time and Completion Time
    for(int i = 0; i < n; i++)
    {
        if(i == 0)
        {
            st[i] = at[i];
        }
        else
        {
            if(ct[i - 1] < at[i])
                st[i] = at[i];
            else
                st[i] = ct[i - 1];
        }

        ct[i] = st[i] + bt[i];
    }

    // Calculate TAT, WT and RT
    for(int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        rt[i] = st[i] - at[i];

        sum1 = sum1 + wt[i];
        sum2 = sum2 + tat[i];
    }

    // Calculate averages
    avg1 = sum1 / n;
    avg2 = sum2 / n;

    // Display results
    printf("\nProcess\tAT\tBT\tST\tCT\tTAT\tWT\tRT\n");

    for(int i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        pid[i], at[i], bt[i], st[i], ct[i],
        tat[i], wt[i], rt[i]);
    }

    printf("\nAverage Waiting Time = %.2f", avg1);
    printf("\nAverage Turnaround Time = %.2f\n", avg2);

    return 0;
}
