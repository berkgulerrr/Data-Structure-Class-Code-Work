/*
* Bogosort
 * --------
 * Bogosort sorts an array by shuffling it randomly until it happens to be
 * in order. It has no strategy: it checks whether the array is sorted,
 * and if it isn't, shuffles everything and tries again. With n elements
 * there are n! possible orderings and only one is sorted, so the expected
 * number of shuffles grows factorially. That makes it one of the least
 * efficient sorting algorithms that still always finishes (with
 * probability 1).
 *
 * The name comes from "bogus", hacker slang for something fake or
 * nonsensical, as listed in the Jargon File, a dictionary of early
 * programmer slang. It is also called permutation sort, stupid sort,
 * shotgun sort, or monkey sort, after the idea of monkeys typing at random
 * until they produce Shakespeare.
 *
 * This program runs bogosort on arrays of size 1 to MAX_N, several trials
 * each, and compares the measured number of shuffles with the n * n!
 * estimate.
 */

#include <stdio.h>
#include <stdlib.h>   // rand, srand
#include <time.h>     // time, clock, CLOCKS_PER_SEC

#define MAX_N 11      // largest array size to test (runtime explodes past ~11)
#define TRIALS 5      // runs per size, averaged

/*
 * Returns 1 if arr is in non-decreasing order, 0 otherwise.
 * Checks each adjacent pair once: O(n).
 */
int isSorted(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) return 0;   // found an out-of-order pair
    }
    return 1;
}

/*
 * Fisher-Yates shuffle: walks from the end of the array to the front,
 * swapping each element with a random element at or before it.
 * Every permutation is (roughly) equally likely. O(n).
 */
void shuffle(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);   // random index in [0, i]
        int temp = arr[i];          // swap arr[i] and arr[j]
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

long long count = 0;   // total shuffles done in one sort; long long since counts get big at n = 10

/*
 * Bogosort: keep shuffling until the array happens to be sorted.
 * Each outer iteration does n shuffles before checking again,
 * so the sortedness check only happens after every n-th shuffle.
 */
void bogoSort(int arr[], int n) {
    while (!isSorted(arr, n)) {
        for (int i = 0; i < n; i++) {
            shuffle(arr, n);
            count++;               // one more shuffle performed
        }
    }
} // Expected ~n! checks * n shuffles each -> O(N * N!) shuffles

/*
 * Iterative n! using long long (fits up to 20!).
 */
long long factorial(int n) {
    long long f = 1;
    for (int i = 2; i <= n; i++) f *= i;
    return f;
}

int main(void) {
    srand(time(NULL));   // seed the RNG with the current time so each run differs

    // test every array size from 1 up to MAX_N
    for (int n = 1; n <= MAX_N; n++) {
        int arr[MAX_N];              // big enough for the largest n
        long long totalTries = 0;    // sum of shuffle counts across all trials
        double totalSecs = 0.0;      // sum of CPU time across all trials

        printf("n = %d  (~n * n! = %lld)\n", n, n * factorial(n));

        for (int t = 0; t < TRIALS; t++) {
            for (int i = 0; i < n; i++) arr[i] = i + 1;  // fill with 1..n
            shuffle(arr, n);                             // random starting order

            count = 0;                   // reset counter for this trial
            clock_t start = clock();     // time only the sort itself
            bogoSort(arr, n);
            double secs = (double)(clock() - start) / CLOCKS_PER_SEC;

            if (!isSorted(arr, n)) {                     // the actual test
                printf("FAIL: n = %d not sorted\n", n);
                return 1;                                // exit with error code
            }

            // per-trial result
            printf("  trial %d: %-14lld tries  %8.3f s\n", t + 1, count, secs);

            totalTries += count;
            totalSecs  += secs;
        }

        // averages over all trials for this n
        printf("  average: %-14lld tries  %8.3f s\n\n",
               totalTries / TRIALS, totalSecs / TRIALS);
    }

    printf("All sizes passed.\n");
    return 0;   // success
}