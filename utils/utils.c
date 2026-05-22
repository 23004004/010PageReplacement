#include "utils.h"
#include <stdio.h>

void clear_frames(int frames[], int n_frames)
{
    for (int i = 0; i < n_frames; i++) {
        frames[i] = -1;
    }
}

int find_page(int frames[], int n_frames, int page)
{
    for (int i = 0; i < n_frames; i++) {
        if (frames[i] == page) {
            return i;
        }
    }
    return -1;
}

void print_frames(int frames[], int n_frames)
{
    printf("[");
    for (int i = 0; i < n_frames; i++) {
        if (frames[i] == -1) {
            printf(" _");
        } else {
            printf(" %d", frames[i]);
        }

        if (i < n_frames - 1) {
            printf(",");
        }
    }
    printf(" ]");
}

int choose_min_victim(int frames[], int n_frames, int ref[], int n_ref, int step)
{
    int victim_index = 0;
    int max_next_use  = -1;

    for (int i = 0; i < n_frames; i++) {
        int next_use = n_ref + 1;

        for (int j = step + 1; j < n_ref; j++) {
            if (ref[j] == frames[i]) {
                next_use = j;
                break;
            }
        }

        if (next_use > max_next_use  ||
            (next_use == max_next_use  && frames[i] < frames[victim_index])) {
            max_next_use  = next_use;
            victim_index = i;
        }
    }

    return victim_index;
}

int choose_lru_victim(int frames[], int n_frames, int last_used[])
{
    int victim_index = 0;

    for (int i = 1; i < n_frames; i++) {
        if (last_used[frames[i]] < last_used[frames[victim_index]] ||
            (last_used[frames[i]] == last_used[frames[victim_index]] &&
             frames[i] < frames[victim_index])) {
            victim_index = i;
        }
    }

    return victim_index;
}