// src/f4staging/f4blk_140620000_f_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>

// @f4 0x14062f7a0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_14062f7a0 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14062f7a0 (function name, parameter names; no locals listed)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; our own template parameter names are T, Handle and T0; bytes with no
// member names are gaps named by their offset)

class TESObjectREFR;
class bhkWorld;
class TargetEntry;
class ZoneEntry;
struct hknpBodyIdBaseDiscriminant;

// src: PDB 1.10.155 (class template, base, the constructor and assignment declarations; the copy constructor
// copies the base handle's bits): a private stand-in for the flag-only kit header, which declares no
// constructors, so the handle is passed by value in a register instead of by invisible reference.
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle&);
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle(unsigned int);
    BSPointerHandle();

    const BSPointerHandle& operator=(const Handle&);
    const BSPointerHandle& operator=(const BSPointerHandle&);
    const BSPointerHandle& operator=(unsigned int);
};

// src: PDB 1.10.155 (struct, base, members, the constructor declarations and the nested enumeration)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0,
        NUM_PRESETS = 1
    };

    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& b);
    hknpBodyId(Preset p);
    hknpBodyId(int i);
    hknpBodyId(hkFinishLoadedObjectFlag flag);
    hknpBodyId();
};

// src: PDB 1.10.155 (the class template, from its instance bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
// (the parameter name is ours), the constructor with its parameter names, the methods, members at their offsets, the size, 0x20)
template <class T0>
class bhkTTNode
{
public:
    bhkTTNode(T0 ahRef, hknpBodyId aBodyId) : uiFlags(0), pNext(0), BodyId(aBodyId), hRef(ahRef) {}

    virtual ~bhkTTNode() {}

    const bhkTTNode<T0>* QNext() const;
    bhkTTNode<T0>* QNext();
    void SetNext(bhkTTNode<T0>* apNode) { pNext = apNode; }
    void SetFlags(unsigned int auiFlags, bool abTF)
    {
        if (abTF)
            uiFlags |= auiFlags;
        else
            uiFlags &= ~auiFlags;
    }
    unsigned int GetFlags(unsigned int auiFlags) const;
    bhkTTNode<T0>* RemoveFromList(bhkTTNode<T0>* apHead);
    const T0 QReference() const;
    T0 QReference();
    hknpBodyId QBodyId() const;
    const bhkTTNode<T0>* GetEntry(hknpBodyId aBodyId) const;
    bhkTTNode<T0>* GetEntry(hknpBodyId aBodyId);
    const bhkTTNode<T0>* GetEntry(const T0 ahRef) const;
    bhkTTNode<T0>* GetEntry(const T0 ahRef)
    {
        bhkTTNode<T0>* pNode = this;
        while (pNode && pNode->hRef.iBits != ahRef.iBits)
        {
            pNode = pNode->pNext;
        }
        return pNode;
    }

    unsigned int uiFlags;     // 08
    bhkTTNode<T0>* pNext;     // 10
    hknpBodyId BodyId;        // 18
    T0 hRef;                  // 1c
};

// src: PDB 1.10.155 (base, the constructor and its parameter names, the destructor, virtual slots 1 to 2
// (overload groups in descending slot order), member at its offset, the size, 0x28)
class ZoneEntry : public bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    ZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);

    virtual ~ZoneEntry();
    virtual TargetEntry* AddTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
                                   hknpBodyId aBodyId, unsigned int aiFlags, bool& arbAdded);
    virtual void Run(const bhkWorld&, bool&);

    void RemoveTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    TargetEntry* AddTrapTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
                                hknpBodyId aBodyId, unsigned int aiFlags, bool& arbAdded);
    ZoneEntry* QNextEntry();
    ZoneEntry* GetZoneEntry(hknpBodyId aZoneBodyId);
    ZoneEntry* GetZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahZone);
    TargetEntry* GetTargetEntry(hknpBodyId);
    TargetEntry* GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    TargetEntry* QTargetEntryList();
    void EmptyList();
    unsigned int GetObjectCount() const;
    void RemoveTargetEntry(TargetEntry* ahTarget);

    TargetEntry* pTargets;  // 20
};

// src: PDB 1.10.155 (base, the constructor and its parameter names, the destructor, virtual slots 1 to 2,
// members at their offsets, the size, 0x50)
class TargetEntry : public bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    static void* operator new(size_t blocksize)
    {
        return MemoryManager::Instance().Allocate(blocksize, 16, true);
    }

    TargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId)
        : bhkTTNode<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >(ahRef, aBodyId),
          PositionAtHit(hkVector4f::getZero()), VelocityAtHit(hkVector4f::getZero()), eMaterialAtHit(0)
    {
    }

    virtual void Run(const bhkWorld&, ZoneEntry*, bool&);
    virtual void DataSetupFinished(ZoneEntry*, bool);

    static void* operator new(unsigned __int64, void*);
    static void operator delete(void*, void*);
    static void operator delete(void* ptr)
    {
        MemoryManager::Instance().Deallocate(ptr, true);
    }
    const TargetEntry* QNextEntry() const;
    TargetEntry* QNextEntry();
    const TargetEntry* GetTargetEntry(hknpBodyId) const;
    TargetEntry* GetTargetEntry(hknpBodyId);
    const TargetEntry* GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) const;
    TargetEntry* GetTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    void SetHit(bool abTF);
    bool QHit() const;
    void SetPositionAtHit(const hkVector4f& arPos);
    void SetVelocityAtHit(const hkVector4f& arVel);
    void SetMaterialAtHit(const unsigned int aeMat);
    const hkVector4f& QPositionAtHit() const;
    const hkVector4f& QVelocityAtHit() const;
    unsigned int QMaterialAtHit() const;

    hkVector4f PositionAtHit;     // 20
    hkVector4f VelocityAtHit;     // 30
    unsigned int eMaterialAtHit;  // 40
};

// src: PC_PDB_2019 0x14062f7a0
TargetEntry* ZoneEntry::AddTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
                                  hknpBodyId aBodyId, unsigned int aiFlags, bool& arbAdded)
{
    TargetEntry* pEntry = pTargets ? static_cast<TargetEntry*>(pTargets->GetEntry(ahTarget)) : 0;

    arbAdded = (pEntry == 0);

    if (!pEntry)
    {
        pEntry = new TargetEntry(ahTarget, aBodyId);
        pEntry->SetFlags(aiFlags, true);
        pEntry->SetNext(pTargets);
        pTargets = pEntry;
    }

    return pEntry;
}
}   // namespace f4m_14062f7a0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
