// src/f4staging/f4blk_141010000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14101d0d0
namespace f4m_14101d0d0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);

template<class T, class Allocator>
class BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&elements);
    }
};

class CombatCoverSearch;
class CombatPathingDebugData;
class CombatPathingSearchArea;
class CombatCoverSearchDebugData : public CombatObject {
    struct EdgeData;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatPathingDebugData> spPathingDebugData;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTArray<EdgeData, BSTArrayHeapAllocator> ResultArray;
    NiPoint3 ThreatLocation, ThreatAimLocation;
public:
    virtual ~CombatCoverSearchDebugData();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14101d0d0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>::Create() const;
}   // namespace f4m_14101d0d0
