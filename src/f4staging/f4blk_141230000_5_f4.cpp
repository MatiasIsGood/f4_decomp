// src/f4staging/f4blk_141230000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141235200
namespace f4m_141235200 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de330(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235200()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235200_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235200_SmartPtr1 {
    _141235200_RefObj* ptr;

    _141235200_SmartPtr1(const _141235200_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235200_SmartPtr1() {
        _141235200_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235200_RefObj2 {
    volatile long refCount;
};

struct _141235200_SmartPtr2 {
    _141235200_RefObj2* ptr;

    _141235200_SmartPtr2() : ptr(NULL) {}

    ~_141235200_SmartPtr2() {
        _141235200_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235200(), p, false);
        }
    }
};

typedef void (*_141235200_WritePtr1Fn)(void* self, const _141235200_SmartPtr1& ptr);
typedef void (*_141235200_WritePtr2Fn)(void* self, _141235200_SmartPtr2* ptr);

struct _141235200_SaveStream {
    void** vftable;
    void* inner;

    _141235200_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235200_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235200_SmartPtr1& p) { ((_141235200_WritePtr1Fn)vftable[12])(this, _141235200_SmartPtr1(p)); }
    void WritePtr2(_141235200_SmartPtr2* p) { ((_141235200_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235200 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x38];
    _141235200_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235200::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235200_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de330(&subObj, stream);
    if (state == 8) {
        _141235200_SaveStream s2(stream);
        _141235200_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235200

// @f4 0x141235330
namespace f4m_141235330 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235330()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235330_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235330_SmartPtr1 {
    _141235330_RefObj* ptr;

    _141235330_SmartPtr1(const _141235330_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235330_SmartPtr1() {
        _141235330_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235330_RefObj2 {
    volatile long refCount;
};

struct _141235330_SmartPtr2 {
    _141235330_RefObj2* ptr;

    _141235330_SmartPtr2() : ptr(NULL) {}

    ~_141235330_SmartPtr2() {
        _141235330_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235330(), p, false);
        }
    }
};

typedef void (*_141235330_WritePtr1Fn)(void* self, const _141235330_SmartPtr1& ptr);
typedef void (*_141235330_WritePtr2Fn)(void* self, _141235330_SmartPtr2* ptr);

struct _141235330_SaveStream {
    void** vftable;
    void* inner;

    _141235330_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235330_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235330_SmartPtr1& p) { ((_141235330_WritePtr1Fn)vftable[12])(this, _141235330_SmartPtr1(p)); }
    void WritePtr2(_141235330_SmartPtr2* p) { ((_141235330_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235330 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141235330_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235330::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235330_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141235330_SaveStream s2(stream);
        _141235330_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235330

// @f4 0x141235460
namespace f4m_141235460 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411ddaf0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235460()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235460_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235460_SmartPtr1 {
    _141235460_RefObj* ptr;

    _141235460_SmartPtr1(const _141235460_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235460_SmartPtr1() {
        _141235460_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235460_RefObj2 {
    volatile long refCount;
};

struct _141235460_SmartPtr2 {
    _141235460_RefObj2* ptr;

    _141235460_SmartPtr2() : ptr(NULL) {}

    ~_141235460_SmartPtr2() {
        _141235460_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235460(), p, false);
        }
    }
};

typedef void (*_141235460_WritePtr1Fn)(void* self, const _141235460_SmartPtr1& ptr);
typedef void (*_141235460_WritePtr2Fn)(void* self, _141235460_SmartPtr2* ptr);

struct _141235460_SaveStream {
    void** vftable;
    void* inner;

    _141235460_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235460_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235460_SmartPtr1& p) { ((_141235460_WritePtr1Fn)vftable[12])(this, _141235460_SmartPtr1(p)); }
    void WritePtr2(_141235460_SmartPtr2* p) { ((_141235460_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235460 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x30];
    _141235460_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235460::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235460_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411ddaf0(&subObj, stream);
    if (state == 8) {
        _141235460_SaveStream s2(stream);
        _141235460_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235460

// @f4 0x141235810
namespace f4m_141235810 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd6f0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235810()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235810_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235810_SmartPtr1 {
    _141235810_RefObj* ptr;

    _141235810_SmartPtr1(const _141235810_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235810_SmartPtr1() {
        _141235810_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235810_RefObj2 {
    volatile long refCount;
};

struct _141235810_SmartPtr2 {
    _141235810_RefObj2* ptr;

    _141235810_SmartPtr2() : ptr(NULL) {}

    ~_141235810_SmartPtr2() {
        _141235810_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235810(), p, false);
        }
    }
};

typedef void (*_141235810_WritePtr1Fn)(void* self, const _141235810_SmartPtr1& ptr);
typedef void (*_141235810_WritePtr2Fn)(void* self, _141235810_SmartPtr2* ptr);

struct _141235810_SaveStream {
    void** vftable;
    void* inner;

    _141235810_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235810_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235810_SmartPtr1& p) { ((_141235810_WritePtr1Fn)vftable[12])(this, _141235810_SmartPtr1(p)); }
    void WritePtr2(_141235810_SmartPtr2* p) { ((_141235810_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235810 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141235810_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235810::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235810_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd6f0(&subObj, stream);
    if (state == 8) {
        _141235810_SaveStream s2(stream);
        _141235810_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235810

// @f4 0x141235940
namespace f4m_141235940 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de0d0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235940()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235940_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235940_SmartPtr1 {
    _141235940_RefObj* ptr;

    _141235940_SmartPtr1(const _141235940_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235940_SmartPtr1() {
        _141235940_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235940_RefObj2 {
    volatile long refCount;
};

struct _141235940_SmartPtr2 {
    _141235940_RefObj2* ptr;

    _141235940_SmartPtr2() : ptr(NULL) {}

    ~_141235940_SmartPtr2() {
        _141235940_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235940(), p, false);
        }
    }
};

typedef void (*_141235940_WritePtr1Fn)(void* self, const _141235940_SmartPtr1& ptr);
typedef void (*_141235940_WritePtr2Fn)(void* self, _141235940_SmartPtr2* ptr);

struct _141235940_SaveStream {
    void** vftable;
    void* inner;

    _141235940_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235940_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235940_SmartPtr1& p) { ((_141235940_WritePtr1Fn)vftable[12])(this, _141235940_SmartPtr1(p)); }
    void WritePtr2(_141235940_SmartPtr2* p) { ((_141235940_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235940 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x48];
    _141235940_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235940::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235940_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de0d0(&subObj, stream);
    if (state == 8) {
        _141235940_SaveStream s2(stream);
        _141235940_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235940

// @f4 0x141235b50
namespace f4m_141235b50 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235b50()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235b50_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235b50_SmartPtr1 {
    _141235b50_RefObj* ptr;

    _141235b50_SmartPtr1(const _141235b50_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235b50_SmartPtr1() {
        _141235b50_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235b50_RefObj2 {
    volatile long refCount;
};

struct _141235b50_SmartPtr2 {
    _141235b50_RefObj2* ptr;

    _141235b50_SmartPtr2() : ptr(NULL) {}

    ~_141235b50_SmartPtr2() {
        _141235b50_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235b50(), p, false);
        }
    }
};

typedef void (*_141235b50_WritePtr1Fn)(void* self, const _141235b50_SmartPtr1& ptr);
typedef void (*_141235b50_WritePtr2Fn)(void* self, _141235b50_SmartPtr2* ptr);

struct _141235b50_SaveStream {
    void** vftable;
    void* inner;

    _141235b50_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235b50_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235b50_SmartPtr1& p) { ((_141235b50_WritePtr1Fn)vftable[12])(this, _141235b50_SmartPtr1(p)); }
    void WritePtr2(_141235b50_SmartPtr2* p) { ((_141235b50_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235b50 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141235b50_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235b50::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235b50_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141235b50_SaveStream s2(stream);
        _141235b50_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235b50

// @f4 0x141235c80
namespace f4m_141235c80 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de330(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235c80()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235c80_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235c80_SmartPtr1 {
    _141235c80_RefObj* ptr;

    _141235c80_SmartPtr1(const _141235c80_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235c80_SmartPtr1() {
        _141235c80_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235c80_RefObj2 {
    volatile long refCount;
};

struct _141235c80_SmartPtr2 {
    _141235c80_RefObj2* ptr;

    _141235c80_SmartPtr2() : ptr(NULL) {}

    ~_141235c80_SmartPtr2() {
        _141235c80_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235c80(), p, false);
        }
    }
};

typedef void (*_141235c80_WritePtr1Fn)(void* self, const _141235c80_SmartPtr1& ptr);
typedef void (*_141235c80_WritePtr2Fn)(void* self, _141235c80_SmartPtr2* ptr);

struct _141235c80_SaveStream {
    void** vftable;
    void* inner;

    _141235c80_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235c80_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235c80_SmartPtr1& p) { ((_141235c80_WritePtr1Fn)vftable[12])(this, _141235c80_SmartPtr1(p)); }
    void WritePtr2(_141235c80_SmartPtr2* p) { ((_141235c80_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235c80 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x38];
    _141235c80_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235c80::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235c80_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de330(&subObj, stream);
    if (state == 8) {
        _141235c80_SaveStream s2(stream);
        _141235c80_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235c80

// @f4 0x141235db0
namespace f4m_141235db0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235db0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235db0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235db0_SmartPtr1 {
    _141235db0_RefObj* ptr;

    _141235db0_SmartPtr1(const _141235db0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235db0_SmartPtr1() {
        _141235db0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235db0_RefObj2 {
    volatile long refCount;
};

struct _141235db0_SmartPtr2 {
    _141235db0_RefObj2* ptr;

    _141235db0_SmartPtr2() : ptr(NULL) {}

    ~_141235db0_SmartPtr2() {
        _141235db0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235db0(), p, false);
        }
    }
};

typedef void (*_141235db0_WritePtr1Fn)(void* self, const _141235db0_SmartPtr1& ptr);
typedef void (*_141235db0_WritePtr2Fn)(void* self, _141235db0_SmartPtr2* ptr);

struct _141235db0_SaveStream {
    void** vftable;
    void* inner;

    _141235db0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235db0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235db0_SmartPtr1& p) { ((_141235db0_WritePtr1Fn)vftable[12])(this, _141235db0_SmartPtr1(p)); }
    void WritePtr2(_141235db0_SmartPtr2* p) { ((_141235db0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235db0 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141235db0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235db0::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235db0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141235db0_SaveStream s2(stream);
        _141235db0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235db0

// @f4 0x141235ee0
namespace f4m_141235ee0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087c1b0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411ddaf0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141235ee0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141235ee0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235ee0_SmartPtr1 {
    _141235ee0_RefObj* ptr;

    _141235ee0_SmartPtr1(const _141235ee0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235ee0_SmartPtr1() {
        _141235ee0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235ee0_RefObj2 {
    volatile long refCount;
};

struct _141235ee0_SmartPtr2 {
    _141235ee0_RefObj2* ptr;

    _141235ee0_SmartPtr2() : ptr(NULL) {}

    ~_141235ee0_SmartPtr2() {
        _141235ee0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141235ee0(), p, false);
        }
    }
};

typedef void (*_141235ee0_WritePtr1Fn)(void* self, const _141235ee0_SmartPtr1& ptr);
typedef void (*_141235ee0_WritePtr2Fn)(void* self, _141235ee0_SmartPtr2* ptr);

struct _141235ee0_SaveStream {
    void** vftable;
    void* inner;

    _141235ee0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141235ee0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141235ee0_SmartPtr1& p) { ((_141235ee0_WritePtr1Fn)vftable[12])(this, _141235ee0_SmartPtr1(p)); }
    void WritePtr2(_141235ee0_SmartPtr2* p) { ((_141235ee0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141235ee0 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x30];
    _141235ee0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141235ee0::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141235ee0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411ddaf0(&subObj, stream);
    if (state == 8) {
        _141235ee0_SaveStream s2(stream);
        _141235ee0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141235ee0
