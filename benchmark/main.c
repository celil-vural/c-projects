#define _GNU_SOURCE
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#include "benchmarks.h"

/* ------------------- MAIN ------------------- */
int main(const int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return 1;
    }

    char path[1024];
    snprintf(path, sizeof(path), "%s/test.bin", argv[1]);

    char *buf;
    posix_memalign((void **)&buf, ALIGNMENT, BUF_SIZE);

    metrics_t m;
    const long blocks = TEST_SIZE / BUF_SIZE;

    /* SEQ WRITE */
    int fd = open(path, O_CREAT | O_WRONLY | O_DIRECT, 0644);
    metrics_init(&m);
    sequential_write(fd, buf, &m);
    fsync(fd);
    close(fd);
    metrics_print("Sequential Write", &m);

    /* SEQ READ */
    fd = open(path, O_RDONLY | O_DIRECT);
    metrics_init(&m);
    sequential_read(fd, buf, &m);
    close(fd);
    metrics_print("Sequential Read", &m);

    /* RAND WRITE */
    fd = open(path, O_WRONLY | O_DIRECT);
    metrics_init(&m);
    random_write(fd, buf, &m, blocks);
    fsync(fd);
    close(fd);
    metrics_print("Random Write", &m);

    /* RAND READ */
    fd = open(path, O_RDONLY | O_DIRECT);
    metrics_init(&m);
    random_read(fd, buf, &m, blocks);
    close(fd);
    metrics_print("Random Read", &m);

    free(buf);
    unlink(path);
    return 0;
}
