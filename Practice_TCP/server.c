#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
#include<string.h>

int main(){

    int sockfd,newsockfd;
    char buffer[256];
    struct sockaddr_in servaddr,cliaddr;
    socklen_t clilen;

    sockfd=socket(AF_INET,SOCK_STREAM,0);
    if(sockfd<0){
        printf("Socket creation failed");
    }
    else{
        printf("Socket creation successfull");
    }

    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(9000);
    servaddr.sin_addr.s_addr=INADDR_ANY;

    if(bind(sockfd,(struct sockaddr *) &servaddr,sizeof(servaddr))<0){
        printf("\nBind Failed");
    }
    else{
        printf("\nBind Successfull");
    }

    listen(sockfd,5);
    clilen=sizeof(cliaddr);

    newsockfd=accept(sockfd,(struct sockaddr *)&cliaddr,&clilen);
    if(newsockfd<0){
        printf("Accept Failed");
    }
    else{
        printf("Accept Success");
    }

    while(1){
        bzero(buffer,256);
        read(newsockfd,buffer,sizeof(buffer));
        printf("Client: %s\n",buffer);
        bzero(buffer,256);
        scanf("%s",buffer);
        write(newsockfd,buffer,sizeof(buffer));

        int i=strcmp("Bye",buffer);
        if(i==0){
            break;
        }
    }

    close(sockfd);
    close(newsockfd);

    return 0;
}