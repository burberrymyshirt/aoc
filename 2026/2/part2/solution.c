#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define READ_CHUNK_SIZE 4096
#define ARRAY_LEN(v) (sizeof(v)/sizeof(v[0]))
#define UNIQUE_INSTRUCTIONS 6 // because the problem defines this
#define ALPHABET_COUNT 26 // because then we can index into a histogram with
                          // ascii, without having to use a hash table 😎

struct instruction_freq { char item; size_t count; };

int read_entire_file(char *buf, FILE *file)
{
    int read_ret = 0;
    int read;
    char read_buf[READ_CHUNK_SIZE];
    while ((read = fread(read_buf, sizeof(char), READ_CHUNK_SIZE, file))) {
        for (int i = 0; i < read; i++) {
            buf[i+read_ret] = read_buf[i];
        }
        read_ret += read;
    }
    buf[read_ret] = '\0';
    return read_ret;
}

size_t alphabet_index(char i)
{
    return i%ALPHABET_COUNT;
}

int main(void)
{
    // char *file_path = "./test.txt";
    char *file_path = "./input.txt";
    FILE *file = fopen(file_path, "r");
    if (file == NULL) {
        perror("fopen");
        exit(67);
    }
    int fd = fileno(file);
    if (fd == -1) {
        perror("fileno");
        exit(67);
    }
    struct stat st = {0};
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        exit(67);
    }
    off_t st_size = st.st_size;
    char program[st_size];
    read_entire_file(program, file);
    char waypoints[] = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
    size_t waypoints_count = sizeof(waypoints) - 1; // exclude nul char
    size_t program_count = ARRAY_LEN(program) - 1;  // exclude newline
    printf("waypoints: %s\n", waypoints);
    printf("program  : %s\n", program);

    struct instruction_freq instruction_freqs[ALPHABET_COUNT];
    memset(instruction_freqs, 0, sizeof(instruction_freqs));
    for (size_t i = 0; i < program_count; i++) {
        char item = program[i];
        size_t hist_i = alphabet_index(item);
        instruction_freqs[hist_i].item = item;
        instruction_freqs[hist_i].count++;
    }

    size_t result = 0;
    for (;;) {
        ssize_t lookahead = UNIQUE_INSTRUCTIONS;
        for (; lookahead > 0; lookahead--) {
            size_t wi = (result + lookahead) % (waypoints_count);
            char next = waypoints[wi];
            size_t hist_i = alphabet_index(next);
            if (instruction_freqs[hist_i].count == 0) continue;
            instruction_freqs[hist_i].count--;
            break;
        }
        if (0 == lookahead) break;
        result += lookahead;
    }
    printf("result: %zu\n", result);
    return 0;
}
