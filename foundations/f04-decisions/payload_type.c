#include <stdio.h>

int main(void){
    int input;
    printf("Enter the Input:");
    
    if(scanf("%d",&input) != 1){
        printf("Invalid input. Please enter a valid payload type. \n");
        return 1;
    }

    if(input < 0){
        printf("Invalid input. Please enter a valid payload type. \n");
        return 1;
    }
    if(input > 127){
        printf("Invalid input. Please enter a valid payload type. \n");
        return 1;
    }

    switch(input){
        case 0:
            printf("PCMU\n");
            break;
        case 8:
            printf("PCMA\n");
            break;
        case 9:
            printf("G722\n");
            break;
        case 18:
            printf("G729\n");
            break;
        default:
            printf("unknown\n");
    }
    return 0;
}