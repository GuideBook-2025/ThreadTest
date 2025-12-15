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

#define ZPOS        -1000
#define VELOCITY    200
#define ACCEL       200
#define DECEL       200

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

// ++====================================================================
// >> RunCompressionTest();
//	  0. 초기 위치 이동 ( Home ) 
//	  1. Z - 위치이동 (ActPos기준 시퀀스)
//			a) Stop 
//			b) ReadGetActPos
//			c) SetCmdPos( 현재위치 ) 
//			d) 위치구동
//			e) InMotion
    // 세팅은 버튼으로 진행<<< 이때 Lock이 걸리든 뭐든 진행 해야함

//	  3. 토크(정방향)구동
//			a) TorqueStart 정방향
//			b) TorqueStop 토크가 몇이상일때 3초간 유지
//				(-Limit 이 해당 토크보다 커야함)
//				(
//    4. 토크(역방향)구동
//			a) TorqueStart 역방향
//			b) rpm에 따른 위치값 도출하여 정지
//	  5. 위치구동
//			Z - 위치구동 시퀀스를 적용하여 7천까지 도착
// ======================================================================