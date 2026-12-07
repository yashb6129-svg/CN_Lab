#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    SOCKADDR_IN addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (SOCKADDR*)&addr, sizeof(addr)) != 0)
    {
        cout << "Connection failed!";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to receiver!" << endl;

    // Set ACK receiving timeout to 3 seconds
    DWORD timeout = 3000;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               (const char*)&timeout, sizeof(timeout));

    int n, seq = 0;

    cout << "Enter number of frames: ";
    cin >> n;

    bool connectionFailed = false;

    for (int i = 0; i < n; i++)
    {
        char frame = '0' + seq;

        bool acknowledged = false;

        while (!acknowledged)
        {
            cout << "\nSending Frame: " << seq << endl;

            if (send(sock, &frame, 1, 0) == SOCKET_ERROR)
            {
                cout << "Frame sending failed!" << endl;
                connectionFailed = true;
                break;
            }

            char ack;

            int bytes = recv(sock, &ack, 1, 0);

            if (bytes == SOCKET_ERROR)
            {
                if (WSAGetLastError() == WSAETIMEDOUT)
                {
                    cout << "Timeout! ACK not received." << endl;
                    cout << "Retransmitting Frame: " << seq << endl;

                    continue;
                }

                cout << "ACK receiving failed!" << endl;
                connectionFailed = true;
                break;
            }

            if (bytes == 0)
            {
                cout << "Receiver disconnected!" << endl;
                connectionFailed = true;
                break;
            }

            cout << "ACK received: " << ack << endl;

            if (ack == '0' + (1 - seq))
            {
                cout << "Frame transmitted successfully." << endl;

                acknowledged = true;

                // Toggle sequence number only after valid ACK
                seq = 1 - seq;
            }
            else
            {
                cout << "Invalid ACK received." << endl;
                cout << "Retransmitting Frame: " << seq << endl;
            }
        }

        if (connectionFailed)
            break;
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}
