#include <stdio.h>
#include <stdint.h>

int main(void){

    uint16_t seq = 65530;

    for (int i = 0; i < 10; i++){
        printf("seq %d\n", seq);
        seq += 1;
    }


}