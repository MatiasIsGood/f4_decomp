// src/f4staging/f4blk_140760000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140762710
namespace f4m_140762710 {
extern volatile long DAT_145c08e70; // NiRefObject's count of live objects

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }

    uint32_t m_uiRefCount;
};

// The member destroyed by BSNavmeshReferenceObstacleArray's destructor.  src: reasoned
struct BSNavmeshReferenceObstacleArrayMember {
    void* data;
};

// destructor of the member
void FUN_1407620b0(BSNavmeshReferenceObstacleArrayMember* member);

// src: RTTI (BSNavmeshReferenceObstacleArray)
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    virtual ~BSNavmeshReferenceObstacleArray();
    uint8_t unk10[0x8];
    BSNavmeshReferenceObstacleArrayMember member;
};

// src: RTTI (BSNavmeshReferenceObstacleArray vtable, then NiRefObject's)
BSNavmeshReferenceObstacleArray::~BSNavmeshReferenceObstacleArray()
{
    FUN_1407620b0(&member);
}
}   // namespace f4m_140762710

// @f4 0x140762db0
namespace f4m_140762db0 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    uint32_t GetSize() const { return size; }
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& rhs);
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class TESForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetFormEditorID() const;   // slot 0x1d0/8
    char pad08[0x14 - 0x8];
    uint32_t formID;    // 0x14
    uint32_t GetFormID() const { return formID; }
};

class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;
};

extern Pathing* DAT_1458cd038;   // Pathing::pinstanceS

struct NavMeshEntry_140762db0 {
    uint32_t uiNavMeshID;
};

struct ObstacleData_140762db0 {
    char pad00[0x128];
    BSTArray<NavMeshEntry_140762db0*> NavMeshArray;   // 0x128
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    char pad10[0x18 - 0x10];
    BSTArray<ObstacleData_140762db0*> ObstacleArray;   // 0x18
};

class DebugTextPrinter_140762db0 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void Print(int a, int b, const char* format, ...);   // slot 0x30/8
};

namespace BSContainer {
enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

class DebugTextPrinterFunctor {
public:
    BSContainer::ForEachResult FUN_140762db0(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> arspArray);
    DebugTextPrinter_140762db0* pPrinter;
};

// src: PC_PDB_2019 0x140762db0  `anonymous namespace'::DebugTextPrinterFunctor::operator()
BSContainer::ForEachResult DebugTextPrinterFunctor::FUN_140762db0(unsigned int auiFormID, NiPointer<BSNavmeshReferenceObstacleArray> arspArray)
{
    TESForm* pform = DAT_1458cd038->GetFormByNumericID(auiFormID);
    if (pform)
        pPrinter->Print(1, 3, "Reference: %s(%08x)", pform->GetFormEditorID(), pform->GetFormID());
    for (uint32_t i = 0; i < arspArray->ObstacleArray.GetSize(); ++i) {
        for (uint32_t j = 0; j < arspArray->ObstacleArray[i]->NavMeshArray.GetSize(); ++j)
            pPrinter->Print(1, 3, "Navmesh %08x", arspArray->ObstacleArray[i]->NavMeshArray[j]->uiNavMeshID);
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140762db0
