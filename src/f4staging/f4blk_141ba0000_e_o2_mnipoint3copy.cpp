// src/f4staging/f4blk_141ba0000_e_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141baef20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141baef20 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 layout (NiGeometryData, size 0x70); Gamebryo 2.6 source NiGeometryData.h
class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0x0000,
        NBT_METHOD_MASK = 0xF000
    };

    template <class T>
    class TPtrAllocation
    {
    public:
        operator bool() const { return m_pData != 0; }
        T& operator[](int iIndex) const { return m_pData[iIndex]; }

        T* m_pData;
    };

    DataFlags GetNormalBinormalTangentMethod() const
    {
        return static_cast<DataFlags>(m_usDataFlags & NBT_METHOD_MASK);
    }

    void SetNormalBinormalTangentMethod(DataFlags eNBTMethod)
    {
        m_usDataFlags = static_cast<unsigned short>((m_usDataFlags & ~NBT_METHOD_MASK) | eNBTMethod);
    }

    void StoreNormalBinormalTangent(DataFlags eNBTMethod);

    void* m_vtable;                     // 0x0
    char m_pad08[8];                    // 0x8
    unsigned short m_usVertices;        // 0x10
    unsigned short m_usID;              // 0x12
    unsigned short m_usDirtyFlags;      // 0x14
    unsigned short m_usDataFlags;       // 0x16
    char m_pad18[0x20];                 // 0x18
    TPtrAllocation<NiPoint3> NormalA;   // 0x38
};

// src: PC_PDB_2019 0x141baef20; Gamebryo 2.6 source NiGeometryData.cpp:122 (StoreNormalBinormalTangent)
void NiGeometryData::StoreNormalBinormalTangent(DataFlags eNBTMethod)
{
    if (GetNormalBinormalTangentMethod() == eNBTMethod)
        return;

    SetNormalBinormalTangentMethod(eNBTMethod);

    if (!NormalA)
        return;

    unsigned int uiFactor = 1;
    if (eNBTMethod != NBT_METHOD_NONE)
        uiFactor = 3;

    unsigned int uiSize = m_usVertices * uiFactor * sizeof(NiPoint3);
    TPtrAllocation<NiPoint3> pkNormal;
    pkNormal.m_pData = static_cast<NiPoint3*>(MemoryManager::Instance().Allocate(uiSize, 4, true));
    TPtrAllocation<NiPoint3> pkSource = NormalA;
    for (unsigned int uiIndex = 0; uiIndex < m_usVertices; uiIndex++)
        pkNormal[uiIndex] = pkSource[uiIndex];

    if (eNBTMethod != NBT_METHOD_NONE)
        memset(&pkNormal[m_usVertices], 0, sizeof(NiPoint3) * m_usVertices * 2);

    NiPoint3* pkOld = NormalA.m_pData;
    MemoryManager::Instance().Deallocate(pkOld, true);
    NormalA = pkNormal;
}
}   // namespace f4m_141baef20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
