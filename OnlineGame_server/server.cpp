#include "head.h"
#include "WindowToNDC.h"

SOCKADDR_IN client_addrs[MAX_CLIENT]{};
int num_client = 0;
int maxfdp1{};

bool IsNewClient(const SOCKADDR_IN& addr)
{
    for (int i = 0; i < num_client; i++)
    {
        if (client_addrs[i].sin_addr.s_addr == addr.sin_addr.s_addr &&
            client_addrs[i].sin_port == addr.sin_port)
            return false;
    }
    return true;
}

int main() {
    WSADATA wsdata;

    if (WSAStartup(MAKEWORD(2, 2), &wsdata) != 0) {
        cout << "WSAStartup Error" << endl;
        return 1;
    }

    SOCKET serverSocket;
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (serverSocket == INVALID_SOCKET) {
        cout << "소켓 생성 실패" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    SOCKADDR_IN serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(serverSocket, (SOCKADDR*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "바인드 실패" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "UDP 서버 시작됨" << endl;

    maxfdp1 = serverSocket + 1;
    fd_set read_fds;

    int fd_num{};
    int read_data{};
    char temp_buf[MAX_BUF_SIZE + 20]{};

    while (true) {
        FD_ZERO(&read_fds);
        FD_SET(serverSocket, &read_fds);

        fd_num = select(maxfdp1, &read_fds, NULL, NULL, NULL);
        if (fd_num < 0) {
            cout << "select 함수 오류" << endl;
            break;
        }

        if (FD_ISSET(serverSocket, &read_fds)) {

            SOCKADDR_IN clientAddr{};
            int addrLen = sizeof(clientAddr);

            read_data = recvfrom(
                serverSocket,
                temp_buf,
                MAX_BUF_SIZE + 20,
                0,
                (SOCKADDR*)&clientAddr,
                &addrLen
            );

            if (read_data <= 0)
                continue;

            temp_buf[read_data] = '\0';
            std::string s_msg_str = temp_buf;

            // 새 클라이언트면 등록
            if (IsNewClient(clientAddr)) {
                client_addrs[num_client++] = clientAddr;
                cout << "새 클라이언트 등록: "
                    << inet_ntoa(clientAddr.sin_addr)
                    << ":" << ntohs(clientAddr.sin_port) << endl;
            }

            cout << "수신: " << s_msg_str << endl;

            // 모든 클라이언트에게 브로드캐스트
            for (int j = 0; j < num_client; j++) {
                sendto(
                    serverSocket,
                    s_msg_str.c_str(),
                    (int)s_msg_str.length(),
                    0,
                    (SOCKADDR*)&client_addrs[j],
                    sizeof(client_addrs[j])
                );
            }
        }
    }

    closesocket(serverSocket);
    WSACleanup();
    cout << "윈도우 소켓 종료" << endl;
}
