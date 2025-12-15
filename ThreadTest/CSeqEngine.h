#pragma once
#include <Windows.h>
#include <atomic>
#include <C:\Program Files (x86)\EzSoftware UC\AXL(Library)\C, C++\AXM.h>
// ++ =======================================================================
// >> AXL(AjineXtek Library) 관련 Library파일을 Link시킵니다.
// ※ [CAUTION] 예제를 복사하여 다른 위치에서 실행시 참조경로 변경이 필요합니다.
// --------------------------------------------------------------------------
#ifdef  _M_X64 
#pragma comment(lib, "C:/Program Files (x86)/EzSoftware UC/AXL(Library)/Library/64Bit/AXL.lib")
#else
#pragma comment(lib, "C:/Program Files (x86)/EzSoftware UC/AXL(Library)/Library/32Bit/AXL.lib")
#endif
// 기존에 쓰시던 것 그대로 사용
constexpr UINT WM_APP_SEQ_UPDATE = WM_APP + 1;
constexpr UINT WM_APP_SEQ_DONE = WM_APP + 2;
constexpr UINT WM_APP_SEQ_FAIL = WM_APP + 3;

enum class SeqState : int
{
    MOVE1_ISSUE, WAIT1,
    MOVE2_ISSUE, WAIT2,
    MOVE3_ISSUE, WAIT3,
    MOVE4_ISSUE, WAIT4,
    MOVE5_ISSUE, WAIT5,
    DONE, FAULT
};

class CSeqEngine
{
public:
    struct Params
    {
        int axis = 0;
        DWORD tmo1 = 10'000;
        DWORD tmo2 = 10'000;
        DWORD tmo3 = 10'000;
        DWORD tmo4 = 10'000;
        DWORD tmo5 = 10'000;
        DWORD pollSleepMs = 10;
    };

public:
    CSeqEngine(HWND hNotifyWnd, std::atomic_bool& stopFlag);

    UINT Run(const Params& p);

private:
    void PostUpdate(SeqState st, long code = 0);
    void PostDone();
    void PostFail(SeqState st, long code);

    static DWORD NowMs() { return ::GetTickCount(); }
    static bool TimeoutExpired(DWORD enter, DWORD limit) { return (NowMs() - enter) > limit; }

    // TODO: 실제 장비 API로 교체할 자리
    bool IssueMove1(const Params& p);
    bool IssueMove2(const Params& p);
    bool IssueMove3(const Params& p);
    bool IssueMove4(const Params& p);
    bool IssueMove5(const Params& p);
    bool IsMotionDone(const Params& p);

private:
    HWND              m_hWnd = nullptr;
    std::atomic_bool& m_stop;
};
