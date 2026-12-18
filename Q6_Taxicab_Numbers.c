#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

typedef unsigned long long ULL;

/* Store a cube sum and the two numbers that create it */
typedef struct {
    ULL sum;
    unsigned int a, b;
} Pair;

/* Sort pairs by their calculated sum */
int compare(const void *x, const void *y) {
    ULL a = ((const Pair *)x)->sum;
    ULL b = ((const Pair *)y)->sum;

    return (a > b) - (a < b);
}

int main(int argc, char *argv[]) {
/* Check that N was provided as a command-line argument */
if (argc != 2) {
printf("Usage: %s N\n", argv[0]);
return 1;
}

char *end;
unsigned long requested = strtoul(argv[1], &end, 10);

/* Validate the requested number of results */
if (*argv[1] == '\0' || *end != '\0' ||
requested < 1 || requested > 1000) {
puts("Enter N between 1 and 1000.");
return 1;
}

            int found = 0;
            ULL bound = 16;
        
            /* Increase the search range until enough results are found */
            while (found < (int)requested) {
                size_t count = (size_t)bound * (bound + 1) / 2;
        
                if (count > SIZE_MAX / sizeof(Pair)) {
                    puts("Search space is too large.");
                    return 1;
                }
        
                Pair *p = malloc(count * sizeof(Pair));
        
                if (!p) {
            puts("Memory allocation failed.");
            return 1;
        }

        size_t k = 0;

        /* Generating sums of two cubes */
        for (ULL a = 1; a <= bound; a++) {
            for (ULL b = a; b <= bound; b++) {
                ULL aa = a * a * a;
                ULL bb = b * b * b;
        
                        /* Preventing negative integer overflow */
                        if (ULLONG_MAX - aa < bb)
                            continue;
        
                        p[k++] = (Pair){
                            aa + bb,
                            (unsigned int)a,
                            (unsigned int)b
                        };
                    }
                }
        
                /* Equal sums will be next to each other after sorting */
                qsort(p, k, sizeof(Pair), compare);
        
                found = 0;
        
                /* Search for groups containing the same cube sum */
                for (size_t i = 0; i < k;) {
                    size_t j = i + 1;
        
                    while (j < k && p[j].sum == p[i].sum)
                        j++;
        
                    /* At least two pairs produce the same sum */
                    if (j - i >= 2) {
                        printf("%d. %llu = %u^3 + %u^3 = %u^3 + %u^3\n",
                               found + 1,
                               p[i].sum,
                               p[i].a, p[i].b,
                               p[i + 1].a, p[i + 1].b);
        
                        found++;
        
                        if (found == (int)requested)
                            break;
                    }
        
                    i = j;
                }
        
                free(p);

/*
* Expand the search range if more results are needed.
* This allows larger cube sums to be found.
*/
if (found < (int)requested) {
if (bound > 1000000) {
    puts("Search limit reached.");
    return 1;
}

bound *= 2;
}
    }

    return 0;
}
