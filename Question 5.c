
 /* Minimal line-based text editor using dynamic memory allocation.
 *
 * Features:
 * - Dynamic array of lines (char**).
 * - Each line allocated exactly to strlen+1.
 * - Supports insert, delete, save/load, and shrink-to-fit.
 * - Robust handling of arbitrarily long lines.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* ---------- Utility: safe memory allocations ---------- */

/* malloc wrapper that exits if allocation fails */
static void *safe_malloc(size_t n) {
    void *p = malloc(n);
    if (!p) {
        fprintf(stderr, "Memory allocation failed (malloc %zu bytes): %s\n", n, strerror(errno));
        exit(EXIT_FAILURE);
    }
    return p;
}

/* realloc wrapper that exits if allocation fails */
static void *safe_realloc(void *ptr, size_t n) {
    void *p = realloc(ptr, n);
    if (!p && n != 0) {
        fprintf(stderr, "Memory allocation failed (realloc %zu bytes): %s\n", n, strerror(errno));
        exit(EXIT_FAILURE);
    }
    return p;
}

/* ---------- Portable function to read arbitrarily long lines ---------- */
/* Returns malloc'd string (without newline). NULL on EOF with no input. */
char *read_line(FILE *in) {
    size_t cap = 128;      // initial buffer capacity
    size_t len = 0;
    char *buf = safe_malloc(cap);
    int c;

    while ((c = fgetc(in)) != EOF) {
        if (c == '\r') continue; // ignore carriage return
        if (c == '\n') break;    // stop at newline

        // grow buffer if needed
        if (len + 1 >= cap) {
            cap *= 2;
            buf = safe_realloc(buf, cap);
        }
        buf[len++] = (char)c;
    }

    if (c == EOF && len == 0) { // nothing read
        free(buf);
        return NULL;
    }

    buf[len] = '\0';
    buf = safe_realloc(buf, len + 1); // shrink to exact size
    return buf;
}

/* ---------- Buffer structure and management ---------- */

typedef struct {
    char **lines;    // dynamic array of pointers to strings
    size_t size;     // current number of lines
    size_t capacity; // allocated capacity of lines array
} Buffer;

#define INITIAL_CAPACITY 4 // initial array size

/* Initialize buffer */
void initBuffer(Buffer *b) {
    b->size = 0;
    b->capacity = INITIAL_CAPACITY;
    b->lines = safe_malloc(b->capacity * sizeof(char *));
}

/* Free all lines and pointer array */
void freeAll(Buffer *b) {
    if (!b) return;
    for (size_t i = 0; i < b->size; ++i) free(b->lines[i]);
    free(b->lines);
    b->lines = NULL;
    b->size = 0;
    b->capacity = 0;
}

/* Ensure buffer has at least minCapacity */
void ensureCapacity(Buffer *b, size_t minCapacity) {
    if (b->capacity >= minCapacity) return;
    size_t newcap = b->capacity ? b->capacity : 1;
    while (newcap < minCapacity) newcap *= 2;
    b->lines = safe_realloc(b->lines, newcap * sizeof(char *));
    b->capacity = newcap;
}

/* Reduce allocated memory to exactly the current number of lines */
void shrinkToFit(Buffer *b) {
    if (b->size == 0) {
        free(b->lines);
        b->lines = NULL;
        b->capacity = 0;
    } else {
        b->lines = safe_realloc(b->lines, b->size * sizeof(char *));
        b->capacity = b->size;
    }
}

/* ---------- Line operations ---------- */

/* Insert a copy of text at index (0..size). Returns 0 on success. */
int insertLine(Buffer *b, size_t index, const char *text) {
    if (index > b->size) {
        fprintf(stderr, "insertLine: invalid index %zu (size %zu)\n", index, b->size);
        return -1;
    }
    ensureCapacity(b, b->size + 1);

    // Shift pointers to make room (do not move string bytes)
    if (index < b->size) {
        memmove(&b->lines[index + 1], &b->lines[index],
                (b->size - index) * sizeof(char *));
    }

    // Allocate exact-sized copy of string
    size_t needed = strlen(text) + 1;
    char *copy = safe_malloc(needed);
    memcpy(copy, text, needed);

    b->lines[index] = copy;
    b->size++;
    return 0;
}

/* Delete line at index. Returns 0 on success. */
int deleteLine(Buffer *b, size_t index) {
    if (index >= b->size) {
        fprintf(stderr, "deleteLine: invalid index %zu (size %zu)\n", index, b->size);
        return -1;
    }
    free(b->lines[index]);

    // Shift remaining pointers left
    if (index + 1 < b->size) {
        memmove(&b->lines[index], &b->lines[index + 1],
                (b->size - index - 1) * sizeof(char *));
    }
    b->size--;
    if (b->size < b->capacity) b->lines[b->size] = NULL;
    return 0;
}

