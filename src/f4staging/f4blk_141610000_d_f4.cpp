// src/f4staging/f4blk_141610000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14161d140
namespace f4m_14161d140 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14161d140Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown14161d140Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A Havok object with an intrusive count: the low 16 bits count references, the high 16 bits hold the
// allocation size (0 for objects that are not reference counted).  src: PC_PDB_2019 hkReferencedObject
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk08();
    virtual void Unk10();
    virtual void deleteThisReferencedObject() const;

    uint16_t GetMemSize() const { return reinterpret_cast<const uint16_t*>(&m_memSizeAndRefCount)[1]; }

    void addReference() const
    {
        if (GetMemSize() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() const
    {
        if (GetMemSize() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue)) != oldValue);
            if ((newValue & 0xffff) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    mutable uint32_t m_memSizeAndRefCount;
};

// A Havok string.  src: PC_PDB_2019 hkStringPtr
class hkStringPtr {
public:
    const char* m_stringAndFlag;
};

// src: PC_PDB_2019 hkaSkeleton (m_floatSlots at 0x58)
class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;
    void* m_parentIndicesData;
    int m_parentIndicesSize;
    int m_parentIndicesCapacity;
    void* m_bonesData;
    int m_bonesSize;
    int m_bonesCapacity;
    void* m_referencePoseData;
    int m_referencePoseSize;
    int m_referencePoseCapacity;
    void* m_referenceFloatsData;
    int m_referenceFloatsSize;
    int m_referenceFloatsCapacity;
    hkStringPtr* m_floatSlotsData;
    int m_floatSlotsSize;
    int m_floatSlotsCapacity;
};

// A reference to a Havok object.  src: PC_PDB_2019 0x14161d140 (hkRefPtr)
template <class T>
class Unknown14161d140RefPtr {
public:
    Unknown14161d140RefPtr(const Unknown14161d140RefPtr& other)
    {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }
    ~Unknown14161d140RefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
    }

    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }

    T* m_pntr;
};

// src: PC_PDB_2019 hkbCharacterSetup
class hkbCharacterSetup : public hkReferencedObject {
public:
    void* m_retargetingSkeletonMappersData;
    int m_retargetingSkeletonMappersSize;
    int m_retargetingSkeletonMappersCapacity;
    Unknown14161d140RefPtr<const hkaSkeleton> m_animationSkeleton;
};

class NiAVObject;

// src: f4decomp_symbols.json (BShkNonTransformController)
class BShkNonTransformController {
public:
    // src: f4decomp_symbols.json (BShkNonTransformController::Create)
    static BShkNonTransformController* Create(const hkStringPtr& arName, uint32_t auiIndex, NiAVObject* apRoot);
};

// A BSTArray of controllers on the heap allocator.
struct Unknown14161d140ControllerArray {
    void SetAllocSize(uint32_t count)
    {
        Unknown14161d140Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, count, sizeof(BShkNonTransformController*));
    }

    void Add(BShkNonTransformController* const& item)
    {
        Unknown14161d140Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BShkNonTransformController*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BShkNonTransformController**>(allocator.data) + index) BShkNonTransformController*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 hkbCharacter
class hkbCharacter : public hkReferencedObject {
public:
    void* m_nearbyCharactersData;
    int m_nearbyCharactersSize;
    int m_nearbyCharactersCapacity;
    uint64_t m_userData;
    int16_t m_currentLod;
    int16_t m_numTracksInLod;
    void* m_generatorOutput;
    hkStringPtr m_name;
    hkReferencedObject* m_ragdollDriver;
    hkReferencedObject* m_ragdollInterface;
    hkReferencedObject* m_characterControllerDriver;
    hkReferencedObject* m_footIkDriver;
    hkReferencedObject* m_handIkDriver;
    hkReferencedObject* m_dockingDriver;
    hkReferencedObject* m_aiControlDriver;
    Unknown14161d140RefPtr<hkbCharacterSetup> m_setup;
    hkReferencedObject* m_behaviorGraph;
    hkReferencedObject* m_projectData;
    hkReferencedObject* m_animationBindingSet;
    void* m_spatialQueryInterface;
    void* m_world;
    void* m_boneAttachmentsData;
    int m_boneAttachmentsSize;
    int m_boneAttachmentsCapacity;
    void* m_eventQueue;
    void* m_characterLuaState;
    void* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PC_PDB_2019 BShkbAnimationGraph (base BSIRagdollDriver)
class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
};

// src: PC_PDB_2019 BShkbAnimationGraph (base BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

