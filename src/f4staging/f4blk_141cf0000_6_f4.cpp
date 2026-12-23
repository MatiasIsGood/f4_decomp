// src/f4staging/f4blk_141cf0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141cf6c40
namespace f4m_141cf6c40 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0();
};

template <class T>
class BSTArray_141cf6c40 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_141cf6c40()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

namespace BSProceduralGeometry
{
    class Geometry
    {
    public:
        ~Geometry() { Clear(); }
        void Clear();

        char pad00[0x50];
    };

    namespace Lightning
    {
        struct Segment;

        class Instance : public Geometry
        {
        public:
            BSTArray_141cf6c40<Segment> Segments;   // 0x50
            char pad68[8];
        };

        struct GenerationParams { void* p; };
        struct ProcessParams { char pad[0x1c]; };
    }
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class BSDynamicTriShape : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && AtomicDecrement(&pObject->m_uiRefCount) == 0)
            pObject->DeleteThis();
    }
    T* m_pObject;
};

class BSTaskJobber
{
public:
    class Task
    {
    public:
        virtual ~Task();
        char pad08[0x18];
    };
};

class __declspec(novtable) BSProceduralLightningTasklet : public BSTaskJobber::Task
{
public:
    virtual ~BSProceduralLightningTasklet();

    BSProceduralGeometry::Lightning::Instance LightningInstance;        // 0x20
    NiPointer<BSDynamicTriShape> spShape;                               // 0x90
    BSProceduralGeometry::Lightning::GenerationParams GenParams;        // 0x98
    BSProceduralGeometry::Lightning::ProcessParams ProcParams;          // 0xa0
    unsigned int uiRefCount;                                            // 0xbc
    bool bComplete;                                                     // 0xc0
};

// src: PC_PDB_2019 0x141cf6c40
BSProceduralLightningTasklet::~BSProceduralLightningTasklet()
{
}
}   // namespace f4m_141cf6c40
