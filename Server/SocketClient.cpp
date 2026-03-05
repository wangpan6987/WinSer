#include "StdAfx.h"
#include "SocketClient.h"


#pragma warning(disable: 4996)

SOCKET m_ClientSocket;

CSocketClient::CSocketClient(void)
{
	m_bRunSocket = false;
	m_bRunThread = false;
	m_ClientSocket = INVALID_SOCKET;
}


CSocketClient::~CSocketClient(void)
{
	CloseSocke();

	m_bRunThread = false;

	Sleep(100);
}

void CSocketClient::CloseSocke()
{
	m_bRunSocket = false;
	closesocket(m_ClientSocket);
	m_ClientSocket = INVALID_SOCKET;

	m_bRunThread = false;

	Sleep(100);
}

void CSocketClient::InitSocket(HWND _Hwnd, int _Port, const char* _ip)
{
	m_hwnd = _Hwnd;
	strcpy_s(m_IP, _ip);
	m_nPort = _Port;

	DWORD dwCode;
	WSADATA wsaData;

	dwCode = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (dwCode != 0)
	{
		MessageBox(m_hwnd, L"Can't find find a usable WinSock DLL", L"Error", 0);
		return;
	}
	if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2)
	{
		MessageBox(m_hwnd, L"Can't find the socket version required.", L"Error", 0);
		return;
	}

	m_bRunThread = true;

	CreateThread(NULL, 0, ThreadFun, this, 0, NULL);
}

DWORD WINAPI CSocketClient::ThreadFun(LPVOID lparam)
{
	CSocketClient *pThis = (CSocketClient*)lparam;
	return pThis->ThreadFun();
}

DWORD CSocketClient::ThreadFun()
{
	while (m_bRunThread)
	{
		if (!m_bRunSocket)
		{
			if (m_ClientSocket == INVALID_SOCKET)
			{
				m_ClientSocket = socket(AF_INET,
					SOCK_STREAM,
					IPPROTO_TCP);
			}

			sockaddr_in saServer;
			saServer.sin_family = AF_INET; //地址家族  
			saServer.sin_port = htons(m_nPort); //注意转化为网络节序  
			saServer.sin_addr.S_un.S_addr = inet_addr(m_IP);  
			//inet_pton(AF_INET, m_IP, &saServer.sin_addr);
			if (SOCKET_ERROR == connect(m_ClientSocket, (SOCKADDR *)&saServer, sizeof(saServer)))
			{
				int error = WSAGetLastError();
				Sleep(2000);
			}
			else
			{
				m_bRunSocket = true;
			}

		}
		else
		{
			char szBuf[1024] = { 0 };
			int ret = recv(m_ClientSocket, szBuf, 1024, 0);
			if (SOCKET_ERROR == ret || ret == 0)
			{
				int nError = WSAGetLastError();
				m_bRunSocket = false;
				closesocket(m_ClientSocket);
				m_ClientSocket = INVALID_SOCKET;
			}
			else
			{


			}
		}

	}

	closesocket(m_ClientSocket);
	m_ClientSocket = INVALID_SOCKET;

	return 0;
}

int CSocketClient::SendMsg(const char* msg, int len)
{
	if (!m_bRunSocket)
		return -1;
	return send(m_ClientSocket, msg, len, 0);
}