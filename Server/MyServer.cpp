#include "stdafx.h"
#include "MyServer.h"

vector<MyClient> CMyServer::m_Client;

CMyServer::CMyServer(void)
{

}


CMyServer::~CMyServer(void)
{
	for( unsigned int i = 0; i<CMyServer::m_Client.size();i++ )
	{
		closesocket( CMyServer::m_Client.at(i).s );
	}
	closesocket( Listen );
}

BOOL CMyServer::InitSocket(HWND hwnd, int port)
{
	m_hwnd = hwnd;
	wchar_t sMsg[MAX_PATH];
	Listen = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if(Listen == INVALID_SOCKET)
	{
		swprintf_s(sMsg, L"Can't create the socket, error code%d", WSAGetLastError());
		MessageBox(NULL, sMsg, L"Error", 0);
		return FALSE;
	}

	SOCKADDR_IN sockAddr;
	sockAddr.sin_family = AF_INET;
	sockAddr.sin_addr.s_addr = htonl(INADDR_ANY);//ADDR_ANY;
	sockAddr.sin_port = htons( port );
	int dwCode = bind( Listen, (SOCKADDR*)&sockAddr, sizeof(SOCKADDR) );
	if(dwCode == SOCKET_ERROR)
	{
		::closesocket( Listen );
		swprintf_s(sMsg, L"Can't bind the socket, error code:%d", WSAGetLastError() );
		MessageBox(NULL, sMsg, L"Error", 0);
		return FALSE;
	}
	::WSAAsyncSelect( Listen, hwnd, WM_SOCKETSEVER, FD_ACCEPT | FD_CLOSE );
	listen( Listen, 5 );

	return TRUE;
}

LRESULT CMyServer::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	wchar_t sMsg[MAX_PATH];
	DWORD	dwCode;
	char Buf[1024] = "";
	wchar_t * pWCHAR = NULL; 
	DWORD num = 0;

	
	switch( message )
	{
	case WM_SOCKETSEVER:
		if(WSAGETSELECTERROR(lParam))	// 检查错误
		{
			swprintf_s( sMsg, L"Occured an error for socket %d, error code %d", wParam, WSAGETSELECTERROR(lParam) );
			closesocket( wParam );
			for( unsigned int i = 0; i<m_Client.size();i++ )
			{
				if ( m_Client.at(i).s == wParam )
				{
					SendMessage(m_hwnd, WM_SUB_SCOKET, WPARAM(m_Client.at(i).ip), LPARAM(m_Client.at(i).s));
					m_Client.erase( m_Client.begin()+i );
					break;  // 修复：erase 后必须 break，否则可能越界
				}
			}
			m_iTotalClients--;
			break;
		}
		swprintf_s( sMsg, L"Total clients:%d", m_iTotalClients );

		int len = 100;
		sockaddr * add = new sockaddr;
		sockaddr_in* si;
		char * ipp;
		switch( WSAGETSELECTEVENT(lParam) )
		{
		case FD_ACCEPT:
			
			MyClient c;
			Accept = ::accept( wParam, add, &len );
			si = (sockaddr_in*)(add);
			ipp = inet_ntoa(si->sin_addr);
			c.s = Accept;
			memset( c.ip, 0, sizeof(c.ip) );
			strcpy_s( c.ip, ipp );
			m_Client.push_back( c );

			swprintf_s( sMsg, L"Socket %d connected...", Accept );

			WSAAsyncSelect( Accept, m_hwnd, WM_SOCKETSEVER, FD_READ | FD_WRITE | FD_CLOSE );
			m_iTotalClients++;

			SendMessage(m_hwnd, WM_ADD_SCOKET, WPARAM(c.ip), LPARAM(c.s));
			break;
		case FD_READ:
			dwCode = recv( wParam, Buf, 1024, 0 );
			if(dwCode == SOCKET_ERROR)
			{
				swprintf_s( sMsg, L"An error occured when reading data from socket %d, error code %d",
							wParam, ::WSAGetLastError() );
				break;
			}
			//Buf[dwCode] = '\0';

			/*if (strcmp(Buf, "project_power_off") == 0)
			{
				SendMessage(m_hwnd,WM_PROJECTOR_POWER_OFF, 0, 0);
			}
			else if (strcmp(Buf, "project_power_on") == 0)
			{
				SendMessage(m_hwnd, WM_PROJECTOR_POWER_ON, 0, 0);
			}
			else */
			if (strcmp(Buf, "open_all_exhibition") == 0)
			{
				SendMessage(m_hwnd, WM_OPEN_ALL, 0, 0);
				//for (unsigned int i = 0; i < m_Client.size(); i++)
					//::send(m_Client.at(i).s, Buf, strlen(Buf), 0);
			}
			else if (strcmp(Buf, "close_all_exhibition") == 0)
			{
				SendMessage(m_hwnd, WM_CLOSE_ALL, 0, 0);
			}
			else if (strcmp(Buf, "open_all_light") == 0)
			{
				SendMessage(m_hwnd, WM_OPENLIGHT_ALL, 0, 0);
			}
			else if (strcmp(Buf, "close_all_light") == 0)
			{
				SendMessage(m_hwnd, WM_CLOSELIGHT_ALL, 0, 0);
			}
			//判断灯光
			{	
				std::string szTemp = Buf;
				int nPos = szTemp.find("openlight_sub");
				if (nPos != -1)
				{
					int len = szTemp.size() - 13;
					std::string cmd = szTemp.substr(nPos + 13, len);
					SendMessage(m_hwnd, WM_OPENLIGHT_SUB, atoi(cmd.c_str()), 0);
				}

				nPos = szTemp.find("closelight_sub");
				if (nPos != -1)
				{
					int len = szTemp.size() - 14;
					std::string cmd = szTemp.substr(nPos + 14, len);
					SendMessage(m_hwnd, WM_CLOSELIGHT_SUB, atoi(cmd.c_str()), 0);
				}
			}
			//判断多媒体指令
			{
				SendMessage(m_hwnd, WM_MEDIA_CMD, (WPARAM)(Buf), 0);
			}
			//判断注册信息
			{
				sendbase* _sendbase = { 0 };
				_sendbase = (sendbase*)Buf;
				if (_sendbase->_send == 10 && strlen(_sendbase->_name) != 0)
				{
					SendMessage(m_hwnd, WM_ADD_EXBIT, wParam, LPARAM(_sendbase));
				}
			}
			
		    break;
		case FD_WRITE:
			break;
		case FD_CLOSE:
			for( unsigned int i = 0; i<m_Client.size();i++ )
			{
				if ( m_Client.at(i).s == wParam )
				{
					SendMessage(m_hwnd, WM_SUB_SCOKET, WPARAM(m_Client.at(i).ip), LPARAM(m_Client.at(i).s));
					m_Client.erase( m_Client.begin()+i );
					break;  // 修复：erase 后必须 break，否则可能越界
				}
			}
			closesocket( wParam );
			m_iTotalClients--;
			break;
		}
		delete add;  // 修复：使用 delete 而不是 delete[]，因为是单个对象
		break;
	}
	return 0;
}

unsigned int __stdcall CMyServer::send_msg(PVOID pM)
{
	char* msg = (char*)pM;

	for( unsigned int i = 0; i<m_Client.size();i++ )
		::send(m_Client.at(i).s, msg, strlen(msg), 0);

	return 1;
}