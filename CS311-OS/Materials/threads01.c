#include <stdio.h>
#include <pthread.h>

#define LOOPCOUNT 10 
#define NUMTHREADS 2

void* thread_func1(void *argp) {
    for(int i=0; i<LOOPCOUNT; i++)
        printf("hello world 1\n");
    return NULL;
}

void* thread_func2(void *argp) {
    for(int i=0; i<LOOPCOUNT; i++)
        printf("hello world 2\n");
    return NULL;
}


int main(int argc, char* argv[]) {

    pthread_t tid[NUMTHREADS];

    // for(int i=0; i<NUMTHREADS; i++)
    pthread_create(&tid[0], NULL, thread_func1, NULL);
    pthread_create(&tid[1], NULL, thread_func2, NULL);

    printf("in mian: after creation\n");

    // wait for threads to finish
    for(int i=0; i<NUMTHREADS; i++)
        pthread_join(tid[i], NULL);

    printf("in mian: after threads ended\n");

	return 0;
}
