#include "calc.h"

int main()
{
    char input[MAX_INPUT];
    float result;

    printf("Masukkan input: ");
    fgets(input, sizeof(input), stdin);

    if (!process(input, &result))
    {
        printf("Ada kesalahan pada proses");
        return 1;
    }

    printf("%0.2f", result);

    return 0;
}