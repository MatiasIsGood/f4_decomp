// src/f4staging/f4blk_141230000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141234020
namespace f4m_141234020 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de330(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234020()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234020_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234020_SmartPtr1 {
    _141234020_RefObj* ptr;

    _141234020_SmartPtr1(const _141234020_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234020_SmartPtr1() {
        _141234020_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234020_RefObj2 {
    volatile long refCount;
};

struct _141234020_SmartPtr2 {
    _141234020_RefObj2* ptr;

    _141234020_SmartPtr2() : ptr(NULL) {}

    ~_141234020_SmartPtr2() {
        _141234020_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234020(), p, false);
        }
    }
};

typedef void (*_141234020_WritePtr1Fn)(void* self, const _141234020_SmartPtr1& ptr);
typedef void (*_141234020_WritePtr2Fn)(void* self, _141234020_SmartPtr2* ptr);

struct _141234020_SaveStream {
    void** vftable;
    void* inner;

    _141234020_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234020_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234020_SmartPtr1& p) { ((_141234020_WritePtr1Fn)vftable[12])(this, _141234020_SmartPtr1(p)); }
    void WritePtr2(_141234020_SmartPtr2* p) { ((_141234020_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234020 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x38];
    _141234020_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234020::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234020_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de330(&subObj, stream);
    if (state == 8) {
        _141234020_SaveStream s2(stream);
        _141234020_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234020

// @f4 0x141234150
namespace f4m_141234150 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234150()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234150_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234150_SmartPtr1 {
    _141234150_RefObj* ptr;

    _141234150_SmartPtr1(const _141234150_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234150_SmartPtr1() {
        _141234150_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234150_RefObj2 {
    volatile long refCount;
};

struct _141234150_SmartPtr2 {
    _141234150_RefObj2* ptr;

    _141234150_SmartPtr2() : ptr(NULL) {}

    ~_141234150_SmartPtr2() {
        _141234150_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234150(), p, false);
        }
    }
};

typedef void (*_141234150_WritePtr1Fn)(void* self, const _141234150_SmartPtr1& ptr);
typedef void (*_141234150_WritePtr2Fn)(void* self, _141234150_SmartPtr2* ptr);

struct _141234150_SaveStream {
    void** vftable;
    void* inner;

    _141234150_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234150_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234150_SmartPtr1& p) { ((_141234150_WritePtr1Fn)vftable[12])(this, _141234150_SmartPtr1(p)); }
    void WritePtr2(_141234150_SmartPtr2* p) { ((_141234150_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234150 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234150_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234150::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234150_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141234150_SaveStream s2(stream);
        _141234150_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234150

// @f4 0x141234280
namespace f4m_141234280 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411ddaf0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234280()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234280_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234280_SmartPtr1 {
    _141234280_RefObj* ptr;

    _141234280_SmartPtr1(const _141234280_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234280_SmartPtr1() {
        _141234280_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234280_RefObj2 {
    volatile long refCount;
};

struct _141234280_SmartPtr2 {
    _141234280_RefObj2* ptr;

    _141234280_SmartPtr2() : ptr(NULL) {}

    ~_141234280_SmartPtr2() {
        _141234280_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234280(), p, false);
        }
    }
};

typedef void (*_141234280_WritePtr1Fn)(void* self, const _141234280_SmartPtr1& ptr);
typedef void (*_141234280_WritePtr2Fn)(void* self, _141234280_SmartPtr2* ptr);

struct _141234280_SaveStream {
    void** vftable;
    void* inner;

    _141234280_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234280_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234280_SmartPtr1& p) { ((_141234280_WritePtr1Fn)vftable[12])(this, _141234280_SmartPtr1(p)); }
    void WritePtr2(_141234280_SmartPtr2* p) { ((_141234280_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234280 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x30];
    _141234280_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234280::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234280_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411ddaf0(&subObj, stream);
    if (state == 8) {
        _141234280_SaveStream s2(stream);
        _141234280_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234280

// @f4 0x141234630
namespace f4m_141234630 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd6f0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234630()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234630_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234630_SmartPtr1 {
    _141234630_RefObj* ptr;

    _141234630_SmartPtr1(const _141234630_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234630_SmartPtr1() {
        _141234630_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234630_RefObj2 {
    volatile long refCount;
};

struct _141234630_SmartPtr2 {
    _141234630_RefObj2* ptr;

    _141234630_SmartPtr2() : ptr(NULL) {}

    ~_141234630_SmartPtr2() {
        _141234630_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234630(), p, false);
        }
    }
};

typedef void (*_141234630_WritePtr1Fn)(void* self, const _141234630_SmartPtr1& ptr);
typedef void (*_141234630_WritePtr2Fn)(void* self, _141234630_SmartPtr2* ptr);

struct _141234630_SaveStream {
    void** vftable;
    void* inner;

    _141234630_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234630_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234630_SmartPtr1& p) { ((_141234630_WritePtr1Fn)vftable[12])(this, _141234630_SmartPtr1(p)); }
    void WritePtr2(_141234630_SmartPtr2* p) { ((_141234630_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234630 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234630_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234630::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234630_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd6f0(&subObj, stream);
    if (state == 8) {
        _141234630_SaveStream s2(stream);
        _141234630_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234630

// @f4 0x141234760
namespace f4m_141234760 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de0d0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234760()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234760_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234760_SmartPtr1 {
    _141234760_RefObj* ptr;

    _141234760_SmartPtr1(const _141234760_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234760_SmartPtr1() {
        _141234760_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234760_RefObj2 {
    volatile long refCount;
};

struct _141234760_SmartPtr2 {
    _141234760_RefObj2* ptr;

    _141234760_SmartPtr2() : ptr(NULL) {}

    ~_141234760_SmartPtr2() {
        _141234760_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234760(), p, false);
        }
    }
};

typedef void (*_141234760_WritePtr1Fn)(void* self, const _141234760_SmartPtr1& ptr);
typedef void (*_141234760_WritePtr2Fn)(void* self, _141234760_SmartPtr2* ptr);

struct _141234760_SaveStream {
    void** vftable;
    void* inner;

    _141234760_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234760_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234760_SmartPtr1& p) { ((_141234760_WritePtr1Fn)vftable[12])(this, _141234760_SmartPtr1(p)); }
    void WritePtr2(_141234760_SmartPtr2* p) { ((_141234760_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234760 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x48];
    _141234760_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234760::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234760_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de0d0(&subObj, stream);
    if (state == 8) {
        _141234760_SaveStream s2(stream);
        _141234760_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234760

// @f4 0x141234970
namespace f4m_141234970 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234970()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234970_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234970_SmartPtr1 {
    _141234970_RefObj* ptr;

    _141234970_SmartPtr1(const _141234970_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234970_SmartPtr1() {
        _141234970_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234970_RefObj2 {
    volatile long refCount;
};

struct _141234970_SmartPtr2 {
    _141234970_RefObj2* ptr;

    _141234970_SmartPtr2() : ptr(NULL) {}

    ~_141234970_SmartPtr2() {
        _141234970_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234970(), p, false);
        }
    }
};

typedef void (*_141234970_WritePtr1Fn)(void* self, const _141234970_SmartPtr1& ptr);
typedef void (*_141234970_WritePtr2Fn)(void* self, _141234970_SmartPtr2* ptr);

struct _141234970_SaveStream {
    void** vftable;
    void* inner;

    _141234970_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234970_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234970_SmartPtr1& p) { ((_141234970_WritePtr1Fn)vftable[12])(this, _141234970_SmartPtr1(p)); }
    void WritePtr2(_141234970_SmartPtr2* p) { ((_141234970_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234970 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234970_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234970::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234970_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141234970_SaveStream s2(stream);
        _141234970_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234970

// @f4 0x141234aa0
namespace f4m_141234aa0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411de330(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234aa0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234aa0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234aa0_SmartPtr1 {
    _141234aa0_RefObj* ptr;

    _141234aa0_SmartPtr1(const _141234aa0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234aa0_SmartPtr1() {
        _141234aa0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234aa0_RefObj2 {
    volatile long refCount;
};

struct _141234aa0_SmartPtr2 {
    _141234aa0_RefObj2* ptr;

    _141234aa0_SmartPtr2() : ptr(NULL) {}

    ~_141234aa0_SmartPtr2() {
        _141234aa0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234aa0(), p, false);
        }
    }
};

typedef void (*_141234aa0_WritePtr1Fn)(void* self, const _141234aa0_SmartPtr1& ptr);
typedef void (*_141234aa0_WritePtr2Fn)(void* self, _141234aa0_SmartPtr2* ptr);

struct _141234aa0_SaveStream {
    void** vftable;
    void* inner;

    _141234aa0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234aa0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234aa0_SmartPtr1& p) { ((_141234aa0_WritePtr1Fn)vftable[12])(this, _141234aa0_SmartPtr1(p)); }
    void WritePtr2(_141234aa0_SmartPtr2* p) { ((_141234aa0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234aa0 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x38];
    _141234aa0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234aa0::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234aa0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411de330(&subObj, stream);
    if (state == 8) {
        _141234aa0_SaveStream s2(stream);
        _141234aa0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234aa0

// @f4 0x141234bd0
namespace f4m_141234bd0 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234bd0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234bd0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234bd0_SmartPtr1 {
    _141234bd0_RefObj* ptr;

    _141234bd0_SmartPtr1(const _141234bd0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234bd0_SmartPtr1() {
        _141234bd0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234bd0_RefObj2 {
    volatile long refCount;
};

struct _141234bd0_SmartPtr2 {
    _141234bd0_RefObj2* ptr;

    _141234bd0_SmartPtr2() : ptr(NULL) {}

    ~_141234bd0_SmartPtr2() {
        _141234bd0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234bd0(), p, false);
        }
    }
};

typedef void (*_141234bd0_WritePtr1Fn)(void* self, const _141234bd0_SmartPtr1& ptr);
typedef void (*_141234bd0_WritePtr2Fn)(void* self, _141234bd0_SmartPtr2* ptr);

struct _141234bd0_SaveStream {
    void** vftable;
    void* inner;

    _141234bd0_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234bd0_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234bd0_SmartPtr1& p) { ((_141234bd0_WritePtr1Fn)vftable[12])(this, _141234bd0_SmartPtr1(p)); }
    void WritePtr2(_141234bd0_SmartPtr2* p) { ((_141234bd0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234bd0 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234bd0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234bd0::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234bd0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141234bd0_SaveStream s2(stream);
        _141234bd0_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234bd0

// @f4 0x141234d00
namespace f4m_141234d00 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411ddaf0(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234d00()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234d00_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234d00_SmartPtr1 {
    _141234d00_RefObj* ptr;

    _141234d00_SmartPtr1(const _141234d00_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234d00_SmartPtr1() {
        _141234d00_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234d00_RefObj2 {
    volatile long refCount;
};

struct _141234d00_SmartPtr2 {
    _141234d00_RefObj2* ptr;

    _141234d00_SmartPtr2() : ptr(NULL) {}

    ~_141234d00_SmartPtr2() {
        _141234d00_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234d00(), p, false);
        }
    }
};

typedef void (*_141234d00_WritePtr1Fn)(void* self, const _141234d00_SmartPtr1& ptr);
typedef void (*_141234d00_WritePtr2Fn)(void* self, _141234d00_SmartPtr2* ptr);

struct _141234d00_SaveStream {
    void** vftable;
    void* inner;

    _141234d00_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234d00_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234d00_SmartPtr1& p) { ((_141234d00_WritePtr1Fn)vftable[12])(this, _141234d00_SmartPtr1(p)); }
    void WritePtr2(_141234d00_SmartPtr2* p) { ((_141234d00_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234d00 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x30];
    _141234d00_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234d00::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234d00_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411ddaf0(&subObj, stream);
    if (state == 8) {
        _141234d00_SaveStream s2(stream);
        _141234d00_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234d00

// @f4 0x141234e30
namespace f4m_141234e30 {
extern "C" {
extern void* DAT_145a5c770;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_14087bfb0(void* obj, void* stream);
void FUN_140f3fe10(void* wrapper, void* stream);
void FUN_140f3fe30(void* wrapper);
void FUN_1411dd550(void* member, void* stream);
void FUN_1411decc0(void* mgr, void* obj, void* outPtr);
void FUN_14249c4f0(void* ptr);
void FUN_141b0f450(void* memMgr, uint32_t* state);
void FUN_141b0f2e0(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr_141234e30()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141234e30_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234e30_SmartPtr1 {
    _141234e30_RefObj* ptr;

    _141234e30_SmartPtr1(const _141234e30_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234e30_SmartPtr1() {
        _141234e30_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234e30_RefObj2 {
    volatile long refCount;
};

struct _141234e30_SmartPtr2 {
    _141234e30_RefObj2* ptr;

    _141234e30_SmartPtr2() : ptr(NULL) {}

    ~_141234e30_SmartPtr2() {
        _141234e30_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            FUN_141b0f2e0(GetMemMgr_141234e30(), p, false);
        }
    }
};

typedef void (*_141234e30_WritePtr1Fn)(void* self, const _141234e30_SmartPtr1& ptr);
typedef void (*_141234e30_WritePtr2Fn)(void* self, _141234e30_SmartPtr2* ptr);

struct _141234e30_SaveStream {
    void** vftable;
    void* inner;

    _141234e30_SaveStream(void* stream) { FUN_140f3fe10(this, stream); }
    ~_141234e30_SaveStream() { FUN_140f3fe30(this); }
    void WritePtr1(const _141234e30_SmartPtr1& p) { ((_141234e30_WritePtr1Fn)vftable[12])(this, _141234e30_SmartPtr1(p)); }
    void WritePtr2(_141234e30_SmartPtr2* p) { ((_141234e30_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT_141234e30 {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234e30_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT_141234e30::SaveGame(void* stream)
{
    FUN_14087bfb0(this, stream);
    {
        _141234e30_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    FUN_1411dd550(&subObj, stream);
    if (state == 8) {
        _141234e30_SaveStream s2(stream);
        _141234e30_SmartPtr2 ptr2;
        FUN_1411decc0(DAT_145a5c770, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace f4m_141234e30
