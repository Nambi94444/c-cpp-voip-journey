#include <stdio.h>
#include <stdint.h>

int main(void){

    uint16_t seq = 65534;
    printf("seq = %d\n", seq);
    seq += 1;
    printf("seq = %d\n", seq);
    seq += 1;
    printf("seq = %d\n", seq);
    seq += 1;
    printf("seq = %d\n", seq);
    return 0;
}