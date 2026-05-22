#include "main.h"
#include "./FIFO/fifo.h"
#include "./LRU/lru.h"
#include "./MIN/min.h"

int main()
{
    int n_frames = 3;
    int secuencia[] = {7,0,1,2,0,3,0,4,2,3,0,3,2,1,2,0,1,7,0,1};
    int n_ref = sizeof(secuencia) / sizeof(secuencia[0]);
    int ref[MAX_REF];

    for (int i = 0; i < n_ref; i++) {
        ref[i] = secuencia[i];
    }

    printf("Frame count: %d\n", n_frames);
    printf("Reference string:");
    for (int i = 0; i < n_ref; i++) {
        printf(" %d", ref[i]);
    }
    printf("\n");

    AlgoResult r_fifo = fifo(ref, n_ref, n_frames);
    AlgoResult r_min = run_min(ref, n_ref, n_frames);
    AlgoResult r_lru = run_lru(ref, n_ref, n_frames);

    printf("\n============================================\n");
    printf("       COMPARISON SUMMARY (N=%d)\n", n_frames);
    printf("============================================\n");
    printf("%-12s %-8s %-8s %s\n", "Algorithm", "Hits", "Misses", "Hit Rate");
    printf("--------------------------------------------\n");
    printf("%-12s %-8d %-8d %.2f%%\n", "FIFO", r_fifo.hits, r_fifo.misses, r_fifo.hit_rate);
    printf("%-12s %-8d %-8d %.2f%%\n", "MIN", r_min.hits, r_min.misses, r_min.hit_rate);
    printf("%-12s %-8d %-8d %.2f%%\n", "LRU", r_lru.hits, r_lru.misses, r_lru.hit_rate);
    printf("============================================\n");


    // ============ BELADY'S ANOMALY ============
    int belady_seq[]  = {1,2,3,4,1,2,5,1,2,3,4,5};
    int belady_n_ref  = sizeof(belady_seq) / sizeof(belady_seq[0]);
    int belady_ref[MAX_REF];

    for (int i = 0; i < belady_n_ref; i++) {
        belady_ref[i] = belady_seq[i];
    }

    printf("\n\n============================================\n");
    printf("       BELADY'S ANOMALY DEMO\n");
    printf("       FIFO only\n");
    printf("============================================\n");

    AlgoResult b3 = fifo(belady_ref, belady_n_ref, 3);
    AlgoResult b4 = fifo(belady_ref, belady_n_ref, 4);

    printf("\n--------------------------------------------\n");
    printf("%-12s %-8s %-8s %s\n", "Frames", "Hits", "Misses", "Hit Rate");
    printf("--------------------------------------------\n");
    printf("%-12d %-8d %-8d %.2f%%\n", 3, b3.hits, b3.misses, b3.hit_rate);
    printf("%-12d %-8d %-8d %.2f%%\n", 4, b4.hits, b4.misses, b4.hit_rate);
    printf("--------------------------------------------\n");
    printf("N=4 tiene %d misses MAS que N=3\n", b4.misses - b3.misses);
    printf("============================================\n");

    return 0;
}
