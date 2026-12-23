// src/f4staging/f4blk_1400d0000_f_f4_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include <windows.h>

// @f4 0x1400df500
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1400df500 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400df500 Shared/ExtraData/MultiBoundMarkerData.cpp
typedef BSUntypedPointerHandle<21,5> RefBits;
// A nontrivial copy makes a by-value handle indirect in the original ABI.
template<> class BSPointerHandle<TESObjectREFR, RefBits> : public RefBits
{
public:
    BSPointerHandle(const BSPointerHandle& other) : RefBits(other) {}
};
typedef BSPointerHandle<TESObjectREFR, RefBits> RefHandle;
template<class T> class NiPointer
{
    T* m_pObject;
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* p)
    {
        T* old = m_pObject;
        if (old != p)
        {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};
// Library L0582 (KKdevo), checked against the retained non-const lookup at 0x14000ab60.
template<class H> class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<RefBits> {};
extern "C" HandleManager::Entry DAT_1438cd030[];
template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T,RefBits>&, NiPointer<T>&);
};
template<class T,class M>
bool BSPointerHandleManagerInterface<T,M>::GetSmartPointer(BSPointerHandle<T,RefBits>& handle,NiPointer<T>& result)
{
    const unsigned bits = handle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        const HandleManager::Entry& entry = DAT_1438cd030[index];
        result = static_cast<T*>(entry.spPointer.operator->());
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (result->BSHandleRefObject::GetRefCount() >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
        result = 0;
    return result != 0;
}

class TES
{
public:
    static bool LineVsRect(const tagRECT&, const NiPoint3&, const NiPoint3&, NiPoint3&);
};
extern "C" TESBoundObject *DAT_1459d6ef0, *DAT_1459d6f00;
extern "C" const NiPoint3& FUN_1404807a0(TESObjectREFR*); // GetMultiBoundHalfExtent
extern "C" NiMatrix3& FUN_140408790(const TESObjectREFR*, NiMatrix3&); // GetOrientation

class MultiBoundMarkerData
{
    NiPoint3 HalfExtents;
public:
    static bool MultiBoundIntersectsCell(RefHandle ahRef, int aiCellX, int aiCellY);
};
static_assert(sizeof(RefHandle)==4 && sizeof(TESObjectREFR)==272 && sizeof(NiMatrix3)==48, "Reference geometry");
static __forceinline NiPoint3 axis(const NiPoint4& row, float extent)
{
    return NiPoint3(row.v.x,row.v.y,row.v.z)*extent;
}
bool MultiBoundMarkerData::MultiBoundIntersectsCell(RefHandle ahRef, int aiCellX, int aiCellY)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef,spref);
    if (!spref || (spref->data.pObjectReference != DAT_1459d6ef0 && spref->data.pObjectReference != DAT_1459d6f00))
        return false;

    RECT cellrect;
    cellrect.left = aiCellX * 4096;
    cellrect.bottom = aiCellY * 4096;
    cellrect.right = cellrect.left + 4096;
    cellrect.top = cellrect.bottom + 4096;
    const NiPoint3 extent = FUN_1404807a0(spref);
    const NiPoint3 center = spref->data.Location;
    NiMatrix3 rot;
    FUN_140408790(spref,rot);
    const NiPoint3 x = axis(rot.m_pEntry[0],extent.x);
    const NiPoint3 y = axis(rot.m_pEntry[1],extent.y);
    const NiPoint3 z = axis(rot.m_pEntry[2],extent.z);
    NiPoint3 boundverts[8];
    boundverts[0] = center+x+y+z;
    boundverts[1] = center+x+y-z;
    boundverts[2] = center+x-y+z;
    boundverts[3] = center+x-y-z;
    boundverts[4] = center-x+y+z;
    boundverts[5] = center-x+y-z;
    boundverts[6] = center-x-y+z;
    boundverts[7] = center-x-y-z;

    char vertconn[8][4] = {
        {0,1,2,4}, {3,1,2,7}, {5,1,4,7}, {6,2,4,7}
    };
    NiPoint3 ignore;
    for (int i=0; i<4; ++i)
    {
        const NiPoint3 startpt = boundverts[vertconn[i][0]];
        for (int j=1; j<4; ++j)
        {
            const NiPoint3 endpt = boundverts[vertconn[i][j]];
            if (TES::LineVsRect(cellrect,startpt,endpt,ignore))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_1400df500
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
