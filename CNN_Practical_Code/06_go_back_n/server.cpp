
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET receiver;
    SOCKADDR_IN addr, senderAddr;
    int addrLen = sizeof(senderAddr);

    receiver = socket(AF_INET, SOCK_DGRAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(receiver, (SOCKADDR*)&addr, sizeof(addr));

    cout << "Receiver waiting for frames..." << endl;

    int expected = 0;
    int frame;
    int n;

    // First datagram contains total frame count
    recvfrom(receiver, (char*)&n, sizeof(n), 0,
             (SOCKADDR*)&senderAddr, &addrLen);

    while (expected < n)
    {
        int bytes = recvfrom(receiver, (char*)&frame,
                             sizeof(frame), 0,
                             (SOCKADDR*)&senderAddr,
                             &addrLen);

        if (bytes != sizeof(frame))
            continue;

        cout << "\nReceived Frame: " << frame;

        if (frame == expected)
        {
            cout << " - Accepted";
            expected++;
        }
        else
        {
            cout << " - Discarded (Out of order)";
        }

        int ack = expected - 1;

        sendto(receiver, (char*)&ack, sizeof(ack), 0,
               (SOCKADDR*)&senderAddr, addrLen);

        cout << "\nCumulative ACK sent: " << ack << endl;
    }

    cout << "\nAll frames received successfully.";

    closesocket(receiver);
    WSACleanup();

    return 0;
}
