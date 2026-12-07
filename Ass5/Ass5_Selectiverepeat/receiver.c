
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int main()
{
    int sock;

    struct sockaddr_in receiver, transmitter;

    int packet, total_packets, window_size;
    int tt, tp, loss;

    int recv_base = 1;
    int global_counter = 0;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if(sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    memset(&receiver, 0, sizeof(receiver));

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = INADDR_ANY;

    if(bind(sock, (struct sockaddr *)&receiver,
            sizeof(receiver)) < 0)
    {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    socklen_t len = sizeof(transmitter);

    // Receive configuration

    recvfrom(sock, &total_packets, sizeof(total_packets), 0,
             (struct sockaddr *)&transmitter, &len);

    recvfrom(sock, &window_size, sizeof(window_size), 0,
             (struct sockaddr *)&transmitter, &len);

    recvfrom(sock, &tt, sizeof(tt), 0,
             (struct sockaddr *)&transmitter, &len);

    recvfrom(sock, &tp, sizeof(tp), 0,
             (struct sockaddr *)&transmitter, &len);

    recvfrom(sock, &loss, sizeof(loss), 0,
             (struct sockaddr *)&transmitter, &len);

    if(total_packets < 1 || window_size < 1 ||
       window_size > total_packets || loss < 2)
    {
        printf("Invalid configuration\n");
        close(sock);
        return 1;
    }

    printf("Receiver ready. Expecting %d packets, window %d\n\n",
           total_packets, window_size);

    int *buffered = calloc(total_packets + 2, sizeof(int));

    if(buffered == NULL)
    {
        printf("Memory allocation failed\n");
        close(sock);
        return 1;
    }

    while(recv_base <= total_packets)
    {
        int bytes = recvfrom(sock, &packet, sizeof(packet), 0,
                             (struct sockaddr *)&transmitter, &len);

        if(bytes != sizeof(packet))
            continue;

        // Old duplicate packet

        if(packet >= 1 && packet < recv_base)
        {
            sendto(sock, &packet, sizeof(packet), 0,
                   (struct sockaddr *)&transmitter, len);

            printf("Packet %d re-ACKed (old)\n", packet);

            continue;
        }

        // Packet outside receiving window

        if(packet < 1 || packet > total_packets ||
           packet >= recv_base + window_size)
        {
            printf("Packet %d dropped (out of window)\n", packet);
            continue;
        }

        // Simulate packet loss

        global_counter++;

        if(global_counter % loss == 0)
        {
            printf("Packet %d LOST\n", packet);
            continue;
        }

        // Store packet

        if(!buffered[packet])
        {
            buffered[packet] = 1;
            printf("Packet %d received\n", packet);
        }
        else
        {
            printf("Duplicate packet %d received\n", packet);
        }

        // Send individual ACK

        sendto(sock, &packet, sizeof(packet), 0,
               (struct sockaddr *)&transmitter, len);

        printf("ACK %d sent\n", packet);

        // Deliver packets in order

        while(recv_base <= total_packets &&
              buffered[recv_base])
        {
            printf(" -> Delivered packet %d\n", recv_base);
            recv_base++;
        }
    }

    printf("\nAll %d packets received.\n", total_packets);

    free(buffered);

    close(sock);

    return 0;
}
