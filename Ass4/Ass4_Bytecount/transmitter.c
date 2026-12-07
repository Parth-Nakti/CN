
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int len_function(char *data)
{
    int count = 0;

    while(data[count] != '\0')
    {
        count++;
    }

    return count;
}

int main()
{
    int sock;
    struct sockaddr_in receiver = {0};

    char data[100][100];
    char res[10000] = "";
    char len[2];

    int size = 0;
    int len_int;

    printf("Enter number of packets to transmit: ");
    scanf("%d",&size);

    if(size < 1 || size > 100)
    {
        printf("Invalid number of packets\n");
        return 0;
    }

    for(int i = 0; i < size; i++)
    {
        printf("Enter packet %d: ",i+1);
        scanf("%99s",data[i]);

        if(len_function(data[i]) > 8)
        {
            printf("Packet length should be maximum 8 characters\n");
            return 0;
        }
    }

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    for(int i = 0; i < size; i++)
    {
        len_int = len_function(data[i]) + 1;

        len[0] = len_int + '0';
        len[1] = '\0';

        if(strlen(res) + len_int >= sizeof(res))
        {
            printf("Message too large\n");
            return 0;
        }

        strcat(res,len);
        strcat(res,data[i]);
    }

    printf("\nTransmitted Data: %s\n",res);

    sock = socket(AF_INET,SOCK_DGRAM,0);

    if(sock < 0)
    {
        printf("Socket creation failed\n");
        return 0;
    }

    sendto(sock,res,strlen(res)+1,0,
           (struct sockaddr *)&receiver,
           sizeof(receiver));

    close(sock);

    return 0;
}
