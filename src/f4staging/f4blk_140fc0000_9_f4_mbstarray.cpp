// src/f4staging/f4blk_140fc0000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include <new>

// @f4 0x140fc9330
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140fc9330 {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            ::new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiAfter = size - auiIndex - auiCount;
        const uint32_t uiMove = uiAfter < auiCount ? uiAfter : auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop (the verified body of 0x140fc9740's unit).
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR: TESForm, BSHandleRefObject at 0x20; the virtual functions after TESForm's are
// numbered up to the one this function calls)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual074();   // slot 74
    virtual void Virtual075();   // slot 75
    virtual void Virtual076();   // slot 76
    virtual void Virtual077();   // slot 77
    virtual void Virtual078();   // slot 78
    virtual void Virtual079();   // slot 79
    virtual void Virtual080();   // slot 80
    virtual void Virtual081();   // slot 81
    virtual void Virtual082();   // slot 82
    virtual void Virtual083();   // slot 83
    virtual void Virtual084();   // slot 84
    virtual void Virtual085();   // slot 85
    virtual void Virtual086();   // slot 86
    virtual void Virtual087();   // slot 87
    virtual void Virtual088();   // slot 88
    virtual void Virtual089();   // slot 89
    virtual void Virtual090();   // slot 90
    virtual void Virtual091();   // slot 91
    virtual void Virtual092();   // slot 92
    virtual void Virtual093();   // slot 93
    virtual void Virtual094();   // slot 94
    virtual void Virtual095();   // slot 95
    virtual void Virtual096();   // slot 96
    virtual void Virtual097();   // slot 97
    virtual void Virtual098();   // slot 98
    virtual void Virtual099();   // slot 99
    virtual void Virtual100();   // slot 100
    virtual void Virtual101();   // slot 101
    virtual void Virtual102();   // slot 102
    virtual void Virtual103();   // slot 103
    virtual void Virtual104();   // slot 104
    virtual void Virtual105();   // slot 105
    virtual void Virtual106();   // slot 106
    virtual void Virtual107();   // slot 107
    virtual void Virtual108();   // slot 108
    virtual void Virtual109();   // slot 109
    virtual void Virtual110();   // slot 110
    virtual void Virtual111();   // slot 111
    virtual void Virtual112();   // slot 112
    virtual void Virtual113();   // slot 113
    virtual void Virtual114();   // slot 114
    virtual void Virtual115();   // slot 115
    virtual void Virtual116();   // slot 116
    virtual void Virtual117();   // slot 117
    virtual void Virtual118();   // slot 118
    virtual void Virtual119();   // slot 119
    virtual void Virtual120();   // slot 120
    virtual void Virtual121();   // slot 121
    virtual void Virtual122();   // slot 122
    virtual void Virtual123();   // slot 123
    virtual void Virtual124();   // slot 124
    virtual void Virtual125();   // slot 125
    virtual void Virtual126();   // slot 126
    virtual void Virtual127();   // slot 127
    virtual void Virtual128();   // slot 128
    virtual void Virtual129();   // slot 129
    virtual void Virtual130();   // slot 130
    virtual void Virtual131();   // slot 131
    virtual void Virtual132();   // slot 132
    virtual void Virtual133();   // slot 133
    virtual void Virtual134();   // slot 134
    virtual void Virtual135();   // slot 135
    virtual void Virtual136();   // slot 136
    virtual void Virtual137();   // slot 137
    virtual void Virtual138();   // slot 138
    virtual void Virtual139();   // slot 139
    virtual void Virtual140();   // slot 140
    virtual void Virtual141();   // slot 141
    virtual void Virtual142();   // slot 142
    virtual void Virtual143();   // slot 143
    virtual void Virtual144();   // slot 144
    virtual void Virtual145();   // slot 145
    virtual void Virtual146();   // slot 146
    virtual void Virtual147();   // slot 147
    virtual void Virtual148();   // slot 148
    virtual void Virtual149();   // slot 149
    virtual void Virtual150();   // slot 150
    virtual void Virtual151();   // slot 151
    virtual void Virtual152();   // slot 152
    virtual void Virtual153();   // slot 153
    virtual void Virtual154();   // slot 154
    virtual void Virtual155();   // slot 155
    virtual void Virtual156();   // slot 156
    virtual void Virtual157();   // slot 157
    virtual void Virtual158();   // slot 158
    virtual void Virtual159();   // slot 159
    virtual void Virtual160();   // slot 160
    virtual void Virtual161();   // slot 161
    virtual void Virtual162();   // slot 162
    virtual void Virtual163();   // slot 163
    virtual void Virtual164();   // slot 164
    virtual void Virtual165();   // slot 165
    virtual void Virtual166();   // slot 166
    virtual void Virtual167();   // slot 167
    virtual void Virtual168();   // slot 168
    virtual void Virtual169();   // slot 169
    virtual void Virtual170();   // slot 170
    virtual void Virtual171();   // slot 171
    virtual void Virtual172();   // slot 172
    virtual void Virtual173();   // slot 173
    virtual void Virtual174();   // slot 174
    virtual void Virtual175();   // slot 175
    virtual void Virtual176();   // slot 176
    virtual void Virtual177();   // slot 177
    virtual void Virtual178();   // slot 178
    virtual void Virtual179();   // slot 179
    virtual void Virtual180();   // slot 180
    virtual void Virtual181();   // slot 181
    virtual void Virtual182();   // slot 182
    virtual void Virtual183();   // slot 183
    virtual void Virtual184();   // slot 184
    virtual void Virtual185();   // slot 185
    virtual void Virtual186();   // slot 186
    virtual void Virtual187();   // slot 187
    virtual void Virtual188();   // slot 188
    virtual void Virtual189();   // slot 189
    virtual void Virtual190();   // slot 190
    virtual void Virtual191();   // slot 191
    virtual void Virtual192();   // slot 192
    virtual void Virtual193();   // slot 193
    virtual void Virtual194();   // slot 194
    virtual void Virtual195();   // slot 195
    virtual void Virtual196();   // slot 196
    virtual void Virtual197();   // slot 197
    virtual void Virtual198();   // slot 198
    virtual void Virtual199();   // slot 199
    virtual void Virtual200();   // slot 200
    virtual void Virtual201();   // slot 201
    virtual void Virtual202();   // slot 202
    virtual void Virtual203();   // slot 203
    virtual void Virtual204();   // slot 204
    virtual void Virtual205();   // slot 205
    virtual void Virtual206();   // slot 206
    virtual void Virtual207();   // slot 207
    virtual void Virtual208();   // slot 208
    virtual void Virtual209();   // slot 209
    virtual void Virtual210();   // slot 210
    virtual void Virtual211();   // slot 211
    virtual void Virtual212();   // slot 212
    virtual void Virtual213();   // slot 213
    virtual void Virtual214();   // slot 214
    virtual void Virtual215();   // slot 215
    virtual void Virtual216();   // slot 216
    virtual void Virtual217();   // slot 217
    virtual void Virtual218();   // slot 218
    virtual void Virtual219();   // slot 219
    virtual void Virtual220();   // slot 220
    virtual bool IsLimitedProjectile() const;   // slot 221 (+0x6e8)  src: reasoned name (the manager keeps such projectiles in its limited list)

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool FUN_1403f4da0() const;   // src: PC_PDB_2019 (TESObjectREFR::GetPersistFlagValue; no map name)

    char cPad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;     // 0xb8
    char cPad0c0[0x110 - 0xc0];
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    void RemoveReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(unsigned int auiFormID);
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueSet3DNull(TESObjectREFR* apRef);
};

namespace DeferredDeleter
{
void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle);
}

