#include <stdio.h>

typedef struct {
    char pattern[6];
    char position;
} Pattern;

void init_pattern(Pattern *pattern) {
    pattern->pattern[0] = 'r';
    pattern->pattern[1] = 'o';
    pattern->pattern[2] = 'y';
    pattern->pattern[3] = 'g';
    pattern->pattern[4] = 'b';
    pattern->pattern[5] = 'v';
    pattern->position = 0;
}

int color_index(char c) {
    const char *colors = "roygbv";
    for (int i = 0; i < 6; i++) {
        if (colors[i] == c) {
            return i;
        }
    }
    return -1;
}

int get_count(Pattern *pattern, char c) {
    int count = 0;
    do {
        pattern->position = (pattern->position + 1) % 6;
        count++;
    } while (pattern->pattern[pattern->position] != c);

    return count;
}

unsigned int max_distance(int freq[6]) {
    int position = 0;
    unsigned int total = 0;
    int remaining = 0;

    for (int i = 0; i < 6; i++) {
        remaining += freq[i];
    }

    while (remaining > 0) {
        for (int step = 0; step < 6; step++) {
            int color = (position - step + 6) % 6;
            if (freq[color] > 0) {
                total += 6 - step;
                freq[color]--;
                position = color;
                remaining--;
                break;
            }
        }
    }

    return total;
}

int main() {
    FILE *file = fopen("input", "r");
    if (file == NULL) {
        perror("Failed to open file");
        return 1;
    }

    unsigned int part1 = 0;
    int freq[6] = {0};

    Pattern pattern = {};
    init_pattern(&pattern);

    int c;
    while ((c = getc(file)) != EOF) {
        int index = color_index((char)c);
        if (index < 0) {
            continue;
        }
        freq[index]++;
        part1 += get_count(&pattern, (char)c);
    }

    fclose(file);

    unsigned int part2 = max_distance(freq);

    printf("Part 1: %u\n", part1);
    printf("Part 2: %u\n", part2);
    return 0;
}
