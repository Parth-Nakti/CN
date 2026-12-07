
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<poll.h>
#include<time.h>
#include<errno.h>

int min(int x, int y)
{
    return (x < y ? x : y);
}

long long current_time()
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);

    return (long long)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

int total_packets, window_size, base;
int *sent, *acked;

void printWindow()
{
    printf("Window: ");

    for(int i = base; i < base + window_size && i <= total_packets; i++)
    {
        if(sent[i] && !acked[i])
            printf("%d ", i);
    }

    printf("(base=%d)\n\n", base);
}

int main()
{
    int sock;
    struct sockaddr_in receiver, from;
    socklen_t len = sizeof(from);

    int tt, tp, loss;

    printf("Enter Transmission Time: ");
    scanf("%d", &tt);

    printf("Enter Propagation Time: ");
    scanf("%d", &tp);

    printf("Enter loss interval: ");
    scanf("%d", &loss);

    if(tt <= 0 || tp < 0 || loss < 2)
    {
        printf("Invalid input\n");
        return 0;
    }

    int a = tp / tt;

    total_packets = 1 + 2 * a;

    if(total_packets < 1)
        total_packets = 1;

    window_size = 1;

    while(window_size * 2 <= total_packets)
        window_size *= 2;

    int rtt = 2 * (tt + tp);

    printf("\nTotal Packets: %d | Window Size: %d\n\n",
           total_packets, window_size);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if(sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    memset(&receiver, 0, sizeof(receiver));

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(9000);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    sendto(sock, &total_packets, sizeof(total_packets), 0,
           (struct sockaddr *)&receiver, sizeof(receiver));

    sendto(sock, &window_size, sizeof(window_size), 0,
           (struct sockaddr *)&receiver, sizeof(receiver));

    sendto(sock, &tt, sizeof(tt), 0,
           (struct sockaddr *)&receiver, sizeof(receiver));

    sendto(sock, &tp, sizeof(tp), 0,
           (struct sockaddr *)&receiver, sizeof(receiver));

    sendto(sock, &loss, sizeof(loss), 0,
           (struct sockaddr *)&receiver, sizeof(receiver));

    sent = calloc(total_packets + 2, sizeof(int));
    acked = calloc(total_packets + 2, sizeof(int));

    long long *deadline = calloc(total_packets + 2,
                                 sizeof(long long));

    if(sent == NULL || acked == NULL || deadline == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    base = 1;
    int next_seq = 1;
    int total_transmissions = 0;

    long long start = current_time();

    while(base <= total_packets)
    {
        // Send packets within the window

        while(next_seq <= total_packets &&
              next_seq < base + window_size)
        {
            sleep(tt);

            sendto(sock, &next_seq, sizeof(next_seq), 0,
                   (struct sockaddr *)&receiver,
                   sizeof(receiver));

            sent[next_seq] = 1;

            deadline[next_seq] = current_time() +
                                 (long long)rtt * 1000;

            total_transmissions++;

            printf("Sent packet %d\n", next_seq);

            next_seq++;
        }

        printWindow();

        // Find earliest timeout among unacknowledged packets

        long long earliest = -1;

        for(int s = base; s < next_seq; s++)
        {
            if(sent[s] && !acked[s])
            {
                if(earliest == -1 || deadline[s] < earliest)
                    earliest = deadline[s];
            }
        }

        if(earliest == -1)
            continue;

        long long now = current_time();
        int wait_time = (earliest > now) ?
                        (int)(earliest - now) : 0;

        struct pollfd pfd;

        pfd.fd = sock;
        pfd.events = POLLIN;
        pfd.revents = 0;

        int result = poll(&pfd, 1, wait_time);

        if(result < 0 && errno != EINTR)
        {
            perror("Poll failed");
            break;
        }

        // Receive ACK if available

        if(result > 0 && (pfd.revents & POLLIN))
        {
            int ack;

            int bytes = recvfrom(sock, &ack, sizeof(ack), 0,
                                 (struct sockaddr *)&from, &len);

            if(bytes == sizeof(ack))
            {
                if(ack >= 1 && ack <= total_packets &&
                   ack >= base && ack < next_seq &&
                   sent[ack])
                {
                    if(!acked[ack])
                    {
                        acked[ack] = 1;
                        printf("ACK %d received\n", ack);
                    }
                }
            }
        }

        // Retransmit only timed-out unacknowledged packets

        now = current_time();

        for(int s = base; s < next_seq; s++)
        {
            if(sent[s] && !acked[s] && deadline[s] <= now)
            {
                sleep(tt);

                sendto(sock, &s, sizeof(s), 0,
                       (struct sockaddr *)&receiver,
                       sizeof(receiver));

                deadline[s] = current_time() +
                              (long long)rtt * 1000;

                total_transmissions++;

                printf("Timeout -> Resent packet %d\n", s);
            }
        }

        // Slide the window

        while(base <= total_packets && acked[base])
            base++;
    }

    long long total_time = (current_time() - start) / 1000;

    printf("\nAll packets delivered.\n");

    printf("Total time: %lld seconds\n", total_time);

    printf("Total transmissions: %d\n", total_transmissions);

    free(sent);
    free(acked);
    free(deadline);

    close(sock);

    return 0;
}
