// src/f4staging/f4blk_141bc0000_d_o2_mbsscraparray-bstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x141bcd670
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141bcd670 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiPoint4 {
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    void ComputeFromData(int iQuantity, const NiPoint3* pkData) throw();
    void Update(const NiBound& kBound, const NiTransform& kXform) throw();

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject {
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) throw()
    {
        InitialReserve(auiReserve);
    }
    ~BSTArray() throw()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& aItem) throw()
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }

private:
    bool InitialReserve(uint32_t auiCount) throw()
    {
        return BSTArrayBase::InitialReserve(Functor(this), auiCount, sizeof(T));
    }
    uint32_t AddUninitialized() throw()
    {
        return BSTArrayBase::AddUninitialized(Functor(this), this->capacity, sizeof(T));
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve) throw() : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

class NiSkinData : public NiObject {
public:
    class BoneVertData {
    public:
        uint16_t m_usVert;
        float m_fWeight;
    };

    class BoneData {
    public:
        NiTransform m_kSkinToBone;
        NiBound m_kBound;
        BoneVertData* m_pkBoneVertData;
        uint16_t m_usVerts;
    };

protected:
    void ComputeBoneBounds(const NiPoint3* pkVerts) throw();

    NiTransform m_kRootParentToSkin;
    BoneData* m_pkBoneData;
    unsigned int m_uiBones;
};

// src: PC_PDB_2019 0x141bcd670
void NiSkinData::ComputeBoneBounds(const NiPoint3* pkVerts) throw()
{
    for (unsigned int i = 0; i < m_uiBones; i++) {
        unsigned int uiVerts = m_pkBoneData[i].m_usVerts;
        if (uiVerts == 0)
            continue;

        BSScrapArray<NiPoint3> verts(uiVerts);
        for (unsigned int j = 0; j < uiVerts; j++)
            verts.Add(pkVerts[m_pkBoneData[i].m_pkBoneVertData[j].m_usVert]);

        m_pkBoneData[i].m_kBound.ComputeFromData(uiVerts, static_cast<NiPoint3*>(verts.data));
        m_pkBoneData[i].m_kBound.Update(m_pkBoneData[i].m_kBound, m_pkBoneData[i].m_kSkinToBone);
    }
}
}   // namespace f4m_141bcd670
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
