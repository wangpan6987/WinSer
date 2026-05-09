
// ServerDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "Server.h"
#include "ServerDlg.h"
#include "afxdialogex.h"
#include "tinyxml2/tinyxml2.h"
#include <thread>
#include "Global.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CServerDlg 对话框


CServerDlg::CServerDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_SERVER_DIALOG, pParent),
	m_strSlectMac(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);

	DWORD dwCode;
	WSADATA wsaData;

	dwCode = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (dwCode != 0)
	{
		MessageBox( L"Can't find find a usable WinSock DLL");
		return;
	}
	if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2)
	{
		MessageBox(L"Can't find the socket version required.");
		return;
	}
}

// 修复：添加析构函数清理 Winsock 资源
CServerDlg::~CServerDlg()
{
	WSACleanup();  // 清理 Winsock 资源
}

void CServerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Control(pDX, IDC_COMBO1, m_combox);
}

BEGIN_MESSAGE_MAP(CServerDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_PRO_CLOSE, &CServerDlg::OnPowerOffProjector)
	ON_BN_CLICKED(IDC_PRO_OPEN, &CServerDlg::OnPowerOnProjector)
	ON_BN_CLICKED(IDC_EX_COLSE, &CServerDlg::OnPowerOffPC)
	ON_BN_CLICKED(IDC_BTN_VOLA, &CServerDlg::OnAddVoice)
	ON_BN_CLICKED(IDC_BTN_VOLB, &CServerDlg::OnReduceVoice)
	ON_BN_CLICKED(IDC_BTN_MUTE, &CServerDlg::OnMuteVolume)
	ON_BN_CLICKED(IDC_BTN_UNMUTE, &CServerDlg::StartVolume)
	ON_CBN_SELCHANGE(IDC_COMBO1, &CServerDlg::OnCbnSelchangeCombo1)
	ON_BN_CLICKED(IDC_BUTTON11, &CServerDlg::OnOpenLight)
	ON_BN_CLICKED(IDC_BUTTON12, &CServerDlg::OnCloseLight)
	ON_BN_CLICKED(IDC_EX_OPEN, &CServerDlg::OnBnClickedExOpen)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON9, &CServerDlg::OnBnClickedButton9)
	ON_BN_CLICKED(IDC_BUTTON10, &CServerDlg::OnBnClickedButton10)
END_MESSAGE_MAP()


// CServerDlg 消息处理程序

