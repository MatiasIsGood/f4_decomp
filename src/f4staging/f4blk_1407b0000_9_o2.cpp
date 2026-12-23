// src/f4staging/f4blk_1407b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x1407b9370
namespace f4m_1407b9370 {
class BGSTerrainNode;     // src: PDB 1.10.155
class BSGeometry;         // src: PDB 1.10.155
class BSMultiBoundNode;   // src: PDB 1.10.155
class NiTexture;          // src: PDB 1.10.155

// src: PDB 1.10.155 (NiPointer<T>: the engine's reference-counting pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;   // 0
};

class BSGeometry : public NiRefObject {};        // src: PDB 1.10.155
class BSMultiBoundNode : public NiRefObject {};  // src: PDB 1.10.155

namespace BSTextureDB
{
    struct DBTraits;   // src: PDB 1.10.155
}

namespace BSResource
{
    struct EntryBase   // src: PDB 1.10.155
    {
        unsigned char pad_0000[0x20];
    };

    class EntryDBBaseUtil   // src: PDB 1.10.155
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);   // 0x141b6e100
    };

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs;
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    };

    template <class T>
    class EntryQueue   // src: PDB 1.10.155
    {
    public:
        void Push(T* apEntry);         // 0x1400f06c0

        BSNonReentrantSpinLock Lock;   // 0
        T* pHead;                      // 8
        T** ppTail;                    // 0x10
    };

    template <class T, unsigned int N>
    class EntryBucketQueue   // src: PDB 1.10.155
    {
    public:
        EntryQueue<T> Buckets[N];      // 0
        volatile unsigned int uiStep;  // 0x600
    };

    template <class Traits>
    class EntryDB   // src: PDB 1.10.155
    {
    public:
        typedef Entry<NiPointer<NiTexture>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        unsigned char pad_00000[0x22700];
        EntryBucketQueue<EntryType, 64> ReleaseQueue;   // 0x22700
    };

    template <class T, class DB>
    class RHandleType   // src: PDB 1.10.155
    {
    public:
        T* pEntry;   // 0
    };
}

extern unsigned DAT_145a40020;   // BGSTerrainChunk::iChunkCount (1.10.155 name)
extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;                        // texture database singleton
extern BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > DAT_145a40030;   // NoiseTextureHandle
extern BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > DAT_145a40038;   // DetailNormalTextureHandle

// src: PDB 1.10.155 (layout of BGSTerrainChunk)
class BGSTerrainChunk
{
public:
    ~BGSTerrainChunk();   // src: PC_PDB_2019 0x1407b9370

    BGSTerrainNode* pNode;                             // 0
    NiPointer<BSGeometry> spLandMesh;                  // 8
    NiPointer<BSMultiBoundNode> spWaterNode;           // 0x10
    NiPointer<BSMultiBoundNode> spNode;                // 0x18
    bool bDoneLoading;                                 // 0x20
    bool bAttached;                                    // 0x21
    bool bWaterAttached;                               // 0x22
    bool bPrepared;                                    // 0x23
};

// src: PDB 1.10.155 (BSResource::Entry<NiPointer<NiTexture>, ...>: one entry of the texture database)
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

// Drops one reference on a scene object; the object deletes itself when the count reaches zero.
// src: reasoned
static void ReleaseObject(NiRefObject* apObject)
{
    if (apObject)
        apObject->DecRefCount();
}

BGSTerrainChunk::~BGSTerrainChunk()
{
    spNode = 0;
    spLandMesh = 0;
    spWaterNode = 0;

    if (--DAT_145a40020 == 0)
    {
        if (DAT_145a40030.pEntry)
        {
            TextureEntry* pEntry = DAT_145a40030.pEntry;
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
            DAT_145a40030.pEntry = 0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 63;
                uiIndex &= 0x3F;
                pDB->ReleaseQueue.Buckets[uiIndex].Push(pEntry);
            }
        }
        if (DAT_145a40038.pEntry)
        {
            TextureEntry* pEntry = DAT_145a40038.pEntry;
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
            DAT_145a40038.pEntry = 0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 63;
                uiIndex &= 0x3F;
                pDB->ReleaseQueue.Buckets[uiIndex].Push(pEntry);
            }
        }
    }

    bAttached = false;

    ReleaseObject(spNode.m_pObject);
    ReleaseObject(spWaterNode.m_pObject);
    ReleaseObject(spLandMesh.m_pObject);
}
}   // namespace f4m_1407b9370

