
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int main()
{
    int n, f;

    int rec_socket;

    struct sockaddr_in receiverAddress;
    struct sockaddr_in transmitterAddress;

    rec_socket = socket(AF_INET, SOCK_DGRAM, 0);

    if(rec_socket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    receiverAddress.sin_family = AF_INET;
    receiverAddress.sin_port = htons(9000);
    receiverAddress.sin_addr.s_addr = INADDR_ANY;

    if(bind(rec_socket, (struct sockaddr *)&receiverAddress,
            sizeof(receiverAddress)) < 0)
    {
        perror("Bind failed");
        close(rec_socket);
        return 1;
    }

    socklen_t len = sizeof(transmitterAddress);

    // Receive configuration information

    recvfrom(rec_socket, &n, sizeof(n), 0,
             (struct sockaddr *)&transmitterAddress, &len);

    recvfrom(rec_socket, &f, sizeof(f), 0,
             (struct sockaddr *)&transmitterAddress, &len);

    int freq[f];
    int hop_seq[n];

    recvfrom(rec_socket, freq, sizeof(freq), 0,
             (struct sockaddr *)&transmitterAddress, &len);

    recvfrom(rec_socket, hop_seq, sizeof(hop_seq), 0,
             (struct sockaddr *)&transmitterAddress, &len);

    printf("\nConfiguration received successfully!\n");

    printf("Number of packets: %d\n", n);

    printf("Frequencies: ");
    for(int i = 0; i < f; i++)
        printf("%d ", freq[i]);

    printf("\nHopping sequence: ");
    for(int i = 0; i < n; i++)
        printf("%d ", hop_seq[i]);

    printf("\n\n");

    // Receive packets according to hopping sequence

    for(int i = 0; i < n; i++)
    {
        int received_frequency;
        char message[256];

        recvfrom(rec_socket, &received_frequency,
                 sizeof(received_frequency), 0,
                 (struct sockaddr *)&transmitterAddress, &len);

        int bytes = recvfrom(rec_socket, message,
                             sizeof(message) - 1, 0,
                             (struct sockaddr *)&transmitterAddress, &len);

        if(bytes < 0)
        {
            perror("Receive failed");
            close(rec_socket);
            return 1;
        }

        message[bytes] = '\0';

        int expected_frequency = freq[hop_seq[i]];

        if(received_frequency == expected_frequency)
        {
            printf("Packet %d received on Frequency %d: %s\n",
                   i + 1, received_frequency, message);
        }
        else
        {
            printf("Packet %d received on wrong Frequency %d\n",
                   i + 1, received_frequency);
        }
    }

    close(rec_socket);

    return 0;
}
