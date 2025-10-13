#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int main(void) {
    FILE *in = fopen("input.txt", "r");
    FILE *out = fopen("output.txt", "w");
    if (!in || !out) {
        fprintf(stderr, "Error: could not open input.txt or output.txt\n");
        return 1;
    }

    int n, k;
    if (fscanf(in, "%d %d", &n, &k) != 2) {
        fprintf(out, "0\n\n");
        fclose(in);
        fclose(out);
        return 0;
    }

    long long *pages = (long long*) malloc(sizeof(long long) * n);
    if (!pages) {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(in);
        fclose(out);
        return 1;
    }

    long long sum = 0;
    long long maxp = 0;
    for (int i = 0; i < n; ++i) {
        if (fscanf(in, "%lld", &pages[i]) != 1) pages[i] = 0;
        sum += pages[i];
        if (pages[i] > maxp) maxp = pages[i];
    }

    // Binary search for the optimal answer
    long long lo = maxp, hi = sum;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        // greedy check for feasibility
        int students = 1;
        long long current = 0;
        for (int i = 0; i < n; ++i) {
            if (current + pages[i] <= mid) {
                current += pages[i];
            } else {
                students++;
                current = pages[i];
            }
        }
        if (students <= k) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    long long ans = lo;

    int *sep = (int*) calloc(n, sizeof(int));
    int remaining = k;
    long long current = 0;
    for (int i = n - 1; i >= 0; --i) {
        if (current + pages[i] > ans || i + 1 < remaining) {
            sep[i] = 1;
            remaining--;
            current = pages[i];
        } else {
            current += pages[i];
        }
    }

    // Output showing the minimum possible maximum pages
    fprintf(out, "%lld\n", ans);

    // Formatted output with brackets
    int insideBracket = 0;
    for (int i = 0; i < n; ++i) {
        if (!insideBracket) {
            fprintf(out, "[");
            insideBracket = 1;
        }
        fprintf(out, "%lld", pages[i]);
        if (i == n - 1 || sep[i]) {
            fprintf(out, "]");
            insideBracket = 0;
            if (i != n - 1) fprintf(out, " ");
        } else {
            fprintf(out, " ");
        }
    }
    fprintf(out, "\n");

    // cleaning up allocated memory and closing files
    free(pages);
    free(sep);
    fclose(in);
    fclose(out);
    return 0;
}
