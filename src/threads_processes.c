
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <stdint.h>  

static void* worker(void* arg) {
    int* data = (int*)arg;
    *data = *data + 1;
    printf("Data is %d\n", *data);

  
    return (void*)(intptr_t)42;
}

int data;  

int main(void) {
    int status = 0;
    data = 0;

    pthread_t thread;
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
      
        void* retval = NULL;

        pthread_create(&thread, NULL, worker, &data);
        pthread_join(thread, &retval);

        printf("Child got worker return value: %ld\n", (long)(intptr_t)retval);
        return 0;
    } else {
        
        void* retval = NULL;

        pthread_create(&thread, NULL, worker, &data);
        pthread_join(thread, &retval);
        printf("Parent got worker return value: %ld\n", (long)(intptr_t)retval);

        pthread_create(&thread, NULL, worker, &data);
        pthread_join(thread, &retval);
        printf("Parent got worker return value: %ld\n", (long)(intptr_t)retval);

        wait(&status);
    }

    return 0;
}