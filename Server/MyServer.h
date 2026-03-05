#pragma once


#define WM_SOCKETSEVER (WM_USER + 1011)

struct MyClient
{
	SOCKET s;
	char   ip[50];
};

struct sendbase
{
	int _send;
	char _name[MAX_PATH];
	bool isProjector;
	char _projector_ip[MAX_PATH];
	wchar_t _mac[100];
};

class CMyServer
{
public:
	CMyServer(void);
	~CMyServer(void);

	static vector<MyClient> m_Client;

	BOOL InitSocket(HWND hwnd, int port);

	LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);

	static unsigned int __stdcall send_msg(PVOID pM);

private:
	SOCKET       Listen;
	SOCKET       Accept;
	int          m_iTotalClients;
	HWND         m_hwnd;
};

