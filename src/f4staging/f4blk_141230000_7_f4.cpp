// src/f4staging/f4blk_141230000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141237090
namespace f4m_141237090 {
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

static inline void* GetMemMgr_141237090()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141237090_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237090_SmartPtr1 {
    _141237090_RefObj* ptr;

    _141237090_SmartPtr1(const _141237090_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237090_SmartPtr1() {
        _141237090_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237090_RefObj2 {
    volatile long refCount;
};

struct _141237090_SmartPtr2 {
    _141237090_RefObj2* ptr;

    _141237090_SmartPtr2() : ptr(NULL) {}

    ~_141237090_SmartPtr2() {
        _141237090_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141237090(), p, false);
        }
    }
};

typedef void (*_141237090_WritePtr1Fn)(void* self, const _141237090_SmartPtr1& ptr);
typedef void (*_141237090_WritePtr2Fn)(void* self, _141237090_SmartPtr2* ptr);

struct _141237090_SaveStream {
    void** vftable;
    void* inner;

    _141237090_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141237090_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141237090_SmartPtr1& p) { ((_141237090_WritePtr1Fn)vftable[12])(this, _141237090_SmartPtr1(p)); }
    void WritePtr2(_141237090_SmartPtr2* p) { ((_141237090_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141237090 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x30];
    _141237090_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141237090::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _141237090_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411ddaf0(&subObj, stream);
    if (state == 8) {
        _141237090_SaveStream s2(stream);
        _141237090_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141237090

// @f4 0x1412371c0
namespace f4m_1412371c0 {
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

static inline void* GetMemMgr_1412371c0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412371c0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412371c0_SmartPtr1 {
    _1412371c0_RefObj* ptr;

    _1412371c0_SmartPtr1(const _1412371c0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412371c0_SmartPtr1() {
        _1412371c0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412371c0_RefObj2 {
    volatile long refCount;
};

struct _1412371c0_SmartPtr2 {
    _1412371c0_RefObj2* ptr;

    _1412371c0_SmartPtr2() : ptr(NULL) {}

    ~_1412371c0_SmartPtr2() {
        _1412371c0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_1412371c0(), p, false);
        }
    }
};

typedef void (*_1412371c0_WritePtr1Fn)(void* self, const _1412371c0_SmartPtr1& ptr);
typedef void (*_1412371c0_WritePtr2Fn)(void* self, _1412371c0_SmartPtr2* ptr);

struct _1412371c0_SaveStream {
    void** vftable;
    void* inner;

    _1412371c0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_1412371c0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _1412371c0_SmartPtr1& p) { ((_1412371c0_WritePtr1Fn)vftable[12])(this, _1412371c0_SmartPtr1(p)); }
    void WritePtr2(_1412371c0_SmartPtr2* p) { ((_1412371c0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_1412371c0 {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _1412371c0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_1412371c0::SaveGame(void* stream)
{
    FUN_1408abc70(this, stream);
    {
        _1412371c0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _1412371c0_SaveStream s2(stream);
        _1412371c0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_1412371c0

// @f4 0x141237690
namespace f4m_141237690 {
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

static inline void* GetMemMgr_141237690()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141237690_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237690_SmartPtr1 {
    _141237690_RefObj* ptr;

    _141237690_SmartPtr1(const _141237690_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237690_SmartPtr1() {
        _141237690_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237690_RefObj2 {
    volatile long refCount;
};

struct _141237690_SmartPtr2 {
    _141237690_RefObj2* ptr;

    _141237690_SmartPtr2() : ptr(NULL) {}

    ~_141237690_SmartPtr2() {
        _141237690_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141237690(), p, false);
        }
    }
};

typedef void (*_141237690_WritePtr1Fn)(void* self, const _141237690_SmartPtr1& ptr);
typedef void (*_141237690_WritePtr2Fn)(void* self, _141237690_SmartPtr2* ptr);

struct _141237690_SaveStream {
    void** vftable;
    void* inner;

    _141237690_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141237690_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141237690_SmartPtr1& p) { ((_141237690_WritePtr1Fn)vftable[12])(this, _141237690_SmartPtr1(p)); }
    void WritePtr2(_141237690_SmartPtr2* p) { ((_141237690_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141237690 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _141237690_SmartPtr1 ptr40;
    uint8_t sub48[8];

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional flight data to the save stream.
// src: RTTI
void CombatPathT_141237690::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _141237690_SaveStream s1(stream);
        s1.WritePtr1(ptr40);
    }
    FUN_1411dd550(sub48, stream);
    if (state == 8) {
        _141237690_SaveStream s2(stream);
        _141237690_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141237690

// @f4 0x1412377b0
namespace f4m_1412377b0 {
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

static inline void* GetMemMgr_1412377b0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412377b0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412377b0_SmartPtr1 {
    _1412377b0_RefObj* ptr;

    _1412377b0_SmartPtr1(const _1412377b0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412377b0_SmartPtr1() {
        _1412377b0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412377b0_RefObj2 {
    volatile long refCount;
};

struct _1412377b0_SmartPtr2 {
    _1412377b0_RefObj2* ptr;

    _1412377b0_SmartPtr2() : ptr(NULL) {}

    ~_1412377b0_SmartPtr2() {
        _1412377b0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_1412377b0(), p, false);
        }
    }
};

typedef void (*_1412377b0_WritePtr1Fn)(void* self, const _1412377b0_SmartPtr1& ptr);
typedef void (*_1412377b0_WritePtr2Fn)(void* self, _1412377b0_SmartPtr2* ptr);

struct _1412377b0_SaveStream {
    void** vftable;
    void* inner;

    _1412377b0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_1412377b0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _1412377b0_SmartPtr1& p) { ((_1412377b0_WritePtr1Fn)vftable[12])(this, _1412377b0_SmartPtr1(p)); }
    void WritePtr2(_1412377b0_SmartPtr2* p) { ((_1412377b0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_1412377b0 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x30];
    _1412377b0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_1412377b0::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _1412377b0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411ddaf0(&subObj, stream);
    if (state == 8) {
        _1412377b0_SaveStream s2(stream);
        _1412377b0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_1412377b0

// @f4 0x141237b40
namespace f4m_141237b40 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1411dad90(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd6f0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141237b40()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141237b40_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237b40_SmartPtr1 {
    _141237b40_RefObj* ptr;

    _141237b40_SmartPtr1(const _141237b40_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237b40_SmartPtr1() {
        _141237b40_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237b40_RefObj2 {
    volatile long refCount;
};

struct _141237b40_SmartPtr2 {
    _141237b40_RefObj2* ptr;

    _141237b40_SmartPtr2() : ptr(NULL) {}

    ~_141237b40_SmartPtr2() {
        _141237b40_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141237b40(), p, false);
        }
    }
};

typedef void (*_141237b40_WritePtr1Fn)(void* self, const _141237b40_SmartPtr1& ptr);
typedef void (*_141237b40_WritePtr2Fn)(void* self, _141237b40_SmartPtr2* ptr);

struct _141237b40_SaveStream {
    void** vftable;
    void* inner;

    _141237b40_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141237b40_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141237b40_SmartPtr1& p) { ((_141237b40_WritePtr1Fn)vftable[12])(this, _141237b40_SmartPtr1(p)); }
    void WritePtr2(_141237b40_SmartPtr2* p) { ((_141237b40_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141237b40 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _141237b40_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141237b40::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _141237b40_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd6f0(&subObj, stream);
    if (state == 8) {
        _141237b40_SaveStream s2(stream);
        _141237b40_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141237b40

// @f4 0x141237c60
namespace f4m_141237c60 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1411dad90(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de0d0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141237c60()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141237c60_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237c60_SmartPtr1 {
    _141237c60_RefObj* ptr;

    _141237c60_SmartPtr1(const _141237c60_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237c60_SmartPtr1() {
        _141237c60_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237c60_RefObj2 {
    volatile long refCount;
};

struct _141237c60_SmartPtr2 {
    _141237c60_RefObj2* ptr;

    _141237c60_SmartPtr2() : ptr(NULL) {}

    ~_141237c60_SmartPtr2() {
        _141237c60_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141237c60(), p, false);
        }
    }
};

typedef void (*_141237c60_WritePtr1Fn)(void* self, const _141237c60_SmartPtr1& ptr);
typedef void (*_141237c60_WritePtr2Fn)(void* self, _141237c60_SmartPtr2* ptr);

struct _141237c60_SaveStream {
    void** vftable;
    void* inner;

    _141237c60_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141237c60_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141237c60_SmartPtr1& p) { ((_141237c60_WritePtr1Fn)vftable[12])(this, _141237c60_SmartPtr1(p)); }
    void WritePtr2(_141237c60_SmartPtr2* p) { ((_141237c60_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141237c60 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x48];
    _141237c60_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141237c60::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _141237c60_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de0d0(&subObj, stream);
    if (state == 8) {
        _141237c60_SaveStream s2(stream);
        _141237c60_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141237c60

// @f4 0x141237e60
namespace f4m_141237e60 {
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

static inline void* GetMemMgr_141237e60()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141237e60_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237e60_SmartPtr1 {
    _141237e60_RefObj* ptr;

    _141237e60_SmartPtr1(const _141237e60_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237e60_SmartPtr1() {
        _141237e60_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237e60_RefObj2 {
    volatile long refCount;
};

struct _141237e60_SmartPtr2 {
    _141237e60_RefObj2* ptr;

    _141237e60_SmartPtr2() : ptr(NULL) {}

    ~_141237e60_SmartPtr2() {
        _141237e60_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141237e60(), p, false);
        }
    }
};

typedef void (*_141237e60_WritePtr1Fn)(void* self, const _141237e60_SmartPtr1& ptr);
typedef void (*_141237e60_WritePtr2Fn)(void* self, _141237e60_SmartPtr2* ptr);

struct _141237e60_SaveStream {
    void** vftable;
    void* inner;

    _141237e60_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141237e60_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141237e60_SmartPtr1& p) { ((_141237e60_WritePtr1Fn)vftable[12])(this, _141237e60_SmartPtr1(p)); }
    void WritePtr2(_141237e60_SmartPtr2* p) { ((_141237e60_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141237e60 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _141237e60_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141237e60::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _141237e60_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141237e60_SaveStream s2(stream);
        _141237e60_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141237e60

// @f4 0x141237f80
namespace f4m_141237f80 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1411dad90(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de330(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141237f80()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141237f80_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237f80_SmartPtr1 {
    _141237f80_RefObj* ptr;

    _141237f80_SmartPtr1(const _141237f80_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237f80_SmartPtr1() {
        _141237f80_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237f80_RefObj2 {
    volatile long refCount;
};

struct _141237f80_SmartPtr2 {
    _141237f80_RefObj2* ptr;

    _141237f80_SmartPtr2() : ptr(NULL) {}

    ~_141237f80_SmartPtr2() {
        _141237f80_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141237f80(), p, false);
        }
    }
};

typedef void (*_141237f80_WritePtr1Fn)(void* self, const _141237f80_SmartPtr1& ptr);
typedef void (*_141237f80_WritePtr2Fn)(void* self, _141237f80_SmartPtr2* ptr);

struct _141237f80_SaveStream {
    void** vftable;
    void* inner;

    _141237f80_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141237f80_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141237f80_SmartPtr1& p) { ((_141237f80_WritePtr1Fn)vftable[12])(this, _141237f80_SmartPtr1(p)); }
    void WritePtr2(_141237f80_SmartPtr2* p) { ((_141237f80_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141237f80 {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x38];
    _141237f80_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141237f80::SaveGame(void* stream)
{
    FUN_1411dad90(this, stream);
    {
        _141237f80_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de330(&subObj, stream);
    if (state == 8) {
        _141237f80_SaveStream s2(stream);
        _141237f80_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141237f80
