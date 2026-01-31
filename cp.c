#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/stat.h>

int get_file_size(const char* filename) {

    struct stat st;

    if(stat(filename, &st) == -1) {
        fprintf(stderr, "Failed to get size of file %s\n", filename); 
        perror("stat");
    }

    return st.st_size;
}

int main(int argc, char* argv[]) {
    char* target;

    if (argc == 1) {
        fprintf(stderr, "Usage: cp <src> ... <dest>\n");
        return 1;
    } else if (argc != 2) {
        // Set the target to the last arg
        target = argv[argc-1];
    }

    // Confirm existence of all source files
    for (int i=1; i<argc-1; i++) {
        int source_fd = open(argv[i], 0, O_RDONLY);
        if (source_fd < 0) {
            fprintf(stderr, "cp: failed to open file '%s'\n", argv[i]);
            perror("open");
            return 1;
        }

        // Copy source to target
        int target_fd = open(argv[argc-1], O_CREAT |  O_WRONLY, 0666);
        int size_source = get_file_size(argv[i]);
        void* buf = malloc(size_source);
        if (read(source_fd, buf, size_source) != 0) {
            fprintf(stderr, "Failed to read from %s\n", argv[i]);
            perror("read");
        }

        if (write(target_fd, buf, size_source) != size_source) {
            fprintf(stderr, "Failed to write into %s\n", target);
            perror("write");
        }
        printf("Contents of %s copied into %s\n", argv[i], target);
    }

    return 0;
}
