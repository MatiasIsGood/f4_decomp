// src/f4staging/f4blk_141020000_8_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141028eb0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141028eb0 {
#define BSTARRAY_SPECIAL_MEMBERS


class Actor;
class HandleManager;

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
            this->size = 0;
    }
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiAllocSize, sizeof(T));
    }
    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& rhs) { uiHandle = rhs.uiHandle; return *this; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern unsigned int DAT_1438cce04;   // the value of an invalid handle

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // An object whose reference count (low 10 bits) is zero gets the invalid handle; otherwise one is made.
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff)) {
            BSPointerHandle<T> hNone;
            hNone.uiHandle = DAT_1438cce04;
            return hNone;
        }
        return CreateHandle(apObject);
    }
};

extern float DAT_145ac7a08;          // the current AI time

// Only the size (0x20) matters here: Actor reaches its handle count through the second base.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles; // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;      // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;   // 0x1A
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long uiRefCount;   // 0x08; the low 10 bits are the reference count
};

class BSHandleRefObject : public NiRefObject
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

// One target of a combat group (size 0xD0); only the fields this function reads are named.
struct CombatTarget
{
    BSPointerHandle<Actor> hTarget;   // 0x00 (name is a guess)
    unsigned int uiUnknown04;         // meaning unknown
    uint64_t uiUnknown08;             // meaning unknown
    uint64_t uiUnknown10;             // meaning unknown
    uint64_t uiUnknown18;             // meaning unknown
    uint64_t uiUnknown20;             // meaning unknown
    uint64_t uiUnknown28;             // meaning unknown
    uint64_t uiUnknown30;             // meaning unknown
    uint64_t uiUnknown38;             // meaning unknown
    uint64_t uiUnknown40;             // meaning unknown
    NiPoint3 LastSeenLocation;        // 0x48 (name is a guess)
    unsigned int uiUnknown54;         // meaning unknown
    uint64_t uiUnknown58;             // meaning unknown
    uint64_t uiUnknown60;             // meaning unknown
    uint64_t uiUnknown68;             // meaning unknown
    uint64_t uiUnknown70;             // meaning unknown
    uint64_t uiUnknown78;             // meaning unknown
    uint64_t uiUnknown80;             // meaning unknown
    uint64_t uiUnknown88;             // meaning unknown
    uint64_t uiUnknown90;             // meaning unknown
    uint64_t uiUnknown98;             // meaning unknown
    uint64_t uiUnknownA0;             // meaning unknown
    float fLastSeenTimeStamp;         // 0xA8 (name is a guess)
    unsigned int uiUnknownAC;         // meaning unknown
    uint64_t uiUnknownB0;             // meaning unknown
    uint64_t uiUnknownB8;             // meaning unknown
    uint64_t uiUnknownC0;             // meaning unknown
    uint64_t uiUnknownC8;             // meaning unknown
};

// src: PC_PDB_2019 (class layout; only the fields up to TargetArray)
class CombatGroup
{
public:
    void BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arLastSeenLocationArray,
                                          float afMaxTime, Actor* apIgnoreActor) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
};

// src: PC_PDB_2019 0x141028eb0
void CombatGroup::BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator>& arLastSeenLocationArray,
                                                   float afMaxTime, Actor* apIgnoreActor) const
{
    arLastSeenLocationArray.Clear();
    arLastSeenLocationArray.SetAllocSize(TargetArray.size);

    BSPointerHandle<Actor> hignoreActor;
    hignoreActor = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apIgnoreActor);
    for (unsigned int i = 0; i < TargetArray.size; ++i) {
        const CombatTarget& kTarget = TargetArray[i];
        if (DAT_145ac7a08 - kTarget.fLastSeenTimeStamp >= afMaxTime || kTarget.hTarget.uiHandle == hignoreActor.uiHandle)
            continue;
        arLastSeenLocationArray.Add(kTarget.LastSeenLocation);
    }
}
}   // namespace f4m_141028eb0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
