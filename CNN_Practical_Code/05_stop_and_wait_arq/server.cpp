#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server, client;
    SOCKADDR_IN addr;

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (SOCKADDR*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Receiver waiting for sender..." << endl;

    client = accept(server, NULL, NULL);

    cout << "Sender connected!" << endl;

    int expected = 0;
    char frame;

    while (recv(client, &frame, 1, 0) > 0)
    {
        int seq = frame - '0';

        cout << "\nReceived Frame: " << seq;

        if (seq == expected)
        {
            cout << "\nFrame accepted.";

            expected = 1 - expected;
        }
        else
        {
            cout << "\nDuplicate frame received.";
        }

        char ack = '0' + expected;

        send(client, &ack, 1, 0);

        cout << "\nACK sent: " << ack << endl;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
