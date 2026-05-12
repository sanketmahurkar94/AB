#include <iostream>
#include <cuda_runtime.h>

using namespace std;

// CUDA Kernel
__global__ void vectorAdd(int *a, int *b, int *c, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if(i < n)
    {
        c[i] = a[i] + b[i];
    }
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int size = n * sizeof(int);

    // Host arrays
    int *h_a = new int[n];
    int *h_b = new int[n];
    int *h_c = new int[n];

    cout << "Enter elements of first vector:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> h_a[i];
    }

    cout << "Enter elements of second vector:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> h_b[i];
    }

    // Device arrays
    int *d_a, *d_b, *d_c;

    cudaMalloc((void**)&d_a, size);
    cudaMalloc((void**)&d_b, size);
    cudaMalloc((void**)&d_c, size);

    // Copy data from CPU to GPU
    cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice);

    // Kernel Launch
    vectorAdd<<<1, n>>>(d_a, d_b, d_c, n);

    // Copy result back to CPU
    cudaMemcpy(h_c, d_c, size, cudaMemcpyDeviceToHost);

    cout << "\nResultant Vector:\n";

    for(int i = 0; i < n; i++)
    {
        cout << h_c[i] << " ";
    }

    cout << endl;

    // Free Memory
    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);

    delete[] h_a;
    delete[] h_b;
    delete[] h_c;

    return 0;
}