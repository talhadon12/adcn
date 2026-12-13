
#include <stdio.h>
#include <string.h>

void crc(char data[], char gen[])
{
    int n = strlen(data);
    int r = strlen(gen) - 1;

    char dividend[100], codeword[100], bits[100];
    char CRC[100], rem[100];

    strcpy(dividend, data);

    for(int i = 0; i < r; i++)
        dividend[n+i] = '0';

    dividend[n+r] = '\0';

    strcpy(bits, dividend);

    printf("\nCRC Generation:\n");

    for(int i = 0; i <= strlen(bits) - strlen(gen); i++)
    {
        if(bits[i] == '1')
        {
            for(int j = 0; j < strlen(gen); j++)
            {
                bits[i+j] = (bits[i+j] == gen[j]) ? '0' : '1';
            }
        }
    }

    strcpy(CRC, bits + strlen(bits) - r);

    printf("CRC Remainder: %s\n", CRC);

    strcpy(codeword, data);
    strcat(codeword, CRC);

    printf("Codeword: %s\n", codeword);

    strcpy(bits, codeword);

    printf("\nCRC Verification:\n");

    for(int i = 0; i <= strlen(bits) - strlen(gen); i++)
    {
        if(bits[i] == '1')
        {
            for(int j = 0; j < strlen(gen); j++)
            {
                bits[i+j] = (bits[i+j] == gen[j]) ? '0' : '1';
            }
        }
    }

    strcpy(rem, bits + strlen(bits) - r);

    printf("Verification Remainder: %s\n", rem);

    if(strcmp(rem, "0") == 0)
        printf("There is no error\n");
    else
        printf("There is error in the message\n");
}

int main()
{
    char data[100], gen[100];

    printf("Enter the Data: ");
    scanf("%s", data);

    printf("Enter the Generator: ");
    scanf("%s", gen);

    crc(data, gen);

    return 0;
}
