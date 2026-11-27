#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

/* Каталог */
static void make_dir(const char *path) {
    if (mkdir(path, 0755) == -1) { perror(path); exit(1); }
}

/* Пустой файл */
static void make_empty(const char *path) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) { perror(path); exit(1); }
    close(fd);
}

/* Файл с заданной строкой */
static void make_text(const char *path, const char *text) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) { perror(path); exit(1); }
    write(fd, text, strlen(text));
    close(fd);
}

/* Файл заданного размера: random = 1 - случайные байты, 0 - нули */
static void make_bin(const char *path, size_t size, int random) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) { perror(path); exit(1); }
    char *buf = calloc(size ? size : 1, 1);
    if (random)
        for (size_t i = 0; i < size; i++) buf[i] = rand() & 0xFF;
    write(fd, buf, size);
    free(buf);
    close(fd);
}

/* Символьная ссылка: target считается от каталога, где лежит ссылка */
static void make_symlink(const char *target, const char *linkpath) {
    if (symlink(target, linkpath) == -1) { perror(linkpath); exit(1); }
}

/* Жесткая ссылка: оба пути от текущего каталога */
static void make_hardlink(const char *target, const char *linkpath) {
    if (link(target, linkpath) == -1) { perror(linkpath); exit(1); }
}

int main(void) {
    srand(time(NULL));

    /* ===== Меняйте только этот блок под задание ===== */
    make_dir("a");
    make_dir("a/b");
    make_dir("a/c");
    make_dir("a/e");

    make_text("a/b/cat.txt", "catts\n");
    make_empty("a/c/dog.txt");
    make_symlink("c", "a/d");
    make_hardlink("a/b/cat.txt", "a/e/f.txt");
    make_bin("a/g.bin", 500, 1);
    make_bin("a/h.bin", 35, 0);
    /* ================================================ */

    return 0;
}
