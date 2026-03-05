#pragma once
#include <Winsock2.h>
#include <Ws2tcpip.h>
#pragma comment(lib,"Ws2_32.lib")

class CSocketClient
{
public:
	CSocketClient(void);
	~CSocketClient(void);

	bool m_bRunSocket;
	bool m_bRunThread;
	char m_IP[20];
	int  m_nPort;
	HANDLE m_hThread;  // 添加：保存线程句柄以便正确关闭

	static DWORD WINAPI ThreadFun(LPVOID lparam);
	DWORD ThreadFun();
	void InitSocket(HWND _Hwnd, int _Port, const char* _ip);
	void CloseSocke();
	int SendMsg(const char* msg, int len);
private:
	HWND m_hwnd;
	SOCKET m_ClientSocket;  // 修复：将全局变量改为类成员变量
};

