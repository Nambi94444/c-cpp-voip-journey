#include <stdio.h>

int main(void){

    char method[] = "INVITE";
    printf("%s\n", method);
    printf("%zu\n", sizeof(method));
    int length = 0;
    while (method[length] != '\0'){
        length++;
    }
    printf("length = %d\n", length);
    return 0;
}