extern TESDataHandler* DAT_1458cf080;        // TESDataHandler's singleton
extern TaskQueueInterface* DAT_145ac64f0;    // TaskQueueInterface's singleton
extern const unsigned int DAT_143727830;     // the most limited projectiles kept (a setting's value; no map name)

struct RunAnimationsParams;

// src: PC_PDB_2019 (Projectile; the impacts array and the flags)
class Projectile : public TESObjectREFR
{
public:
    class Manager;

    // src: PC_PDB_2019 (Projectile::WobbleControl, 0x40 bytes)
    class WobbleControl
    {
    public:
        bool Update();

        char cData[0x40];
    };

    void Kill();

    BSTArray<unsigned char, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    char cPad128[0x260 - 0x128];
    unsigned __int64 uiFlags;                                  // 0x260
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object, kept alive while the handle is valid)
template <class Interface>
class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
{
public:
    // Q14: the initializer's store is repeated after the count, as in the game's copies (verified form of 0x14075fae0)
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& arOther) : pObject(arOther.pObject)
    {
        Projectile* p = arOther.pObject;
        if (p)
            p->IncRefCount();
        pObject = p;
    }
    ~BSPointerHandleSmartPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    Projectile* get() const { return pObject; }
    Projectile* operator->() const { return pObject; }
    operator Projectile*() const { return pObject; }

    Projectile* pObject;
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;

// Kept out of line for this element type in the game (its own entry in the map).
template <>
void BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::RemoveFast(uint32_t auiIndex, uint32_t auiCount);

namespace
{
void DoUpdate(Projectile* apProjectile, RunAnimationsParams& arParams);
}

