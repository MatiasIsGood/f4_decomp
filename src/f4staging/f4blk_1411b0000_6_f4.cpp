// src/f4staging/f4blk_1411b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411b69b0
namespace f4m_1411b69b0 {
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
extern "C" void FUN_1410122a0(const void* goal, BGSSaveGameBuffer* buf);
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

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t base[0x38];
    float dist;
    uint32_t pad;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_1410122a0(base, buf);
        buf->WriteFloat(dist);
    }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t base[0x18];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        FUN_1411ece80(base, buf);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void SaveGame_1411b69b0(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::SaveGame_1411b69b0(BGSSaveGameBuffer* buf) const {
    {
        SaveWrapper w(buf);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_1411b69b0

// @f4 0x1411b6b00
namespace f4m_1411b6b00 {
class BGSSaveGameBuffer;

struct BSPathingRequest
{
    virtual ~BSPathingRequest();
    long refCount;
};

template <class T>
struct BSTSmartPointer
{
    T* ptr;

    BSTSmartPointer(T* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            delete p;
        }
    }
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& req); // +0x60
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* buffer;
};

inline void SaveRequest(BSPathingStreamWrite& stream, BSPathingRequest* req)
{
    stream.WriteRequest(BSTSmartPointer<BSPathingRequest>(req));
}

class CombatPathingGoalPolicySearchWander
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t unk00[0x30];
};

class CombatPathingSearchPolicyStandard
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t unk00[0x18];
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    BSPathingRequest* spRequest; // 0x00
    GoalPolicy GoalData;         // 0x08
    SearchPolicy SearchData;     // 0x38

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411b6b00
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::SaveGame(
    BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        SaveRequest(stream, spRequest);
    }
    GoalData.SaveGame(apSaveGameBuffer);
    SearchData.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1411b6b00
