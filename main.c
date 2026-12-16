#include <stdio.h>
#include <stdint.h>

int main()
{
    printf("sizeof void* %zu\n", sizeof(void*));
    printf("sizeof char* %zu\n", sizeof(char*));
    printf("sizeof unsigned char* %zu\n", sizeof(unsigned char*));
    printf("sizeof int* %zu\n", sizeof(int*));
    printf("sizeof unsigned int* %zu\n", sizeof(unsigned int*));
    printf("sizeof int32_t* %zu\n", sizeof(int32_t*));
    printf("sizeof int16_t* %zu\n", sizeof(int16_t*));

    return 0;
}
