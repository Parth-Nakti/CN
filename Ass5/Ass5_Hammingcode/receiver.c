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
    struct sockaddr_in receiver, sender;
    memset(&receiver, 0, sizeof(receiver));
    memset(&sender, 0, sizeof(sender));

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9100);
    receiver.sin_addr.s_addr = INADDR_ANY;

    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    if (bind(sock, (struct sockaddr *)&receiver,
             sizeof(receiver)) < 0)
    {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    socklen_t len = sizeof(sender);
    char buffer[300];

    printf("Waiting for Hamming codeword...\n\n");

    int rcv = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                       (struct sockaddr *)&sender, &len);

    if (rcv < 0)
    {
        perror("Receive failed");
        close(sock);
        return 1;
    }

    buffer[rcv] = '\0';

    char parity;
    int n;
    char codestr[200];

    if (sscanf(buffer, "%c,%d,%199s",
               &parity, &n, codestr) != 3 ||
        n < 1 || n >= 200 ||
        (int)strlen(codestr) != n)
    {
        printf("Invalid message received.\n");
        close(sock);
        return 1;
    }

    int isEven = (parity == 'e' || parity == 'E');

    if (!isEven && parity != 'o' && parity != 'O')
    {
        printf("Invalid parity method.\n");
        close(sock);
        return 1;
    }

    printf("Received raw message: %s\n", buffer);
    printf("Parity method: %s\n", isEven ? "Even" : "Odd");
    printf("Codeword length: %d\n", n);
    printf("Received codeword: %s\n\n", codestr);

    int *code = calloc(n + 1, sizeof(int));

    if (code == NULL)
    {
        printf("Memory allocation failed.\n");
        close(sock);
        return 1;
    }

    /* Store the string in position-indexed form */
    int idx = 0;

    for (int i = n; i >= 1; i--)
    {
        if (codestr[idx] != '0' && codestr[idx] != '1')
        {
            printf("Invalid codeword bits.\n");
            free(code);
            close(sock);
            return 1;
        }

        code[i] = codestr[idx++] - '0';
    }

    /* Determine number of parity positions */
    int r = 0;

    while (pow(2, r) <= n)
        r++;

    int syndrome = 0;

    printf("Recomputing parity checks:\n");

    for (int i = 0; i < r; i++)
    {
        int p = (int)pow(2, i);
        int x = 0;

        if (p > n)
            break;

        for (int j = p; j <= n; j += 2 * p)
        {
            for (int k = j; k < j + p && k <= n; k++)
            {
                x = xorBit(x, code[k]);
            }
        }

        int mismatch;

        if (isEven)
            mismatch = x;
        else
            mismatch = 1 - x;

        printf("Check C%d: mismatch = %d\n", p, mismatch);

        syndrome = syndrome + mismatch * p;
    }

    printf("\nError position (syndrome) = %d\n", syndrome);

    if (syndrome == 0)
    {
        printf("No error detected.\n\n");
    }
    else if (syndrome <= n)
    {
        printf("Error detected at position %d: %d -> %d\n\n",
               syndrome, code[syndrome],
               1 - code[syndrome]);

        code[syndrome] = 1 - code[syndrome];
    }
    else
    {
        printf("Syndrome is outside the codeword; cannot correct it.\n");
        free(code);
        close(sock);
        return 1;
    }

    printf("Corrected Hamming codeword (position %d down to 1): ", n);

    for (int i = n; i >= 1; i--)
        printf("%d", code[i]);

    printf("\n");

    printf("Extracted actual data: ");

    for (int i = n; i >= 1; i--)
    {
        if (!isPowerOf2(i))
            printf("%d", code[i]);
    }

    printf("\n");

    free(code);
    close(sock);

    return 0;
}