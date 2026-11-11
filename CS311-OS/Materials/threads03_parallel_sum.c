/*
 * make_array_random(long size):
 *   dynamically allocates an array of "size" integers
 *   initialiezes the array with random values less than MODULO
 *   returns the address of this initialized array
 *
 * long sum_array(long *arr, long size):
 *   sums the elements of the array and returns the result
 *
 *

*/



#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#define N 1000000000
#define NTHREADS 8
#define MODULO 10

long * make_array_random(long size) {

    srand(time(NULL));

    long * arr = malloc(size*sizeof(long));
    if (arr==NULL) exit(-1);

    for(long i=0; i<size; i++)
        arr[i] = rand()%MODULO;

    return arr;
}


long sum_array(long *arr, long size) {
    long sum = 0;
    for(long i=0; i<size; i++)
        sum = sum + arr[i];

    return sum;
}

struct data {
    long *start;
    long len;
};

void *partial_sum(void *argp){
    struct data *d = (struct data *)argp;

    long sum = 0;
    for(long i=0; i<d->len; i++)
        sum = sum + d->start[i];

    return (void *)sum;

}

long sum_array_parallel(long *arr, long size) {
    int chunksize = size/NTHREADS;

    struct data d_array[NTHREADS];
    for(int i=0; i<NTHREADS; i++){
        d_array[i].start = arr + i*chunksize;
        d_array[i].len = chunksize;
    }

    pthread_t tids[NTHREADS];
    for(int i=0; i<NTHREADS; i++)
        pthread_create(&tids[i], NULL, partial_sum, &d_array[i]);

    long result[NTHREADS] = {0};
    for(int i=0; i<NTHREADS; i++)
        pthread_join(tids[i], (void **)&result[i]);

    long sum = 0;
    for(int i=0; i<NTHREADS; i++)
        sum = sum + result[i];

    return sum;
}



int main() {

    struct timeval start_time, end_time;
    long seconds, microseconds;
    double elapsed_time;

    long * arr = make_array_random(N);


    gettimeofday(&start_time, NULL);
    long sum1 = sum_array(arr, N);
    gettimeofday(&end_time, NULL);
    seconds = end_time.tv_sec - start_time.tv_sec;
    microseconds = end_time.tv_usec - start_time.tv_usec;
    elapsed_time = seconds + microseconds / 1000000.0;
    printf("single thread sum =%ld;  took %lf seconds\n", sum1, elapsed_time);

    gettimeofday(&start_time, NULL);
    long sum2 = sum_array_parallel(arr, N);
    gettimeofday(&end_time, NULL);
    seconds = end_time.tv_sec - start_time.tv_sec;
    microseconds = end_time.tv_usec - start_time.tv_usec;
    elapsed_time = seconds + microseconds / 1000000.0;
    printf("multi thread sum =%ld;  took %lf seconds\n", sum2, elapsed_time);

    free(arr);
    return 0;
}

