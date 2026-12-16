#include <stdio.h>

int main(void){
    int sipport = 5060;
    int rtpptime = 20;
    int onesec = 1000;  
    int bitrate = 64000;
    int packetpersec = onesec/rtpptime;
    printf("Packet per second = %d\n", packetpersec);
    printf("Payload bytes per packet = %d\n", bitrate/8/packetpersec);
    printf("sipport = %d\nrtptime = %d\nonesec is %dmil sec\nbitrate = %d\npacketpersec = %d\n", sipport, rtpptime, onesec, bitrate, packetpersec);
}