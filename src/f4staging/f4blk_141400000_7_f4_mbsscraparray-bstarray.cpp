// src/f4staging/f4blk_141400000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <utility>
#include <float.h>

// @f4 0x1414075f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1414075f0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }
};

class TESObjectREFR;
class BSPathingAvoidNodeArray;

// src: PC_PDB_2019 (BSPathingLocation)
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 (NavMeshSearchFitSphere)
class NavMeshSearchFitSphere
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();

    bool FindClosestLocationForSphere(BSPathingLocation& arStart, float afSearchRadius, float afSphereRadius, BSPathingLocation& arResult,
                                      BSPathingAvoidNodeArray* apAvoidNodeArray, unsigned char aucActorTraversalFlags, bool abAllowWaterTriangles);

    void* pData[52];
};

// src: PC_PDB_2019 (Pathing)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
};

// Pathing::pinstanceS.  src: PC_PDB_2019 (static member)
extern Pathing* DAT_1458cd038;

// Default sphere radius (550.0 in the image; writable data).  src: reasoned
extern float DAT_143748460;

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kFloat = 4,
        kArrayOffset = 10
    };

    TypeInfo() : uiData(0) {}
    TypeInfo(RawType aeType) : uiData(0) { eRawType = aeType; }
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    void SetArray() { eRawType += kArrayOffset; }

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        std::swap(kOld.value, value);
        kOld.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM)
    {
        TypeInfo kType(TypeInfo::kFloat);
        TypeInfo kArrayType(kType);
        kArrayType.SetArray();
        return kArrayType;
    }
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1414075f0
BSScript::ArrayWrapper<float> mem_ObjectReference_GetSafePosition(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, float arg1, float arg2)
{
    BSScript::ArrayWrapper<float> kResult(*apVM);
    float fSearchRadius = arg1 > 0.0f ? arg1 : FLT_MAX;
    float fSphereRadius = arg2 > 0.0f ? arg2 : DAT_143748460;
    NavMeshSearchFitSphere searchFitSphere;
    BSPathingLocation searchStart = DAT_1458cd038->MakePathingLocation(apSelf);
    BSPathingLocation resultLocation(searchStart);
    if (searchFitSphere.FindClosestLocationForSphere(searchStart, fSearchRadius, fSphereRadius, resultLocation, 0, 1, false))
    {
        BSTArray<float, BSScrapArrayAllocator> positionComponentsA;
        positionComponentsA.push_back(resultLocation.Location.x);
        positionComponentsA.push_back(resultLocation.Location.y);
        positionComponentsA.push_back(resultLocation.Location.z);
        kResult.ReplaceArray(positionComponentsA, *apVM);
    }
    return kResult;
}
} // namespace
} // namespace GameScript
}   // namespace f4m_1414075f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
