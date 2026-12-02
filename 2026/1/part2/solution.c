#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define HISTOGRAM_SIZE 1024
#define READ_CHUNK_SIZE 8192
#define IDS_WANTED_COUNT 3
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

int mystrtoi(const char *str)
{
    // we just assume all things coming in are numbers, I've seen the input file, okay ...
    int v = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] < '0' || str[i] > '9') {
            fprintf(stderr, "given character was not a digit (%c), crashing out.\n", str[i]);
            exit(67);
        }
        int n = str[i] - '0';
        v = v * 10 + n;
    }
    return v;
}

int intcmp(const void* v1, const void* v2)
{
    // lowest number at the beginning, because part 2.
    int a = (int)*(int*)v1;
    int b = (int)*(int*)v2;
    if (a == b) return 0;
    if (a > b) return 1;
    return -1;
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
    char buf[st_size + 1]; // umm +1 for '\0' I think.
    read_entire_file(buf, file);
    int numbers[HISTOGRAM_SIZE]; // 900 possible integers in input.txt, so this is more than enough 💀.
    memset(numbers, 0, HISTOGRAM_SIZE*sizeof(int));
    size_t beginning;
    for (size_t i = 0; i < sizeof(buf) && buf[i] != '\0'; i++) {
        beginning = i;
        char numstr[8];
        while (buf[i] != '\n') i++; // \n is skipped by the for i++;
        memcpy(numstr, buf + beginning, i - beginning);
        int my_parsed_integer = mystrtoi(numstr);
        numbers[my_parsed_integer]++;
    }
    int numbers_cpy[sizeof(numbers)];
    memcpy(numbers_cpy, numbers, sizeof(numbers));
    qsort(numbers, ARRAY_LEN(numbers), sizeof(int), intcmp);
    size_t numbers_start = 0;
    for (size_t i = 0; i < ARRAY_LEN(numbers); i++) {
        if (numbers[i] == 0) numbers_start++;
    }
    int result = 1;
    for (size_t i = 0; i < IDS_WANTED_COUNT; i++) {
        for (size_t j = 0; j < ARRAY_LEN(numbers_cpy); j++) {
            if (numbers_cpy[j] == numbers[i+numbers_start]) {
                result *= j;
                // invalidate an already seen result. Tried to figure out a
                // smarter solution, but this is all that really worked for me.
                numbers_cpy[j] = 0;
                break;
            }
        }
    }
    printf("result = %d\n", result);
    return 0;
}
