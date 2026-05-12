#include <iostream>
#include <omp.h>

using namespace std;

/* ---------- Minimum ---------- */
int findMin(int arr[], int n) {

    int minVal = arr[0];

    #pragma omp parallel for reduction(min:minVal)
    for (int i = 0; i < n; i++) {

        if (arr[i] < minVal)
            minVal = arr[i];
    }

    return minVal;
}

/* ---------- Maximum ---------- */
int findMax(int arr[], int n) {

    int maxVal = arr[0];

    #pragma omp parallel for reduction(max:maxVal)
    for (int i = 0; i < n; i++) {

        if (arr[i] > maxVal)
            maxVal = arr[i];
    }

    return maxVal;
}

/* ---------- Sum ---------- */
int findSum(int arr[], int n) {

    int sum = 0;

    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++) {

        sum += arr[i];
    }

    return sum;
}

/* ---------- Average ---------- */
float findAverage(int sum, int n) {

    return (float)sum / n;
}

/* ---------- Main Function ---------- */
int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int minVal = findMin(arr, n);
    int maxVal = findMax(arr, n);
    int sum = findSum(arr, n);
    float avg = findAverage(sum, n);

    cout << "\nMinimum = " << minVal << endl;
    cout << "Maximum = " << maxVal << endl;
    cout << "Sum     = " << sum << endl;
    cout << "Average = " << avg << endl;

    return 0;
}