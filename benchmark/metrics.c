#include "metrics.h"

/* ------------------- METRICS ------------------- */

void metrics_init(metrics_t *m) {
    m->min_mb_s = 1e18;
    m->max_mb_s = 0.0;
    m->total_time = 0.0;
    m->total_bytes = 0;
}

void metrics_update(metrics_t *m, const size_t bytes, const double sec) {
    const double mb = bytes / (1024.0 * 1024.0);
    const double speed = mb / sec;

    if (speed < m->min_mb_s) m->min_mb_s = speed;
    if (speed > m->max_mb_s) m->max_mb_s = speed;

    m->total_time += sec;
    m->total_bytes += bytes;
}

void metrics_print(const char *title, const metrics_t *m) {
    const double total_mb = m->total_bytes / (1024.0 * 1024.0);
    const double avg = total_mb / m->total_time;

    printf("\n[%s]\n", title);
    printf("  Total Data : %.2f MB\n", total_mb);
    printf("  Total Time : %.3f s\n", m->total_time);
    printf("  Avg Speed  : %.2f MB/s\n", avg);
    printf("  Min Speed  : %.2f MB/s\n", m->min_mb_s);
    printf("  Max Speed  : %.2f MB/s\n", m->max_mb_s);
}
