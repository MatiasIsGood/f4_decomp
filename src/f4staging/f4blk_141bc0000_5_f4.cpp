// src/f4staging/f4blk_141bc0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bc5230
namespace f4m_141bc5230 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriShape
{
public:
    NiTriShape(unsigned short usVertices,
               NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
               NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
               NiGeometryData::TPtrAllocation<NiColorA> pkColor,
               NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
               NiGeometryData::DataFlags eNBTMethod,
               unsigned short usTriangles,
               unsigned short* pusTriList);
    virtual ~NiTriShape();

    char triShapeState[0x148];
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther)
    {
        T* pTemp = arOther.pPtr;
        pPtr = pTemp;
        if (pTemp)
            pTemp->IncRef();
    }
    ~BSTSmartPointer();

    T* pPtr;
};

class BSGeometrySegmentSharedData
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    volatile long uiRefCount;
};

class BSGeometrySegmentData
{
public:
    BSGeometrySegmentData(unsigned int auiNumSegments, unsigned int auiNumTriangles, BSTSmartPointer<BSGeometrySegmentSharedData> aspSharedData);

    char segmentState[0x40];
};

class BSSegmentedTriShape : public NiTriShape
{
public:
    BSSegmentedTriShape(unsigned short usVertices,
                        NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                        NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                        NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                        NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                        NiGeometryData::DataFlags eNBTMethod,
                        unsigned short usTriangles,
                        unsigned short* pusTriList,
                        unsigned int auiNumSegments,
                        const BSTSmartPointer<BSGeometrySegmentSharedData>& arspSharedData);
    virtual ~BSSegmentedTriShape();

    BSGeometrySegmentData SegmentData;
};

// src: PC_PDB_2019 0x141bc5230
BSSegmentedTriShape::BSSegmentedTriShape(unsigned short usVertices,
                                         NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                         NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                         NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                                         NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                         NiGeometryData::DataFlags eNBTMethod,
                                         unsigned short usTriangles,
                                         unsigned short* pusTriList,
                                         unsigned int auiNumSegments,
                                         const BSTSmartPointer<BSGeometrySegmentSharedData>& arspSharedData)
    : NiTriShape(usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles, pusTriList),
      SegmentData(auiNumSegments, usTriangles, arspSharedData)
{
}
}   // namespace f4m_141bc5230

// @f4 0x141bc5320
namespace f4m_141bc5320 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141bc5320
{
    explicit ScopedMemoryContext_141bc5320(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141bc5320() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCullingProcess;

class NiAVObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void OnVisible(NiCullingProcess& kCuller);
    char pad8[0x178 - 8];
};

class BSSegmentedTriShape : public NiAVObject
{
public:
    virtual void OnVisible(NiCullingProcess& kCuller);

    uint32_t uiCount178;        // 0x178
    char pad17c[0x184 - 0x17c];
    uint32_t uiCount184;        // 0x184
    char pad188[0x18d - 0x188];
    bool bFlag18d;              // 0x18d
};

// src: PC_PDB_2019 0x141bc5320
void BSSegmentedTriShape::OnVisible(NiCullingProcess& kCuller)
{
    ScopedMemoryContext_141bc5320 scope(0x3f);
    if ((bFlag18d && uiCount184 > 0) || uiCount178 > 0)
        NiAVObject::OnVisible(kCuller);
}
}   // namespace f4m_141bc5320
