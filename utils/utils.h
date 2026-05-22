#ifndef UTILS_H
#define UTILS_H

void clear_frames(int frames[], int n_frames);
int find_page(int frames[], int n_frames, int page);
void print_frames(int frames[], int n_frames);
int choose_min_victim(int frames[], int n_frames, int ref[], int n_ref, int step);
int choose_lru_victim(int frames[], int n_frames, int last_used[]);

#endif
