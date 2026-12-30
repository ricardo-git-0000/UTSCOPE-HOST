#ifndef PC_STARTUP_GATE_H
#define PC_STARTUP_GATE_H
#include <windows.h>

/* No TCP lock is held while a worker prepares. Interlocked operations publish
 * readiness and gate transitions across the UI/acquisition/scan threads. */
class PCStartupGate {
    volatile LONG state_; /* 0 run, 1 prepare, 2 commit, 3 failed, 4 stop, 5 idle */
    volatile LONG owner_;
    CRITICAL_SECTION lifecycle_;
public:
    PCStartupGate() : state_(5), owner_(0) { InitializeCriticalSection(&lifecycle_); }
    ~PCStartupGate() { DeleteCriticalSection(&lifecycle_); }
    bool Begin() {
        if (!TryEnterCriticalSection(&lifecycle_)) return false;
        LONG old=InterlockedCompareExchange(&state_,0,0);
        if (old!=0 && old!=3 && old!=5) { LeaveCriticalSection(&lifecycle_); return false; }
        InterlockedExchange(&state_,1);
        InterlockedExchange(&owner_,(LONG)GetCurrentThreadId());
        return true;
    }
    bool WorkersHeld() {
        LONG state=InterlockedCompareExchange(&state_,0,0);
        return state!=0 && state!=5;
    }
    bool HoldTriggers() {
        LONG state=InterlockedCompareExchange(&state_,0,0);
        return state!=0 && !(state==2 && (DWORD)InterlockedCompareExchange(&owner_,0,0)==GetCurrentThreadId());
    }
    bool Commit() {
        return (DWORD)InterlockedCompareExchange(&owner_,0,0)==GetCurrentThreadId() &&
               InterlockedCompareExchange(&state_,2,1)==1;
    }
    bool Release() {
        if (InterlockedCompareExchange(&state_,0,2)!=2) return false;
        InterlockedExchange(&owner_,0);
        LeaveCriticalSection(&lifecycle_);
        return true;
    }
    void Fail() { InterlockedExchange(&state_,3); }
    void EndFailure() { InterlockedExchange(&owner_,0); LeaveCriticalSection(&lifecycle_); }
    bool BeginStop() {
        if (!TryEnterCriticalSection(&lifecycle_)) {
            LONG state=InterlockedCompareExchange(&state_,0,0);
            if (state==1 || state==2) InterlockedCompareExchange(&state_,3,state);
            return false;
        }
        LONG state=InterlockedCompareExchange(&state_,0,0);
        if (state!=0 && state!=3 && state!=5) {
            if (state==1 || state==2) InterlockedExchange(&state_,3);
            LeaveCriticalSection(&lifecycle_);
            return false;
        }
        InterlockedExchange(&owner_,(LONG)GetCurrentThreadId());
        InterlockedExchange(&state_,4);
        return true;
    }
    void EndStop(bool success) {
        InterlockedExchange(&state_,success ? 5 : 3);
        InterlockedExchange(&owner_,0);
        LeaveCriticalSection(&lifecycle_);
    }
};
#endif
