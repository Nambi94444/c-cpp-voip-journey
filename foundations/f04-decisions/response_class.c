#include <stdio.h>

int main(void){
    int response;
    printf("Please enter a SIP response code (100-699): ");
    if(scanf("%d",&response) != 1){
        printf("Invalid input. Please enter a valid SIP response code. \n");
        return 1;
    }
    int challenge = response / 100;

    if(response >= 100 && response <= 199){
        printf("provisional. response code %d. Challenge: %d\n", response, challenge);
    }else if(response >= 200 && response <= 299){
        printf("success. response code %d. Challenge: %d\n", response, challenge);
    }else if(response >= 300 && response <= 399){
        printf("redirection. response code %d. Challenge: %d\n", response, challenge);
    }else if(response >= 400 && response <= 499){
        printf("client error. response code %d. Challenge: %d\n", response, challenge);
    }else if(response >= 500 && response <= 599){
        printf("server error. response code %d. Challenge: %d\n", response, challenge);
    }else if(response >= 600 && response <= 699){
        printf("global failure. response code %d. Challenge: %d\n", response, challenge);
    }else{
        printf("Invalid response code. Please enter a valid SIP response code between 100 and 699.\n");
        return 1;
    }
}