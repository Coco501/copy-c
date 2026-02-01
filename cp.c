#include <linux/limits.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

char base[PATH_MAX];
char target[PATH_MAX];

// Returns the size of a file in bytes
int get_file_size(const char *filename) {

    struct stat st;

    if (stat(filename, &st) == -1) {
        fprintf(stderr, "Failed to get size of file %s\n", filename); 
        perror("stat");
        return -1;
    }

    return st.st_size;
}

int main(int argc, char *argv[]) {
    if (argc == 1 || 
            !strcmp(argv[1], "--help") || 
            !strcmp(argv[1], "-help") || 
            !strcmp(argv[1], "help")) 
    {
        fprintf(stderr, "Usage: cp <src> ... <dest>\n");
        return 1;
    } 

    // Normalize target by trimming trailing '/'
    snprintf(base, sizeof(base), "%s", argv[argc - 1]);
    int len = strlen(base);
    while (base[len-1] == '/') {
        base[len-1] = '\0';
        len--;
    }

    // Loop through source files args
    for (int i=1; i<argc-1; i++) {
        // Stat the target file to get information
        struct stat st;
        stat(base, &st);

        // Change target to 'target/src' if target is a directory
        if (S_ISDIR(st.st_mode)) {
            snprintf(target, sizeof(target), "%s/%s", base, argv[i]);
        } else if (argc > 3) {
            // Case where we have more than 2 args but the last one is not a dir, should throw error
            fprintf(stderr, "cp: target '%s' is not a directory\n", base);
            return 1;
        } else {
            snprintf(target, sizeof(target), "%s", base);
        }

        int source_fd = open(argv[i], 0, O_RDONLY); 
        if (source_fd < 0) {
            fprintf(stderr, "cp: failed to open file '%s'\n", argv[i]);
            perror("open");
            return 1;
        }

        // Grab size of source file 
        int size_source = get_file_size(argv[i]);
        if (size_source < 0) {
            fprintf(stderr, "Failed to get size of '%s'\n", argv[i]);
            return 1;
        }

        // Read source into buffer
        void *buf = malloc(size_source);
        if (read(source_fd, buf, size_source) == -1) {
            fprintf(stderr, "Failed to read from %s\n", argv[i]);
            perror("read");
            return 1;
        }

        // Write buffer to target
        int target_fd = open(target, O_CREAT |  O_WRONLY, 0666);
        if (write(target_fd, buf, size_source) != size_source) {
            fprintf(stderr, "Failed to write into %s\n", target);
            perror("write");
            return 1;
        } else {
            printf("%s copied to %s\n", argv[i], target);
        }
    }

    return 0;
}
