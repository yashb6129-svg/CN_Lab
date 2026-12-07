
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sender;
    SOCKADDR_IN addr;

    sender = socket(AF_INET, SOCK_DGRAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Set timeout for ACK reception
    int timeout = 2000;
    setsockopt(sender, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    int n, windowSize;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> windowSize;

    if (n <= 0 || windowSize <= 0)
    {
        cout << "Invalid input!";
        closesocket(sender);
        WSACleanup();
        return 1;
    }

    // Send total number of frames
    sendto(sender, (char*)&n, sizeof(n), 0,
           (SOCKADDR*)&addr, sizeof(addr));

    int base = 0;
    bool error = false;

    while (base < n)
    {
        int nextFrame = base;

        // Send frames within the window
        while (nextFrame < base + windowSize &&
               nextFrame < n)
        {
            cout << "\nSending Frame: "
                 << nextFrame << endl;

            // Simulate loss of first transmission of frame 2
            if (nextFrame == 2 && !error)
            {
                cout << "Frame 2 lost!" << endl;
                error = true;
            }
            else
            {
                sendto(sender, (char*)&nextFrame,
                       sizeof(nextFrame), 0,
                       (SOCKADDR*)&addr, sizeof(addr));
            }

            nextFrame++;
        }

        // Receive cumulative acknowledgements
        while (base < nextFrame)
        {
            int ack;

            int bytes = recvfrom(sender, (char*)&ack,
                                 sizeof(ack), 0,
                                 NULL, NULL);

            if (bytes != sizeof(ack))
            {
                cout << "\nTimeout occurred!";
                break;
            }

            cout << "\nACK received: " << ack << endl;

            if (ack >= base && ack < nextFrame)
            {
                base = ack + 1;
            }
        }

        // Retransmit all unacknowledged frames
        if (base < nextFrame)
        {
            cout << "\nGo-Back-N: Retransmitting frames..."
                 << endl;

            for (int i = base; i < nextFrame; i++)
            {
                cout << "Retransmitting Frame: "
                     << i << endl;

                sendto(sender, (char*)&i, sizeof(i), 0,
                       (SOCKADDR*)&addr, sizeof(addr));
            }

            // Receive ACKs for retransmitted frames
            while (base < nextFrame)
            {
                int ack;

                int bytes = recvfrom(sender, (char*)&ack,
                                     sizeof(ack), 0,
                                     NULL, NULL);

                if (bytes != sizeof(ack))
                {
                    cout << "Waiting for ACK timed out."
                         << endl;
                    break;
                }

                cout << "ACK received: " << ack << endl;

                if (ack >= base && ack < nextFrame)
                    base = ack + 1;
            }
        }
    }

    cout << "\nAll frames transmitted successfully!";

    closesocket(sender);
    WSACleanup();

    return 0;
}
