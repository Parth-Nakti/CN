
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAXV 50
#define MAXE 500
#define INF LLONG_MAX

struct Edge {
    int u, v, w;
};

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    char message[4096];
    int V, E, source;
    struct Edge edges[MAXE];
    long long dist[MAXV];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));
    listen(server_fd, 1);

    printf("Waiting for sender...\n");
    client_fd = accept(server_fd, (struct sockaddr *)&client, &len);

    int n = recv(client_fd, message, sizeof(message) - 1, 0);

    if (n <= 0) {
        close(client_fd);
        close(server_fd);
        return 0;
    }

    message[n] = '\0';

    // READ V AND E
    int pos = 0;

    sscanf(message, "%d %d%n", &V, &E, &pos);

    if (V < 1 || V > MAXV || E < 0 || E > MAXE) {
        printf("Invalid graph size.\n");
        close(client_fd);
        close(server_fd);
        return 0;
    }

    // READ EDGES
    for (int i = 0; i < E; i++) {

        sscanf(message + pos, "%d %d %d%n",
               &edges[i].u,
               &edges[i].v,
               &edges[i].w,
               &n);

        pos = pos + n;

        if (edges[i].u < 0 || edges[i].u >= V ||
            edges[i].v < 0 || edges[i].v >= V) {

            printf("Invalid edge vertex.\n");
            close(client_fd);
            close(server_fd);
            return 0;
        }
    }

    // READ SOURCE
    sscanf(message + pos, "%d", &source);

    if (source < 0 || source >= V) {
        printf("Invalid source vertex.\n");
        close(client_fd);
        close(server_fd);
        return 0;
    }

    // INITIALIZE DISTANCES
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
    }

    dist[source] = 0;

    // BELLMAN-FORD ALGORITHM
    for (int i = 1; i < V; i++) {

        int changed = 0;

        for (int j = 0; j < E; j++) {

            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].w;

            if (dist[u] != INF && dist[u] + w < dist[v]) {

                dist[v] = dist[u] + w;
                changed = 1;
            }
        }

        if (!changed)
            break;
    }

    int negativeCycle = 0;

    for (int j = 0; j < E; j++) {

        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;

        if (dist[u] != INF && dist[u] + w < dist[v]) {

            negativeCycle = 1;
            break;
        }
    }

    if (negativeCycle) {
        printf("Negative-weight cycle reachable from source!\n");
    }
    else {
        for (int i = 0; i < V; i++) {

            if (dist[i] == INF) {
                printf("Distance to %d: INF (unreachable)\n", i);
            }
            else {
                printf("Distance to %d: %lld\n", i, dist[i]);
            }
        }
    }

    close(client_fd);
    close(server_fd);

    return 0;
}
