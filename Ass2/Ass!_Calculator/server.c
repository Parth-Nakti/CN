#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>

int main()
{
    int serversocket, client_socket, bindstatus;
    int a, b, result;
    char op;

    struct sockaddr_in serveraddress;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    if(serversocket < 0)
    {
        printf("Socket creation failed\n");
        return 0;
    }

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    bindstatus = bind(serversocket,
                      (struct sockaddr *)&serveraddress,
                      sizeof(serveraddress));

    if(bindstatus < 0)
        printf("Binding failed\n");
    else
        printf("Binding successful\n");

    listen(serversocket,3);

    printf("Waiting for client...\n");

    client_socket = accept(serversocket,NULL,NULL);

    if(client_socket < 0)
    {
        printf("Connection rejected\n");
        return 0;
    }

    printf("Client Connected\n");

    recv(client_socket,&a,sizeof(a),0);
    recv(client_socket,&b,sizeof(b),0);
    recv(client_socket,&op,sizeof(op),0);

    switch(op)
    {
        case '+':
            result = a+b;
            break;

        case '-':
            result = a-b;
            break;

        case '*':
            result = a*b;
            break;

        case '/':
            result = a/b;
            break;

        default:
            result = 0;
    }

    send(client_socket,&result,sizeof(result),0);

    close(client_socket);
    close(serversocket);

    return 0;
}