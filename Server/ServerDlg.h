
// ServerDlg.h : ͷ�ļ�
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
	string _name;  //չ������
	string _ip;    //չ��ip
	string _mac;   //mac��ַ
	int    _state; //0:���� 1:����
	string _projector_ip;//ͶӰ��IP
	int    _projector_state;//ͶӰ��״̬ -1:û�� 0:�ػ� 1:����
};

// CServerDlg �Ի���
class CServerDlg : public CDialogEx
{
// ����
public:
	CServerDlg(CWnd* pParent = NULL);	// ��׼���캯��
	~CServerDlg();

// �Ի�������
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SERVER_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV ֧��


// ʵ��
protected:
	HICON m_hIcon;

	// ���ɵ���Ϣӳ�亯��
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

	// 每天自动重启的时间（可修改）
	static const int RESTART_HOUR = 0;    // 重启小时 (0-23)
	static const int RESTART_MINUTE = 0;  // 重启分钟 (0-59)
	
	void ControlPower(UINT8 doUint[16]);
	void ControlLight(UINT8 index, bool bDo, bool all = false);
	static std::string IntoX(std::string cmd, int* len);//�ַ�תʮ������
	char m_strSlectIp[50];
	CString m_strSlectMac;
	void ControlExt(const char* _exhName);
	bool ComptureStart(CString strMac);
	void StringSplit(CString source, CStringArray &  dest, CString  division);
	void OnOpenAll();
	void OnCloseAll();
	void ScheduleMidnightRestart();
public:
	afx_msg void OnCbnSelchangeCombo1();
	afx_msg void OnOpenLight();
	afx_msg void OnCloseLight();
	afx_msg void OnBnClickedExOpen();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButton9();
	afx_msg void OnBnClickedButton10();
};
