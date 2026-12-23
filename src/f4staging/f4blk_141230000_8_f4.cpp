// src/f4staging/f4blk_141230000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1412380b0
namespace f4m_1412380b0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1411dad90(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_1412380b0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412380b0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412380b0_SmartPtr1 {
    _1412380b0_RefObj* ptr;

    _1412380b0_SmartPtr1(const _1412380b0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412380b0_SmartPtr1() {
        _1412380b0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412380b0_RefObj2 {
    volatile long refCount;
};

struct _1412380b0_SmartPtr2 {
    _1412380b0_RefObj2* ptr;

    _1412380b0_SmartPtr2() : ptr(NULL) {}

    ~_1412380b0_SmartPtr2() {
        _1412380b0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_1412380b0(), p, false);
        }
    }
};

typedef void (*_1412380b0_WritePtr1Fn)(void* self, const _1412380b0_SmartPtr1& ptr);
typedef void (*_1412380b0_WritePtr2Fn)(void* self, _1412380b0_SmartPtr2* ptr);

struct _1412380b0_SaveStream {
    void** vftable;
    void* inner;

    _1412380b0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_1412380b0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _1412380b0_SmartPtr1& p) { ((_1412380b0_WritePtr1Fn)vftable[12])(this, _1412380b0_SmartPtr1(p)); }
    void WritePtr2(_1412380b0_SmartPtr2* p) { ((_1412380b0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_1412380b0 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _1412380b0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_1412380b0::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _1412380b0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _1412380b0_SaveStream s2(stream);
        _1412380b0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_1412380b0

// @f4 0x1412381d0
namespace f4m_1412381d0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1411dad90(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411ddaf0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_1412381d0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412381d0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412381d0_SmartPtr1 {
    _1412381d0_RefObj* ptr;

    _1412381d0_SmartPtr1(const _1412381d0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412381d0_SmartPtr1() {
        _1412381d0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412381d0_RefObj2 {
    volatile long refCount;
};

struct _1412381d0_SmartPtr2 {
    _1412381d0_RefObj2* ptr;

    _1412381d0_SmartPtr2() : ptr(NULL) {}

    ~_1412381d0_SmartPtr2() {
        _1412381d0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_1412381d0(), p, false);
        }
    }
};

typedef void (*_1412381d0_WritePtr1Fn)(void* self, const _1412381d0_SmartPtr1& ptr);
typedef void (*_1412381d0_WritePtr2Fn)(void* self, _1412381d0_SmartPtr2* ptr);

struct _1412381d0_SaveStream {
    void** vftable;
    void* inner;

    _1412381d0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_1412381d0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _1412381d0_SmartPtr1& p) { ((_1412381d0_WritePtr1Fn)vftable[12])(this, _1412381d0_SmartPtr1(p)); }
    void WritePtr2(_1412381d0_SmartPtr2* p) { ((_1412381d0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_1412381d0 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x30];
    _1412381d0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_1412381d0::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _1412381d0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411ddaf0(&subObj, stream);
    if (state == 8) {
        _1412381d0_SaveStream s2(stream);
        _1412381d0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_1412381d0

// @f4 0x1412382f0
namespace f4m_1412382f0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1411dad90(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_1412382f0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412382f0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412382f0_SmartPtr1 {
    _1412382f0_RefObj* ptr;

    _1412382f0_SmartPtr1(const _1412382f0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412382f0_SmartPtr1() {
        _1412382f0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412382f0_RefObj2 {
    volatile long refCount;
};

struct _1412382f0_SmartPtr2 {
    _1412382f0_RefObj2* ptr;

    _1412382f0_SmartPtr2() : ptr(NULL) {}

    ~_1412382f0_SmartPtr2() {
        _1412382f0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_1412382f0(), p, false);
        }
    }
};

typedef void (*_1412382f0_WritePtr1Fn)(void* self, const _1412382f0_SmartPtr1& ptr);
typedef void (*_1412382f0_WritePtr2Fn)(void* self, _1412382f0_SmartPtr2* ptr);

struct _1412382f0_SaveStream {
    void** vftable;
    void* inner;

    _1412382f0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_1412382f0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _1412382f0_SmartPtr1& p) { ((_1412382f0_WritePtr1Fn)vftable[12])(this, _1412382f0_SmartPtr1(p)); }
    void WritePtr2(_1412382f0_SmartPtr2* p) { ((_1412382f0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_1412382f0 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _1412382f0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_1412382f0::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _1412382f0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _1412382f0_SaveStream s2(stream);
        _1412382f0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_1412382f0
