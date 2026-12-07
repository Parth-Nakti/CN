
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int main()
{
    int sock;

    char received[10000] = {0};
    char data[10000] = {0};

    struct sockaddr_in sender = {0};
    struct sockaddr_in receiver = {0};

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = INADDR_ANY;

    sock = socket(AF_INET,SOCK_DGRAM,0);

    if(sock < 0)
    {
        printf("Socket creation failed\n");
        return 0;
    }

    if(bind(sock,(struct sockaddr *)&receiver,
            sizeof(receiver)) < 0)
    {
        printf("Binding failed\n");
        close(sock);
        return 0;
    }

    printf("Waiting for client...\n");

    socklen_t len = sizeof(sender);

    int bytes = recvfrom(sock,received,
                         sizeof(received)-1,0,
                         (struct sockaddr *)&sender,
                         &len);

    if(bytes < 0)
    {
        printf("Receiving failed\n");
        close(sock);
        return 0;
    }

    received[bytes] = '\0';

    printf("\nReceived Data: %s\n",received);

    int i = 0, k = 0;
    int n;

    while(received[i] != '\0')
    {
        n = received[i] - '0';

        if(n < 2 || n > 9 || i+n > bytes)
        {
            printf("Invalid packet data\n");
            close(sock);
            return 0;
        }

        for(int j = 0; j < n-1; j++,k++)
        {
            data[k] = received[i+j+1];
        }

        i += n;
    }

    data[k] = '\0';

    printf("\nThe actual data is: %s\n",data);

    close(sock);

    return 0;
}
