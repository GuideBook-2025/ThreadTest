
// ThreadTestDlg.h: 헤더 파일
//

#pragma once
#include <atomic>
// UI에 전달할 최소 정보(단계, 코드, 부가값 등)
// wParam: SeqState
// lParam: 부가코드(에러코드/진행률/축번호 등)로 사용

// CThreadTestDlg 대화 상자
class CThreadTestDlg : public CDialogEx
{
// 생성입니다.
public:
	CThreadTestDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_THREADTEST_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;
protected:
	UINT_PTR m_uTimer10ms = 0;   // 타이머 ID
	DWORD    m_uiTickCnt = 0;   // UI 타이머 카운터

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	BOOL InitLibrary();
	// === UI 메시지 핸들러 ===
	afx_msg LRESULT OnSeqUpdate(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSeqDone(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSeqFail(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

private:
	// === 스레드 제어 ===
	CWinThread* m_pWorker = nullptr;
	std::atomic_bool     m_stopRequested{ false };
	std::atomic_bool     m_running{ false };

	// === 워커 진입점 ===
	static UINT AFX_CDECL WorkerEntry(LPVOID pParam);
	UINT WorkerLoop(); // 실제 루프

public:
	afx_msg void OnBnClickedBtnStart();
	afx_msg void OnBnClickedBtnStop();


	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedBtnHomeStart();
};
