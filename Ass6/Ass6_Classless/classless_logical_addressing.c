
#include <stdio.h>
#include <stdlib.h>

void toBinary(int num, int binary[], int start) {
    for (int i = start + 7; i >= start; i--) {
        binary[i] = num % 2;
        num = num / 2;
    }
}

int toDecimal(int binary[], int start) {
    int decimal = 0, power = 1;

    for (int i = start + 7; i >= start; i--) {
        decimal = decimal + binary[i] * power;
        power = power * 2;
    }

    return decimal;
}

void print_ip(int ip[]) {
    for (int i = 0; i < 32; i += 8) {
        printf("%d", toDecimal(ip, i));

        if (i < 24)
            printf(".");
    }
    printf("\n");
}

void copy_ip(int ip[], int copy[]) {
    for (int i = 0; i < 32; i++)
        copy[i] = ip[i];
}

int power_of_2(int n) {
    int result = 1;

    for (int i = 0; i < n; i++)
        result = result * 2;

    return result;
}

// Increment binary IP by one
void increment(int ip[]) {
    for (int i = 31; i >= 0; i--) {
        if (ip[i] == 0) {
            ip[i] = 1;
            break;
        }
        else {
            ip[i] = 0;
        }
    }
}

// Add a block size to an IP
void add_block(int ip[], int size) {
    for (int i = 0; i < size; i++)
        increment(ip);
}

// Check whether two IPs are equal
int compare_ip(int a[], int b[]) {
    for (int i = 0; i < 32; i++) {
        if (a[i] != b[i])
            return 0;
    }
    return 1;
}

// Check whether IP is aligned to block size
int is_aligned(int ip[], int host_bits) {
    for (int i = 32 - host_bits; i < 32; i++) {
        if (ip[i] != 0)
            return 0;
    }
    return 1;
}

// Align IP to next block boundary
void align_ip(int ip[], int host_bits) {
    int start = 32 - host_bits;

    int aligned = 1;

    for (int i = start; i < 32; i++) {
        if (ip[i] != 0)
            aligned = 0;
    }

    if (!aligned) {
        for (int i = start; i < 32; i++)
            ip[i] = 0;

        for (int i = start - 1; i >= 0; i--) {
            if (ip[i] == 0) {
                ip[i] = 1;
                break;
            }
            else {
                ip[i] = 0;
            }
        }
    }
}

// Print subnet details
void print_subnet(int start[], int prefix, int hosts) {

    int network[32], first[32];
    int last[32], broadcast[32], mask[32];

    copy_ip(start, network);
    copy_ip(start, first);
    copy_ip(start, last);
    copy_ip(start, broadcast);

    // First usable IP
    increment(first);

    // Broadcast address
    for (int i = prefix; i < 32; i++)
        broadcast[i] = 1;

    copy_ip(broadcast, last);
    decrement:
    for (int i = 31; i >= 0; i--) {
        if (last[i] == 1) {
            last[i] = 0;
            break;
        }
        else {
            last[i] = 1;
        }
    }

    // Last usable IP = Broadcast - 1
    copy_ip(last, last);
    for (int i = 31; i >= 0; i--) {
        if (last[i] == 1) {
            last[i] = 0;
            break;
        }
        else {
            last[i] = 1;
        }
    }

    // Subnet mask
    for (int i = 0; i < 32; i++)
        mask[i] = (i < prefix) ? 1 : 0;

    printf("\nNetwork Address : ");
    print_ip(network);

    printf("First IP        : ");
    print_ip(first);

    printf("Last IP         : ");
    print_ip(last);

    printf("Broadcast       : ");
    print_ip(broadcast);

    printf("Subnet Mask     : ");
    print_ip(mask);

    printf("Prefix          : /%d", prefix);
    printf("\nUsable Hosts    : %d\n", hosts);
}

// Find host bits needed
int find_host_bits(int hosts) {
    int bits = 0;

    while (power_of_2(bits) < hosts + 2)
        bits++;

    return bits;
}

