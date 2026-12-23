// src/f4staging/f4blk_1408b0000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1408b74a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1408b74a0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern long DAT_145c08e70;   // NiRefObject::ms_uiObjects

// src: PC_PDB_2019 (NiRefObject: its inline constructor counts the live objects)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSFixedString constructors)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);

    void* pData;
};

extern unsigned int DAT_1458d4178;   // the first-use flags of the empty string below
extern BSFixedString DAT_1458d4170;  // "empty"; src: PC_PDB_2019 data names
extern const char DAT_142c4bb83[];   // ""
void __cdecl FUN_142b57d10();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The pointer held at 0x10 (its real type is not in the facts): starts out null.
template <class T>
class NullPointer
{
public:
    NullPointer() : pObject(0) {}

    T* pObject;
};

// src: PC_PDB_2019 (CombatObjectBase)
class CombatObjectBase : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatCoveredPathDebugData; field names assumed)
class CombatCoveredPathDebugData : public CombatObjectBase
{
public:
    explicit CombatCoveredPathDebugData(const BSFixedString& arName = QEmptyString()) : strName(arName) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    NullPointer<void> spPath;        // 0x10
    BSTArray<void*> PointsA;         // 0x18
    BSFixedString strName;           // 0x30
};

// src: PC_PDB_2019 (BSTDerivedCreator<T, Base>::Create)
template <class Base>
class IBSTCreator
{
public:
    virtual Base* Create() const = 0;
};

template <class T, class Base>
class BSTDerivedCreator : public IBSTCreator<Base>
{
public:
    virtual Base* Create() const;
};

// Creates a covered-path debug data object.
// src: PC_PDB_2019 0x1408b74a0
template <>
CombatObjectBase* BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>::Create() const
{
    return new CombatCoveredPathDebugData;
}
}   // namespace f4m_1408b74a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