BOOL CServerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	// 执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码
	m_list.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	m_list.InsertColumn(0, _T(""), LVCFMT_CENTER, 1);
	m_list.InsertColumn(1, _T("展项名称"), LVCFMT_CENTER, 150);
	m_list.InsertColumn(2, _T("展项IP"), LVCFMT_CENTER, 150);
	m_list.InsertColumn(3, _T("展项状态"), LVCFMT_CENTER, 150);
	m_list.InsertColumn(4, _T("投影机IP"), LVCFMT_CENTER, 150);
	m_list.InsertColumn(5, _T("投影机状态"), LVCFMT_CENTER, 150);
	m_list.InsertColumn(6, _T("MAC 地址"), LVCFMT_CENTER, 150);
	m_list.ModifyStyle(0, LVS_REPORT);

	GetDlgItem(IDC_PRO_OPEN)->EnableWindow(FALSE);
	GetDlgItem(IDC_PRO_CLOSE)->EnableWindow(FALSE);
	GetDlgItem(IDC_EX_OPEN)->EnableWindow(FALSE);
	GetDlgItem(IDC_EX_COLSE)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_VOLA)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_VOLB)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_MUTE)->EnableWindow(FALSE);
	GetDlgItem(IDC_BTN_UNMUTE)->EnableWindow(FALSE);


	char _config_path[MAX_PATH];
	GetModuleFileNameA(NULL, _config_path, MAX_PATH);
	strrchr(_config_path, '\\')[1] = 0;
	strcat_s(_config_path, "config.xml");

	tinyxml2::XMLDocument doc;
	doc.LoadFile(_config_path);
	tinyxml2::XMLError error = doc.ErrorID();
	if (error == tinyxml2::XML_SUCCESS)
	{
		tinyxml2::XMLElement* root = doc.FirstChildElement();
		for (tinyxml2::XMLElement* elem = root->FirstChildElement(); elem != NULL; elem = elem->NextSiblingElement())
		{
			std::string elemName = elem->Value();
			if (elemName == "exhibition")
			{
				const char * _name = elem->FirstChildElement("name")->GetText();
				const char * _ip = elem->FirstChildElement("ip")->GetText();
				const char * _projector_ip = elem->FirstChildElement("ProjectorIP")->GetText();
				const char * _mac = elem->FirstChildElement("MAC")->GetText();

				MyExhibition e;
				e._name = _name;
				e._ip = _ip;
				e._state = 0;
				if (strcmp(_projector_ip, "null") == 0)
				{
					e._projector_ip = "无";
					e._projector_state = -1;
				}
				else
				{
					e._projector_ip = _projector_ip;
					e._projector_state = -1;
				}
				e._mac = _mac;

				m_Exhibitions.push_back(e);

				USES_CONVERSION;
				m_combox.AddString(A2T(e._name.c_str()));
			}
		}
	}

	for (int i = 0; i < m_Exhibitions.size(); i++)
	{
		m_list.InsertItem(i, L"");

		wchar_t * pWCHAR = NULL;
		DWORD num = MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._name.c_str(), -1, NULL, 0);
		pWCHAR = (wchar_t*)malloc(num * sizeof(wchar_t));
		if (pWCHAR == NULL)
			continue;  // 修复：malloc 失败时跳过此项，而不是继续使用空指针

		memset(pWCHAR, 0, num * sizeof(wchar_t));
		//多字节转换为宽字节
		MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._name.c_str(), -1, pWCHAR, num);
		m_list.SetItemText(i, 1, pWCHAR);
		free(pWCHAR);

		num = MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._ip.c_str(), -1, NULL, 0);
		pWCHAR = (wchar_t*)malloc(num * sizeof(wchar_t));
		if (pWCHAR == NULL)
			continue;  // 修复：malloc 失败时跳过此项

		memset(pWCHAR, 0, num * sizeof(wchar_t));
		MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._ip.c_str(), -1, pWCHAR, num);
		m_list.SetItemText(i, 2, pWCHAR);
		free(pWCHAR);

		m_list.SetItemText(i, 3, _T("离线"));

		num = MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._projector_ip.c_str(), -1, NULL, 0);
		pWCHAR = (wchar_t*)malloc(num * sizeof(wchar_t));
		if (pWCHAR == NULL)
			continue;  // 修复：malloc 失败时跳过此项

		memset(pWCHAR, 0, num * sizeof(wchar_t));
		MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._projector_ip.c_str(), -1, pWCHAR, num);
		m_list.SetItemText(i, 4, pWCHAR);
		free(pWCHAR);

		if (m_Exhibitions[i]._projector_state == -1)
		{
			m_list.SetItemText(i, 5, L"无");
		}
		else if (m_Exhibitions[i]._projector_state == 0)
		{
			m_list.SetItemText(i, 5, L"开机");
		}
		else if (m_Exhibitions[i]._projector_state == 1)
		{
			m_list.SetItemText(i, 5, L"关机");
		}
		USES_CONVERSION;
		m_list.SetItemText(i, 6, A2T(m_Exhibitions[i]._mac.c_str()));
	}

	//串口
	char _config_path1[MAX_PATH];
	GetModuleFileNameA(NULL, _config_path1, MAX_PATH);
	strrchr(_config_path1, '\\')[1] = 0;
	strcat_s(_config_path1, "com.xml");
	tinyxml2::XMLDocument doc1;
	doc1.LoadFile(_config_path1);
	tinyxml2::XMLError error1 = doc1.ErrorID();
	if (error1 == tinyxml2::XML_SUCCESS)
	{
		tinyxml2::XMLElement* root = doc1.FirstChildElement();
		tinyxml2::XMLElement* comIdElem = root->FirstChildElement("comId");
		tinyxml2::XMLElement* BaudrateElem = root->FirstChildElement("Baudrate");

		m_pSerialPort = std::make_shared<SerialPort>(comIdElem->GetText(), atoi(BaudrateElem->GetText()));

		for (int i = 0; i < 12; i++)
		{
			char szT[100];
			sprintf_s(szT, "light%d", i+1);
			tinyxml2::XMLElement* elem = root->FirstChildElement(szT);
			m_nLightIndex[i] = atoi(elem->GetText());
		}

		tinyxml2::XMLElement* netElem = root->FirstChildElement("net");
		const char* _port = netElem->FirstChildElement("port")->GetText();
		const char* _ip = netElem->FirstChildElement("ip")->GetText();

		m_pClient = std::make_shared<CSocketClient>();
		m_pClient->InitSocket(m_hWnd, atoi(_port), _ip);

		m_nWaitTimer = atoi(root->FirstChildElement("time")->GetText());

		int dsafs = 0;
	}
	m_MyServer.InitSocket(m_hWnd, 2345);

	// 精确设置到下一个0点的定时器
	ScheduleMidnightRestart();

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CServerDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CServerDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CServerDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CServerDlg::OnPowerOffProjector()
{
	// TODO: 在此添加控件通知处理程序代码
	for(int i = 0; i < m_Exhibitions.size(); i++)
	{
		if (strcmp(m_Exhibitions[i]._projector_ip.c_str(), "无") != 0)
		{
			int client_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
			if (client_socket != INVALID_SOCKET) {
				// 配置信息   

				struct sockaddr_in sockaddr;
				sockaddr.sin_addr.S_un.S_addr = inet_addr(m_Exhibitions[i]._projector_ip.c_str());
				sockaddr.sin_port = htons(53484);
				sockaddr.sin_family = AF_INET;
				// end

				int ret = connect(client_socket, (struct sockaddr*)&sockaddr, sizeof(sockaddr)); // 连接 socket    
				if (ret != 0) {
					goto Failed;
				}
				char cmd[10];
				cmd[0] = 0x02;
				cmd[1] = 0x0a;
				cmd[2] = 0x53;
				cmd[3] = 0x4f;
				cmd[4] = 0x4e;
				cmd[5] = 0x59;
				cmd[6] = 0x00;
				cmd[7] = 0x17;
				cmd[8] = 0x2f;
				cmd[9] = 0x00;
				::send(client_socket, cmd, 10, 0);

			Failed:
				if (client_socket != INVALID_SOCKET) {
					closesocket(client_socket); //关掉 socket    
				}
			}
		}
	}
}


