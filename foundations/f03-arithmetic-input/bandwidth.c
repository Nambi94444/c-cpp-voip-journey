#include <stdio.h>
#include <stdint.h>

int main(void){
    /*
    In total there are 64000 bits are there per sec
    so ip = 20 * 8 = 160
    udp = 8*8 = 64
    rtp = 12* 8 = 96
    add everything up
    */
    int ptime;
    uint8_t ip = 20 * 8;
    uint8_t udp = 8 * 8;
    uint8_t rtp = 12 * 8;
    int bitrate;


    if(scanf("%d %d", &ptime, &bitrate) != 2){
        return 1;
    }
    if(ptime <= 0 || bitrate <= 0){
        printf("ptime and bitrate should be greater than 0\n");
        return 1;
    }
    printf("ptime is %d\n" , ptime);
    printf("bitrate is %d\n" , bitrate);
    uint16_t  totalheaderbyte = ip + udp + rtp;
    printf("totalheader %d\n", totalheaderbyte);

    printf("bandwith per direction in bits %d\n", totalheaderbyte * 1000/ptime + bitrate);

    return 0;
    


    
}