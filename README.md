# distance_kernel
Calculates the distances between the coordinate points across two vectors in C program and x86-64 assembly language.

## Execution Time (average of 30 runs)

| Vector size | C (ms) | x86-64 (ms) | Speedup |
|---|---|---|---|
| 2^20 (1,048,576) | 5.0000 | 1.6333 | 3.06× |
| 2^24 (16,777,216) | 72.5667 | 26.3667 | 2.75× |
| 2^28 (268,435,456) | 1158.6333 | 415.6333 | 2.79× |

2^30 was not used because it exceeds the available memory, so 2^28 was used
instead, as allowed by the assignment.

## Analysis

Both kernels scale linearly with vector size: increasing n by 16× increases
execution time by roughly 16×, since every element requires the same fixed
amount of work.

The x86-64 kernel was consistently about 2.8× faster than the C kernel. The C
version was compiled without optimization (Debug mode), so the compiler stores
and reloads variables such as i, dx and dy from memory on every iteration. The
x86-64 kernel keeps everything in registers (the loop counter in rax, the
values in xmm0 and xmm1) and uses only the instructions needed per element:
movss, subss, mulss, addss, sqrtss and a movss store.

The 2^20 speedup (3.06×) differs slightly from the others because the times
are small and the timer only measures in milliseconds, so small variations
have a bigger effect.

## Correctness Check

The C kernel is the answer key; every element of the x86-64 output is compared
against it.

### Example input (n = 4)
![example](screenshots/input.png)

### 2^20
![2^20](screenshots/n20.png)

### 2^24
![2^24](screenshots/n24.png)

### 2^28
![2^28](screenshots/n28.png)

## Demo

https://github.com/user-attachments/assets/423fb8a4-f14a-46e3-93fb-be738d8e8b79