void CServerDlg::OnPowerOnProjector()
{
	for (int i = 0; i < m_Exhibitions.size(); i++)
	{
		if (strcmp(m_Exhibitions[i]._projector_ip.c_str(), "无") != 0)
		{
			int client_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
			if (client_socket != INVALID_SOCKET) {
				// 配置信息 

				struct sockaddr_in sockaddr;
				sockaddr.sin_addr.S_un.S_addr = inet_addr(m_Exhibitions[i]._projector_ip.c_str());
				sockaddr.sin_port = htons(53484);
				sockaddr.sin_family = AF_INET;
				// end

				int ret = connect(client_socket, (struct sockaddr*)&sockaddr, sizeof(sockaddr)); // 连接 socket  
				if (ret != 0) {
					goto Failed;
				}
				char cmd[10];
				cmd[0] = 0x02;
				cmd[1] = 0x0a;
				cmd[2] = 0x53;
				cmd[3] = 0x4f;
				cmd[4] = 0x4e;
				cmd[5] = 0x59;
				cmd[6] = 0x00;
				cmd[7] = 0x17;
				cmd[8] = 0x2e;
				cmd[9] = 0x00;
				::send(client_socket, cmd, 10, 0);

			Failed:
				if (client_socket != INVALID_SOCKET) {
					closesocket(client_socket); // 关掉 socket  
				}
			}
		}
	}
}


