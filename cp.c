#include <linux/limits.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

char target[PATH_MAX];

int get_file_size(const char *filename) {

    struct stat st;

    if (stat(filename, &st) == -1) {
        fprintf(stderr, "Failed to get size of file %s\n", filename); 
        perror("stat");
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

    // Loop through provided source file args
    for (int i=1; i<argc-1; i++) {
        snprintf(target, sizeof(target), "%s", argv[argc - 1]);

        struct stat st;
        if (argc > 3 && stat(target, &st) == -1 ) {
            fprintf(stderr, "cp: target '%s' is not a directory\n", target);
            return 1;
        }

        // Change target to dir/dest if last arg was a directory
        if (S_ISDIR(st.st_mode)) {
            snprintf(target, sizeof(target), "%s/%s", argv[argc - 1], argv[i]);
        } else if (argc > 3) {
            // Case where we have more than 2 args but the last one is not a dir, should throw error
            fprintf(stderr, "cp: %s is not a directory\n", target);
        }

        int source_fd = open(argv[i], 0, O_RDONLY); 
        if (source_fd < 0) {
            fprintf(stderr, "cp: failed to open file '%s'\n", argv[i]);
            perror("open");
            return 1;
        }

        // Read source into buffer
        int target_fd = open(target, O_CREAT |  O_WRONLY, 0666);
        int size_source = get_file_size(argv[i]);
        void *buf = malloc(size_source);
        if (read(source_fd, buf, size_source) == -1) {
            fprintf(stderr, "Failed to read from %s\n", argv[i]);
            perror("read");
        }

        // Write buffer to target
        if (write(target_fd, buf, size_source) != size_source) {
            printf("File descriptor of target %s: %d\n", target, target_fd);
            fprintf(stderr, "Failed to write into %s\n", target);
            perror("write");
        } else {
            printf("Contents of %s copied into %s\n", argv[i], target);
        }
    }

    return 0;
}