int main() {

    int choice;
    char ip[16];

    int int_ip[32] = {0};

    printf("1. Fixed Length Subnetting (FLSM)\n");
    printf("2. Variable Length Subnetting (VLSM)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("\nEnter network IP: ");
    scanf("%15s", ip);

    // Convert IP string to binary array
    int temp = 0, i = 0, x, octet = 0;

    while (ip[i] != '\0') {

        if (ip[i] == '.') {
            if (octet >= 3 || temp > 255) {
                printf("Invalid IP address\n");
                return 0;
            }

            toBinary(temp, int_ip, octet * 8);

            temp = 0;
            octet++;
            i++;
            continue;
        }

        if (ip[i] < '0' || ip[i] > '9') {
            printf("Invalid IP address\n");
            return 0;
        }

        x = ip[i] - '0';
        temp = temp * 10 + x;

        if (temp > 255) {
            printf("Invalid IP address\n");
            return 0;
        }

        i++;
    }

    if (octet != 3 || temp > 255) {
        printf("Invalid IP address\n");
        return 0;
    }

    toBinary(temp, int_ip, octet * 8);

    printf("\nIP Address in Binary: ");

    for (int i = 0; i < 32; i++)
        printf("%d ", int_ip[i]);

    int prefix;

    printf("\nEnter prefix: ");
    scanf("%d", &prefix);

    if (prefix < 1 || prefix > 30) {
        printf("Invalid prefix\n");
        return 0;
    }

    // Find original network address
    int network[32];

    copy_ip(int_ip, network);

    for (int i = prefix; i < 32; i++)
        network[i] = 0;

    printf("\nOriginal Network: ");
    print_ip(network);

    // FLSM
    if (choice == 1) {

        int n, required_hosts;

        printf("\nEnter number of subnets: ");
        scanf("%d", &n);

        printf("Enter minimum hosts required per subnet: ");
        scanf("%d", &required_hosts);

        if (n <= 0 || required_hosts < 1) {
            printf("Invalid requirements\n");
            return 0;
        }

        int bits = 0;
        int t = n;

        while (t > 1 && t % 2 == 0) {
            t = t / 2;
            bits++;
        }

        if (t != 1) {
            printf("Number of subnets must be a power of 2\n");
            return 0;
        }

        int new_prefix = prefix + bits;

        if (new_prefix > 30) {
            printf("Not enough address space\n");
            return 0;
        }

        int host_bits = 32 - new_prefix;
        int size = power_of_2(host_bits);
        int available_hosts = size - 2;

        if (required_hosts > available_hosts) {
            printf("Required hosts cannot fit in each subnet\n");
            return 0;
        }

        printf("\nBorrowed Bits: %d\n", bits);
        printf("New Prefix: /%d\n", new_prefix);
        printf("Number of Subnets: %d\n", n);

        int current[32];

        copy_ip(network, current);

        for (int i = 0; i < n; i++) {

            printf("\nSubnet %d", i + 1);

            print_subnet(current, new_prefix, available_hosts);

            add_block(current, size);
        }
    }

    // VLSM
    else if (choice == 2) {

        int n;

        printf("\nEnter number of subnets: ");
        scanf("%d", &n);

        if (n <= 0 || n > 100) {
            printf("Invalid number of subnets\n");
            return 0;
        }

        int hosts[100], original[100];
        int prefixes[100], host_bits[100];

        for (int i = 0; i < n; i++) {

            printf("Enter hosts required for subnet %d: ", i + 1);
            scanf("%d", &hosts[i]);

            if (hosts[i] < 1) {
                printf("Invalid host requirement\n");
                return 0;
            }

            original[i] = i + 1;
            host_bits[i] = find_host_bits(hosts[i]);
            prefixes[i] = 32 - host_bits[i];

            if (prefixes[i] < prefix || prefixes[i] > 30) {
                printf("Invalid host requirement for subnet %d\n",
                       original[i]);
                return 0;
            }
        }

        // Sort in descending order
        for (int i = 0; i < n - 1; i++) {

            for (int j = i + 1; j < n; j++) {

                if (hosts[i] < hosts[j]) {

                    int t = hosts[i];
                    hosts[i] = hosts[j];
                    hosts[j] = t;

                    t = original[i];
                    original[i] = original[j];
                    original[j] = t;

                    t = prefixes[i];
                    prefixes[i] = prefixes[j];
                    prefixes[j] = t;

                    t = host_bits[i];
                    host_bits[i] = host_bits[j];
                    host_bits[j] = t;
                }
            }
        }

        int current[32];

        copy_ip(network, current);

        printf("\nVLSM Allocation (Largest First)\n");

        for (int i = 0; i < n; i++) {

            // Align current address to block boundary
            align_ip(current, host_bits[i]);

            int size = power_of_2(host_bits[i]);

            int available_hosts = size - 2;

            printf("\nSubnet for requirement %d", original[i]);

            print_subnet(current, prefixes[i], available_hosts);

            // Move to next block
            add_block(current, size);
        }
    }

    else {
        printf("Invalid choice\n");
    }

    return 0;
}