LRESULT CServerDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	// TODO: 在此添加专用代码和/或调用基类

	m_MyServer.DefWindowProc(message, wParam, lParam);
	if (message == WM_ADD_SCOKET)
	{
		char * _ip = (char *)wParam;
		for (int i = 0; i < m_Exhibitions.size(); i++)
		{
			if (strcmp(_ip, m_Exhibitions[i]._ip.c_str()) == 0)
			{
				m_Exhibitions[i]._state = 1;
				m_list.SetItemText(i, 3, _T("在线"));
			}
		}
	}
	else if (message == WM_SUB_SCOKET)
	{
		char * _ip = (char *)wParam;
		for (int i = 0; i < m_Exhibitions.size(); i++)
		{
			if (strcmp(_ip, m_Exhibitions[i]._ip.c_str()) == 0)
			{
				m_Exhibitions[i]._state = 0;
				m_list.SetItemText(i, 3, _T("离线"));
			}
		}
	}
	else if (message == WM_PROJECTOR_POWER_ON)
	{
		std::shared_ptr<std::thread> t = std::make_shared<std::thread>(CServerDlg::OnPowerOnProjectorG, this);
		t->detach();

		//OnPowerOnProjector();
	}
	else if (message == WM_PROJECTOR_POWER_OFF)
	{
		std::shared_ptr<std::thread> t = std::make_shared<std::thread>(CServerDlg::OnPowerOffProjectorG, this);
		t->detach();
		//OnPowerOffProjector();
	}
	else if (message == WM_ADD_EXBIT)
	{
		sendbase *_sendbase = (sendbase*)lParam;

		//char * _name = (char *)wParam;
		//char * _ip = (char *)lParam;
		bool _bhave = false;
		for (int i = 0; i < m_Exhibitions.size(); i++)
		{
			if (strcmp(_sendbase->_name, m_Exhibitions[i]._name.c_str()) == 0)
			{
				_bhave = true;
			}
		}
		if (!_bhave)
		{
			MyExhibition e;
			e._name = _sendbase->_name;
			SOCKET s = (SOCKET)wParam;
			struct sockaddr_in sa;
			int len = sizeof(sa);
			if (!getpeername(s, (struct sockaddr *)&sa, &len)){
				e._ip = inet_ntoa(sa.sin_addr);
			}

			e._state = 0;
			if (!_sendbase->isProjector)
			{
				e._projector_ip = "无";
				e._projector_state = -1;
			}
			else
			{
				e._projector_ip = _sendbase->_projector_ip;
				e._projector_state = -1;
			}
			USES_CONVERSION;
			e._mac = T2A(_sendbase->_mac);
			m_Exhibitions.push_back(e);
			m_combox.AddString(A2T(e._name.c_str()));

			char _config_path[MAX_PATH];
			GetModuleFileNameA(NULL, _config_path, MAX_PATH);
			strrchr(_config_path, '\\')[1] = 0;
			strcat_s(_config_path, "config.xml");

			tinyxml2::XMLDocument doc;
			doc.LoadFile(_config_path);
			tinyxml2::XMLError error = doc.ErrorID();
			if (error == tinyxml2::XML_SUCCESS)
			{
				tinyxml2::XMLElement* pRoot = doc.FirstChildElement();
				doc.InsertEndChild(pRoot);
				tinyxml2::XMLElement * pElement = doc.NewElement("exhibition");
				tinyxml2::XMLElement * pSubElement1 = doc.NewElement("name");
				pSubElement1->SetText(e._name.c_str());
				pElement->InsertFirstChild(pSubElement1);
				tinyxml2::XMLElement * pSubElement2 = doc.NewElement("ip");
				pSubElement2->SetText(e._ip.c_str());
				pElement->InsertEndChild(pSubElement2);
				tinyxml2::XMLElement * pSubElement3 = doc.NewElement("ProjectorIP");
				if (_sendbase->isProjector){
					pSubElement3->SetText(e._projector_ip.c_str());
				}
				else {
					pSubElement3->SetText("null");
				}
				pElement->InsertEndChild(pSubElement3);
				tinyxml2::XMLElement * pSubElement4 = doc.NewElement("MAC");
				USES_CONVERSION;
				pSubElement4->SetText(e._mac.c_str());
				pElement->InsertEndChild(pSubElement4);

				pRoot->InsertEndChild(pElement);

				doc.SaveFile(_config_path);

			}

			int i = m_Exhibitions.size() - 1;
			{
				m_list.InsertItem(i, L"");

				wchar_t * pWCHAR = NULL;
				DWORD num = MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._name.c_str(), -1, NULL, 0);
				pWCHAR = (wchar_t*)malloc(num * sizeof(wchar_t));
				if (pWCHAR == NULL)
					free(pWCHAR);

				memset(pWCHAR, 0, num * sizeof(wchar_t));
				//多字节转换为宽字节  
				MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._name.c_str(), -1, pWCHAR, num);
				m_list.SetItemText(i, 1, pWCHAR);
				free(pWCHAR);

				num = MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._ip.c_str(), -1, NULL, 0);
				pWCHAR = (wchar_t*)malloc(num * sizeof(wchar_t));
				if (pWCHAR == NULL)
					free(pWCHAR);

				memset(pWCHAR, 0, num * sizeof(wchar_t));
				MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._ip.c_str(), -1, pWCHAR, num);
				m_list.SetItemText(i, 2, pWCHAR);
				free(pWCHAR);

				m_list.SetItemText(i, 3, _T("在线"));

				num = MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._projector_ip.c_str(), -1, NULL, 0);
				pWCHAR = (wchar_t*)malloc(num * sizeof(wchar_t));
				if (pWCHAR == NULL)
					free(pWCHAR);

				memset(pWCHAR, 0, num * sizeof(wchar_t));
				MultiByteToWideChar(CP_ACP, 0, m_Exhibitions[i]._projector_ip.c_str(), -1, pWCHAR, num);
				m_list.SetItemText(i, 4, pWCHAR);
				free(pWCHAR);

				m_Exhibitions[i]._state = 1;
				if (m_Exhibitions[i]._projector_state == -1)
				{
					m_list.SetItemText(i, 5, L"无");
				}
				else if (m_Exhibitions[i]._projector_state == 0)
				{
					m_list.SetItemText(i, 5, L"关机");
				}
				else if (m_Exhibitions[i]._projector_state == 1)
				{
					m_list.SetItemText(i, 5, L"开机");
				}
				USES_CONVERSION;
				m_list.SetItemText(i, 6, A2T(m_Exhibitions[i]._mac.c_str()));
			}
		}
	}
	else if (message == WM_OPEN_ALL)
	{
		OnOpenAll();
		SetTimer(3, 12000, nullptr);
	}
	else if (message == WM_CLOSE_ALL)
	{
		OnCloseAll();		
	}
	else if (message == WM_OPENLIGHT_ALL)
	{
		ControlLight(0, true, true);
	}
	else if (message == WM_CLOSELIGHT_ALL)
	{
		ControlLight(0, false, true);
	}
	else if (message == WM_OPENLIGHT_SUB)
	{
		int _index = int(wParam) - 1;
		ControlLight(m_nLightIndex[_index], true);
	}
	else if (message == WM_CLOSELIGHT_SUB)
	{
		int _index = int(wParam) - 1;
		ControlLight(m_nLightIndex[_index], false);
	}
	else if (message == WM_MEDIA_CMD)
	{
		char* cmd = (char*)wParam;

		for (int i = 0; i < m_Exhibitions.size(); i++)
		{
			std::string szTemp = cmd;
			int nPos = szTemp.find(m_Exhibitions[i]._name);
			if (nPos != -1)
			{
				int a = atoi(szTemp.substr(m_Exhibitions[i]._name.length() + 1, 1).c_str());
				if (a == 1)
				{
					USES_CONVERSION;
					ComptureStart(A2T(m_Exhibitions[i]._mac.c_str()));
				}
				for (int j = 0; j < CMyServer::m_Client.size(); j++)
				{
					if (strcmp(m_Exhibitions[i]._ip.c_str(), CMyServer::m_Client[j].ip) == 0)
					{
						if (a == 2)
						{
							char* msg = "pc_power_off";
							::send(CMyServer::m_Client.at(j).s, msg, strlen(msg), 0);
						}
						else if (a == 3)
						{
							char* msg = "play_game";
							::send(CMyServer::m_Client.at(j).s, msg, strlen(msg), 0);
						}
						else if (a == 4)
						{
							char* msg = "pause_game";
							::send(CMyServer::m_Client.at(j).s, msg, strlen(msg), 0);
						}
						else if (a == 5)
						{
							char* msg = "replay_game";
							::send(CMyServer::m_Client.at(j).s, msg, strlen(msg), 0);
						}
						else if (a == 6)
						{
							char* msg = "MuteVolume";
							::send(CMyServer::m_Client.at(j).s, msg, strlen(msg), 0);
						}
						else if (a == 7)
						{
							char* msg = "StartVolume";
							::send(CMyServer::m_Client.at(j).s, msg, strlen(msg), 0);
						}
						else if (a == 8)
						{
							char* msg = "Volume++";
							::send(CMyServer::m_Client.at(j).s, msg, strlen(msg), 0);
						}
						else if (a == 9)
						{
							char* msg = "Volume--";
							::send(CMyServer::m_Client.at(j).s, msg, strlen(msg), 0);
						}
						break;
					}
				}
				break;
			}
		}
	}
	return CDialogEx::DefWindowProc(message, wParam, lParam);
}

