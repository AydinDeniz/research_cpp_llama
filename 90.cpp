#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to send a DNS query
void sendDnsQuery(const std::string& domainName, const std::string& dnsServerIp) {
    // Create a socket
    int socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket < 0) {
        std::cerr << "Error creating socket" << std::endl;
        return;
    }

    // Set up the DNS server address
    struct sockaddr_in dnsServerAddress;
    dnsServerAddress.sin_family = AF_INET;
    dnsServerAddress.sin_port = htons(53);
    inet_pton(AF_INET, dnsServerIp.c_str(), &dnsServerAddress.sin_addr);

    // Send the DNS query
    std::string query = "\x00\x01\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00";
    query += domainName;
    query += "\x00\x00\x01\x00\x01";
    sendto(socket, query.c_str(), query.size(), 0, (struct sockaddr*)&dnsServerAddress, sizeof(dnsServerAddress));

    // Receive the DNS response
    char buffer[1024];
    socklen_t dnsServerAddressLength = sizeof(dnsServerAddress);
    recvfrom(socket, buffer, 1024, 0, (struct sockaddr*)&dnsServerAddress, &dnsServerAddressLength);

    // Parse the DNS response
    std::string ipAddress;
    for (int i = 0; i < 4; i++) {
        ipAddress += std::to_string((unsigned char)buffer[12 + i]) + ".";
    }
    ipAddress.pop_back();

    // Print the IP address
    std::cout << "IP Address: " << ipAddress << std::endl;

    // Close the socket
    close(socket);
}

int main() {
    // Get the domain name and DNS server IP from the user
    std::string domainName;
    std::cout << "Enter the domain name: ";
    std::cin >> domainName;

    std::string dnsServerIp;
    std::cout << "Enter the DNS server IP: ";
    std::cin >> dnsServerIp;

    // Send the DNS query
    sendDnsQuery(domainName, dnsServerIp);

    return 0;
}