// A BSTArray on the heap allocator, its items not used here.
struct Unknown14161d140Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 BShkbAnimationGraph (base BSTEventSource<...>)
struct Unknown14161d140EventSource {
    Unknown14161d140Array sinks;
    Unknown14161d140Array pendingRegisters;
    Unknown14161d140Array pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

// A BSTSmallArray with room for one local item of type T.  src: PC_PDB_2019 BShkbAnimationGraph
template <class T>
struct Unknown14161d140SmallArray {
    uint32_t capacity : 31;
    uint32_t local : 1;
    T localItem;
    uint32_t size;
};

// One pushed animation state or speed contour: three 8-byte words.
struct Unknown14161d140QueueItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 BShkbAnimationGraph
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted {
public:
    // src: f4decomp_symbols.json (BShkbAnimationGraph::KillNonTransControllers)
    void KillNonTransControllers();
    void GenerateNonTransControllers();

    Unknown14161d140EventSource activeGraphIfInactiveEventSource;
    Unknown14161d140EventSource animationGraphEventSource;
    Unknown14161d140EventSource movementDataChangedEventSource;
    Unknown14161d140EventSource subGraphActivationUpdateSource;
    Unknown14161d140EventSource transformDeltaEventSource;
    hkbCharacter CharacterInstance;
    Unknown14161d140Array BoneMappingA;
    Unknown14161d140ControllerArray NonTransControllerA;
    Unknown14161d140Array BoneLODA;
    Unknown14161d140SmallArray<hkReferencedObject*> LoadedEventPayloadA;
    Unknown14161d140SmallArray<Unknown14161d140QueueItem> iStateQueueA;
    Unknown14161d140SmallArray<Unknown14161d140QueueItem> SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    const char* ProjectName;
    void* ProjectHandle;
    void* pProjectDBData;
    hkReferencedObject* sphkbBehaviorGraph;
    uint64_t uiHolderID;
    NiAVObject* spSkeletonRoot;
};
// Makes a controller for every float slot of the character's skeleton.
// src: PC_PDB_2019 0x14161d140
void BShkbAnimationGraph::GenerateNonTransControllers()
{
    KillNonTransControllers();
    Unknown14161d140RefPtr<const hkaSkeleton> spSkeleton(CharacterInstance.m_setup->m_animationSkeleton);
    if (spSkeleton) {
        uint32_t count = spSkeleton->m_floatSlotsSize;
        NonTransControllerA.SetAllocSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            BShkNonTransformController* pController = BShkNonTransformController::Create(spSkeleton->m_floatSlotsData[static_cast<int>(i)], i, spSkeletonRoot);
            if (pController) {
                NonTransControllerA.Add(pController);
            }
        }
    }
}
}   // namespace f4m_14161d140

// @f4 0x14161d710
namespace f4m_14161d710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

inline hkMemoryAllocator& getAllocator()
{
    return DAT_14382a4d0;
}

struct hkMemoryRouter_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* heap;
};

inline hkMemoryAllocator* getHeap()
{
    return static_cast<hkMemoryRouter_14161d710*>(TlsGetValue(DAT_145b02960))->heap;
}

void FUN_1414aea50(hkMemoryAllocator* allocator, void* p);

template <typename T>
struct hkArray_14161d710
{
    hkArray_14161d710() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    ~hkArray_14161d710()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            getAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Cinfo_14161d710
{
    Cinfo_14161d710() : unk00(1), unk04(0), unk08(0), unk10(0), unk14(0x15), unk28(0) {}

    int unk00;
    int unk04;
    void* unk08;
    int unk10;
    int unk14;
    hkArray_14161d710<int> unk18;
    int unk28;
};

struct Block_14161d710
{
    ~Block_14161d710()
    {
        if (owned)
        {
            void* block = data;
            FUN_1414aea50(getHeap(), block);
        }
    }

    void operator delete(void* p)
    {
        getHeap()->blockFree(p, sizeof(Block_14161d710));
    }

    void* data;
    bool owned;
};

Block_14161d710* FUN_14187d870(void* memory, Cinfo_14161d710* cinfo);

struct Shape_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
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
    int unk60;
};

struct Collidable_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Shape_14161d710* unk20;
};

struct Entity_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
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
    Collidable_14161d710* unk78;
};

void FUN_14187f5f0(Entity_14161d710* entity, Cinfo_14161d710* cinfo);
void FUN_14187ec60(Entity_14161d710* entity);
void FUN_141627e00(Block_14161d710* block, int flags, Shape_14161d710* shape);

struct Owner_14161d710
{
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    Entity_14161d710 unk1c8;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    Block_14161d710* unk390;
    Block_14161d710* unk398;

    void FUN_14161d710();
};

void Owner_14161d710::FUN_14161d710()
{
    delete unk390;
    delete unk398;

    Cinfo_14161d710 cinfo;
    FUN_14187f5f0(&unk1c8, &cinfo);
    cinfo.unk10 = unk1c8.unk78->unk20->unk60;

    void* memory = getHeap()->blockAlloc(sizeof(Block_14161d710));
    unk390 = memory ? FUN_14187d870(memory, &cinfo) : 0;
    memory = getHeap()->blockAlloc(sizeof(Block_14161d710));
    unk398 = memory ? FUN_14187d870(memory, &cinfo) : 0;

    if (unk390)
    {
        FUN_141627e00(unk390, 0, unk1c8.unk78->unk20);
    }
    if (unk398)
    {
        FUN_141627e00(unk398, 0, unk1c8.unk78->unk20);
    }
    FUN_14187ec60(&unk1c8);
}
}   // namespace f4m_14161d710