void  CServerDlg::OnPowerOnProjectorG(CServerDlg *p)
{
	CServerDlg *pThis = (CServerDlg*)p;
	//p->OnPowerOnProjector();
}

void  CServerDlg::OnPowerOffProjectorG(CServerDlg *p)
{
	CServerDlg *pThis = (CServerDlg*)p;
	//p->OnPowerOffProjector();
}

void CServerDlg::OnPowerOffPC()
{
	char * msg = "pc_power_off";
	for (unsigned int i = 0; i < CMyServer::m_Client.size(); i++)
	{
		if (strcmp(m_strSlectIp, CMyServer::m_Client[i].ip) == 0)
			::send(CMyServer::m_Client.at(i).s, msg, strlen(msg), 0);
	}
}


void CServerDlg::OnAddVoice()
{
	// TODO: 在此添加控件通知处理程序代码
	char * msg = "Volume++";
	for (unsigned int i = 0; i < CMyServer::m_Client.size(); i++)
	{
		if (strcmp(m_strSlectIp, CMyServer::m_Client[i].ip) == 0)
			::send(CMyServer::m_Client.at(i).s, msg, strlen(msg), 0);
	}
}


void CServerDlg::OnReduceVoice()
{
	// TODO: 在此添加控件通知处理程序代码
	char * msg = "Volume--";
	for (unsigned int i = 0; i < CMyServer::m_Client.size(); i++)
	{
		if (strcmp(m_strSlectIp, CMyServer::m_Client[i].ip) == 0)
			::send(CMyServer::m_Client.at(i).s, msg, strlen(msg), 0);
	}
}


void CServerDlg::OnMuteVolume()
{
	// TODO: 在此添加控件通知处理程序代码
	char * msg = "MuteVolume";
	for (unsigned int i = 0; i < CMyServer::m_Client.size(); i++)
	{
		if(strcmp(m_strSlectIp, CMyServer::m_Client[i].ip) == 0)
			::send(CMyServer::m_Client.at(i).s, msg, strlen(msg), 0);
	}
}


void CServerDlg::StartVolume()
{
	// TODO: 在此添加控件通知处理程序代码
	char * msg = "StartVolume";
	for (unsigned int i = 0; i < CMyServer::m_Client.size(); i++)
	{
		if (strcmp(m_strSlectIp, CMyServer::m_Client[i].ip) == 0)
			::send(CMyServer::m_Client.at(i).s, msg, strlen(msg), 0);
	}
}

void CServerDlg::ControlExt(const char* _exhName)
{
	bool isHave = false;
	int _index = 0;
	for (int i = 0; i < m_Exhibitions.size(); i++)
	{
		if (strcmp(_exhName, m_Exhibitions[i]._name.c_str()) == 0)
		{
			_index = i;
			isHave = true;
			break;
		}
	}

	if (!isHave)
		return;

	if (m_Exhibitions[_index]._state == 1)
	{
		GetDlgItem(IDC_EX_OPEN)->EnableWindow(TRUE);
		GetDlgItem(IDC_EX_COLSE)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_VOLA)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_VOLB)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_MUTE)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_UNMUTE)->EnableWindow(TRUE);
	}
	else 
	{
		GetDlgItem(IDC_EX_OPEN)->EnableWindow(TRUE);
		GetDlgItem(IDC_EX_COLSE)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_VOLA)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_VOLB)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_MUTE)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_UNMUTE)->EnableWindow(FALSE);
	}

	strcpy_s(m_strSlectIp, m_Exhibitions[_index]._ip.c_str());
	USES_CONVERSION;
	m_strSlectMac = CString(A2T(m_Exhibitions[_index]._mac.c_str()));
}

