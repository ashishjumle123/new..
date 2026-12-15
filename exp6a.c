#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_BUFF 1024

int main() {
    const char *myfifo1 = "myfifo1";
    const char *myfifo2 = "myfifo2";

    char buff[MAX_BUFF];
    int c = 0;
    int res;
    int ch;
    int fd1, fd2;

    /* Remove stale FIFOs if left over from an earlier run */
    unlink(myfifo1);
    unlink(myfifo2);

    res = mkfifo(myfifo1, 0666);
    if (res == -1) {
        perror("mkfifo myfifo1 failed");
        return 1;
    }

    printf("Enter the input string (end with '#'):\n");
    fd1 = open(myfifo1, O_WRONLY);
    if (fd1 == -1) {
        perror("open myfifo1 failed");
        return 1;
    }

    while ((ch = getchar()) != EOF && ch != '#') {
        if (c < MAX_BUFF - 1) {
            buff[c++] = (char)ch;
        }
    }
    buff[c] = '\0';

    write(fd1, buff, strlen(buff) + 1);
    close(fd1);

    fd2 = open(myfifo2, O_RDONLY);
    if (fd2 == -1) {
        perror("open myfifo2 failed");
        return 1;
    }

    ssize_t n = read(fd2, buff, MAX_BUFF - 1);
    if (n > 0) {
        buff[n] = '\0';
        printf("\nContents received from exp6b:\n%s\n", buff);
    }

    close(fd2);
    unlink(myfifo1);
    unlink(myfifo2);

    return 0;
}
