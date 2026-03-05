
// ServerDlg.h : 头文件
//

#pragma once
#include "afxcmn.h"
#include "MyServer.h"
#include "SerialPort.h"
#include <memory>
#include <thread>
#include "SocketClient.h"

struct MyExhibition
{
	string _name;  //展项名称
	string _ip;    //展项ip
	string _mac;   //mac地址
	int    _state; //0:离线 1:在线
	string _projector_ip;//投影机IP
	int    _projector_state;//投影机状态 -1:没有 0:关机 1:开机
};

// CServerDlg 对话框
class CServerDlg : public CDialogEx
{
// 构造
public:
	CServerDlg(CWnd* pParent = NULL);	// 标准构造函数
	~CServerDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SERVER_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_list;
	vector<MyExhibition>	m_Exhibitions;
	CMyServer				m_MyServer;
	CComboBox				m_combox;
	afx_msg void OnPowerOffProjector();
	afx_msg void OnPowerOnProjector();
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);

	static void  OnPowerOnProjectorG(CServerDlg *p);
	static void  OnPowerOffProjectorG(CServerDlg *p);
	static void	 OnControlPower(CServerDlg *p, bool bDo);
	afx_msg void OnPowerOffPC();
	afx_msg void OnAddVoice();
	afx_msg void OnReduceVoice();
	afx_msg void OnMuteVolume();
	afx_msg void StartVolume();
	void ControlPower(UINT8 index, bool bDo, bool all = false);

	std::shared_ptr<CSocketClient> m_pClient;
private:
	std::shared_ptr<SerialPort> m_pSerialPort;
	
	int	m_nLightIndex[12];
	int	m_nWaitTimer;
	
	void ControlPower(UINT8 doUint[16]);
	void ControlLight(UINT8 index, bool bDo, bool all = false);
	static std::string IntoX(std::string cmd, int* len);//字符转十六进制
	char m_strSlectIp[50];
	CString m_strSlectMac;
	void ControlExt(const char* _exhName);
	bool ComptureStart(CString strMac);
	void StringSplit(CString source, CStringArray &  dest, CString  division);
	void OnOpenAll();
	void OnCloseAll();
public:
	afx_msg void OnCbnSelchangeCombo1();
	afx_msg void OnOpenLight();
	afx_msg void OnCloseLight();
	afx_msg void OnBnClickedExOpen();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButton9();
	afx_msg void OnBnClickedButton10();
};
