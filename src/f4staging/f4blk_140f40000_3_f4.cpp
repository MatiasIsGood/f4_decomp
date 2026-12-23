// src/f4staging/f4blk_140f40000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f43620
namespace f4m_140f43620 {
// src: PC_PDB_2019 (BSFixedString constructors, operator=, destructor)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

extern unsigned int DAT_1458d4178;   // the first-use flags of the empty string below
extern BSFixedString DAT_1458d4170;  // "empty"; src: PC_PDB_2019 data names
extern const char DAT_142c4bb83[];   // ""
void __cdecl FUN_142b57d10();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

extern unsigned int DAT_145ad42d8;   // the first-use flags of the name below
extern BSFixedString DAT_145ad42d0;  // ForceReleaseStr ("ForceRelease"); src: PC_PDB_2019 data names
extern const char DAT_142d490b0[];   // "ForceRelease"
void __cdecl FUN_142be5920();        // destroys it at exit

// src: modding community (InputEvent, IDEvent, ButtonEvent layouts)
class InputEvent
{
public:
    InputEvent() : eDevice(-1), iDeviceID(0), eEventType(7), pNext(0), uiTimeCode(-1), eHandled(0) {}
    virtual ~InputEvent() {}

    int eDevice;              // 0x08
    int iDeviceID;            // 0x0c
    int eEventType;           // 0x10
    InputEvent* pNext;        // 0x18
    int uiTimeCode;           // 0x20
    int eHandled;             // 0x24
};

class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(QEmptyString()) {}

    BSFixedString strUserEvent;   // 0x28
};

class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : uiIDCode(-1), bDisabled(false), fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = 0; }

    int uiIDCode;             // 0x30
    bool bDisabled;           // 0x34
    float fValue;             // 0x38
    float fHeldDownSecs;      // 0x3c
};

// src: PC_PDB_2019 (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock DAT_145ad4280;   // guards the held-state handler list

// src: PC_PDB_2019 (PlayerInputHandler, HeldStateHandler); slot 8 takes a button event and slot 11 sets the held state (names assumed)
class PlayerInputHandler
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void OnButtonEvent(const ButtonEvent* apEvent);
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void UpdateHeldStateActive(bool abActive);

    char cHandlerData08[0x18];
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    bool bUnknown20;
    bool bHeldStateActive;   // 0x21
};

// The engine's dynamic array over the shared allocator and base.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T* iterator;
    iterator begin() { return size == 0 ? 0 : static_cast<T*>(Allocator::data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(Allocator::data) + size; }
};

// src: PC_PDB_2019 (PlayerControls layout)
class PlayerControls
{
public:
    void ForceReleaseHeldStateHandlers();

    char cControlsData[0x90];
    BSTArray<PlayerInputHandler*> HandlersA;          // 0x90
    BSTArray<HeldStateHandler*> HeldStateHandlersA;   // 0xa8
};

// Releases every held-state handler that is still held.
// src: PC_PDB_2019 0x140f43620
void PlayerControls::ForceReleaseHeldStateHandlers()
{
    ButtonEvent kEvent;
    if (!(DAT_145ad42d8 & 1))
    {
        DAT_145ad42d8 |= 1;
        new (&DAT_145ad42d0) BSFixedString(DAT_142d490b0);
        atexit(FUN_142be5920);
    }
    kEvent.strUserEvent = DAT_145ad42d0;
    BSAutoReadLock kLock(&DAT_145ad4280);
    for (BSTArray<HeldStateHandler*>::iterator it = HeldStateHandlersA.begin(), itEnd = HeldStateHandlersA.end(); it != itEnd; ++it)
    {
        HeldStateHandler* pHandler = *it;
        if (pHandler->bHeldStateActive)
        {
            pHandler->OnButtonEvent(&kEvent);
            kEvent.eHandled = 1;
            pHandler->UpdateHeldStateActive(false);
            pHandler->bHeldStateActive = false;
        }
    }
}
}   // namespace f4m_140f43620

// @f4 0x140f43d60
namespace f4m_140f43d60 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        FUN_1400244d0(lock, 0);
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct HandleList {
    void FUN_140f43d60(const uint32_t* handle);

    uint8_t unk00[0x1c0];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t unk1d4;
    BSSpinLock lock;
};

// Removes handle from the list under the lock.
void HandleList::FUN_140f43d60(const uint32_t* handle) {
    BSAutoLock locker(&lock);
    int32_t found = -1;
    uint32_t count = base.size;
    for (uint32_t i = 0; i < count; ++i) {
        if (found != -1) {
            break;
        }
        if (static_cast<uint32_t*>(allocator.data)[i] == *handle) {
            found = i;
        }
    }
    if (found != -1) {
        if (count == 1) {
            if (allocator.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(allocator.data, found, found + 1, count - found - 1, sizeof(uint32_t));
            --base.size;
        }
    }
}
}   // namespace f4m_140f43d60
