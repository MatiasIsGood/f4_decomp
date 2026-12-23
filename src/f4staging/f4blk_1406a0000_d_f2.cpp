// src/f4staging/f4blk_1406a0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406ad060
namespace f4m_1406ad060 {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};

// src: PC_PDB_2019 (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};

extern const BSFixedString kPackageDataFloatTypeName;
extern const float fPackageDataFloatDefault;

// src: PC_PDB_2019 (BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>: the value at 0x10)
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
class BGSPackageDataBasicTemplate : public BGSNamedPackageData<T>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    DataT Data;
};

// Whether the other package data differs from this one (in name, type or value).
// src: PC_PDB_2019 0x1406ad060
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
bool BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<T>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataBasicTemplate* pOther = dynamic_cast<const BGSPackageDataBasicTemplate*>(apCompare);
        bDiffers = !pOther || Data != pOther->Data;
    }
    return bDiffers;
}

template class BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>;
}   // namespace f4m_1406ad060
