#include<stdio.h>
int ReadTestConfigure() {
    char read;
    int a = -1;
    printf("IN\n");
    scanf("%c", read);
    if (read >= '0' && read < '9') {
        a = read - '0';
    } else {
        a = -1;
    }
    printf("READ\n");
    return a;
}

int main() {
    int b = 0;
    b = ReadTestConfigure();
    printf("%d", b);
    return 0;
}