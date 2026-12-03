#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>

int main() {
    pid_t original_pid = getpid();

    int *counts = mmap(NULL, 2 * sizeof(int),
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (counts == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    counts[0] = 1;  // Total processes
    counts[1] = 0;  // Child processes

    int i = 0;

    for (++i; i < 5; i++) {
        if (i % 2 == 0) {
            fork();
             fork();
        }
    }

    // Every process increments the shared counters.
    __sync_fetch_and_add(&counts[0], 1);
    __sync_fetch_and_add(&counts[1], 1);

    // Wait for children, where possible.
    while (wait(NULL) > 0);

    if (getpid() == original_pid) {
        printf("Total Processes: %d\n", counts[0]);
        printf("Child Processes: %d\n", counts[1]);
    }

    munmap(counts, 2 * sizeof(int));
    return 0;
}
