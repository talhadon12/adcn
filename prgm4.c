
#include <stdio.h>

int main()
{
    int code[8], rec[8];
    int s1, s2, s4, error, pos;

    printf("Enter 4 data bits: ");
    scanf("%d %d %d %d", &code[3], &code[5], &code[6], &code[7]);

    code[1] = code[3] ^ code[5] ^ code[7];
    code[2] = code[3] ^ code[6] ^ code[7];
    code[4] = code[5] ^ code[6] ^ code[7];

    printf("Generated Hamming Code: ");

    for (int i = 1; i <= 7; i++)
    {
        printf("%d", code[i]);
        rec[i] = code[i];
    }

    printf("\nEnter error position (1-7, 0 for no error): ");
    scanf("%d", &pos);

    if (pos >= 1 && pos <= 7)
        rec[pos] = rec[pos] ^ 1;

    printf("\nReceived Code: ");

    for (int i = 1; i <= 7; i++)
        printf("%d", rec[i]);

    s1 = rec[1] ^ rec[3] ^ rec[5] ^ rec[7];
    s2 = rec[2] ^ rec[3] ^ rec[6] ^ rec[7];
    s4 = rec[4] ^ rec[5] ^ rec[6] ^ rec[7];

    error = s1 + (s2 * 2) + (s4 * 4);

    if (error == 0)
    {
        printf("\nNo error detected.");
    }
    else
    {
        printf("\nError detected at position: %d", error);

        rec[error] = rec[error] ^ 1;

        printf("\nCorrected Hamming Code: ");

        for (int i = 1; i <= 7; i++)
            printf("%d", rec[i]);
    }

    return 0;
}
