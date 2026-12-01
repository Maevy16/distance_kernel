#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

extern void distance(int n, float* x1, float* x2, float* y1, float* y2, float* z);

#define RUNS 30     //number of times to run each kernel

void cdistance(int n, float* x1, float* x2, float* y1, float* y2, float* z) {
    for (int i = 0; i < n; i++) {
        float dx = x2[i] - x1[i];   //difference in x
        float dy = y2[i] - y1[i];   //difference in y
        z[i] = sqrtf(dx * dx + dy * dy);
    }
}

int main() {
    int n;      //size of vector
    FILE* fp;   //input file
    int useFile = (fopen_s(&fp, "input.txt", "r") == 0);   //use input.txt if it exists

    if (useFile) {
        fscanf_s(fp, "%d", &n);     //get the size of vector from file
    }
    else {
        printf("Size of vector: ");
        scanf_s("%d", &n);  //get the size of vector from user
    }

    float* x1 = (float*)malloc(n * sizeof(float));  // room for n floats
    float* x2 = (float*)malloc(n * sizeof(float));
    float* y1 = (float*)malloc(n * sizeof(float));
    float* y2 = (float*)malloc(n * sizeof(float));
    float* zc = (float*)malloc(n * sizeof(float));  //result of C kernel
    float* za = (float*)malloc(n * sizeof(float));  //result of asm kernel
    if (x1 == NULL || x2 == NULL || y1 == NULL || y2 == NULL || zc == NULL || za == NULL) {
        printf("Not enough memory\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        if (useFile) {
            // Read coordinates for each point
            fscanf_s(fp, "%f %f %f %f", &x1[i], &x2[i], &y1[i], &y2[i]);
        }
        else {
            //random value from 0 to 10
            x1[i] = (float)rand() / RAND_MAX * 10.0f;
            x2[i] = (float)rand() / RAND_MAX * 10.0f;
            y1[i] = (float)rand() / RAND_MAX * 10.0f;
            y2[i] = (float)rand() / RAND_MAX * 10.0f;
        }
    }
    if (useFile) {
        fclose(fp);
    }

    printf("\nInput:\n");
    printf("  i        x1          x2          y1          y2\n");
    for (int i = 0; i < 10 && i < n; i++) {
        printf("%3d  %10.6f  %10.6f  %10.6f  %10.6f\n", i, x1[i], x2[i], y1[i], y2[i]);
    }

    clock_t start, end;     //for timing

    start = clock();
    for (int r = 0; r < RUNS; r++) {
        cdistance(n, x1, x2, y1, y2, zc);   //call the C kernel
    }
    end = clock();
    double timeC = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC / RUNS;

    start = clock();
    for (int r = 0; r < RUNS; r++) {
        distance(n, x1, x2, y1, y2, za);    //call the assembly kernel
    }
    end = clock();
    double timeAsm = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC / RUNS;

    printf("\nSize of vector: %d\n", n);
    printf("C average time: %.4f ms\n", timeC);
    printf("x86-64 average time: %.4f ms\n", timeAsm);

    printf("\nResult (C): ");
    for (int i = 0; i < 10 && i < n; i++) {
        printf("%.8f ", zc[i]);
    }

    printf("\nResult (x86-64): ");
    for (int i = 0; i < 10 && i < n; i++) {
        printf("%.8f ", za[i]);
    }

    int errors = 0;   
    for (int i = 0; i < n; i++) {
        if (fabsf(zc[i] - za[i]) > 1e-5f) {
            errors++;
        }
    }
    
    if (errors == 0) {
        printf("\n\nx86-64 kernel output is correct\n");
    }
    else {
        printf("\n\nx86-64 kernel output is incorrect (%d errors)\n", errors);
    }

    free(x1);
    free(x2);
    free(y1);
    free(y2);
    free(zc);
    free(za);
    return 0;
}