// @f4 0x1407b9510
namespace f4m_1407b9510 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_1458d0ab0;
extern void* DAT_145a544c0;

struct AllocationContextScope_1407b9510
{
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct Request_1407b9510
{
    float unk00;                       
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint32_t unk18;                    
};

struct Trans_1407b9510
{
    Trans_1407b9510& operator=(const Trans_1407b9510& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
    float x, y, z;
};

struct WaterNode_1407b9510;
struct BoundNode_1407b9510;
struct SegmentData_1407b9510;
struct SegmentSource_1407b9510;
struct WaterElement_1407b9510;

struct NodeInner_1407b9510
{
    uint64_t unk00;                    
    void* unk08;                       
};

struct TerrainNode_1407b9510
{
    NodeInner_1407b9510* unk00;        
    uint8_t unk08[0x38];               
    uint32_t unk40;                    
};

struct ManagerObject_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0(BoundNode_1407b9510* node, bool attach);
};

struct LandMesh_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0(void* node);
};

struct BoundNode_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(WaterNode_1407b9510* node);

    uint8_t data08[0x58];
    Trans_1407b9510 kTrans;
};


struct SegmentSource_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual SegmentData_1407b9510* unk1d8();
};

struct WaterElement_1407b9510
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50();
    virtual void unk58();
    virtual void unk60();
    virtual SegmentSource_1407b9510* unk68();
};

struct WaterNode_1407b9510
{
    uint8_t unk00[0x60];               
    Trans_1407b9510 kTrans;
    uint8_t unk6c[0xbc];               
    WaterElement_1407b9510** unk128;   
    uint8_t unk130[4];                 
    uint16_t unk134;                   
};

inline void CopyTranslate(WaterNode_1407b9510* apDest, const BoundNode_1407b9510* apSource)
{
    apDest->kTrans = apSource->kTrans;
}


class BGSTerrainChunk
{
public:
    void Attach();

private:
    void Prepare();

public:
    TerrainNode_1407b9510* pNode;
    LandMesh_1407b9510* spLandMesh;
    WaterNode_1407b9510* spWaterNode;
    BoundNode_1407b9510* spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

ManagerObject_1407b9510* FUN_1407c1f60(uint32_t index);
void FUN_141ba3be0(void* object, Request_1407b9510* request);
void FUN_141b9cd00(SegmentData_1407b9510* data);
void FUN_1407dfff0(void* waterSystem, void* object, void* worldSpace, void* node,
                   void* boundNode, bool flag);

// src: PC_PDB_2019 0x1407b9510
void BGSTerrainChunk::Attach()
{
    AllocationContextScope_1407b9510 scope;
    scope.Enter(0x52);

    if (bDoneLoading && !bAttached)
    {
        if (spNode)
        {
            ManagerObject_1407b9510* manager = FUN_1407c1f60((pNode->unk40 >> 21) & 0x3fc);
            manager->unk1d0(spNode, true);

            Prepare();

            Request_1407b9510 request;
            request.unk08 = 0;
            request.unk10 = 0;
            request.unk18 = 0;
            request.unk00 = 0.0f;
            if (spLandMesh)
                FUN_141ba3be0(spLandMesh, &request);

            if (spWaterNode)
            {
                spNode->unk1e8(spWaterNode);
                CopyTranslate(spWaterNode, spNode);
                FUN_141ba3be0(spWaterNode, &request);

                for (uint32_t slot = 0; slot < spWaterNode->unk134; ++slot)
                {
                    void* waterObject = spWaterNode->unk128[slot]->unk50();
                    SegmentSource_1407b9510* source = spWaterNode->unk128[slot]->unk68();
                    if (source)
                        FUN_141b9cd00(source->unk1d8());
                    FUN_1407dfff0(DAT_1458d0ab0, waterObject, pNode->unk00->unk08,
                                  DAT_145a544c0, spWaterNode, true);
                    FUN_141ba3be0(DAT_145a544c0, &request);
                }
                bWaterAttached = true;
            }

            ManagerObject_1407b9510* manager2 = FUN_1407c1f60(
                (pNode->unk40 >> 21) & 0x3fc);
            FUN_141ba3be0(manager2, &request);
            bAttached = true;
        }
        spLandMesh->unk1a0(nullptr);
    }

    scope.Leave();
}
}   // namespace f4m_1407b9510

