#include <iostream>
#include <vector>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

const int W = 4;
const int MAX = 10000;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    SOCKADDR_IN addr = {}, sender = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (SOCKADDR*)&addr, sizeof(addr));

    cout << "Receiver waiting for frames..." << endl;

    vector<bool> received(MAX + 1, false);
    int base = 1;

    while (true)
    {
        int frame;
        int len = sizeof(sender);

        int bytes = recvfrom(s, (char*)&frame, sizeof(frame), 0,
                             (SOCKADDR*)&sender, &len);

        if (bytes != sizeof(frame))
            continue;

        if (frame == -1)
            break;

        cout << "\nReceived Frame: " << frame;

        if (frame >= base && frame < base + W && frame <= MAX)
        {
            if (!received[frame])
            {
                received[frame] = true;

                if (frame == base)
                    cout << " - Accepted";
                else
                    cout << " - Buffered";
            }
            else
                cout << " - Duplicate";

            // Send individual ACK
            sendto(s, (char*)&frame, sizeof(frame), 0,
                   (SOCKADDR*)&sender, len);

            cout << "\nACK sent for Frame: " << frame << endl;

            // Slide receiver window
            while (base <= MAX && received[base])
                base++;
        }
        else if (frame < base && frame >= 1)
        {
            // Resend ACK for duplicate frame
            sendto(s, (char*)&frame, sizeof(frame), 0,
                   (SOCKADDR*)&sender, len);

            cout << " - Duplicate, ACK sent again" << endl;
        }
        else
            cout << " - Outside window, discarded" << endl;
    }

    cout << "\nAll frames received successfully!" << endl;

    closesocket(s);
    WSACleanup();
    return 0;
}
