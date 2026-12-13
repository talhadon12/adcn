
#include <stdio.h>
#include <string.h>
#include <math.h>

int main()
{
    int n, r = 0, i, j, pos, error = 0;
    char data[100], code[200];

    printf("Enter data bits: ");
    scanf("%s", data);

    n = strlen(data);

    while (pow(2, r) < n + r + 1)
        r++;

    int len = n + r;

    j = 0;

    for (i = 1; i <= len; i++)
    {
        if ((i & (i - 1)) == 0)
            code[i] = '0';
        else
            code[i] = data[j++];
    }

    for (i = 0; i < r; i++)
    {
        int p = (int)pow(2, i);
        int x = 0;

        for (j = 1; j <= len; j++)
        {
            if (j & p)
                x ^= code[j] - '0';
        }

        code[p] = x + '0';
    }

    printf("Generated Hamming Code: ");
    for (i = 1; i <= len; i++)
        printf("%c", code[i]);

    printf("\nEnter error position (1-%d, 0 for no error): ", len);
    scanf("%d", &pos);

    if (pos > 0 && pos <= len)
        code[pos] = (code[pos] == '0') ? '1' : '0';

    printf("\nReceived Code: ");
    for (i = 1; i <= len; i++)
        printf("%c", code[i]);

    for (i = 0; i < r; i++)
    {
        int p = (int)pow(2, i);
        int x = 0;

        for (j = 1; j <= len; j++)
        {
            if (j & p)
                x ^= code[j] - '0';
        }

        if (x == 1)
            error += p;
    }

    if (error == 0)
    {
        printf("\nNo error detected!");
    }
    else
    {
        printf("\nError detected at position: %d", error);

        code[error] = (code[error] == '0') ? '1' : '0';

        printf("\nCorrected Hamming Code: ");
        for (i = 1; i <= len; i++)
            printf("%c", code[i]);
    }

    printf("\n");

    return 0;
}
