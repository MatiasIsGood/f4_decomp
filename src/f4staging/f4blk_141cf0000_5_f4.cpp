// src/f4staging/f4blk_141cf0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141cf5700
namespace f4m_141cf5700 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

class NiAVObject;
class NiInterpolator;
class NiShadeProperty;
class BSDynamicTriShape;
class BSProceduralLightningTasklet;
struct BSProceduralGeomEvent;

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

class NiObject {
public:
    virtual ~NiObject();

    uint32_t m_uiRefCount;
};

class NiTimeController : public NiObject {
public:
    uint16_t m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiAVObject* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiInterpController : public NiTimeController {
protected:
    NiInterpController();
};

struct EventSinkArray {
    EventSinkArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSProceduralGeometry {
namespace Lightning {

// The PDB places this member at +0xb0 after an 8-byte member at +0xa0: the type is 16-byte aligned.
class __declspec(align(16)) Instance {
public:
    Instance();

    uint32_t uiBranchCount;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float fStartX;
    float fStartY;
    float fStartZ;
    uint32_t unk3c;
    bool bDirty;
    void* unk48;
    BSTArrayHeapAllocator branchAllocator;
    BSTArrayBase branchBase;
};

struct GenerationParams {
    GenerationParams() : uiSeed(0), usBranches(0) {}

    uint32_t uiSeed;
    uint16_t usBranches;
};

struct ProcessParams {
    ProcessParams()
        : pData(0), uiFlags(0), fScaleX(1.0f), fOffset(0.0f), fScaleY(1.0f),
          bAnimate(false), bMutate(false), bFade(false), bVisible(true) {}

    void* pData;
    uint32_t uiFlags;
    float fScaleX;
    float fOffset;
    float fScaleY;
    bool bAnimate;
    bool bMutate;
    bool bFade;
    bool bVisible;
};

}
}

class BSProceduralLightningController : public NiInterpController, public BSTEventSource<BSProceduralGeomEvent> {
public:
    BSProceduralLightningController();
    virtual ~BSProceduralLightningController();

    NiPointer<BSDynamicTriShape> spShape;
    BSProceduralGeometry::Lightning::Instance LightningInstance;
    NiPointer<NiShadeProperty> spShaderProperty;
    NiPointer<NiInterpolator> InterpolatorA[9];
    BSProceduralGeometry::Lightning::GenerationParams GenParams;
    BSProceduralGeometry::Lightning::ProcessParams ProcParams;
    BSProceduralLightningTasklet* pTasklet;
    bool bPreviousGenerationVal;
    bool bPreviousMutationVal;
};

// src: PC_PDB_2019 0x141cf5700
BSProceduralLightningController::BSProceduralLightningController()
    : pTasklet(0), bPreviousGenerationVal(false), bPreviousMutationVal(false) {
}
}   // namespace f4m_141cf5700

// @f4 0x141cf5830
namespace f4m_141cf5830 {
// BSTArray base destructors, not yet declared in the shared header.
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }

    T* m_pObject;
};

class BSDynamicTriShape : public NiRefObject {};
class NiShadeProperty : public NiRefObject {};
class NiInterpolator : public NiRefObject {};

template <class T>
class BSTArray {
public:
    ~BSTArray()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }

    BSTArrayHeapAllocator heap;  // +0x00
    BSTArrayBase base;           // +0x10
};

class BSProceduralGeomEvent;

template <class Event>
class BSTEventSource {
public:
    ~BSTEventSource();

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

class NiTimeController {
public:
    virtual ~NiTimeController();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class NiInterpController : public NiTimeController {};

class BSProceduralLightningTasklet {
public:
    virtual ~BSProceduralLightningTasklet();

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t unkb8;
    volatile long iRefCount;  // +0xbc
};

namespace BSProceduralGeometry {
class Geometry {
public:
    ~Geometry() { Clear(); }
    void Clear();

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    bool bDirty;  // +0x40
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint32_t unk44;
    uint64_t unk48;
};

namespace Lightning {
class Instance : public Geometry {
public:
    BSTArray<void*> Segments;  // +0x50
    uint64_t unk68;
};

struct GenerationParams {
    uint64_t unk0;
};

struct ProcessParams {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
};
}  // namespace Lightning
}  // namespace BSProceduralGeometry

class BSProceduralLightningController : public NiInterpController, public BSTEventSource<BSProceduralGeomEvent> {
public:
    virtual ~BSProceduralLightningController();

    NiPointer<BSDynamicTriShape> spShape;                          // +0xa0
    uint64_t unka8;
    BSProceduralGeometry::Lightning::Instance LightningInstance;   // +0xb0
    NiPointer<NiShadeProperty> spShaderProperty;                   // +0x120
    NiPointer<NiInterpolator> InterpolatorA[9];                    // +0x128
    BSProceduralGeometry::Lightning::GenerationParams GenParams;   // +0x170
    BSProceduralGeometry::Lightning::ProcessParams ProcParams;     // +0x178
    BSProceduralLightningTasklet* pTasklet;                        // +0x198
    bool bPreviousGenerationVal;                                   // +0x1a0
    bool bPreviousMutationVal;                                     // +0x1a1
};

// src: PC_PDB_2019 0x141cf5830
BSProceduralLightningController::~BSProceduralLightningController()
{
    if (pTasklet) {
        pTasklet->DecRef();
        pTasklet = 0;
    }
    LightningInstance.bDirty = true;
    LightningInstance.Clear();
}
}   // namespace f4m_141cf5830