void CServerDlg::OnCbnSelchangeCombo1()
{
	int iPos = m_combox.GetCurSel();
	CString strContent;
	m_combox.GetLBText(iPos, strContent); 
	USES_CONVERSION;
	ControlExt(T2A(strContent));
}


void CServerDlg::OnOpenLight()
{
	// TODO: 在此添加控件通知处理程序代码
	ControlLight(0, true, true);
}


void CServerDlg::OnCloseLight()
{
	ControlLight(0, false, true);
}

/* CRC 高位字节值表 */
const UINT8 auchCRCHi[] = {
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
	0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
	0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
	0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
	0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
	0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
	0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40
};

/* CRC低位字节值表*/
const UINT8 auchCRCLo[] = {
	0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06,
	0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD,
	0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
	0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A,
	0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC, 0x14, 0xD4,
	0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
	0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3,
	0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
	0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
	0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29,
	0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED,
	0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
	0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60,
	0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67,
	0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
	0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
	0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E,
	0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
	0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71,
	0x70, 0xB0, 0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92,
	0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
	0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B,
	0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B,
	0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
	0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42,
	0x43, 0x83, 0x41, 0x81, 0x80, 0x40
};


UINT16 crc16(UINT8 *puchMsg, UINT8 usDataLen)
{
	UINT8  uchCRCHi = 0xFF; /* 高CRC字节初始化 */
	UINT8  uchCRCLo = 0xFF; /* 低CRC字节初始化 */
	UINT16 uIndex;          /* CRC循环中的索引 */

	while (usDataLen--)        /* 传输消息缓冲区  */
	{
		uIndex = uchCRCHi^*puchMsg++; /* 计算CRC */
		uchCRCHi = uchCRCLo^auchCRCHi[uIndex];
		uchCRCLo = auchCRCLo[uIndex];
	}
	return (uchCRCHi << 8 | uchCRCLo);
}

//字符串分割函数
std::vector<std::string> split(std::string str, std::string pattern)
{
	std::string::size_type pos;
	std::vector<std::string> result;
	str += pattern;//扩展字符串以方便操作
	int size = str.size();
	for (int i = 0; i < size; i++)
	{
		pos = str.find(pattern, i);
		if (pos < size)
		{
			std::string s = str.substr(i, pos - i);
			result.push_back(s);
			i = pos + pattern.size() - 1;
		}
	}
	return result;
}

std::string CServerDlg::IntoX(std::string cmd, int* len)
{
	std::vector<std::string> arr = split(cmd, " ");
	char temp[MAX_PATH];
	std::string ret = "";
	*len = arr.size();
	for (int i = 0; i < arr.size(); i++)
	{
		int a;
		sscanf_s(arr[i].c_str(), "%x", &a);
		char s = a;
		ret += s;
	}

	return ret;
}
void CServerDlg::OnControlPower(CServerDlg *p, bool bDo)
{
	CServerDlg *pThis = (CServerDlg*)p;
	for (int i = 0; i < 12; i++)
	{
		pThis->ControlPower(i, bDo);
		Sleep(500);
	}
	if (bDo)
	{
		::SetTimer(pThis->m_hWnd, 1, 2000, nullptr);
	}
	else
	{
		//全关 01 0F 00 00 00 12 03 00 00 00  D8 75
		int len = 0;
		std::string ret = IntoX("01 0F 00 00 00 12 03 00 00 00  D8 75", &len);
		pThis->m_pClient->SendMsg(ret.c_str(), len);
	}
}

void CServerDlg::ControlPower(UINT8 index, bool bDo, bool all)
{
	if (all)
	{
		std::shared_ptr<std::thread> t = std::make_shared<std::thread>(CServerDlg::OnControlPower, this, bDo);
		t->detach();
		if (bDo)
		{
			//全开 01 0F 00 00 00 12 03 FF FF FF  E9 F5 			
			//int len = 0;
			//std::string ret = IntoX("01 0F 00 00 00 12 03 FF FF FF  E9 F5", &len);
			//m_pClient->SendMsg(ret.c_str(), len);		
			
		}
		else
		{
			//全关 01 0F 00 00 00 12 03 00 00 00  D8 75
			/*int len = 0;
			std::string ret = IntoX("01 0F 00 00 00 12 03 00 00 00  D8 75", &len);
			m_pClient->SendMsg(ret.c_str(), len);*/
			
		}
	}
	else
	{
		UINT8 sendMsg[8];
		UINT8 puchMsg[6];
		puchMsg[0] = sendMsg[0] = 0x01;
		puchMsg[1] = sendMsg[1] = 0x05;
		puchMsg[2] = sendMsg[2] = 0x00;
		if (index < 8)
			puchMsg[3] = sendMsg[3] = index;
		else
			puchMsg[3] = sendMsg[3] = index + 2;
		if (bDo)
			puchMsg[4] = sendMsg[4] = 0xff;
		else
			puchMsg[4] = sendMsg[4] = 0x00;
		puchMsg[5] = sendMsg[5] = 0x00;

		UINT16 ret = crc16(puchMsg, 6);
		UINT8 h = ret >> 8;
		UINT8 l = ret;
		sendMsg[6] = h;
		sendMsg[7] = l;

		m_pClient->SendMsg((char*)sendMsg, 8);
	}
}

