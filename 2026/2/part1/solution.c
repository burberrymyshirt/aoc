#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#define READ_CHUNK_SIZE 4096
#define ARRAY_LEN(v) (sizeof(v)/sizeof(v[0]))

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
    size_t result = 0;
    for (size_t i = 0; i < program_count; i++) {
        char instruction = program[i];
        size_t steps_taken = 0;
        for (;;steps_taken++) {
            size_t wi = (result + steps_taken) % (waypoints_count);
            char waypoint = waypoints[wi];
            if (instruction == waypoint && result + steps_taken != result) {
                result += steps_taken;
                break;
            }
        }
    }
    printf("result: %zu\n", result);
    return 0;
}
