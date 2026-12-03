#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define READ_CHUNK_SIZE 4096
#define ARRAY_LEN(v) (sizeof(v)/sizeof(v[0]))

struct vector2 { int x; int y; };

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

off_t get_file_size(FILE *file)
{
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
    return st.st_size;
}

struct vector2 get_dimensions(const char forest[])
{
    struct vector2 ret = {0};
    int found_first_nl = 0;
    for (size_t i = 0; forest[i] != '\0'; i++) {
        if (forest[i] == '\n') {
            ret.y++;
            found_first_nl = 1;
            continue;
        }
        if (! found_first_nl) {
            ret.x++;
        }
    }
    return ret;
}

int spot_valid(char v)
{
    return v == '#';
}

int strip_newlines(char res[], const char *fc, size_t s)
{
    size_t newlines_stripped = 0;
    size_t i = 0;
    while (i < s) {
        if (fc[i] == '\n') newlines_stripped++, i++;
        res[i - newlines_stripped] = fc[i];
        i++;
    }
    res[(i - newlines_stripped)] = '\0';
    return newlines_stripped;
}

int main(void)
{
    char *file_path = "./test.txt";
    // char *file_path = "./input.txt";
    FILE *file = fopen(file_path, "r");
    if (file == NULL) {
        perror("fopen");
        exit(67);
    }
    off_t st_size = get_file_size(file);
    char f[st_size];
    read_entire_file(f, file);
    struct vector2 dimensions = get_dimensions(f);
    char forest[st_size];
    int newlines_stripped = strip_newlines(forest, f, sizeof(f));

    size_t result = 0;
    for (size_t i = 0; i < sizeof(forest)-newlines_stripped; i++) {
        char spot = forest[i];
        printf("spot = %c\n", spot);
        if (spot == '\n') {
            continue;
        }
        if (! spot_valid(spot)) continue;
        printf("max size of j = %zu\n", (sizeof(forest)-newlines_stripped)/dimensions.y);
        char y;
        for (size_t j = i + 1; j < (sizeof(forest)-newlines_stripped)/dimensions.y; j++) {
            printf("forest index = %d\n", dimensions.x*(j));
            y = forest[(dimensions.x*j)];
            printf("y = %c\n", y);
            printf("j = %ld\n", j);
            if (! spot_valid(y)) {
                continue;
            } else {
                printf("success\n");
                // check the final axis
            }
        }
        printf("\n");
    }

    // int xs[dimensions.x][dimensions.y];
    // int ys[dimensions.y][dimensions.x];
    // memset(xs, -1, sizeof(xs));
    // memset(ys, -1, sizeof(ys));
    // {
    //     int bi = 0;
    //     int x = 0;
    //     int y = 0;
    //     for (size_t i = 0; i < sizeof(forest); i++) {
    //         char spot = forest[i];
    //         if (spot == '\n') {
    //             x = 0;
    //             bi = 0;
    //             y++;
    //             continue;
    //         }
    //         if (spot == '#') {
    //             xs[x][bi] = y;
    //             ys[y][bi] = x;
    //             bi++;
    //         }
    //         x++;
    //     }
    // }

    // for (int xi = 0; xi < dimensions.x; xi++) {
    //     for (int bix = 0; bix < dimensions.y; bix++) {
    //         int yx = xs[xi][bix];
    //         if (yx == -1) continue;
    //         int xy = ys[yx][bix];
    //         if (xy == -1) continue;
    //         int res = 1;
    //         printf("asdf");
    //         for (int yi = xi; xi > xy; xi++) {
    //             printf("ytest = %d\n", ys[yi][yi]);
    //             if (ys[yi][yi] != -1) {
    //                 printf("shouldn't hit, %d\n", ys[yi][yi]);
    //                 res = 0;
    //                 break;
    //             }
    //         }
    //         if (res) result++;

    //         //int *yrow = ys[y];
    //         //for (int asdf = xi + 1; asdf < y - 1; asdf++) {
    //         //    int ytest = yrow[asdf];
    //         //    printf("ytest = %d\n", ytest);
    //         //    if (ytest != -1) {
    //         //        printf("shouldn't hit, %d\n",ytest);
    //         //        res = 0;
    //         //        break;
    //         //    }
    //         //}
    //         if (res) result++;
    //     }
    // }

    printf("result: %zu\n", result);
    return 0;
}