// src: PC_PDB_2019 (BSTSingletonSDM<T, Op>: the singleton base; its byte is not read here)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned char unk00;
};

struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (Projectile::Manager)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Update(RunAnimationsParams& arParams);

    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> UnlimitedA;  // 0x08
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> LimitedA;    // 0x20
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> PendingA;    // 0x38
    BSSpinLock ProjectileLock;                                  // 0x50
    BSTArray<WobbleControl, BSTArrayHeapAllocator> WobbleA;     // 0x58
};

// src: PC_PDB_2019 (<lambda_18394d3d1f885d14bf03714a86260bdf>: the pending-list functor; captures this)
class lambda_18394d3d1f885d14bf03714a86260bdf
{
public:
    Projectile::Manager* pThis;
};

// src: PC_PDB_2019 (<lambda_d5e3f59cd69cc32662d089f97067228f>: the limited-list functor; captures this and the parameters)
struct lambda_d5e3f59cd69cc32662d089f97067228f
{
    Projectile::Manager* pThis;
    RunAnimationsParams& rParams;
};

// src: reasoned name (the test the pending-list functor makes too): gone from its cell, or finished
inline bool IsFinished(const Projectile* apProjectile)
{
    return !apProjectile->pParentCell
           || (static_cast<bool>((apProjectile->uiFlags >> 25) & 1)
               && (apProjectile->ImpactsA.size == 0 || static_cast<bool>((apProjectile->uiFlags >> 22) & 1)));
}

// The two list functors' instances are kept out of line in the game (their own entries in the map).
template <>
template <>
void BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::ConditionalRemove<lambda_18394d3d1f885d14bf03714a86260bdf>(
    const lambda_18394d3d1f885d14bf03714a86260bdf& aFunctor, bool abRemoveFast);
template <>
template <>
void BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_d5e3f59cd69cc32662d089f97067228f>(
    const lambda_d5e3f59cd69cc32662d089f97067228f& aFunctor, bool abRemoveFast);

// src: PC_PDB_2019 0x140fc9330
void Projectile::Manager::Update(RunAnimationsParams& arParams)
{
    MemoryContextScope kContext(0x6a);
    BSAutoLock<BSSpinLock> kLock(ProjectileLock);
    const lambda_18394d3d1f885d14bf03714a86260bdf kPendingFunctor = { this };
    PendingA.ConditionalRemove(kPendingFunctor, true);
    const lambda_d5e3f59cd69cc32662d089f97067228f kLimitedFunctor = { this, arParams };
    LimitedA.ConditionalRemove<const lambda_d5e3f59cd69cc32662d089f97067228f>(kLimitedFunctor, false);
    // Q14: the unlimited list's ConditionalRemove (the body above) with its lambda written out in place, the lambda's
    // kContinue result kept in eResult: VS2012 will not inline the lambda's call operator here (the game does; with
    // __forceinline on the call operator and on ConditionalRemove the bytes are the same)
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::iterator it = UnlimitedA.begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != UnlimitedA.end() && eResult == BSContainer::kContinue)
    {
        bool bshouldDelete = false;
        Projectile* pProjectile = it->get();
        if (!pProjectile)
        {
            bshouldDelete = true;
        }
        else if (IsFinished(pProjectile))
        {
            if (DAT_1458cf080->IsFormIDCreated(pProjectile->iFormID) && !pProjectile->FUN_1403f4da0())
            {
                if (pProjectile->pParentCell)
                    pProjectile->pParentCell->RemoveReference(pProjectile);
                DAT_145ac64f0->QueueSet3DNull(pProjectile);
                DeferredDeleter::Add(pProjectile->GetHandle());
            }
            bshouldDelete = true;
        }
        else if (pProjectile->IsLimitedProjectile())
        {
            LimitedA.Add(*it);
            if (LimitedA.size > DAT_143727830)
            {
                ProjectilePtr spOldest(LimitedA[0]);
                if (spOldest.get())
                {
                    spOldest->Kill();
                    LimitedA.Remove(0, 1);
                }
            }
            bshouldDelete = true;
        }
        else
        {
            DoUpdate(*it, arParams);
        }
        eResult = BSContainer::kContinue;
        if (bshouldDelete)
            it = UnlimitedA.RemoveFast(it);
        else
            ++it;
    }
    WobbleA.ConditionalRemove(
        [](Projectile::WobbleControl& arWobble, bool& abShouldDelete) -> BSContainer::ForEachResult
        {
            abShouldDelete = !arWobble.Update();
            return BSContainer::kContinue;
        },
        true);
}
}   // namespace f4m_140fc9330
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
