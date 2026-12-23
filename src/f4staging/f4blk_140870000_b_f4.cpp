// src/f4staging/f4blk_140870000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14087b670
namespace f4m_14087b670 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;

struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
};

struct BSPathingRequest : public BSIntrusiveRefCounted {};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    __forceinline ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

extern "C" void FUN_140f3fe10(void* w, BGSSaveGameBuffer* b);
extern "C" void FUN_140f3fe30(void* w);
extern "C" void FUN_141096310(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void FUN_14108bbf0(BGSSaveGameBuffer* buf, void* ptr);
extern "C" void FUN_1411ece80(const void* search, BGSSaveGameBuffer* buf);

struct SaveWrapper {
    struct Vtbl {
        void* f[12];
        void (*SaveRequest)(SaveWrapper*, const BSTSmartPointer<BSPathingRequest>&);
    };
    Vtbl* vtbl;
    BGSSaveGameBuffer* buf;
    __forceinline SaveWrapper(BGSSaveGameBuffer* b) { FUN_140f3fe10(this, b); }
    __forceinline ~SaveWrapper() { FUN_140f3fe30(this); }
};

class CombatPathingGoalPolicyCharge {
public:
    uint8_t base[0x30];
    void* obj;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_141096310(base, buf);
        FUN_14108bbf0(buf, obj);
    }
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t base[0x18];
    void* obj1;
    void* obj2;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_1411ece80(base, buf);
        FUN_14108bbf0(buf, obj1);
        FUN_14108bbf0(buf, obj2);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void SaveGame_14087b670(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::SaveGame_14087b670(BGSSaveGameBuffer* buf) const {
    {
        SaveWrapper w(buf);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_14087b670

// @f4 0x14087b730
namespace f4m_14087b730 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void FUN_140d0a110(BGSSaveGameBuffer* buf, uint32_t req);

class BGSSaveGameBuffer {
public:
    uint8_t unk00[0x08];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
    __forceinline void WriteFloat(float v) {
        uint32_t nextPos = pos + sizeof(float);
        if (nextPos > capacity) {
            FUN_140d0a110(this, nextPos);
        }
        *reinterpret_cast<float*>(data + pos) = v;
        pos = nextPos;
    }
};

struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
};

struct BSPathingRequest : public BSIntrusiveRefCounted {};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    __forceinline ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

extern "C" void FUN_140f3fe10(void* w, BGSSaveGameBuffer* b);
extern "C" void FUN_140f3fe30(void* w);
extern "C" void FUN_140853800(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void FUN_1411ece80(const void* search, BGSSaveGameBuffer* buf);

struct SaveWrapper {
    struct Vtbl {
        void* f[12];
        void (*SaveRequest)(SaveWrapper*, const BSTSmartPointer<BSPathingRequest>&);
    };
    Vtbl* vtbl;
    BGSSaveGameBuffer* buf;
    __forceinline SaveWrapper(BGSSaveGameBuffer* b) { FUN_140f3fe10(this, b); }
    __forceinline ~SaveWrapper() { FUN_140f3fe30(this); }
};

class CombatPathingGoalPolicyWithdraw {
public:
    uint8_t base[0x28];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_140853800(base, buf);
    }
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t base[0x18];
    float dist;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_1411ece80(base, buf);
        buf->WriteFloat(dist);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void SaveGame_14087b730(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::SaveGame_14087b730(BGSSaveGameBuffer* buf) const {
    {
        SaveWrapper w(buf);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_14087b730

// @f4 0x14087b7f0
namespace f4m_14087b7f0 {
struct _14087b7f0_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _14087b7f0_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_14087bfb0(void* self, void* s);
    void FUN_14087b670(void* sub, void* s);
    void FUN_1411de330(void* sub, void* s);
    void FUN_140f3fe10(_14087b7f0_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_14087b7f0_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _14087b7f0_RefObj** out);
    void FUN_14249c4f0(_14087b7f0_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _14087b7f0_Ptr {
    _14087b7f0_RefObj* p;
    _14087b7f0_Ptr() : p(0) {}
    ~_14087b7f0_Ptr() {
        _14087b7f0_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _14087b7f0_Owner {
    uint8_t pad0[0xb8];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub2[1];
    uint8_t pad2[0x3f];
    uint8_t sub1[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_14087b7f0(void* s);
};

void _14087b7f0_Owner::LoadVersionedStream_14087b7f0(void* s) {
    FUN_14087bfb0(this, s);
    FUN_14087b670(sub1, s);
    FUN_1411de330(sub2, s);
    if (version == 8) {
        _14087b7f0_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _14087b7f0_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_14087b7f0

// @f4 0x14087b8d0
namespace f4m_14087b8d0 {
struct _14087b8d0_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _14087b8d0_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_14087bfb0(void* self, void* s);
    void FUN_14087b730(void* sub, void* s);
    void FUN_1411dd550(void* sub, void* s);
    void FUN_140f3fe10(_14087b8d0_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_14087b8d0_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _14087b8d0_RefObj** out);
    void FUN_14249c4f0(_14087b8d0_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _14087b8d0_Ptr {
    _14087b8d0_RefObj* p;
    _14087b8d0_Ptr() : p(0) {}
    ~_14087b8d0_Ptr() {
        _14087b8d0_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _14087b8d0_Owner {
    uint8_t pad0[0xb8];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub1[1];
    uint8_t pad2[0x4f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_14087b8d0(void* s);
};

void _14087b8d0_Owner::LoadVersionedStream_14087b8d0(void* s) {
    FUN_14087bfb0(this, s);
    FUN_14087b730(sub1, s);
    FUN_1411dd550(sub2, s);
    if (version == 8) {
        _14087b8d0_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _14087b8d0_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_14087b8d0

// @f4 0x14087b9b0
namespace f4m_14087b9b0 {
struct _14087b9b0_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _14087b9b0_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_14087c1b0(void* self, void* s);
    void FUN_14087b670(void* sub, void* s);
    void FUN_1411de330(void* sub, void* s);
    void FUN_140f3fe10(_14087b9b0_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_14087b9b0_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _14087b9b0_RefObj** out);
    void FUN_14249c4f0(_14087b9b0_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _14087b9b0_Ptr {
    _14087b9b0_RefObj* p;
    _14087b9b0_Ptr() : p(0) {}
    ~_14087b9b0_Ptr() {
        _14087b9b0_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _14087b9b0_Owner {
    uint8_t pad0[0x80];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub2[1];
    uint8_t pad2[0x3f];
    uint8_t sub1[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_14087b9b0(void* s);
};

void _14087b9b0_Owner::LoadVersionedStream_14087b9b0(void* s) {
    FUN_14087c1b0(this, s);
    FUN_14087b670(sub1, s);
    FUN_1411de330(sub2, s);
    if (version == 8) {
        _14087b9b0_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _14087b9b0_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_14087b9b0

// @f4 0x14087ba90
namespace f4m_14087ba90 {
struct _14087ba90_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _14087ba90_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_14087c1b0(void* self, void* s);
    void FUN_14087b730(void* sub, void* s);
    void FUN_1411dd550(void* sub, void* s);
    void FUN_140f3fe10(_14087ba90_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_14087ba90_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _14087ba90_RefObj** out);
    void FUN_14249c4f0(_14087ba90_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _14087ba90_Ptr {
    _14087ba90_RefObj* p;
    _14087ba90_Ptr() : p(0) {}
    ~_14087ba90_Ptr() {
        _14087ba90_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _14087ba90_Owner {
    uint8_t pad0[0x80];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub1[1];
    uint8_t pad2[0x4f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_14087ba90(void* s);
};

void _14087ba90_Owner::LoadVersionedStream_14087ba90(void* s) {
    FUN_14087c1b0(this, s);
    FUN_14087b730(sub1, s);
    FUN_1411dd550(sub2, s);
    if (version == 8) {
        _14087ba90_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _14087ba90_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_14087ba90

// @f4 0x14087bb70
namespace f4m_14087bb70 {
struct _14087bb70_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _14087bb70_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_1408abc70(void* self, void* s);
    void FUN_14087b670(void* sub, void* s);
    void FUN_1411de330(void* sub, void* s);
    void FUN_140f3fe10(_14087bb70_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_14087bb70_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _14087bb70_RefObj** out);
    void FUN_14249c4f0(_14087bb70_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _14087bb70_Ptr {
    _14087bb70_RefObj* p;
    _14087bb70_Ptr() : p(0) {}
    ~_14087bb70_Ptr() {
        _14087bb70_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _14087bb70_Owner {
    uint8_t pad0[0x40];
    uint32_t version;
    uint8_t pad1[0x34];
    uint8_t sub2[1];
    uint8_t pad2[0x3f];
    uint8_t sub1[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_14087bb70(void* s);
};

void _14087bb70_Owner::LoadVersionedStream_14087bb70(void* s) {
    FUN_1408abc70(this, s);
    FUN_14087b670(sub1, s);
    FUN_1411de330(sub2, s);
    if (version == 8) {
        _14087bb70_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _14087bb70_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_14087bb70

// @f4 0x14087bc40
namespace f4m_14087bc40 {
struct _14087bc40_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _14087bc40_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_1408abc70(void* self, void* s);
    void FUN_14087b730(void* sub, void* s);
    void FUN_1411dd550(void* sub, void* s);
    void FUN_140f3fe10(_14087bc40_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_14087bc40_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _14087bc40_RefObj** out);
    void FUN_14249c4f0(_14087bc40_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _14087bc40_Ptr {
    _14087bc40_RefObj* p;
    _14087bc40_Ptr() : p(0) {}
    ~_14087bc40_Ptr() {
        _14087bc40_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _14087bc40_Owner {
    uint8_t pad0[0x40];
    uint32_t version;
    uint8_t pad1[0x34];
    uint8_t sub1[1];
    uint8_t pad2[0x4f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_14087bc40(void* s);
};

void _14087bc40_Owner::LoadVersionedStream_14087bc40(void* s) {
    FUN_1408abc70(this, s);
    FUN_14087b730(sub1, s);
    FUN_1411dd550(sub2, s);
    if (version == 8) {
        _14087bc40_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _14087bc40_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_14087bc40

// @f4 0x14087bd10
namespace f4m_14087bd10 {
struct _14087bd10_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _14087bd10_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_1411dad90(void* self, void* s);
    void FUN_14087b670(void* sub, void* s);
    void FUN_1411de330(void* sub, void* s);
    void FUN_140f3fe10(_14087bd10_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_14087bd10_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _14087bd10_RefObj** out);
    void FUN_14249c4f0(_14087bd10_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _14087bd10_Ptr {
    _14087bd10_RefObj* p;
    _14087bd10_Ptr() : p(0) {}
    ~_14087bd10_Ptr() {
        _14087bd10_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _14087bd10_Owner {
    uint8_t pad0[0x14];
    uint32_t version;
    uint8_t pad1[0x28];
    uint8_t sub2[1];
    uint8_t pad2[0x3f];
    uint8_t sub1[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_14087bd10(void* s);
};

void _14087bd10_Owner::LoadVersionedStream_14087bd10(void* s) {
    FUN_1411dad90(this, s);
    FUN_14087b670(sub1, s);
    FUN_1411de330(sub2, s);
    if (version == 8) {
        _14087bd10_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _14087bd10_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_14087bd10

// @f4 0x14087bde0
namespace f4m_14087bde0 {
struct _14087bde0_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _14087bde0_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_1411dad90(void* self, void* s);
    void FUN_14087b730(void* sub, void* s);
    void FUN_1411dd550(void* sub, void* s);
    void FUN_140f3fe10(_14087bde0_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_14087bde0_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _14087bde0_RefObj** out);
    void FUN_14249c4f0(_14087bde0_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _14087bde0_Ptr {
    _14087bde0_RefObj* p;
    _14087bde0_Ptr() : p(0) {}
    ~_14087bde0_Ptr() {
        _14087bde0_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _14087bde0_Owner {
    uint8_t pad0[0x14];
    uint32_t version;
    uint8_t pad1[0x28];
    uint8_t sub1[1];
    uint8_t pad2[0x4f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_14087bde0(void* s);
};

void _14087bde0_Owner::LoadVersionedStream_14087bde0(void* s) {
    FUN_1411dad90(this, s);
    FUN_14087b730(sub1, s);
    FUN_1411dd550(sub2, s);
    if (version == 8) {
        _14087bde0_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _14087bde0_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_14087bde0