// @f4 0x1407b9740
namespace f4m_1407b9740 {
extern "C" void FUN_1407c1fe0(void* self, int* a, int* b);

struct FUN_1407b9740_Struct {
    void* unk00;
    uint8_t unk08[0x18];
    uint8_t unk20;
};

extern "C" void FUN_1407b9740(FUN_1407b9740_Struct* self)
{
    self->unk20 = 1;
    uint8_t* p = reinterpret_cast<uint8_t*>(self->unk00);
    int v30 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x4A));
    int v38 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x48));
    void* inner = *reinterpret_cast<void**>(p);
    FUN_1407c1fe0(inner, &v38, &v30);
}
}   // namespace f4m_1407b9740

// @f4 0x1407b9780
namespace f4m_1407b9780 {
class BSGeometry;
class BSMultiBoundNode;
class NiAVObject;
class NiNode;

// src: RTTI. Only the slots this unit calls are named; the rest keep their vtable index.
class NiObject {
public:
    virtual ~NiObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual NiAVObject* VirtualFunction08();   // returns the object as the type water LOD removal takes
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction60();
};

class NiAVObject : public NiObject {
};

// src: RTTI; DetachChild slot src: modding community
class NiNode : public NiAVObject {
public:
    virtual void DetachChild(NiAVObject* child);

    uint8_t unk08[0x128 - 0x08];
    NiAVObject** children;      // NiTObjectArray<NiPointer<NiAVObject>> data
    uint16_t childCapacity;
    uint16_t childFreeIndex;
    uint16_t childCount;
};

class BSMultiBoundNode : public NiNode {
};

// src: RTTI
class TESWaterSystem {
public:
    void RemoveLODWater(NiAVObject* water, NiNode* lodRoot, BSMultiBoundNode* waterNode);
};

// src: PC_PDB_2019 (class name)
class BGSTerrainNode {
public:
    // LOD level (bits 23-30) times 4: the cell size of this node's level (4, 8, 16 or 32).
    uint32_t GetLODCellSize() const { return (flags >> 21) & 0x3fc; }

    void* pManager;
    uint8_t unk08[0x40 - 0x08];
    uint32_t flags;
};

extern TESWaterSystem* DAT_1458d0ab0;   // TESWaterSystem::pinstanceS
extern NiNode* DAT_145a544c0;
extern NiNode* DAT_145a544d0;

NiNode* FUN_1407c1f60(uint32_t level);   // BGSTerrainManager::GetLODObjectRootForLevel

// Switches the thread's memory context; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019
class BGSTerrainChunk {
public:
    void Detach();

