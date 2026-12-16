#include <stdio.h>
#include <stdint.h>

int main(void){

    uint8_t battery = 250;
    battery += 10;
    printf("%d\n", battery);
    return 0;

}