void CServerDlg::ControlPower(UINT8 doUint[16])
{
	if (m_pSerialPort->isConnected())
	{
		UINT8 Sendmsg[12];
		UINT8 puchMsg[10];
		puchMsg[0] = Sendmsg[0] = 0x01;
		puchMsg[1] = Sendmsg[1] = 0x0F;
		puchMsg[2] = Sendmsg[2] = 0x00;
		puchMsg[3] = Sendmsg[3] = 0x00;
		puchMsg[4] = Sendmsg[4] = 0x00;
		puchMsg[5] = Sendmsg[5] = 0x12;
		puchMsg[6] = Sendmsg[6] = 0x03;

		UINT8 aa = doUint[7] << 7| doUint[6] << 6 | doUint[5] << 5 | doUint[4] << 4 | doUint[3] << 3 | doUint[2] << 2 | doUint[1] << 1 | doUint[0];
		puchMsg[7] = Sendmsg[7] = aa;

		UINT8 bb = doUint[13] << 7 | doUint[12] << 6 | doUint[11] << 5 | doUint[10] << 4 | doUint[9] << 3 | doUint[8] << 2 | 0 << 1 | 0;
		puchMsg[8] = Sendmsg[8] = bb;

		UINT8 cc = doUint[15] << 1 | doUint[14];
		puchMsg[9] = Sendmsg[9] = cc;

		UINT16 ret = crc16(puchMsg, 10);
		UINT8 h = ret >> 8;
		UINT8 l = ret;
		Sendmsg[10] = h;
		Sendmsg[11] = l;

		m_pClient->SendMsg((char*)Sendmsg, 12);
	}
}

void CServerDlg::OnBnClickedExOpen()
{
	ComptureStart(m_strSlectMac);
}

bool CServerDlg::ComptureStart(CString strMac)
{
	strMac.MakeUpper();
	SOCKET socketclient = socket(AF_INET, SOCK_DGRAM, 0);

	SOCKADDR_IN AddrSrv;
	AddrSrv.sin_family = AF_INET;

	BOOL bBroadcast = TRUE;

	const char* szTemp = nullptr;
	AddrSrv.sin_port = htons(9090);
	setsockopt(socketclient, SOL_SOCKET, SO_BROADCAST, (const char*)&bBroadcast, sizeof(BOOL));
	AddrSrv.sin_addr.s_addr = htonl(INADDR_BROADCAST);

	CStringArray ar;
	StringSplit(strMac + _T("-"), ar, _T("-"));
	LPBYTE mac = new BYTE[6];
	for (int i = 0; i < 6; i++)
	{
		int nValue = 0;
		swscanf_s(ar[i], _T("%x"), &nValue);
		mac[i] = nValue;
	}

	int nSendSize = 17 * 6;
	LPBYTE buf = new BYTE[nSendSize];
	for (int i = 0; i < 6; i++)
		buf[i] = 0xff;
	
	for (int i = 1; i <= 16; i++)
		for (int j = 0; j < 6; j++)
			buf[i * 6 + j] = mac[j];
	delete[] mac;  // 修复：使用 delete[] 释放数组

	int nReturn = sendto(socketclient, (char*)buf, nSendSize, 0, (SOCKADDR*)&AddrSrv, sizeof(SOCKADDR));
	delete[] buf;  // 修复：使用 delete[] 释放数组
	return nReturn == nSendSize;
}

void CServerDlg::StringSplit(CString source, CStringArray &  dest, CString  division)
{
	dest.RemoveAll();
	for (int i = 0;i < source.GetLength();i++)
	{
		if (source.GetAt(i) == division)
		{
			dest.Add(source.Left(i));          // 去掉右边   
			for (int j = 0;j  < (dest.GetSize() - 1);j++)
			{
				dest[dest.GetSize() - 1] = dest[dest.GetSize() - 1].Right(dest[dest.GetSize() - 1].GetLength() - dest[j].GetLength() - 1);   // 去掉左边  
			}
		}
	}
}

void CServerDlg::OnOpenAll()
{
	if (!CGlobal::bControl)
		return;
	ControlPower(0, true, true);
	ControlLight(0, true, true);
	
}

void CServerDlg::OnCloseAll()
{
	if (!CGlobal::bControl)
		return;

	CGlobal::bControl = false;

	GetDlgItem(IDC_BUTTON9)->EnableWindow(FALSE);
	GetDlgItem(IDC_BUTTON10)->EnableWindow(FALSE);

	for each (auto a in m_Exhibitions)
	{
		for (int i = 0; i < CMyServer::m_Client.size(); i++)
		{
			if (strcmp(a._ip.c_str(), CMyServer::m_Client[i].ip) == 0)
			{
				char* msg = "pc_power_off";
				::send(CMyServer::m_Client.at(i).s, msg, strlen(msg), 0);
			}
		}
	}

	
	SetTimer(2, m_nWaitTimer * 1000, nullptr);
}

