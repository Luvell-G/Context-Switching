#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

static void* identify(void* arg) {
    (void)arg;
    pid_t pid = getpid();
    printf("My pid is %d\n", pid);
    return NULL;
}

int main(void) {
    pthread_t thread;

    if (pthread_create(&thread, NULL, identify, NULL) != 0) {
        perror("pthread_create");
        return 1;
    }

    
    identify(NULL);

    
    pthread_join(thread, NULL);

    return 0;
}