    BGSTerrainNode* pNode;
    BSGeometry* spLandMesh;
    BSMultiBoundNode* spWaterNode;
    NiAVObject* spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

// src: PC_PDB_2019 0x1407b9780
void BGSTerrainChunk::Detach()
{
    MemoryContextScope context(82);
    if ((spNode || spLandMesh) && pNode && pNode->pManager && DAT_145a544d0) {
        FUN_1407c1f60(pNode->GetLODCellSize())->DetachChild(spNode);
    }
    if (spWaterNode && bWaterAttached) {
        for (uint32_t i = 0; i < spWaterNode->childCount; ++i) {
            NiAVObject* water = spWaterNode->children[i]->VirtualFunction08();
            DAT_1458d0ab0->RemoveLODWater(water, DAT_145a544c0, spWaterNode);
        }
        bAttached = false;
        bWaterAttached = false;
    } else {
        bAttached = false;
    }
    context.Restore();
}
}   // namespace f4m_1407b9780

// @f4 0x1407b98a0
namespace f4m_1407b98a0 {
struct TypeInfo;
extern TypeInfo DAT_146721908;
struct EntryData {
    void* field00; void* field08; void* field10; void* field18;
    void* field20; void* field28; void* field30; void* field38;
    void* field40; void* first; void* second;
};
struct Entry {
    virtual void Method0();
    virtual void Method1();
    virtual TypeInfo* GetType();
    void* field08; void* field10; void* field18; void* field20;
    void* field28; void* field30; void* field38; void* field40;
    void* field48; void* field50; EntryData* data;
};
struct Owner {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0A0;
    void* field0A8;
    void* field0B0;
    void* field0B8;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* field0D8;
    void* field0E0;
    void* field0E8;
    void* field0F0;
    void* field0F8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    Entry* entry;
};
struct Holder { void* field00; Owner* owner; };
void* FUN_1407b98a0(Holder* holder, int index)
{
    Owner* owner = holder->owner;
    if (owner) {
        Entry* entry = owner->entry;
        if (entry && entry->GetType() == &DAT_146721908) {
            if (index == 0)
                return entry->data->first;
            return entry->data->second;
        }
    }
    return 0;
}
}   // namespace f4m_1407b98a0

// @f4 0x1407b9910
namespace f4m_1407b9910 {
// addr: 0x1407b9910
// src: PC_PDB_2019 0x1407b9910
// src: reasoned name

struct Entry_1407b9910;
struct Key_1407b9910
{
    void* pCull;
    void* pCamera;
};

bool FUN_141b6e100(Entry_1407b9910* apEntry) throw();

struct Sub_1407b9910;

struct Item_1407b9910
{
    Sub_1407b9910* pSub;
};

struct ItemArray_1407b9910
{
    void FUN_1407bb9d0(Item_1407b9910* apItem) throw();
};

struct Find_1407b9910
{
    Key_1407b9910* pKey;
    Entry_1407b9910** ppResult;
};

struct Lock_1407b9910
{
    void FUN_1407bb360(Find_1407b9910* apFunctor) throw();
};


struct Queue_1407b9910
{
    void* pItems[3];
    void FUN_14010b510(Entry_1407b9910* apEntry) throw();
};

struct Sub_1407b9910
{
    uint8_t pad00[0x80];
    Lock_1407b9910 kLock;
    uint8_t pad01[0x13600 - 0x80 - sizeof(Lock_1407b9910)];
    ItemArray_1407b9910 kItems;
};

struct Db_1407b9910
{
    uint8_t pad00[0x13700];
    Queue_1407b9910 kQueues[128];
    volatile uint32_t uiIndex;
};

extern Db_1407b9910* DAT_145a40070;

void FUN_1407b9910(void* apFirst, void* apSecond)
{
    Key_1407b9910 kKey;
    kKey.pCull = apSecond;
    kKey.pCamera = apFirst;
    Item_1407b9910 kItem;
    Sub_1407b9910* pSub = (Sub_1407b9910*)(DAT_145a40070->pad00 + 0x100);
    kItem.pSub = pSub;
    for (uint32_t i = 0; i < 128; i++)
    {
        pSub->kItems.FUN_1407bb9d0(&kItem);
    }
    Entry_1407b9910* pEntry = 0;
    Find_1407b9910 kFind;
    kFind.pKey = &kKey;
    kFind.ppResult = &pEntry;
    ((Lock_1407b9910*)(DAT_145a40070->pad00 + 0x180))->FUN_1407bb360(&kFind);
    Entry_1407b9910* pFound = pEntry;
    if (pFound)
    {
        Db_1407b9910* pDB = DAT_145a40070;
        if (FUN_141b6e100(pFound))
        {
            uint32_t uiPrev = pDB->uiIndex + 127;
            uint64_t uiSlot = uiPrev & 127;
            ((Queue_1407b9910*)&((void**)pDB)[uiSlot * 3 + 0x26e0])->FUN_14010b510(pFound);
        }
    }
}
}   // namespace f4m_1407b9910

// @f4 0x1407b99e0
namespace f4m_1407b99e0 {
extern unsigned char DAT_145a40070[];
void FUN_14010b510(__int64, __int64);
void FUN_1407bb200(__int64, __int64);
void FUN_1407bb9d0(__int64, __int64);
unsigned char FUN_141b6e100(__int64);

struct EntryQueue_1407b9ab0
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct DB_145a40070
{
    uint8_t pad0[0x13700];
    EntryQueue_1407b9ab0 maQueues[128];
    uint32_t field_14300;
};

void FUN_1407b99e0(bool abSet)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v_lh2;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1057;
    __int64 v1062;

