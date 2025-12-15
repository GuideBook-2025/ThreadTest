#include "pch.h"
#include "CSeqEngine.h"

CSeqEngine::CSeqEngine(HWND hNotifyWnd, std::atomic_bool& stopFlag)
    : m_hWnd(hNotifyWnd), m_stop(stopFlag)
{
}

void CSeqEngine::PostUpdate(SeqState st, long code)
{
    ::PostMessage(m_hWnd, WM_APP_SEQ_UPDATE, (WPARAM)st, (LPARAM)code);
}
void CSeqEngine::PostDone()
{
    ::PostMessage(m_hWnd, WM_APP_SEQ_DONE, 0, 0);
}
void CSeqEngine::PostFail(SeqState st, long code)
{
    ::PostMessage(m_hWnd, WM_APP_SEQ_FAIL, (WPARAM)st, (LPARAM)code);
}

// ====== TODO 자리(현재는 더미) ======
bool CSeqEngine::IssueMove1(const Params& p)
{
    long lHmDir = 1;
    DWORD uHmsig = 4;
    DWORD uZphas = 0;
    double dHClrTim = 2000.0, dHOffset = 0.0;
    AxmHomeSetMethod(0, lHmDir, uHmsig, uZphas, dHClrTim, dHOffset);
    AxmHomeSetVel(0, 2000, 1000, 200, 50, 20000, 5000);
    AxmHomeSetStart(0);

    CString str = "HomeSearch 완료";
    AfxMessageBox(str);
    TRACE(_T("\n\n Home 완료 [1]... \n\n"));

    return true;
}

bool CSeqEngine::IssueMove2(const Params& p)
{
    double dGetActPos;
    double dSetCmdPos;

    AxmMoveStartPos(p.axis, ZPOS, VELOCITY, ACCEL, DECEL);
    IsMotionDone(p);
    AxmStatusGetActPos(p.axis, &dGetActPos);
    dSetCmdPos = dGetActPos;
    AxmStatusSetCmdPos(p.axis, dSetCmdPos);

    CString str = "Position 이동완료";
    AfxMessageBox(str);
    TRACE(_T("\n\n Position 이동완료 [2]... \n\n"));
    return true;
}
bool CSeqEngine::IssueMove3(const Params& p)
{
        
    return true; 
}
bool CSeqEngine::IssueMove4(const Params& p) { return true; }
bool CSeqEngine::IssueMove5(const Params& p) { return true; }
bool CSeqEngine::IsMotionDone(const Params& p)
{
    DWORD uStatus;
    DWORD dwRet;
    long lTorqueAxis = p.axis;
    AxmStatusReadInMotion(lTorqueAxis, &uStatus);
    while (uStatus)
    {

        Sleep(1);
        AxmStatusReadInMotion(lTorqueAxis, &uStatus);
    }

    return true; 
}
// ====================================

UINT CSeqEngine::Run(const Params& p)
{
    SeqState st = SeqState::MOVE1_ISSUE;
    DWORD enter = NowMs();

    while (true)
    {
        if (m_stop.load())
        {
            PostUpdate(SeqState::FAULT, 1); // 1: 사용자 중단
            PostFail(SeqState::FAULT, 1);
            return 0;
        }

        switch (st)
        {
        // [1]
        case SeqState::MOVE1_ISSUE:
            PostUpdate(st);
            if (!IssueMove1(p)) { st = SeqState::FAULT; break; }
            st = SeqState::WAIT1; enter = NowMs();
            break;

        case SeqState::WAIT1:
            if (IsMotionDone(p)) { st = SeqState::MOVE2_ISSUE; enter = NowMs(); }
            else if (TimeoutExpired(enter, p.tmo1)) { st = SeqState::FAULT; PostUpdate(st, 101); }
            break;

        // [2]
        case SeqState::MOVE2_ISSUE:
            PostUpdate(st);
            if (!IssueMove2(p)) { st = SeqState::FAULT; break; }
            st = SeqState::WAIT2; enter = NowMs();
            break;

        case SeqState::WAIT2:
            if (IsMotionDone(p)) { st = SeqState::MOVE3_ISSUE; enter = NowMs(); }
            else if (TimeoutExpired(enter, p.tmo2)) { st = SeqState::FAULT; PostUpdate(st, 102); }
            break;

        // [3]
        case SeqState::MOVE3_ISSUE:
            PostUpdate(st);
            if (!IssueMove3(p)) { st = SeqState::FAULT; break; }
            st = SeqState::WAIT3; enter = NowMs();
            break;

        case SeqState::WAIT3:
            if (IsMotionDone(p)) { st = SeqState::MOVE3_ISSUE; enter = NowMs(); }
            else if (TimeoutExpired(enter, p.tmo2)) { st = SeqState::FAULT; PostUpdate(st, 103); }
            break;

        // [4]
        case SeqState::MOVE4_ISSUE:
            PostUpdate(st);
            if (!IssueMove2(p)) { st = SeqState::FAULT; break; }
            st = SeqState::WAIT4; enter = NowMs();
            break;

        case SeqState::WAIT4:
            if (IsMotionDone(p)) { st = SeqState::MOVE4_ISSUE; enter = NowMs(); }
            else if (TimeoutExpired(enter, p.tmo2)) { st = SeqState::FAULT; PostUpdate(st, 104); }
            break;

        // [5]
        case SeqState::MOVE5_ISSUE:
            PostUpdate(st);
            if (!IssueMove5(p)) { st = SeqState::FAULT; break; }
            st = SeqState::WAIT5; enter = NowMs();
            break;

        case SeqState::WAIT5:
            if (IsMotionDone(p))
            {
                PostUpdate(SeqState::DONE);
                PostDone();
                return 0;
            }


            else if (TimeoutExpired(enter, p.tmo3)) { st = SeqState::FAULT; PostUpdate(st, 105); }
            break;

        // [11]
        case SeqState::FAULT:
        default:
            PostFail(st, 999);
            return 0;
        }

        ::Sleep(p.pollSleepMs);
    }
}
