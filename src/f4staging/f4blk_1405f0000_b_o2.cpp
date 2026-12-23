// src/f4staging/f4blk_1405f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405fb040
namespace f4m_1405fb040 {
// src: PC_PDB_2019 0x1405fb040

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();
    uint32_t handleBits;
};

class TESObjectREFR;

template <class T, class Untyped>
class BSPointerHandle : public Untyped {
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle DAT_1438cce04;

template <int IndexBits, int AgeBits>
inline BSUntypedPointerHandle<IndexBits, AgeBits>::BSUntypedPointerHandle()
    : handleBits(DAT_1438cce04.handleBits)
{
}

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

struct TeleportDoor {
    TESObjectREFR* door;
};

struct TeleportPath {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArrayHeapAllocator doorsAlloc;
    BSTArrayBase doorsBase;

    uint32_t GetDoorCount() const { return doorsBase.size; }
    TeleportDoor& GetDoor(uint32_t index) const {
        return static_cast<TeleportDoor*>(doorsAlloc.data)[index];
    }
};

class TESQuestTarget {
public:
    struct REF_DATA {
        ObjectRefHandle GetReference(bool aAllowTeleport) const;
        ObjectRefHandle GetTrackingRef() const;

        TeleportPath _TeleportPath;
    };
};

ObjectRefHandle TESQuestTarget::REF_DATA::GetTrackingRef() const
{
    ObjectRefHandle result;
    if (_TeleportPath.GetDoorCount() > 0) {
        if (_TeleportPath.GetDoor(0).door) {
            result = _TeleportPath.GetDoor(0).door->GetHandle();
        } else {
            result = DAT_1438cce04;
        }
    } else {
        result = GetReference(true);
    }
    return result;
}
}   // namespace f4m_1405fb040

// @f4 0x1405fb3c0
namespace f4m_1405fb3c0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (!arFunctor(*it))
                break;
        }
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

template <class T, class Handle>
inline bool operator==(const BSPointerHandle<T, Handle>& arLhs, const BSPointerHandle<T, Handle>& arRhs)
{
    return arLhs.kHandle.uiBits == arRhs.kHandle.uiBits;
}

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class TESCondition;
class BGSKeyword;

// src: PC_PDB_2019 (TESQuestTarget, 56 bytes)
class TESQuestTarget
{
public:
    // A target reference and its path data.  src: PC_PDB_2019 (TESQuestTarget::REF_DATA: the reference handle at 0x50)
    struct REF_DATA
    {
        char cData[0x50];
        BSPointerHandle<TESObjectREFR> hRef;
    };

    void UpdateTargetRef(TESObjectREFR* apUpdateRef);

    unsigned char cFlags;
    TESCondition* objConditions;
    unsigned int uiTargetAlias;
    BGSKeyword* pKeyword;
    BSTArray<REF_DATA*> TargetA;
};

void FUN_1405fb4a0(TESQuestTarget::REF_DATA* apData, bool abFlag1, bool abFlag4);   // `anonymous namespace'::DeferredBuildPathToTarget

// Rebuilds the path to the target data of the updated reference.
struct UpdateTargetRefFunctor
{
    UpdateTargetRefFunctor(const BSPointerHandle<TESObjectREFR>& arHandle, TESQuestTarget* apTarget) : rHandle(arHandle), pTarget(apTarget) {}
    __forceinline bool operator()(TESQuestTarget::REF_DATA* apData) const
    {
        if (apData->hRef == rHandle)
        {
            FUN_1405fb4a0(apData, (pTarget->cFlags & 1) > 0, (pTarget->cFlags & 4) > 0);
            return false;
        }
        return true;
    }
    const BSPointerHandle<TESObjectREFR>& rHandle;
    TESQuestTarget* pTarget;
};

// src: PC_PDB_2019 0x1405fb3c0
void TESQuestTarget::UpdateTargetRef(TESObjectREFR* apUpdateRef)
{
    if (apUpdateRef)
    {
        const BSPointerHandle<TESObjectREFR> hupdate = apUpdateRef->GetHandle();
        UpdateTargetRefFunctor kFunctor(hupdate, this);
        TargetA.ForEach(kFunctor);
    }
}
}   // namespace f4m_1405fb3c0

// @f4 0x1405fb440
namespace f4m_1405fb440 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1405fb440(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405fb440

// @f4 0x1405fb470
namespace f4m_1405fb470 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1405fb470(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405fb470

// @f4 0x1405fbb70
namespace f4m_1405fbb70 {
void FUN_1405fb980(void* object, uint8_t flag, uint8_t first, uint8_t second);
void FUN_1405fb4a0(void* object, uint8_t first, uint8_t second);

struct ObjectState_1405fbb70
{
    char unk00[0x58];    
    void* unk58;         
    uint8_t unk60;       
};

void FUN_1405fbb70(ObjectState_1405fbb70* object, uint8_t flag, uint8_t first, uint8_t second)
{
    if (!object)
        return;

    FUN_1405fb980(object, flag, first, second);

    if (!flag && object->unk60 == flag)
        return;

    if (object->unk58 != 0)
        return;

    object->unk60 = 0;
    FUN_1405fb4a0(object, first, second);
}
}   // namespace f4m_1405fbb70

// @f4 0x1405fbfb0
namespace f4m_1405fbfb0 {
// The bit-flag callback.  src: reasoned name
extern "C" void FUN_1405fb4a0(void* a1, bool a2, bool a3);

// The owner.  src: reasoned name
struct Self
{
    int* m_p0;            // 0x00
    unsigned char* m_p8;  // 0x08
};

// The compared record.  src: reasoned name
struct Other
{
    char pad000[0x50];
    int m_u50;  // 0x50
};

// Compares the record id and runs the flag callback.
// src: reasoned name
int FUN_1405fbfb0(Self* self, Other* a2)
{
    if (a2->m_u50 == *self->m_p0)
    {
        FUN_1405fb4a0(a2, (unsigned)(*self->m_p8 & 1) > 0, (unsigned)(*self->m_p8 & 4) > 0);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1405fbfb0
