#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <math.h>

/* Returns 1 if x is a power of 2 */
int isPowerOf2(int x)
{
    if (x < 1)
        return 0;

    while (x % 2 == 0)
        x = x / 2;

    return x == 1;
}

/* XOR using ordinary comparison */
int xorBit(int a, int b)
{
    return a != b;
}

int main()
{
    char data[200];
    char manip, parity;
    int manipIndex = 0;

    printf("Enter data bits: ");
    scanf("%199s", data);

    int m = strlen(data);

    for (int i = 0; i < m; i++)
    {
        if (data[i] != '0' && data[i] != '1')
        {
            printf("Invalid input: enter only 0s and 1s.\n");
            return 1;
        }
    }

    printf("Do you want to manipulate a bit in the final Hamming code? (y/n): ");
    scanf(" %c", &manip);

    if (manip == 'y' || manip == 'Y')
    {
        printf("Enter bit position to manipulate (1-indexed): ");
        scanf("%d", &manipIndex);
    }

    printf("Choose parity method - even (e) or odd (o): ");
    scanf(" %c", &parity);

    int isEven = (parity == 'e' || parity == 'E');

    int r = 0;

    while (pow(2, r) < m + r + 1)
        r++;

    int n = m + r;

    if (n >= 200)
    {
        printf("Data is too long.\n");
        return 1;
    }

    int *code = calloc(n + 1, sizeof(int));

    if (code == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("\nData: %s\n", data);
    printf("Data length: %d\n", m);
    printf("Parity bits needed: %d\n", r);
    printf("Total codeword length: %d\n", n);
    printf("Parity method: %s\n\n", isEven ? "Even" : "Odd");

    /* Place data bits in non-parity positions */
    int di = 0;

    for (int i = n; i >= 1; i--)
    {
        if (!isPowerOf2(i))
        {
            code[i] = data[di] - '0';
            printf("Position %d -> data bit %d = %d\n",
                   i, di + 1, code[i]);
            di++;
        }
    }

    printf("\n");

    /* Calculate parity bits */
    for (int i = 0; i < r; i++)
    {
        int p = (int)pow(2, i);
        int x = 0;

        printf("Calculating parity bit P%d at position %d\n", p, p);

        for (int j = p; j <= n; j += 2 * p)
        {
            for (int k = j; k < j + p && k <= n; k++)
            {
                x = xorBit(x, code[k]);
            }
        }

        /* For odd parity, invert the even-parity result */
        if (isEven)
            code[p] = x;
        else
            code[p] = 1 - x;

        printf("P%d = %d\n\n", p, code[p]);
    }

    printf("Final Hamming codeword (position %d down to 1):\n", n);

    for (int i = n; i >= 1; i--)
        printf("%d", code[i]);

    printf("\n\n");

    /* Optional bit manipulation to simulate an error */
    if (manipIndex > 0 && manipIndex <= n)
    {
        printf("Manipulating position %d: %d -> %d\n",
               manipIndex, code[manipIndex],
               1 - code[manipIndex]);

        code[manipIndex] = 1 - code[manipIndex];
    }
    else if (manipIndex != 0)
    {
        printf("Invalid position. No manipulation applied.\n");
    }

    printf("Codeword being sent:\n");

    for (int i = n; i >= 1; i--)
        printf("%d", code[i]);

    printf("\n\n");

    /* Convert code array to a string */
    char codestr[200];
    int idx = 0;

    for (int i = n; i >= 1; i--)
        codestr[idx++] = code[i] + '0';

    codestr[n] = '\0';

    /* Message format: parity,n,codeword */
    char buffer[300];

    snprintf(buffer, sizeof(buffer), "%c,%d,%s",
             parity, n, codestr);

    struct sockaddr_in receiver;
    memset(&receiver, 0, sizeof(receiver));

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9100);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        free(code);
        return 1;
    }

    sendto(sock, buffer, strlen(buffer), 0,
           (struct sockaddr *)&receiver, sizeof(receiver));

    printf("Sent to receiver -> %s\n", buffer);

    free(code);
    close(sock);

    return 0;
}