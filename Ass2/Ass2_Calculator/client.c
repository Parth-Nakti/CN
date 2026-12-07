#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>

int main()
{
    int clientsocket;
    int a,b,result;
    char op;

    struct sockaddr_in serveraddress;

    clientsocket = socket(AF_INET,SOCK_STREAM,0);

    if(clientsocket < 0)
    {
        printf("Socket not created\n");
        return 0;
    }

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    int status = connect(clientsocket,
                        (struct sockaddr *)&serveraddress,
                        sizeof(serveraddress));

    if(status < 0)
    {
        printf("Connection Failed\n");
        return 0;
    }

    printf("Connected to Server\n");

    printf("Enter first number: ");
    scanf("%d",&a);

    printf("Enter second number: ");
    scanf("%d",&b);

    printf("Enter operator (+ - * /): ");
    scanf(" %c",&op);

    send(clientsocket,&a,sizeof(a),0);
    send(clientsocket,&b,sizeof(b),0);
    send(clientsocket,&op,sizeof(op),0);

    recv(clientsocket,&result,sizeof(result),0);

    printf("Result = %d\n",result);

    close(clientsocket);

    return 0;
}