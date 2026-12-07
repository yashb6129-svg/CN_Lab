#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int choice;
    char input[100];

    cout << "\n1. Domain Name to IP Address";
    cout << "\n2. IP Address to Domain Name";

    cout << "\nEnter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        cout << "Enter domain name: ";
        cin >> input;

        // Forward DNS lookup
        struct hostent *host = gethostbyname(input);

        if (host == NULL)
        {
            cout << "DNS Lookup Failed!" << endl;
        }
        else
        {
            struct in_addr **address;

            address =
                (struct in_addr **)host->h_addr_list;

            cout << "\nDomain Name: " << input << endl;

            cout << "IP Address: "
                 << inet_ntoa(*address[0]) << endl;
        }
    }
    else if (choice == 2)
    {
        cout << "Enter IP address: ";
        cin >> input;

        // Convert IP address
        unsigned long ip = inet_addr(input);

        if (ip == INADDR_NONE)
        {
            cout << "Invalid IP Address!" << endl;
        }
        else
        {
            // Reverse DNS lookup
            struct hostent *host =
                gethostbyaddr(
                    (const char *)&ip,
                    sizeof(ip),
                    AF_INET
                );

            if (host == NULL)
            {
                cout << "Reverse DNS Lookup Failed!" << endl;
            }
            else
            {
                cout << "\nIP Address: " << input << endl;

                cout << "Domain Name: "
                     << host->h_name << endl;
            }
        }
    }
    else
    {
        cout << "Invalid choice!" << endl;
    }

    WSACleanup();

    return 0;
}
