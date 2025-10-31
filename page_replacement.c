#include <stdio.h> 
#include <stdbool.h>
#include <string.h>

#define MAX_PAGES 20
#define MAX_FRAMES 5

void simulateFIFO(int pages[], int num_pages, int num_frames) {
    int frames[MAX_FRAMES];
    int front = 0;
    int page_faults = 0;

    printf("\n--- FIFO Page Replacement Algorithm ---\n");
    printf("Page Reference String: ");
    for (int i = 0; i < num_pages; i++) {
        printf("%d ", pages[i]);
    }
    printf("\n");

    for (int i = 0; i < num_frames; i++) {
        frames[i] = -1;
    }

    for (int i = 0; i < num_pages; i++) {
        int current_page = pages[i];
        bool found = false;

        for (int j = 0; j < num_frames; j++) {
            if (frames[j] == current_page) {
                found = true;
                break;
            }
        }

        if (!found) {
            frames[front] = current_page;
            front = (front + 1) % num_frames;
            page_faults++;
        }

        printf("Page %d: [", current_page);
        for (int j = 0; j < num_frames; j++) {
            if (frames[j] == -1) {
                printf(" - ");
            } else {
                printf(" %d ", frames[j]);
            }
        }
        printf("]\n");
    }
    printf("Total Page Faults (FIFO): %d\n", page_faults);
}

void simulateLRU(int pages[], int num_pages, int num_frames) {
    int frames[MAX_FRAMES];
    int recency[MAX_FRAMES]; 
    int time = 0;
    int page_faults = 0;

    printf("\n--- LRU Page Replacement Algorithm ---\n");
    printf("Page Reference String: ");
    for (int i = 0; i < num_pages; i++) {
        printf("%d ", pages[i]);
    }
    printf("\n");

    for (int i = 0; i < num_frames; i++) {
        frames[i] = -1;
        recency[i] = -1;
    }

    for (int i = 0; i < num_pages; i++) {
        int current_page = pages[i];
        bool found = false;
        int found_index = -1;

        for (int j = 0; j < num_frames; j++) {
            if (frames[j] == current_page) {
                found = true;
                found_index = j;
                break;
            }
        }

        if (found) {
            recency[found_index] = time;
        } else {
            page_faults++;

            int replace_index = -1;
            int min_recency = 99999; 
            for (int j = 0; j < num_frames; j++) {
                if (frames[j] == -1) {
                    replace_index = j;
                    break;
                }
            }

            if (replace_index == -1) {
                for (int j = 0; j < num_frames; j++) {
                    if (recency[j] < min_recency) {
                        min_recency = recency[j];
                        replace_index = j;
                    }
                }
            }

            frames[replace_index] = current_page;
            recency[replace_index] = time;
        }

        time++; 
        printf("Page %d: [", current_page);
        for (int j = 0; j < num_frames; j++) {
            if (frames[j] == -1) {
                printf(" - ");
            } else {
                printf(" %d ", frames[j]);
            }
        }
        printf("]\n");
    }
    printf("Total Page Faults (LRU): %d\n", page_faults);
}

int main() {
    int pages[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    int num_pages = sizeof(pages) / sizeof(pages[0]);
    int num_frames = 3;

    simulateFIFO(pages, num_pages, num_frames); 
    simulateLRU(pages, num_pages, num_frames);

    return 0;
}
