#include <iostream>
#include <cuda_runtime.h>

using namespace std;

// CUDA Kernel for Matrix Multiplication
__global__ void matrixMultiply(int *a, int *b, int *c, int rows, int cols)
{
    int row = threadIdx.y;
    int col = threadIdx.x;

    int sum = 0;

    if(row < rows && col < cols)
    {
        for(int k = 0; k < cols; k++)
        {
            sum += a[row * cols + k] * b[k * cols + col];
        }

        c[row * cols + col] = sum;
    }
}

int main()
{
    int rows, cols;

    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    int size = rows * cols * sizeof(int);

    // Host matrices
    int *h_a = new int[rows * cols];
    int *h_b = new int[rows * cols];
    int *h_c = new int[rows * cols];

    cout << "\nEnter elements of first matrix:\n";

    for(int i = 0; i < rows * cols; i++)
    {
        cin >> h_a[i];
    }

    cout << "\nEnter elements of second matrix:\n";

    for(int i = 0; i < rows * cols; i++)
    {
        cin >> h_b[i];
    }

    // Device matrices
    int *d_a, *d_b, *d_c;

    cudaMalloc((void**)&d_a, size);
    cudaMalloc((void**)&d_b, size);
    cudaMalloc((void**)&d_c, size);

    // Copy data from CPU to GPU
    cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice);

    // Define thread block size
    dim3 threads(cols, rows);

    // Kernel Launch
    matrixMultiply<<<1, threads>>>(d_a, d_b, d_c, rows, cols);

    // Copy result back to CPU
    cudaMemcpy(h_c, d_c, size, cudaMemcpyDeviceToHost);

    cout << "\nResultant Matrix:\n";

    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            cout << h_c[i * cols + j] << " ";
        }

        cout << endl;
    }

    // Free GPU Memory
    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);

    delete[] h_a;
    delete[] h_b;
    delete[] h_c;

    return 0;
}