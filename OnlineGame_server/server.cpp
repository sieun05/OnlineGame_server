#include "head.h"
#include "WindowToNDC.h"
#include "PlayerManager.h"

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

void BroadcastPlayerStates(SOCKET serverSocket)
{
    for (int i{}; i < num_client; i++) {
        for (auto& p : players) {
            string msg = "STATE|";
            msg += inet_ntoa(p.addr.sin_addr);
            msg += ":";
            msg += to_string(ntohs(p.addr.sin_port));
			msg += "|";
            msg += to_string(p.pos.x) + "|" + to_string(p.pos.y);

			sendto(
				serverSocket,
				msg.c_str(),
				(int)msg.length(),
				0,
				(SOCKADDR*)&client_addrs[i],
				sizeof(client_addrs[i])
			);
        }
    }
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
    char temp_buf[MAX_BUF_SIZE]{};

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
                MAX_BUF_SIZE,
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

            //서버 권위 로직 처리
			OnPacketRecv(clientAddr, s_msg_str);
			//모든 클라이언트에게 플레이어 상태 브로드캐스트
			BroadcastPlayerStates(serverSocket);
        }
    }

    closesocket(serverSocket);
    WSACleanup();
    cout << "윈도우 소켓 종료" << endl;
}
