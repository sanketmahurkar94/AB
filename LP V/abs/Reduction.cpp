#include <iostream>
#include <omp.h>

using namespace std;

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];

    cout << "Enter array elements:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int sum = 0;
    int min = arr[0];
    int max = arr[0];

    // Parallel Sum
    #pragma omp parallel for reduction(+:sum)
    for(int i = 0; i < n; i++)
    {
        sum = sum + arr[i];
    }

    // Parallel Minimum
    #pragma omp parallel for reduction(min:min)
    for(int i = 0; i < n; i++)
    {
        if(arr[i] < min)
        {
            min = arr[i];
        }
    }

    // Parallel Maximum
    #pragma omp parallel for reduction(max:max)
    for(int i = 0; i < n; i++)
    {
        if(arr[i] > max)
        {
            max = arr[i];
        }
    }

    float average = (float)sum / n;

    cout << "\nSum = " << sum;

    cout << "\nMinimum = " << min;

    cout << "\nMaximum = " << max;

    cout << "\nAverage = " << average << endl;

    return 0;
}