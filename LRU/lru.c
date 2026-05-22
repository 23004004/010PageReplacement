#include "lru.h"

#include "./../utils/utils.h"

AlgoResult run_lru(int ref[], int n_ref, int n_frames)
{
    int frames[MAX_FRAMES];
    int last_used[MAX_REF];
    int hits = 0;
    int misses = 0;

    clear_frames(frames, n_frames);
    
    for (int i = 0; i < MAX_REF; i++) {
        last_used[i] = -1;
    }

    printf("\nLRU (N=%d)\n", n_frames);
    printf("step  ref  result  frames        victim\n");

    for (int step = 0; step < n_ref; step++) {
        int page = ref[step];
        int victim = -1;

        if (find_page(frames, n_frames, page) != -1) {
            hits++;
            printf("%-5d %-4d HIT     ", step + 1, page);
        } else {
            misses++;

            int free_slot = find_page(frames, n_frames, -1);

            if (free_slot != -1) {
                frames[free_slot] = page;
            } else {
                int victim_index = choose_lru_victim(frames, n_frames, last_used);
                victim = frames[victim_index];
                frames[victim_index] = page;
            }

            printf("%-5d %-4d MISS    ", step + 1, page);
        }

        last_used[page] = step;
        print_frames(frames, n_frames);
        if (victim == -1) {
            printf("    -\n");
        } else {
            printf("    %d\n", victim);
        }
    }

    printf("Totals: hits=%d misses=%d hit rate=%.2f%%\n",
           hits, misses, (hits * 100.0) / n_ref);

    AlgoResult result;
    result.hits     = hits;
    result.misses   = misses;
    result.hit_rate = (hits * 100.0) / n_ref;
    return result;
}