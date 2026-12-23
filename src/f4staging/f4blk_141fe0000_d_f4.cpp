// src/f4staging/f4blk_141fe0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141fed4e0
namespace f4m_141fed4e0 {
struct hkcdPlanarCsgOperand : hkReferencedObject {};
struct hkcdConvexCellsTree3D;
struct hkcdConvexCellsTree2D;
struct hkcdBspBooleanImpl {
    hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;
    hkcdConvexCellsTree3D* m_regions;
    hkcdConvexCellsTree2D* m_regions2d;
    bool m_swapInputTrees;
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];
    hkcdBspBooleanImpl();
};
// src: PC_PDB_2019 0x141fed4e0
hkcdBspBooleanImpl::hkcdBspBooleanImpl() : m_operandToMerge(0), m_regions(0), m_regions2d(0)
{
    m_result[0] = 0;
    m_result[1] = 0;
}
}   // namespace f4m_141fed4e0

// @f4 0x141fed690
namespace f4m_141fed690 {
class hkReferencedObject
{
public:
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void deleteThisReferencedObject() const {}

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    ~hkRefPtr()
    {
        T* ptr = m_pntr;
        if (ptr != 0 && ptr->m_referenceCount != 0)
        {
            long* word = (long*)&ptr->m_memSizeAndFlags;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                ptr->deleteThisReferencedObject();
            }
        }
        m_pntr = 0;
    }
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
};

class hkcdConvexCellsTree3D;
class hkcdConvexCellsTree2D;

class hkcdBspBooleanImpl
{
public:
    hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;
    hkcdConvexCellsTree3D* m_regions;
    hkcdConvexCellsTree2D* m_regions2d;
    bool m_swapInputTrees;
    unsigned char pad19[7];
    hkRefPtr<const hkcdPlanarCsgOperand> m_result[2];

    ~hkcdBspBooleanImpl();
};

// src: PC_PDB_2019 0x141fed690
hkcdBspBooleanImpl::~hkcdBspBooleanImpl()
{
}
}   // namespace f4m_141fed690
