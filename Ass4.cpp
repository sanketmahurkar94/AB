#include <stdio.h>
#include <omp.h>

#define N 8
#define M 4

int a[N], b[N], c[N];

int p[M][M], q[M][M], r[M][M];

void vectorAdd() {
    #pragma omp parallel for
    for (int i = 0; i < N; i++)
        c[i] = a[i] + b[i];
}

void matMul() {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++) {
            int sum = 0;
            for (int k = 0; k < M; k++)
                sum += p[i][k] * q[k][j]; 
            r[i][j] = sum;
        }
}

int main() {
    for (int i = 0; i < N; i++) {
        a[i] = i + 1;
        b[i] = i + 1;
    }

    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++) {
            p[i][j] = 1;
            q[i][j] = 2;
        }

    vectorAdd();
    printf("Vector Addition:\n");
    for (int i = 0; i < N; i++)
        printf("  %d + %d = %d\n", a[i], b[i], c[i]);

    matMul();
    printf("\nMatrix Multiplication (%dx%d):\n", M, M);
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++)
            printf(" %d ", r[i][j]);
        printf("\n");
    }

    return 0;
}





#include <iostream>
#include <cuda_runtime.h>

using namespace std;

/* ================= VECTOR ADDITION KERNEL ================= */
__global__ void vectorAdd(int *a, int *b, int *c, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < n)
    {
        c[i] = a[i] + b[i];
    }
}

/* ============== MATRIX MULTIPLICATION KERNEL ============== */
__global__ void matrixMultiply(int *a, int *b, int *c, int rows, int cols)
{
    int row = threadIdx.y;
    int col = threadIdx.x;

    int sum = 0;

    if (row < rows && col < cols)
    {
        for (int k = 0; k < cols; k++)
        {
            sum += a[row * cols + k] * b[k * cols + col];
        }

        c[row * cols + col] = sum;
    }
}

/* ========================= MAIN ========================= */
int main()
{
    int choice;

    cout << "1. Vector Addition" << endl;
    cout << "2. Matrix Multiplication" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    /* ================= VECTOR ADDITION ================= */
    if (choice == 1)
    {
        int n;

        cout << "\nEnter number of elements: ";
        cin >> n;

        int size = n * sizeof(int);

        // Host arrays (CPU memory)
        int *h_a = new int[n];
        int *h_b = new int[n];
        int *h_c = new int[n];

        cout << "Enter elements of first vector:\n";
        for (int i = 0; i < n; i++)
            cin >> h_a[i];

        cout << "Enter elements of second vector:\n";
        for (int i = 0; i < n; i++)
            cin >> h_b[i];

        // Device arrays (GPU memory)
        int *d_a, *d_b, *d_c;

        cudaMalloc((void**)&d_a, size);
        cudaMalloc((void**)&d_b, size);
        cudaMalloc((void**)&d_c, size);

        // Copy data from CPU to GPU
        cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice);
        cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice);

        // Launch kernel
        vectorAdd<<<1, n>>>(d_a, d_b, d_c, n);

        // Copy result from GPU to CPU
        cudaMemcpy(h_c, d_c, size, cudaMemcpyDeviceToHost);

        // Display result
        cout << "\nResultant Vector:\n";
        for (int i = 0; i < n; i++)
            cout << h_c[i] << " ";
        cout << endl;

        // Free memory
        cudaFree(d_a);
        cudaFree(d_b);
        cudaFree(d_c);

        delete[] h_a;
        delete[] h_b;
        delete[] h_c;
    }

    /* =============== MATRIX MULTIPLICATION =============== */
    else if (choice == 2)
    {
        int rows, cols;

        cout << "\nEnter number of rows: ";
        cin >> rows;

        cout << "Enter number of columns: ";
        cin >> cols;

        int size = rows * cols * sizeof(int);

        // Host matrices (CPU memory)
        int *h_a = new int[rows * cols];
        int *h_b = new int[rows * cols];
        int *h_c = new int[rows * cols];

        cout << "\nEnter elements of first matrix:\n";
        for (int i = 0; i < rows * cols; i++)
            cin >> h_a[i];

        cout << "\nEnter elements of second matrix:\n";
        for (int i = 0; i < rows * cols; i++)
            cin >> h_b[i];

        // Device matrices (GPU memory)
        int *d_a, *d_b, *d_c;

        cudaMalloc((void**)&d_a, size);
        cudaMalloc((void**)&d_b, size);
        cudaMalloc((void**)&d_c, size);

        // Copy data from CPU to GPU
        cudaMemcpy(d_a, h_a, size, cudaMemcpyHostToDevice);
        cudaMemcpy(d_b, h_b, size, cudaMemcpyHostToDevice);

        // Define thread block dimensions
        dim3 threads(cols, rows);

        // Launch kernel
        matrixMultiply<<<1, threads>>>(d_a, d_b, d_c, rows, cols);

        // Copy result from GPU to CPU
        cudaMemcpy(h_c, d_c, size, cudaMemcpyDeviceToHost);

        // Display result
        cout << "\nResultant Matrix:\n";
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << h_c[i * cols + j] << " ";
            }
            cout << endl;
        }

        // Free memory
        cudaFree(d_a);
        cudaFree(d_b);
        cudaFree(d_c);

        delete[] h_a;
        delete[] h_b;
        delete[] h_c;
    }

    else
    {
        cout << "Invalid Choice!" << endl;
    }

    return 0;
}