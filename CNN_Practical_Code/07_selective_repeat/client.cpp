#include <iostream>
#include <vector>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

const int W = 4;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    SOCKADDR_IN addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 2-second ACK timeout
    DWORD timeout = 2000;

    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (const char*)&timeout, sizeof(timeout));

    int n, lost;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter frame number to simulate loss (0 for none): ";
    cin >> lost;

    if (n <= 0 || n > 10000 || lost < 0 || lost > n)
    {
        cout << "Invalid input!";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    vector<bool> acked(n + 1, false);

    int base = 1, next = 1;
    bool lossDone = false;

    while (base <= n)
    {
        // Send frames within window
        while (next <= n && next < base + W)
        {
            cout << "\nSending Frame: " << next << endl;

            if (next == lost && !lossDone)
            {
                cout << "Frame " << next << " lost!" << endl;
                lossDone = true;
            }
            else
            {
                sendto(s, (char*)&next, sizeof(next), 0,
                       (SOCKADDR*)&addr, sizeof(addr));
            }

            next++;
        }

        // Receive individual ACK
        int ack;
        SOCKADDR_IN from = {};
        int len = sizeof(from);

        int bytes = recvfrom(s, (char*)&ack, sizeof(ack), 0,
                             (SOCKADDR*)&from, &len);

        if (bytes == sizeof(ack))
        {
            if (ack >= base && ack < next && ack <= n)
            {
                acked[ack] = true;

                cout << "ACK received for Frame: " << ack << endl;

                // Slide sender window
                while (base <= n && acked[base])
                    base++;
            }
        }
        else
        {
            int error = WSAGetLastError();

            if (error == WSAETIMEDOUT || error == WSAEWOULDBLOCK)
            {
                cout << "\nTimeout! Retransmitting missing frames..." << endl;

                // Retransmit ONLY unacknowledged frames
                for (int i = base; i < next; i++)
                {
                    if (!acked[i])
                    {
                        cout << "Retransmitting Frame: " << i << endl;

                        sendto(s, (char*)&i, sizeof(i), 0,
                               (SOCKADDR*)&addr, sizeof(addr));
                    }
                }
            }
            else
            {
                cout << "ACK receiving failed!" << endl;
                break;
            }
        }
    }

    // End transmission
    int end = -1;

    sendto(s, (char*)&end, sizeof(end), 0,
           (SOCKADDR*)&addr, sizeof(addr));

    cout << "\nAll frames transmitted successfully!" << endl;

    closesocket(s);
    WSACleanup();
    return 0;
}
