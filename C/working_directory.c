#include <stdio.h>
#include <direct.h>
#include <stdlib.h>

int main(void) {
    char cwd[_MAX_PATH];
    if (_getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("当前工作目录：%s\n", cwd);
    } else {
        perror("_getcwd error");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