    v1003 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    bool flag = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)79360);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        FUN_1407bb9d0((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    v1023 = (__int64)((__int64)&flag);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    FUN_1407bb200((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
        v1042 = (__int64)(v1040);
        v1047 = (unsigned char)FUN_141b6e100((__int64)(v1042));
        if (v1047 != (unsigned char)0) {
            DB_145a40070* pDB = (DB_145a40070*)v1041;
            v1057 = (__int64)(v1040);
            uint32_t uNext = pDB->field_14300 + 0x7f;
            uint32_t uSlot = uNext ^ (uNext & ~0x7fu);
            v1062 = (__int64)((__int64)&pDB->maQueues[uSlot]);
            FUN_14010b510((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace f4m_1407b99e0

// @f4 0x1407b9ab0
namespace f4m_1407b9ab0 {
extern unsigned char DAT_145a40070[];
void FUN_14010b510(__int64, __int64);
void FUN_1407bb410(__int64, __int64);
void FUN_1407bb9d0(__int64, __int64);
unsigned char FUN_141b6e100(__int64);

struct EntryQueue_1407b9ab0
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct DB_145a40070
{
    uint8_t pad0[0x13700];
    EntryQueue_1407b9ab0 maQueues[128];
    uint32_t field_14300;
};

void FUN_1407b9ab0(bool abSet)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v_lh2;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1057;
    __int64 v1062;

    v1003 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    bool flag = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)79360);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        FUN_1407bb9d0((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
    v1023 = (__int64)((__int64)&flag);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    FUN_1407bb410((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)DAT_145a40070));
        v1042 = (__int64)(v1040);
        v1047 = (unsigned char)FUN_141b6e100((__int64)(v1042));
        if (v1047 != (unsigned char)0) {
            DB_145a40070* pDB = (DB_145a40070*)v1041;
            v1057 = (__int64)(v1040);
            uint32_t uNext = pDB->field_14300 + 0x7f;
            uint32_t uSlot = uNext ^ (uNext & ~0x7fu);
            v1062 = (__int64)((__int64)&pDB->maQueues[uSlot]);
            FUN_14010b510((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace f4m_1407b9ab0

// @f4 0x1407b9b80
namespace f4m_1407b9b80 {
struct BGSTerrainManager;
class BGSTerrainChunk;
struct EntryBase_1407b9b80;

struct TerrainCountResult_1407b9b80
{
    BGSTerrainManager* manager;
    uint32_t count;
};

struct TerrainCountContext_1407b9b80
{
    TerrainCountResult_1407b9b80* result;
    EntryBase_1407b9b80** entry;
};

struct QueueBucket
{
    void* slots[3];
};

struct TerrainManagerCache_1407b9b80
{
    uint8_t pad00[0x180];
    uint8_t lock[0x13580];
    QueueBucket Buckets[128];
    volatile unsigned int uiStep;
};

extern "C" void FUN_14010b510(void* bucket, void* entry);

extern TerrainManagerCache_1407b9b80* DAT_145a40070;

void FUN_1407bb150(void* lock, void* params);
bool FUN_141b6e100(EntryBase_1407b9b80* entry);

class BGSTerrainChunk
{
public:
    static unsigned int GetManagerChunkCount(BGSTerrainManager* apManager);
};

// src: PC_PDB_2019 0x1407b9b80
unsigned int BGSTerrainChunk::GetManagerChunkCount(BGSTerrainManager* apManager)
{
    TerrainCountResult_1407b9b80 result;
    result.manager = apManager;
    result.count = 0;

    EntryBase_1407b9b80* entry = 0;

    TerrainCountContext_1407b9b80 context;
    context.result = &result;
    context.entry = &entry;

    FUN_1407bb150(DAT_145a40070->lock, &context);

    EntryBase_1407b9b80* foundEntry = entry;
    if (foundEntry != 0)
    {
        TerrainManagerCache_1407b9b80* cache = DAT_145a40070;
        if (FUN_141b6e100(foundEntry))
        {
            unsigned int step = cache->uiStep + 127U;
            FUN_14010b510(&cache->Buckets[static_cast<size_t>(step) & 127U], foundEntry);
        }
    }

    return result.count;
}
}   // namespace f4m_1407b9b80

// @f4 0x1407b9c30
namespace f4m_1407b9c30 {
struct Obj_1407b9c30 {
    void* vtable;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1407b9c30(Obj_1407b9c30* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vt[0x168 / 8])(p, true);
    }
    void* q = self->unk10;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vt[0x168 / 8])(q, true);
    }
}
}   // namespace f4m_1407b9c30

// @f4 0x1407b9c80
namespace f4m_1407b9c80 {
struct Obj_1407b9c80 {
    void* vtable;
};

struct Self_1407b9c80 {
    uint64_t unk00;
    Obj_1407b9c80* ptr08;
    Obj_1407b9c80* ptr10;
};

extern "C" void FUN_1407b9c80(Self_1407b9c80* self)
{
    Obj_1407b9c80* a = self->ptr08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        typedef void (*Fn)(Obj_1407b9c80*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[0x168 / 8]);
        fn(a, 0);
    }
    Obj_1407b9c80* b = self->ptr10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        typedef void (*Fn)(Obj_1407b9c80*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[0x168 / 8]);
        fn(b, 0);
    }
}
}   // namespace f4m_1407b9c80

// @f4 0x1407b9cd0
namespace f4m_1407b9cd0 {
extern void* DAT_145a40030;
extern void* DAT_145a40038;

void* FUN_1407caba0();
void* FUN_1407cabb0();
void FUN_141c96040(void*, void*, bool, int, int, int, uint8_t, uint8_t, bool);

void FUN_1407b9cd0()
{
    if (DAT_145a40030 == 0) {
        FUN_141c96040(FUN_1407caba0(), &DAT_145a40030, true, 0, 0, 0, 0, 0, true);
    }
    if (DAT_145a40038 == 0) {
        FUN_141c96040(FUN_1407cabb0(), &DAT_145a40038, true, 0, 0, 0, 0, 0, true);
    }
}
}   // namespace f4m_1407b9cd0

// @f4 0x1407b9d60
namespace f4m_1407b9d60 {
class NiTexture;
template <class T> class NiPointer;
namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry);
};

template <class T, class Args> class Entry;
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };

template <class E> class EntryQueue {
public:
    void Push(E* entry);

private:
    long lock;
    E* head;
    E** tail;
};

typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;

template <> class EntryDB<BSTextureDB::DBTraits> {
public:
    unsigned int GetReadQueue() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x22d00);
    }

    EntryQueue<TextureEntry>* GetReleaseQueues()
    {
        return reinterpret_cast<EntryQueue<TextureEntry>*>(reinterpret_cast<char*>(this) + 0x22700);
    }
};
}

extern BSResource::TextureDB* DAT_1458d0800;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
    void Reset()
    {
        E* oldEntry = entry;
        if (oldEntry) {
            DB* database = DAT_1458d0800;
            entry = nullptr;
            if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(oldEntry))) {
                const unsigned int& previous = database->GetReadQueue() + 63;
                database->GetReleaseQueues()[previous % 64].Push(oldEntry);
            }
        }
    }

private:
    E* entry;
};
}

extern BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> DAT_145a40030;
extern BSResource::RHandleType<BSResource::TextureEntry, BSResource::TextureDB> DAT_145a40038;

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abShutdown);
};

// src: PC_PDB_2019 0x1407b9d60
void BGSTerrainChunk::DeallocateStaticData(bool abShutdown)
{
    if (abShutdown) {
        DAT_145a40030.Reset();
        DAT_145a40038.Reset();
    }
}
}   // namespace f4m_1407b9d60
