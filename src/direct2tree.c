#include <stdio.h>
#include <dirent.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "direct2tree.h"

#define MAX_TREE_DEPTH 128 /* Maximum tree depth */
#define MAX_BUFFER_SIZE 256 /* Maximum buffer capacity */

/* append_str: append string to buffer */
static void append_str(char *buf, size_t cap, size_t *used, const char *s)
{
    size_t avail = cap - *used - 1; /* How much capacity is left + null terminator */

    if (avail == 0)
        return;

    int written = snprintf(buf + *used, avail + 1, "%s", s); /* Combine string */

    if (written > 0) {
        size_t added = (size_t)written;
        *used += (added > avail) ? avail : added; /* Add the number of characters appended */
    }
}

/* print_branch: prints branches, branch patter changes with each depth */
static void print_branch(const char *filename, int depth, const bool *has_more, bool is_last)
{
    char str_buffer[MAX_BUFFER_SIZE];
    size_t used = 0;

    str_buffer[0] = '\0'; /* Null terminator */

    /* Add branch type per depth */
    if (depth > 0 && has_more != NULL)
        for (int i = 0; i < depth; i++)
            append_str(str_buffer, sizeof(str_buffer), &used, has_more[i] ? BRANCH_VERT : BRANCH_NONE);

    append_str(str_buffer, sizeof(str_buffer),&used, is_last ? BRANCH_LAST : BRANCH_MID);
    printf("%s%s\n", str_buffer, filename);
}

/* recursive_walk_dir: recursive directory search */
static void recursive_walk_dir(const char *get_path, int depth, bool *has_more)
{
    DIR *sub_directory;

    /* small entry structure for name and type */
    typedef struct {
        char *name;
        unsigned char d_type;
    } dir_item_t;

    dir_item_t *items = NULL;
    size_t count = 0;
    size_t cap = 0;

    struct dirent *entry;

    if ((sub_directory = opendir(get_path) )!= NULL) {
        while ((entry = readdir(sub_directory)) != NULL) {
            /* Ignore current and parent directory */
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
                continue;

            if (count == cap) {
                /* Allocate either 16 or twice the capacity if empty */
                size_t next_cap = (cap == 0) ? 16 : cap * 2;
                dir_item_t *tmp = realloc(items, next_cap * sizeof(*tmp));

                if (tmp == NULL)
                    break;

                items = tmp;
                cap = next_cap;
            }

            items[count].name = strdup(entry->d_name);

            if (items[count].name == NULL)
                break;

            items[count].d_type = entry->d_type;
            count++;
        }

        closedir(sub_directory); // Close directory after

    } else {
        perror(""); // Error: directory is null

        return;
    }

    /* Iterate subdirectories with branch */
    for (size_t i = 0; i < count; i++) {
        bool is_last = (i == count - 1);
        print_branch(items[i].name, depth, has_more, is_last);

        if (items[i].d_type == DT_DIR && depth + 1 < MAX_TREE_DEPTH) {
            char path[PATH_MAX];
            size_t len = strlen(get_path);
            int n;

            if (len > 0 && get_path[len - 1] == '/')
                n = snprintf(path, sizeof(path), "%s%s", get_path, items[i].name);
            else
                n = snprintf(path, sizeof(path), "%s/%s", get_path, items[i].name);

            /*  */
            if (n > 0 && (size_t)n < sizeof(path)) {
                has_more[depth] = !is_last;
                recursive_walk_dir(path, depth + 1, has_more);
                has_more[depth] = false;
            }
        }
    }

    /* Free memory */
    for (size_t i = 0; i < count; i++)
        free(items[i].name);

    free(items);
}

/* walk_dir: walks through the directory through recursion */
void walk_dir(char *get_path)
{
    bool has_more[MAX_TREE_DEPTH] = { false };
    recursive_walk_dir(get_path, 0, has_more);
}