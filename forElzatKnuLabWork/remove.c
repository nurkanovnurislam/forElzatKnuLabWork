#include <stdio.h>
#include <unistd.h>

int main(void) {
    /* Сначала файлы и ссылки */
    const char *files[] = {
        "a/e/f.txt", "a/b/cat.txt", "a/c/dog.txt",
        "a/d", "a/g.bin", "a/h.bin"
    };
    /* Потом каталоги, от самых вложенных */
    const char *dirs[] = { "a/e", "a/c", "a/b", "a" };

    for (int i = 0; i < 6; i++)
        if (unlink(files[i]) == -1) perror(files[i]);
    for (int i = 0; i < 4; i++)
        if (rmdir(dirs[i]) == -1) perror(dirs[i]);
    return 0;
}