void CServerDlg::ScheduleMidnightRestart()
{
	// 计算距离下一个重启时间点的毫秒数
	SYSTEMTIME st;
	GetLocalTime(&st);

	// 今天已过去的秒数
	DWORD dwElapsedSec = (DWORD)st.wHour * 3600 + st.wMinute * 60 + st.wSecond;
	// 目标重启时间的秒数
	DWORD dwTargetSec = (DWORD)RESTART_HOUR * 3600 + RESTART_MINUTE * 60;

	DWORD dwUntilRestart;
	if (dwElapsedSec < dwTargetSec)
	{
		// 今天还没到重启时间，计算到今天重启时间的毫秒数
		dwUntilRestart = (dwTargetSec - dwElapsedSec) * 1000 - st.wMilliseconds;
	}
	else
	{
		// 今天已过重启时间，计算到明天重启时间的毫秒数
		const DWORD dwDayMs = 24 * 3600 * 1000;
		dwUntilRestart = dwDayMs - (dwElapsedSec - dwTargetSec) * 1000 - st.wMilliseconds;
	}

	// 至少等1秒，防止刚好在重启时间启动时立即再次触发
	if (dwUntilRestart < 1000)
		dwUntilRestart += 24 * 3600 * 1000;

	SetTimer(4, dwUntilRestart, nullptr);
}

void CServerDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (nIDEvent == 1)
	{
		KillTimer(nIDEvent);
		for each (auto a in m_Exhibitions)
		{
			USES_CONVERSION;
			ComptureStart(A2T(a._mac.c_str()));
		}
	}
	else if (nIDEvent == 2)
	{
		KillTimer(nIDEvent);
		ControlPower(0, false, true);
		ControlLight(0, false, true);
		CGlobal::bControl = true;
		GetDlgItem(IDC_BUTTON9)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON10)->EnableWindow(TRUE);
	}
	else if (nIDEvent == 3)
	{
		KillTimer(nIDEvent);
		OnOpenAll();
	}
	else if (nIDEvent == 4)
	{
		// 到达重启时间，延迟启动新实例
		TCHAR szPath[MAX_PATH];
		GetModuleFileName(NULL, szPath, MAX_PATH);

		// 构造延迟启动命令：等待10秒后启动新实例
		TCHAR szCmd[MAX_PATH * 2];
		_stprintf_s(szCmd, _T("/c timeout /t 10 /nobreak >nul && start \"\" \"%s\""), szPath);

		// 启动延迟命令（隐藏窗口）
		ShellExecute(NULL, _T("open"), _T("cmd.exe"), szCmd, NULL, SW_HIDE);

		// 关闭所有定时器，确保资源清理
		KillTimer(1);
		KillTimer(2);
		KillTimer(3);
		KillTimer(4);

		// 发送关闭消息
		PostMessage(WM_CLOSE);
	}
	CDialogEx::OnTimer(nIDEvent);
}


void CServerDlg::OnBnClickedButton9()
{
	OnOpenAll();
	SetTimer(3, 12000, nullptr);
}


void CServerDlg::OnBnClickedButton10()
{
	OnCloseAll();
}

void CServerDlg::ControlLight(UINT8 index, bool bDo, bool all /* = false */)
{
	if (m_pSerialPort->isConnected())
	{
		if (all)
		{
			UINT8 sendMsg[8];
			UINT8 puchMsg[6];
			puchMsg[0] = sendMsg[0] = 0x03;
			puchMsg[1] = sendMsg[1] = 0x06;
			puchMsg[2] = sendMsg[2] = 0x00;
			if (!bDo)
				puchMsg[3] = sendMsg[3] = 0x01;
			else
				puchMsg[3] = sendMsg[3] = 0x02;
			puchMsg[4] = sendMsg[4] = 0x00;
			if (!bDo)
				puchMsg[5] = sendMsg[5] = 0x00;
			else
				puchMsg[5] = sendMsg[5] = 0x01;
			UINT16 ret = crc16(puchMsg, 6);
			UINT8 h = ret >> 8;
			UINT8 l = ret;
			sendMsg[6] = h;
			sendMsg[7] = l;

			m_pSerialPort->writeSerialPort((char*)sendMsg, 8);
		}
		else
		{
			UINT8 sendMsg[8];
			UINT8 puchMsg[6];
			puchMsg[0] = sendMsg[0] = 0x03;
			puchMsg[1] = sendMsg[1] = 0x06;
			puchMsg[2] = sendMsg[2] = 0x00;
			puchMsg[3] = sendMsg[3] = index + 3;
			puchMsg[4] = sendMsg[4] = 0x00;
			if (!bDo)
				puchMsg[5] = sendMsg[5] = 0x00;
			else
				puchMsg[5] = sendMsg[5] = 0x01;

			UINT16 ret = crc16(puchMsg, 6);
			UINT8 h = ret >> 8;
			UINT8 l = ret;
			sendMsg[6] = h;
			sendMsg[7] = l;

			m_pSerialPort->writeSerialPort((char*)sendMsg, 8);
		}
	}
}