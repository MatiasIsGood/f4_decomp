// src/f4staging/f4blk_141230000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141236010
namespace f4m_141236010 {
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

static inline void* GetMemMgr_141236010()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141236010_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236010_SmartPtr1 {
    _141236010_RefObj* ptr;

    _141236010_SmartPtr1(const _141236010_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236010_SmartPtr1() {
        _141236010_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236010_RefObj2 {
    volatile long refCount;
};

struct _141236010_SmartPtr2 {
    _141236010_RefObj2* ptr;

    _141236010_SmartPtr2() : ptr(NULL) {}

    ~_141236010_SmartPtr2() {
        _141236010_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141236010(), p, false);
        }
    }
};

typedef void (*_141236010_WritePtr1Fn)(void* self, const _141236010_SmartPtr1& ptr);
typedef void (*_141236010_WritePtr2Fn)(void* self, _141236010_SmartPtr2* ptr);

struct _141236010_SaveStream {
    void** vftable;
    void* inner;

    _141236010_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141236010_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141236010_SmartPtr1& p) { ((_141236010_WritePtr1Fn)vftable[12])(this, _141236010_SmartPtr1(p)); }
    void WritePtr2(_141236010_SmartPtr2* p) { ((_141236010_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141236010 {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141236010_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141236010::SaveGame(void* stream)
{
    FUN_14087c1b0(this, stream);
    {
        _141236010_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141236010_SaveStream s2(stream);
        _141236010_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141236010

// @f4 0x1412363d0
namespace f4m_1412363d0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1408abc70(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de330(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_1412363d0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412363d0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412363d0_SmartPtr1 {
    _1412363d0_RefObj* ptr;

    _1412363d0_SmartPtr1(const _1412363d0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412363d0_SmartPtr1() {
        _1412363d0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412363d0_RefObj2 {
    volatile long refCount;
};

struct _1412363d0_SmartPtr2 {
    _1412363d0_RefObj2* ptr;

    _1412363d0_SmartPtr2() : ptr(NULL) {}

    ~_1412363d0_SmartPtr2() {
        _1412363d0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_1412363d0(), p, false);
        }
    }
};

typedef void (*_1412363d0_WritePtr1Fn)(void* self, const _1412363d0_SmartPtr1& ptr);
typedef void (*_1412363d0_WritePtr2Fn)(void* self, _1412363d0_SmartPtr2* ptr);

struct _1412363d0_SaveStream {
    void** vftable;
    void* inner;

    _1412363d0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_1412363d0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _1412363d0_SmartPtr1& p) { ((_1412363d0_WritePtr1Fn)vftable[12])(this, _1412363d0_SmartPtr1(p)); }
    void WritePtr2(_1412363d0_SmartPtr2* p) { ((_1412363d0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_1412363d0 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x38];
    _1412363d0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_1412363d0::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _1412363d0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de330(&subObj, stream);
    if (state == 8) {
        _1412363d0_SaveStream s2(stream);
        _1412363d0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_1412363d0

// @f4 0x141236500
namespace f4m_141236500 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1408abc70(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141236500()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141236500_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236500_SmartPtr1 {
    _141236500_RefObj* ptr;

    _141236500_SmartPtr1(const _141236500_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236500_SmartPtr1() {
        _141236500_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236500_RefObj2 {
    volatile long refCount;
};

struct _141236500_SmartPtr2 {
    _141236500_RefObj2* ptr;

    _141236500_SmartPtr2() : ptr(NULL) {}

    ~_141236500_SmartPtr2() {
        _141236500_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141236500(), p, false);
        }
    }
};

typedef void (*_141236500_WritePtr1Fn)(void* self, const _141236500_SmartPtr1& ptr);
typedef void (*_141236500_WritePtr2Fn)(void* self, _141236500_SmartPtr2* ptr);

struct _141236500_SaveStream {
    void** vftable;
    void* inner;

    _141236500_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141236500_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141236500_SmartPtr1& p) { ((_141236500_WritePtr1Fn)vftable[12])(this, _141236500_SmartPtr1(p)); }
    void WritePtr2(_141236500_SmartPtr2* p) { ((_141236500_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141236500 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _141236500_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141236500::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _141236500_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141236500_SaveStream s2(stream);
        _141236500_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141236500

// @f4 0x141236630
namespace f4m_141236630 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1408abc70(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411ddaf0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141236630()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141236630_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236630_SmartPtr1 {
    _141236630_RefObj* ptr;

    _141236630_SmartPtr1(const _141236630_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236630_SmartPtr1() {
        _141236630_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236630_RefObj2 {
    volatile long refCount;
};

struct _141236630_SmartPtr2 {
    _141236630_RefObj2* ptr;

    _141236630_SmartPtr2() : ptr(NULL) {}

    ~_141236630_SmartPtr2() {
        _141236630_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141236630(), p, false);
        }
    }
};

typedef void (*_141236630_WritePtr1Fn)(void* self, const _141236630_SmartPtr1& ptr);
typedef void (*_141236630_WritePtr2Fn)(void* self, _141236630_SmartPtr2* ptr);

struct _141236630_SaveStream {
    void** vftable;
    void* inner;

    _141236630_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141236630_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141236630_SmartPtr1& p) { ((_141236630_WritePtr1Fn)vftable[12])(this, _141236630_SmartPtr1(p)); }
    void WritePtr2(_141236630_SmartPtr2* p) { ((_141236630_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141236630 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x30];
    _141236630_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141236630::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _141236630_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411ddaf0(&subObj, stream);
    if (state == 8) {
        _141236630_SaveStream s2(stream);
        _141236630_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141236630

// @f4 0x1412369d0
namespace f4m_1412369d0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1408abc70(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd6f0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_1412369d0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412369d0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412369d0_SmartPtr1 {
    _1412369d0_RefObj* ptr;

    _1412369d0_SmartPtr1(const _1412369d0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412369d0_SmartPtr1() {
        _1412369d0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412369d0_RefObj2 {
    volatile long refCount;
};

struct _1412369d0_SmartPtr2 {
    _1412369d0_RefObj2* ptr;

    _1412369d0_SmartPtr2() : ptr(NULL) {}

    ~_1412369d0_SmartPtr2() {
        _1412369d0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_1412369d0(), p, false);
        }
    }
};

typedef void (*_1412369d0_WritePtr1Fn)(void* self, const _1412369d0_SmartPtr1& ptr);
typedef void (*_1412369d0_WritePtr2Fn)(void* self, _1412369d0_SmartPtr2* ptr);

struct _1412369d0_SaveStream {
    void** vftable;
    void* inner;

    _1412369d0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_1412369d0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _1412369d0_SmartPtr1& p) { ((_1412369d0_WritePtr1Fn)vftable[12])(this, _1412369d0_SmartPtr1(p)); }
    void WritePtr2(_1412369d0_SmartPtr2* p) { ((_1412369d0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_1412369d0 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _1412369d0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_1412369d0::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _1412369d0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd6f0(&subObj, stream);
    if (state == 8) {
        _1412369d0_SaveStream s2(stream);
        _1412369d0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_1412369d0

// @f4 0x141236b00
namespace f4m_141236b00 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1408abc70(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de0d0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141236b00()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141236b00_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236b00_SmartPtr1 {
    _141236b00_RefObj* ptr;

    _141236b00_SmartPtr1(const _141236b00_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236b00_SmartPtr1() {
        _141236b00_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236b00_RefObj2 {
    volatile long refCount;
};

struct _141236b00_SmartPtr2 {
    _141236b00_RefObj2* ptr;

    _141236b00_SmartPtr2() : ptr(NULL) {}

    ~_141236b00_SmartPtr2() {
        _141236b00_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141236b00(), p, false);
        }
    }
};

typedef void (*_141236b00_WritePtr1Fn)(void* self, const _141236b00_SmartPtr1& ptr);
typedef void (*_141236b00_WritePtr2Fn)(void* self, _141236b00_SmartPtr2* ptr);

struct _141236b00_SaveStream {
    void** vftable;
    void* inner;

    _141236b00_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141236b00_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141236b00_SmartPtr1& p) { ((_141236b00_WritePtr1Fn)vftable[12])(this, _141236b00_SmartPtr1(p)); }
    void WritePtr2(_141236b00_SmartPtr2* p) { ((_141236b00_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141236b00 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x48];
    _141236b00_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141236b00::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _141236b00_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de0d0(&subObj, stream);
    if (state == 8) {
        _141236b00_SaveStream s2(stream);
        _141236b00_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141236b00

// @f4 0x141236d00
namespace f4m_141236d00 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1408abc70(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141236d00()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141236d00_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236d00_SmartPtr1 {
    _141236d00_RefObj* ptr;

    _141236d00_SmartPtr1(const _141236d00_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236d00_SmartPtr1() {
        _141236d00_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236d00_RefObj2 {
    volatile long refCount;
};

struct _141236d00_SmartPtr2 {
    _141236d00_RefObj2* ptr;

    _141236d00_SmartPtr2() : ptr(NULL) {}

    ~_141236d00_SmartPtr2() {
        _141236d00_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141236d00(), p, false);
        }
    }
};

typedef void (*_141236d00_WritePtr1Fn)(void* self, const _141236d00_SmartPtr1& ptr);
typedef void (*_141236d00_WritePtr2Fn)(void* self, _141236d00_SmartPtr2* ptr);

struct _141236d00_SaveStream {
    void** vftable;
    void* inner;

    _141236d00_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141236d00_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141236d00_SmartPtr1& p) { ((_141236d00_WritePtr1Fn)vftable[12])(this, _141236d00_SmartPtr1(p)); }
    void WritePtr2(_141236d00_SmartPtr2* p) { ((_141236d00_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141236d00 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _141236d00_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141236d00::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _141236d00_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141236d00_SaveStream s2(stream);
        _141236d00_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141236d00

// @f4 0x141236e30
namespace f4m_141236e30 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1408abc70(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de330(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141236e30()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141236e30_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236e30_SmartPtr1 {
    _141236e30_RefObj* ptr;

    _141236e30_SmartPtr1(const _141236e30_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236e30_SmartPtr1() {
        _141236e30_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236e30_RefObj2 {
    volatile long refCount;
};

struct _141236e30_SmartPtr2 {
    _141236e30_RefObj2* ptr;

    _141236e30_SmartPtr2() : ptr(NULL) {}

    ~_141236e30_SmartPtr2() {
        _141236e30_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141236e30(), p, false);
        }
    }
};

typedef void (*_141236e30_WritePtr1Fn)(void* self, const _141236e30_SmartPtr1& ptr);
typedef void (*_141236e30_WritePtr2Fn)(void* self, _141236e30_SmartPtr2* ptr);

struct _141236e30_SaveStream {
    void** vftable;
    void* inner;

    _141236e30_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141236e30_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141236e30_SmartPtr1& p) { ((_141236e30_WritePtr1Fn)vftable[12])(this, _141236e30_SmartPtr1(p)); }
    void WritePtr2(_141236e30_SmartPtr2* p) { ((_141236e30_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141236e30 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x38];
    _141236e30_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141236e30::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _141236e30_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de330(&subObj, stream);
    if (state == 8) {
        _141236e30_SaveStream s2(stream);
        _141236e30_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141236e30

// @f4 0x141236f60
namespace f4m_141236f60 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1408abc70(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141236f60()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141236f60_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236f60_SmartPtr1 {
    _141236f60_RefObj* ptr;

    _141236f60_SmartPtr1(const _141236f60_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236f60_SmartPtr1() {
        _141236f60_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236f60_RefObj2 {
    volatile long refCount;
};

struct _141236f60_SmartPtr2 {
    _141236f60_RefObj2* ptr;

    _141236f60_SmartPtr2() : ptr(NULL) {}

    ~_141236f60_SmartPtr2() {
        _141236f60_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141236f60(), p, false);
        }
    }
};

typedef void (*_141236f60_WritePtr1Fn)(void* self, const _141236f60_SmartPtr1& ptr);
typedef void (*_141236f60_WritePtr2Fn)(void* self, _141236f60_SmartPtr2* ptr);

struct _141236f60_SaveStream {
    void** vftable;
    void* inner;

    _141236f60_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141236f60_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141236f60_SmartPtr1& p) { ((_141236f60_WritePtr1Fn)vftable[12])(this, _141236f60_SmartPtr1(p)); }
    void WritePtr2(_141236f60_SmartPtr2* p) { ((_141236f60_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141236f60 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _141236f60_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141236f60::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _141236f60_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141236f60_SaveStream s2(stream);
        _141236f60_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141236f60
