#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BLOCK_SIZE 1000

void split(const char *input_file, const int n) {
    int width = 1;
    int tmp = n - 1;

    while (tmp >= 10) {
        tmp /= 10;
        width++;
    }

    FILE *infile = fopen(input_file, "r");
    if (!infile) {
        perror("Error opening input file");
        exit(-1);
    }
    void *buffer=malloc(BLOCK_SIZE);
    if (!buffer) {
        perror("Memory allocation error");
        fclose(infile);
        exit(-1);
    }

    fseek(infile, 0, SEEK_END);
    const long file_size = ftell(infile);
    long part_size = file_size / n;
    const long remainder = file_size % n;
    printf("File Size: %ld bytes, Part Size: %ld bytes, Remainder: %ld bytes\n", file_size, part_size, remainder);

    const char *last_slash = strrchr(input_file, '/');
    const char *filename_only = last_slash ? last_slash + 1 : input_file;
    const char *dot = strrchr(filename_only, '.');
    if (dot) {
        size_t len = dot - filename_only;
        char *temp = (char *)malloc(len + 1);
        if (!temp) {
            perror("Memory allocation error");
            free(buffer);
            fclose(infile);
            exit(-1);
        }
        strncpy(temp, filename_only, len);
        temp[len] = '\0';
        filename_only = temp;
    }
    fseek(infile, 0, SEEK_SET);
    for (int i=0;i<n;i++) {
        if (i==n-1) {
            part_size += remainder;
        }
        bool finished = false;
        char out_filename[256];
        snprintf(out_filename,
         sizeof(out_filename),
         "%s_part_%0*d.bin",
         filename_only,
         width,
         i);

        FILE *outfile = fopen(out_filename, "wb");
        while (!finished) {
            size_t bytes_to_read = BLOCK_SIZE;
            if (i == n - 1) {
                if (ftell(infile) + BLOCK_SIZE >= file_size) {
                    bytes_to_read = file_size - ftell(infile);
                    finished = true;
                }
            } else {
                if (ftell(infile) + BLOCK_SIZE >= (i + 1) * part_size) {
                    bytes_to_read = (i + 1) * part_size - ftell(infile);
                    finished = true;
                }
            }
            const size_t bytes_read = fread(buffer, 1, bytes_to_read, infile);
            fwrite(buffer, 1, bytes_read, outfile);
            if (bytes_read < bytes_to_read) {
                finished = true;
            }
        }
        printf("Created file: %s,created file size:%ld\n", out_filename, ftell(outfile));
        fclose(outfile);
    }
    free(buffer);
    fclose(infile);
}
int main(const int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <num-splits>\n", argv[0]);
        return 1;
    }
    const char *input_file = argv[1];
    const int n = atoi(argv[2]);
    if (n <= 0) {
        fprintf(stderr, "Number of splits must be a positive integer\n");
        return 1;
    }
    split(input_file, n);
    return 0;
}