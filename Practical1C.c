#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_TEMP 20.0f
#define MAX_TEMP 50.0f
#define TARGET 30.0f

//Generate random temperature data
void generateData(float arr[], int n){
    for (int i = 0; i < n; i++){
        arr[i] = MIN_TEMP + ((float)rand() / RAND_MAX) * (MAX_TEMP - MIN_TEMP);
    }
}

//Comparator for quick sort
int cmp(const void *a, const void *b){
    float fa = *(const float *)a;
    float fb = *(const float *)b;
    return (fa > fb) - (fa < fb);
}

//Linear Search: Find first index where temperature >= target
int linearSearch(float arr[], int n, float target){
    for (int i = 0; i < n; i++){
        if (arr[i] >= target)
            return i;
    }
    return -1;
}

//Binary Search: Find first index where temperature > target
int binarySearch(float arr[], int n, float target){
    int low = 0, high = n - 1, ans = -1;
    while (low <= high){
        int mid = low + (high - low) / 2;
        if (arr[mid] > target){
            ans = mid;
            high = mid - 1;
        }else{
            low = mid + 1;
        }
    }
    return ans;
}

int main(){
    srand((unsigned)time(NULL));

    int n = 100; // Data size
    float arr[n];

    printf("Sensor Data Size (n) = %d\n\n", n);

    // Generate and sort data
    generateData(arr, n);
    qsort(arr, n, sizeof(float), cmp);

    // Display first 100 sorted values
    printf("First 100 Sorted Temperatures (10 per line):\n");
    for (int i = 0; i < 100 && i < n; i++){
        printf("%6.2f ", arr[i]);
        if ((i + 1) % 10 == 0)
            printf("\n");
    }

    //Linear Search Timing
    clock_t t0 = clock();
    int idx_lin = linearSearch(arr, n, TARGET);
    clock_t t1 = clock();
    double time_lin_ms = (double)(t1 - t0) * 1000.0 / CLOCKS_PER_SEC;

    //Binary Search Timing
    clock_t t2 = clock();
    int idx_bin = binarySearch(arr, n, TARGET);
    clock_t t3 = clock();
    double time_bin_ms = (double)(t3 - t2) * 1000.0 / CLOCKS_PER_SEC;

    //Output Results
    printf("\nSearch Results:\n");
    if (idx_lin >= 0)
        printf("  Linear Search (>= %.2f): Index = %d, Value = %.4f\n", TARGET, idx_lin, arr[idx_lin]);
    else
        printf("  Linear Search: No temperature >= %.2f found.\n", TARGET);

    if (idx_bin >= 0)
        printf("  Binary Search (> %.2f): Index = %d, Value = %.4f\n", TARGET, idx_bin, arr[idx_bin]);
    else
        printf("  Binary Search: No temperature > %.2f found.\n", TARGET);

    //Time Taken
    printf("\nExecution Time:\n");
    printf("  Linear Search: %.4f ms\n", time_lin_ms);
    printf("  Binary Search: %.4f ms\n", time_bin_ms);

    return 0;
}