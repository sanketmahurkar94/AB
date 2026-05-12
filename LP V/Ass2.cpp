#include <iostream>
#include <omp.h>

using namespace std;

// ---------- Sequential Bubble Sort ----------
void bubbleSequential(int a[], int n)
{
    for(int i = 0; i < n-1; i++)
    {
        for(int j = 0; j < n-i-1; j++)
        {
            if(a[j] > a[j+1])
            {
                swap(a[j], a[j+1]);
            }
        }
    }
}

// ---------- Parallel Bubble Sort ----------
void bubbleParallel(int a[], int n)
{
    for(int i = 0; i < n; i++)
    {
        #pragma omp parallel for
        for(int j = 0; j < n-1; j++)
        {
            if(a[j] > a[j+1])
            {
                swap(a[j], a[j+1]);
            }
        }
    }
}

// ---------- Merge Function ----------
void merge(int a[], int l, int m, int r)
{
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];

    for(int i = 0; i < n1; i++)
        L[i] = a[l+i];

    for(int j = 0; j < n2; j++)
        R[j] = a[m+1+j];

    int i = 0, j = 0, k = l;

    while(i < n1 && j < n2)
    {
        if(L[i] <= R[j])
            a[k++] = L[i++];
        else
            a[k++] = R[j++];
    }

    while(i < n1)
        a[k++] = L[i++];

    while(j < n2)
        a[k++] = R[j++];
}

// ---------- Sequential Merge Sort ----------
void mergeSequential(int a[], int l, int r)
{
    if(l < r)
    {
        int m = (l + r) / 2;

        mergeSequential(a, l, m);
        mergeSequential(a, m+1, r);

        merge(a, l, m, r);
    }
}

// ---------- Parallel Merge Sort ----------
void mergeParallel(int a[], int l, int r)
{
    if(l < r)
    {
        int m = (l + r) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            mergeParallel(a, l, m);

            #pragma omp section
            mergeParallel(a, m+1, r);
        }

        merge(a, l, m, r);
    }
}

// ---------- Print Array ----------
void printArray(int a[], int n)
{
    for(int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << endl;
}

// ---------- Main ----------
int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int a1[n], a2[n], a3[n], a4[n];

    cout << "Enter elements:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> a1[i];

        a2[i] = a1[i];
        a3[i] = a1[i];
        a4[i] = a1[i];
    }

    double start, end;

    // Sequential Bubble Sort
    start = omp_get_wtime();

    bubbleSequential(a1, n);

    end = omp_get_wtime();

    cout << "\nSequential Bubble Sort:\n";
    printArray(a1, n);

    cout << "Time = " << end-start << " seconds\n";

    // Parallel Bubble Sort
    start = omp_get_wtime();

    bubbleParallel(a2, n);

    end = omp_get_wtime();

    cout << "\nParallel Bubble Sort:\n";
    printArray(a2, n);

    cout << "Time = " << end-start << " seconds\n";

    // Sequential Merge Sort
    start = omp_get_wtime();

    mergeSequential(a3, 0, n-1);

    end = omp_get_wtime();

    cout << "\nSequential Merge Sort:\n";
    printArray(a3, n);

    cout << "Time = " << end-start << " seconds\n";

    // Parallel Merge Sort
    start = omp_get_wtime();

    mergeParallel(a4, 0, n-1);

    end = omp_get_wtime();

    cout << "\nParallel Merge Sort:\n";
    printArray(a4, n);

    cout << "Time = " << end-start << " seconds\n";

    return 0;
}