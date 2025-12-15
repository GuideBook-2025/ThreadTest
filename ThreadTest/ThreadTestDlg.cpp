


#include "pch.h"
#include "framework.h"
#include "ThreadTest.h"
#include "ThreadTestDlg.h"
#include "afxdialogex.h"
#include "CSeqEngine.h"
// ThreadTestDlg.cpp: 구현 파일
//
// ++ =======================================================================
// >> AXL(AjineXtek Library) 관련 Header파일 포함시킵니다.
// ※ [CAUTION] 예제를 복사하여 다른 위치에서 실행시 참조경로 변경이 필요합니다.
// --------------------------------------------------------------------------
#include <C:\Program Files (x86)\EzSoftware UC\AXL(Library)\C, C++\AXL.h>
#include <C:\Program Files (x86)\EzSoftware UC\AXL(Library)\C, C++\AXM.h>
#include <C:\Program Files (x86)\EzSoftware UC\AXL(Library)\C, C++\AXDev.h>
#include <C:\Program Files (x86)\EzSoftware UC\AXL(Library)\C, C++\AXHS.h>
#include <C:\Program Files (x86)\EzSoftware UC\AXL(Library)\C, C++\AXHD.h>

// ++ =======================================================================
// >> AXL(AjineXtek Library) 관련 Library파일을 Link시킵니다.
// ※ [CAUTION] 예제를 복사하여 다른 위치에서 실행시 참조경로 변경이 필요합니다.
// --------------------------------------------------------------------------
#ifdef  _M_X64 
#pragma comment(lib, "C:/Program Files (x86)/EzSoftware UC/AXL(Library)/Library/64Bit/AXL.lib")
#else
#pragma comment(lib, "C:/Program Files (x86)/EzSoftware UC/AXL(Library)/Library/32Bit/AXL.lib")
#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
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


// CThreadTestDlg 대화 상자



CThreadTestDlg::CThreadTestDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_THREADTEST_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CThreadTestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CThreadTestDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_START, &CThreadTestDlg::OnBnClickedBtnStart)
	ON_BN_CLICKED(IDC_BTN_STOP, &CThreadTestDlg::OnBnClickedBtnStop)

	ON_MESSAGE(WM_APP_SEQ_UPDATE, &CThreadTestDlg::OnSeqUpdate)
	ON_MESSAGE(WM_APP_SEQ_DONE, &CThreadTestDlg::OnSeqDone)
	ON_MESSAGE(WM_APP_SEQ_FAIL, &CThreadTestDlg::OnSeqFail)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_HOME_START, &CThreadTestDlg::OnBnClickedBtnHomeStart)
END_MESSAGE_MAP()


// CThreadTestDlg 메시지 처리기

BOOL CThreadTestDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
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

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.
	AxlOpen(7);
	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	m_uTimer10ms = SetTimer(1, 10, nullptr);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CThreadTestDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CThreadTestDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CThreadTestDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CThreadTestDlg::OnBnClickedBtnStart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_running.load())
		return; // 재진입 방지

	m_stopRequested.store(false);		//이전 실행에서 Stop 버튼을 눌러 true로 남아 있을 수 있는 값을 초기화
	m_running.store(true);				//중복 실행 방지 (Start 버튼 연타 방어), UI상태 표시, 종료 시점 판단의 기준 플래그

	// MFC 권장 워커 생성
	m_pWorker = AfxBeginThread(&CThreadTestDlg::WorkerEntry, this, THREAD_PRIORITY_NORMAL, 0, 0, nullptr);
	if (!m_pWorker)
	{
		m_running.store(false);
		// UI에 실패 처리(간단히)
		PostMessage(WM_APP_SEQ_FAIL, 0, -1);
		return;
	}
}

void CThreadTestDlg::OnBnClickedBtnStop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_stopRequested.store(true);
}


// ============================================================================
// 워커 스레드 진입 함수
//  - AfxBeginThread / _beginthreadex 등에서 호출되는 실제 스레드 엔트리
//  - 정적 함수 형태를 요구하므로, pParam을 통해 this 포인터를 전달받음
// ============================================================================
UINT AFX_CDECL CThreadTestDlg::WorkerEntry(LPVOID pParam)
{
	auto* pDlg = reinterpret_cast<CThreadTestDlg*>(pParam);
	return pDlg->WorkerLoop();
}



// ============================================================================
// 현재 시각(ms) 획득 유틸 함수
//  - GetTickCount()를 래핑하여 가독성과 교체 가능성 확보
// ============================================================================

UINT CThreadTestDlg::WorkerLoop()
{
	CSeqEngine engine(this->GetSafeHwnd(), m_stopRequested);

	CSeqEngine::Params p;
	p.axis = 0;

	const UINT ret = engine.Run(p);

	m_running.store(false);
	return ret;
}



LRESULT CThreadTestDlg::OnSeqUpdate(WPARAM wParam, LPARAM lParam)
{
    const SeqState st = (SeqState)wParam;
    const long code = (long)lParam;

    // TODO: 예) 상태 표시 라벨 갱신, 로그 추가 등
    // SetDlgItemText(IDC_STATIC_STATUS, ...);

    return 0;
}

LRESULT CThreadTestDlg::OnSeqDone(WPARAM, LPARAM)
{
    // TODO: UI에서 "완료" 처리(버튼 enable/disable, 로그 등)
    return 0;
}

LRESULT CThreadTestDlg::OnSeqFail(WPARAM wParam, LPARAM lParam)
{
    const SeqState st = (SeqState)wParam;
    const long code = (long)lParam;

    // TODO: UI에서 "실패/중단" 처리
    return 0;
}

void CThreadTestDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == m_uTimer10ms)
	{
		++m_uiTickCnt;

		// 표시 문자열 생성
		CString str;
		str.Format(_T("%lu (10ms)"), m_uiTickCnt);

		// Edit Control에 실시간 표시
		SetDlgItemText(IDC_EDIT_TICK, str);
	}
	

	CDialogEx::OnTimer(nIDEvent);
}


void CThreadTestDlg::OnBnClickedBtnHomeStart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	

}
