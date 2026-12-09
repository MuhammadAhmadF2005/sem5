#include <stdio.h>
#include <pthread.h>
#include <sys/time.h>
#include <stdlib.h>

#define LOOPCOUNT 10000 
#define NUMTHREADS 2

pthread_mutex_t m;

int counter = 0;
void* thread_func(void *argp) {
    int count = (int) argp;
    for(int i=0; i<count; i++) {
        pthread_mutex_lock(&m);
        counter = counter +1;
        pthread_mutex_unlock(&m);
    }
    return NULL;
}


int main(int argc, char* argv[]) {

    // inti mutex
    pthread_mutex_init(&m, NULL);

    int count = atoi(argv[1]);

    pthread_t tid[NUMTHREADS];

    // for(int i=0; i<NUMTHREADS; i++)
    pthread_create(&tid[0], NULL, thread_func, (void *)count);
    pthread_create(&tid[1], NULL, thread_func, (void *)count);

    printf("in mian: after creation\n");

    // wait for threads to finish
    for(int i=0; i<NUMTHREADS; i++)
        pthread_join(tid[i], NULL);

    printf("counter after threads = %d\n", counter);

    pthread_mutex_destroy(&m);
	return 0;
}
