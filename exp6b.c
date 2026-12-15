#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUF 1024

int main() {
    const char *myfifo1 = "myfifo1";
    const char *myfifo2 = "myfifo2";
    int fd1, fd2;
    char buf[MAX_BUF];
    char summary[MAX_BUF];
    int words = 0, characters = 0, lines = 0;
    int in_word = 0;

    /* Ensure myfifo2 exists before exp6a opens it */
    if (mkfifo(myfifo2, 0666) == -1 && access(myfifo2, F_OK) == -1) {
        perror("mkfifo myfifo2 failed");
        return 1;
    }

    fd1 = open(myfifo1, O_RDONLY);
    if (fd1 == -1) {
        perror("open myfifo1 failed");
        return 1;
    }

    ssize_t n = read(fd1, buf, MAX_BUF - 1);
    if (n <= 0) {
        close(fd1);
        return 1;
    }
    buf[n] = '\0';
    close(fd1);

    printf("\nMessage Received:\n%s\n", buf);

    for (int i = 0; buf[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)buf[i];

        if (ch == '\n') {
            lines++;
        }

        /* Count non-whitespace characters (adjust if you want spaces counted too) */
        if (!isspace(ch)) {
            characters++;
        }

        if (isspace(ch)) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            words++;
        }
    }

    /* If text was entered without a trailing newline, count that line */
    if (n > 0 && buf[n - 1] != '\n') {
        lines++;
    }

    snprintf(summary, sizeof(summary),
             "No. of Lines: %d\nNo. of Characters: %d\nNo. of Words: %d\n",
             lines, characters, words);

    printf("\n%s", summary);

    FILE *fp = fopen("b.txt", "w");
    if (fp != NULL) {
        fputs(summary, fp);
        fclose(fp);
    }

    fd2 = open(myfifo2, O_WRONLY);
    if (fd2 == -1) {
        perror("open myfifo2 failed");
        return 1;
    }

    write(fd2, summary, strlen(summary));
    close(fd2);

    return 0;
}