/* Print all lines with indices */
void printAllLines(const Buffer *b) {
    puts("------ Buffer start ------");
    for (size_t i = 0; i < b->size; ++i)
        printf("%zu: %s\n", i, b->lines[i]);
    puts("------- Buffer end -------");
}

/* ---------- File operations ---------- */

/* Save buffer to file (auto-add .txt if missing) */
int saveToFile(const Buffer *b, const char *filename) {
    char adjusted[260];
    if (!strchr(filename, '.')) snprintf(adjusted, sizeof(adjusted), "%s.txt", filename), filename = adjusted;

    FILE *f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "saveToFile: cannot open '%s': %s\n", filename, strerror(errno));
        return -1;
    }

    for (size_t i = 0; i < b->size; ++i)
        if (fprintf(f, "%s\n", b->lines[i]) < 0) {
            fprintf(stderr, "saveToFile: write error\n");
            fclose(f);
            return -1;
        }

    fclose(f);
    return 0;
}

/* Load buffer from file (auto-add .txt if missing) */
int loadFromFile(Buffer *b, const char *filename) {
    char adjusted[260];
    if (!strchr(filename, '.')) snprintf(adjusted, sizeof(adjusted), "%s.txt", filename), filename = adjusted;

    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "loadFromFile: cannot open '%s': %s\n", filename, strerror(errno));
        return -1;
    }

    // Free existing content
    for (size_t i = 0; i < b->size; ++i) free(b->lines[i]);
    b->size = 0;

    if (b->capacity == 0) {
        b->capacity = INITIAL_CAPACITY;
        b->lines = safe_malloc(b->capacity * sizeof(char *));
    }

    // Read each line
    char *line;
    while ((line = read_line(f)) != NULL) {
        ensureCapacity(b, b->size + 1);
        b->lines[b->size++] = line; // assign pointer returned by read_line
    }

    fclose(f);
    return 0;
}

/* ---------- Command-line UI ---------- */

void print_help(void) {
    puts("Commands:");
    puts("  i [index]  - insert at index");
    puts("  d index    - delete line");
    puts("  p          - print all");
    puts("  s filename - save buffer");
    puts("  l filename - load buffer");
    puts("  sf         - shrinkToFit memory");
    puts("  q          - quit editor");
    puts("  h          - show this help");
}

/* Parse unsigned integer index from string */
int parse_index(const char *s, size_t *out) {
    errno = 0;
    char *end = NULL;
    unsigned long long val = strtoull(s, &end, 10);
    if (errno || end == s || *end != '\0') return 0;
    *out = (size_t)val;
    return 1;
}

/* ---------- Main program loop ---------- */

int main(void) {
    Buffer buf;
    initBuffer(&buf);

    puts("Minimal Line-Based Text Editor");
    puts("Type 'h' for help.");

    char cmdline[256];

    while (1) {
        printf("editor> ");
        if (!fgets(cmdline, sizeof(cmdline), stdin)) break;

        cmdline[strcspn(cmdline, "\n")] = '\0'; // remove newline

        // Skip leading spaces
        char *p = cmdline;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') continue;

        char *tok = strtok(p, " \t");
        if (!tok) continue;

        if (strcmp(tok, "h") == 0) print_help();

        else if (strcmp(tok, "p") == 0) printAllLines(&buf);

        else if (strcmp(tok, "i") == 0) {
            char *idxStr = strtok(NULL, " \t");
            size_t index;
            if (!idxStr) index = buf.size;
            else if (!parse_index(idxStr, &index) || index > buf.size) {
                fprintf(stderr, "Invalid index\n");
                continue;
            }

            printf("Enter line:\n");
            char *line = read_line(stdin);
            if (!line) continue;

            insertLine(&buf, index, line);
            free(line);

            printf("Inserted at %zu\n", index);
        }

        else if (strcmp(tok, "d") == 0) {
            char *idxStr = strtok(NULL, " \t");
            size_t index;
            if (!idxStr || !parse_index(idxStr, &index)) {
                fprintf(stderr, "Invalid index\n");
                continue;
            }
            if (deleteLine(&buf, index) == 0)
                printf("Deleted line %zu\n", index);
        }

        else if (strcmp(tok, "s") == 0) {
            char *filename = strtok(NULL, " \t");
            if (!filename) { fprintf(stderr, "Filename required\n"); continue; }
            if (saveToFile(&buf, filename) == 0) printf("Saved.\n");
        }

        else if (strcmp(tok, "l") == 0) {
            char *filename = strtok(NULL, " \t");
            if (!filename) { fprintf(stderr, "Filename required\n"); continue; }
            if (loadFromFile(&buf, filename) == 0) printf("Loaded (%zu lines)\n", buf.size);
        }

        else if (strcmp(tok, "sf") == 0) {
            shrinkToFit(&buf);
            printf("Shrink applied\n");
        }

        else if (strcmp(tok, "q") == 0) break;

        else fprintf(stderr, "Unknown command\n");
    }

    freeAll(&buf);
    puts("Goodbye.");
    return 0;
}

