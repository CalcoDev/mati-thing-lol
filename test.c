#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    puts("Generating 10 random values:");
    printf("Address of puts: %p\n", puts);
    for(int i = 0; i < 10; i++){
       printf("This is the random num got from the c code: %d\n ", rand());
    }
    return 0;
}    
