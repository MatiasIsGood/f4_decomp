// src/f4staging/f4blk_141180000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1411821e0
namespace f4m_1411821e0 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;

struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
    __forceinline void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }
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
extern "C" void FUN_14116feb0(const void* goal, BGSSaveGameBuffer* buf);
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

class CombatPathingGoalPolicyReturnToCombatArea {};
class CombatPathingSearchPolicyStandard {};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    uint8_t goalPolicy[0x40];
    uint8_t searchPolicy[0x18];

    void SaveGame_1411821e0(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::SaveGame_1411821e0(BGSSaveGameBuffer* buf) const {
    {
        SaveWrapper w(buf);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    FUN_14116feb0(goalPolicy, buf);
    FUN_1411ece80(searchPolicy, buf);
}
}   // namespace f4m_1411821e0

// @f4 0x141182340
namespace f4m_141182340 {
struct _141182340_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _141182340_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_14087bfb0(void* self, void* s);
    void FUN_1411821e0(void* sub, void* s);
    void FUN_1411dd550(void* sub, void* s);
    void FUN_140f3fe10(_141182340_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_141182340_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _141182340_RefObj** out);
    void FUN_14249c4f0(_141182340_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _141182340_Ptr {
    _141182340_RefObj* p;
    _141182340_Ptr() : p(0) {}
    ~_141182340_Ptr() {
        _141182340_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _141182340_Owner {
    uint8_t pad0[0xb8];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub1[1];
    uint8_t pad2[0x5f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_141182340(void* s);
};

void _141182340_Owner::LoadVersionedStream_141182340(void* s) {
    FUN_14087bfb0(this, s);
    FUN_1411821e0(sub1, s);
    FUN_1411dd550(sub2, s);
    if (version == 8) {
        _141182340_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _141182340_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_141182340

// @f4 0x141182420
namespace f4m_141182420 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a5c770;
void FUN_14087c1b0(void* object, void* argument);
void FUN_141182150(void* member, void* argument);
void FUN_140f3fe10(void* local, void* argument);
void FUN_140f3fe30(void* local);
void FUN_1411decc0(void* context, void* object, void** result);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
void FUN_14249c4f0(void* counted);

struct Counted {
    long refCount;
};

struct Handler;

struct HandlerVTable {
    void* slot_00;
    void* slot_01;
    void* slot_02;
    void* slot_03;
    void* slot_04;
    void* slot_05;
    void* slot_06;
    void* slot_07;
    void* slot_08;
    void* slot_09;
    void* slot_0a;
    void* slot_0b;
    void* slot_0c;
    void (*Run)(Handler* self, Counted** result);
};

struct Handler {
    Handler(void* argument) { FUN_140f3fe10(this, argument); }
    ~Handler() { FUN_140f3fe30(this); }

    const HandlerVTable* vtable;
    void* field_08;
};

struct Owner {
    char field_00[0x80];
    int mode;
    char field_84[0x14];
    char field_98[8];
};

// Updates the object from an argument and, in one mode, runs a handler and releases its result.
void FUN_141182420(Owner* owner, void* argument) {
    FUN_14087c1b0(owner, argument);
    FUN_141182150(owner->field_98, argument);
    if (owner->mode == 8) {
        Handler handler(argument);
        Counted* result = 0;
        FUN_1411decc0(DAT_145a5c770, owner, reinterpret_cast<void**>(&result));
        handler.vtable->Run(&handler, &result);
        Counted* counted = result;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            FUN_14249c4f0(counted);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, counted, false);
        }
    }
}
}   // namespace f4m_141182420

// @f4 0x1411824f0
namespace f4m_1411824f0 {
struct _1411824f0_StreamBuf {
    void** vtbl;
    uint8_t pad[8];
    void CallVfn(void* out) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[13])(this, out);
    }
};

struct _1411824f0_RefObj {
    volatile long refCount;
};

extern "C" {
    extern void* DAT_145a5c770;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_14087c1b0(void* self, void* s);
    void FUN_1411821e0(void* sub, void* s);
    void FUN_1411dd550(void* sub, void* s);
    void FUN_140f3fe10(_1411824f0_StreamBuf* buf, void* s);
    void FUN_140f3fe30(_1411824f0_StreamBuf* buf);
    void FUN_1411decc0(void* glob, void* self, _1411824f0_RefObj** out);
    void FUN_14249c4f0(_1411824f0_RefObj* obj);
    void FUN_141b0f450(void* mgr, uint32_t* st);
    void __fastcall FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

struct _1411824f0_Ptr {
    _1411824f0_RefObj* p;
    _1411824f0_Ptr() : p(0) {}
    ~_1411824f0_Ptr() {
        _1411824f0_RefObj* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            FUN_14249c4f0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, r, false);
        }
    }
};

struct _1411824f0_Owner {
    uint8_t pad0[0x80];
    uint32_t version;
    uint8_t pad1[0x14];
    uint8_t sub1[1];
    uint8_t pad2[0x5f];
    uint8_t sub2[1];

    // Loads object fields and optional legacy versioned stream attachment.
    // src: RTTI
    void LoadVersionedStream_1411824f0(void* s);
};

void _1411824f0_Owner::LoadVersionedStream_1411824f0(void* s) {
    FUN_14087c1b0(this, s);
    FUN_1411821e0(sub1, s);
    FUN_1411dd550(sub2, s);
    if (version == 8) {
        _1411824f0_StreamBuf buf;
        FUN_140f3fe10(&buf, s);
        {
            _1411824f0_Ptr ptr;
            FUN_1411decc0(DAT_145a5c770, this, &ptr.p);
            buf.CallVfn(&ptr.p);
        }
        FUN_140f3fe30(&buf);
    }
}
}   // namespace f4m_1411824f0

// @f4 0x1411825d0
namespace f4m_1411825d0 {
class BGSSaveGameBuffer;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

class BSPathingSolution {
public:
    volatile long refCount;
};
void FUN_14249c4f0(BSPathingSolution*) throw();

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R> class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
        }
    }
    T* pObject;
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite() throw();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void WriteSmartPointer(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPointer) throw();   // slot 13
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) throw();
    virtual ~PathingStreamSaveGame() throw();

    BGSSaveGameBuffer* pBuffer;
};

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void Slot01();
    virtual void Slot02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    char pad08[0x40 - 0x8];
    int iType;          // 0x40
};

class CombatCoveredPath : public CombatPath
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    char pad48[0x78 - 0x48];
};

class CombatPathingGoalPolicyFindValidLocation {};
class CombatPathingSearchPolicyStandard {};

template <class G, class S> class CombatPathRequestGeneric
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const throw();
    char pad00[0x30];
};

class CombatPathDestinationNone {};

class CombatPathManager
{
public:
    bool GetPath(const CombatPath* apPath, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath) throw();
};
extern CombatPathManager* DAT_145a5c770;

template <class P, class R, class D>
class CombatPathT : public P, public R, public D
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> FVLRequest;

// src: PC_PDB_2019 0x1411825d0
template <>
void CombatPathT<CombatCoveredPath, FVLRequest, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatCoveredPath::SaveGame(apSaveGameBuffer);
    FVLRequest::SaveGame(apSaveGameBuffer);
    if (iType == 8)
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath;
        DAT_145a5c770->GetPath(this, sppath);
        BSPathingStreamWrite& rStream = stream;
        rStream.WriteSmartPointer(sppath);
    }
}
}   // namespace f4m_1411825d0
