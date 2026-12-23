#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <new>

extern SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap;
extern __declspec(thread) void* DAT_146a8d548;
extern char DAT_1436e9e10;
extern float DAT_1436e9bbc;
extern const char* DAT_1436e9ac8;
extern const void* DAT_142c4a948[];
// Q14: aligned extern float[4] masks match the game's aligned movaps loads (kit HK_MASKTOCMP_F emits movups).
extern __declspec(align(16)) const float DAT_142c86950[4];
extern __declspec(align(16)) const float DAT_142c86960[4];
extern __declspec(align(16)) const float DAT_142c86980[4];

class bhkWorld;
class TESWorldSpace;
class TESObjectCELL;
class NiNode;
class NiAVObject;
class NiObjectNET;
class NiCollisionObject;
class NiExtraData;
class BSXFlags;
class BaseExtraList;
class ExtraCombinedRefs;
class bhkPhysicsSystem;
class bhkNPCollisionObject;
struct bhkIAddToWorld;
class hknpShape;
class hknpCompressedMeshShape;

extern bhkWorld** DAT_1458d0a90;

extern void FUN_141b13830(void* self);
extern void* FUN_141b138a0(const void* self, unsigned int auiSize);
extern void FUN_141b138c0(const void* self, void* apBlock);
extern void FUN_141b13890(void* self);

struct BSTObjectArenaScrapAllocBase {
    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc : BSTObjectArenaScrapAllocBase {
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    struct Page {
        T entries[N];
        Page* next;
    };
    struct Iterator {
        T* entry;
        Page* block;
        Iterator(T* p, Page* b) : entry(p), block(b) {}
        Iterator(const Iterator& other) : entry(other.entry), block(other.block) {}
        bool operator!=(const Iterator& rhs) const { return entry != rhs.entry; }
        T& operator*() const { return *entry; }
        void operator++() {
            ++entry;
            if (entry >= block->entries + N) {
                block = block->next;
                if (block)
                    entry = block->entries;
            }
        }
    };
    // Q14: hold pScrapHeap directly instead of inheriting BSTObjectArenaScrapAllocBase so the inlined ctor/out-of-line dtor do not emit an extra base destructor call.
    void* pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;

    __forceinline BSTObjectArena() {
        FUN_141b13830(this);
        pHead = 0;
        ppTail = &pHead;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        Size = 0;
    }
    ~BSTObjectArena();

    Iterator end() const {
        T* limit = pCurrAddPos;
        if (pCurr && limit >= pCurr->entries + N && pCurr->next)
            limit = pCurr->next->entries;
        return Iterator(limit, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};

class ScrapHeap {
public:
    void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef A Allocator;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<NiNode*, TESObjectREFR*, BSTScatterTableDefaultKVStorage> Entry;
    unsigned int uiReserved;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    typename Traits::Allocator allocator;
    Entry* pTable;

    // Q14: __forceinline matches the game's inlined scatter-table constructor and reloads uiSize for Allocate/init loop.
    explicit __forceinline BSTScatterTableBase(unsigned int auiMinSize) {
        unsigned int size = 1;
        int maxShifts = 31;
        if (size < auiMinSize) {
            do {
                if (!maxShifts--)
                    break;
                size *= 2;
            } while (size < auiMinSize);
        }
        uiSize = size;
        uiFree = size;
        uiLastFree = size;
        pTerminator = &DAT_1436e9e10;
        allocator.pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        Entry* entries = static_cast<Entry*>(allocator.pScrapHeap->Allocate(uiSize * sizeof(Entry), 16));
        pTable = entries;
        if (entries) {
            unsigned int count = uiSize;
            while (count--) {
                entries->next = 0;
                ++entries;
            }
        }
    }
    ~BSTScatterTableBase();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<
    NiNode*, TESObjectREFR*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiNode*>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<
        NiNode*, TESObjectREFR*, BSTScatterTableDefaultKVStorage> >,
    8> >
    PortalGraphRefTable;

struct PortalGraphRefMap {
    void* policy;
    PortalGraphRefTable table;
    explicit __forceinline PortalGraphRefMap(unsigned int auiMinSize) : table(auiMinSize) {}
};

struct CollectedObjectData {
    unsigned char raw[0x40];
};

struct CollectedBTreeNode {
    unsigned char entries[0xa0];
    CollectedBTreeNode* children[11];
    unsigned int size;
};

struct NoOpFunctor {};

extern void FUN_1403cd720(void* self, CollectedBTreeNode** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);

class CollectedGeomMap {
public:
    // Q14: direct pScrapHeap field + explicit FUN_141b13830/890 calls avoid a duplicate base destructor.
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    CollectedBTreeNode* pRoot;
    CollectedBTreeNode* pAvailNodes;

    __forceinline CollectedGeomMap() {
        FUN_141b13830(this);
        uiActiveEntry = 0;
        uiAllocatedSize = 10;
        pRoot = 0;
        pAvailNodes = 0;
        CollectedBTreeNode* root = static_cast<CollectedBTreeNode*>(FUN_141b138a0(this, 0x100));
        root->size = 0;
        root->children[0] = 0;
        pRoot = root;
    }
    __forceinline ~CollectedGeomMap() {
        CollectedBTreeNode* root = pRoot;
        if (root) {
            NoOpFunctor noop;
            unsigned int count = root->size;
            if (count) {
                CollectedBTreeNode** child = root->children;
                do {
                    FUN_1403cd720(this, child, noop, true);
                    ++child;
                } while (--count);
                FUN_1403cd720(this, child, noop, true);
            }
            FUN_141b138c0(this, root);
            uiAllocatedSize -= 10;
        }
        pRoot = 0;
        CollectedBTreeNode* avail = pAvailNodes;
        while (avail) {
            CollectedBTreeNode* cur = avail;
            avail = avail->children[0];
            FUN_141b138c0(this, cur);
        }
        uiActiveEntry = 0;
        FUN_141b13890(this);
    }
};

struct AddedSetNode {
    unsigned char keys[0x20];
    AddedSetNode* children[9];
    unsigned int size;
};

extern void FUN_14018e110(void* self);

class AddedScrapSet {
public:
    // Q14: direct pScrapHeap field + out-of-line FUN_14018e110 destructor matches the game's call without an extra base destructor.
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    AddedSetNode* pRoot;
    AddedSetNode* pAvailNodes;

    __forceinline AddedScrapSet() {
        FUN_141b13830(this);
        uiActiveEntry = 0;
        uiAllocatedSize = 8;
        pRoot = 0;
        pAvailNodes = 0;
        AddedSetNode* root = static_cast<AddedSetNode*>(FUN_141b138a0(this, 0x80));
        root->size = 0;
        root->children[0] = 0;
        pRoot = root;
    }
    __forceinline ~AddedScrapSet() {
        FUN_14018e110(this);
    }
};

struct hknpMotionId {
    unsigned int m_value;
};
struct hknpBodyQualityId {
    unsigned char m_value;
};
struct hknpMaterialId {
    unsigned short m_value;
};
enum hknpBodyFlags { HKNP_BODY_FLAG_NONE = 0 };
enum hknpBodySpuFlags { HKNP_BODY_SPU_FLAG_NONE = 0 };

class hknpShape : public hkReferencedObject {};
class hknpCompressedMeshShape : public hknpShape {};

struct hknpBodyCinfo {
    hknpBodyCinfo();
    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkFlags<hknpBodySpuFlags, hkUint8> m_spuFlags;
    hkRefPtr<hkReferencedObject> m_localFrame;
};

class hknpMaterial {
public:
    hknpMaterial();
    hknpMaterial& operator=(const hknpMaterial& other);
    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkHalf m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    unsigned char materialRest[0x36];
};

// Q14: explicit pushBackRef matches the inlined hkArray<hkRefPtr>::pushBack refcount sequence without hkRefPtr's extra null check.
struct RefObjectArray : hkArray<const hkReferencedObject*> {
    __forceinline void pushBackRef(const hkReferencedObject* obj) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::s_alloc, this, sizeof(const hkReferencedObject*));
        }
        const hkReferencedObject** slot = m_data + m_size;
        if (slot) {
            obj->addReference();
            *slot = obj;
        }
        ++m_size;
    }
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();
    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    RefObjectArray m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    unsigned char data[0x28];
};

class NiCollisionObject : public NiRefObject {
public:
    unsigned char collisionData[0x18];
};

class bhkNPCollisionObject : public NiCollisionObject {
public:
    unsigned char npData[0x8];
};

class NiObjectNET : public NiRefObject {
public:
    BSFixedString name;
    void* pExtra;
    void* pControllers;
};

class NiAVObject : public NiObjectNET {
public:
    void* pParent;
    unsigned char rotMat[0x30];
    NiPoint3 m_translate;
    float m_scale;
    unsigned char rest[0x120 - 0x70];
};

class NiNode : public NiAVObject {
public:
    unsigned char nodeData[0x20];
};

struct NiUpdateData {
    float fTime;
    void* pCamera;
    unsigned int uiFlags;
    unsigned int uiRenderObjects;
    unsigned int uiFadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class ExtraCombinedRefs : public BSExtraData {
public:
    unsigned char extraData[0x90 - sizeof(BSExtraData)];
};

extern BSExtraData* FUN_140080680(const BaseExtraList* self, unsigned char acType);
extern BSExtraData* FUN_140080410(BaseExtraList* self, BSExtraData* apExtra);

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    explicit __forceinline BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock) { pLock->LockForRead(); }
    __forceinline ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

struct BSAutoWriteLock {
    BSReadWriteLock* pLock;
    explicit __forceinline BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock) { pLock->LockForWrite(); }
    __forceinline ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
};

class ExtraDataList {
public:
    void* vtable;
    unsigned char baseExtraList[0x18];
    BSReadWriteLock rwLock;

    __forceinline BSExtraData* GetByType(unsigned char acType) {
        BSAutoReadLock lock(rwLock);
        return FUN_140080680(reinterpret_cast<const BaseExtraList*>(baseExtraList), acType);
    }
    __forceinline BSExtraData* Add(BSExtraData* apExtra) {
        BSAutoWriteLock lock(rwLock);
        return FUN_140080410(reinterpret_cast<BaseExtraList*>(baseExtraList), apExtra);
    }
};

struct ExteriorCellData {
    int iCellX;
    int iCellY;
};

struct HeapArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern unsigned int FUN_141b10d80(BSTArrayBase* self, const HeapArrayFunctor& functor, unsigned int allocSize, unsigned int elemSize);

// Q14: compose allocator and base as members instead of multiple inheritance to avoid a null check on base pointer adjustment in Add; 64-bit counter in Clear matches dec rdi.
struct CombinedNodeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    __forceinline void Clear() {
        NiPointer<NiNode>* items = static_cast<NiPointer<NiNode>*>(allocator.data);
        if (items) {
            unsigned int count = base.size;
            if (count) {
                size_t n = count;
                do {
                    items->~NiPointer<NiNode>();
                    ++items;
                } while (--n);
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }
    __forceinline void Add(const NiPointer<NiNode>& node) {
        HeapArrayFunctor functor = { DAT_142c4a948, &allocator };
        unsigned int index = FUN_141b10d80(&base, functor, allocator.capacity, sizeof(NiPointer<NiNode>));
        if (index != 0xffffffffu) {
            NiPointer<NiNode>* slot = static_cast<NiPointer<NiNode>*>(allocator.data) + index;
            if (slot)
                new (slot) NiPointer<NiNode>(node);
        }
    }
};

struct LoadedCellData {
    unsigned char beforeCombined[0xc0];
    CombinedNodeArray combinedObjectNodes;
};

struct CellRefArray : BSTArrayHeapAllocator, BSTArrayBase {
    TESObjectREFR* operator[](int i) const { return static_cast<TESObjectREFR**>(data)[i]; }
};

class TESObjectCELL : public TESForm {
public:
    unsigned char cellBeforeFlags[0x40 - sizeof(TESForm)];
    // Q14: low byte of PDB unsigned short sCellFlags gives movzx eax, byte ptr [rsi+0x40] in GetGridX/GetGridY.
    unsigned char ucCellFlags;
    unsigned char cellFlagsRest[7];
    ExtraDataList* pExtraList;
    ExteriorCellData* pExteriorData;
    unsigned char cellBeforeRefs[0x70 - 0x58];
    CellRefArray ReferencesA;
    unsigned char cellBeforeLock[0xc0 - 0x88];
    BSSpinLock SpinLock;
    TESWorldSpace* pWorldSpace;
    LoadedCellData* pLoadedData;

    __forceinline int GetGridX() const { return (!(ucCellFlags & 1) && pExteriorData) ? pExteriorData->iCellX : 0; }
    __forceinline int GetGridY() const { return (!(ucCellFlags & 1) && pExteriorData) ? pExteriorData->iCellY : 0; }
    void BuildCollectedObjectsForRefs();
};

typedef BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64> CollectedObjectArena;
typedef BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32> CombinedBodiesArena;

struct Lambda1 {
    TESObjectCELL* self;
    PortalGraphRefMap* portalgraphrefmap;
    Lambda1(TESObjectCELL* a, PortalGraphRefMap* b) : self(a), portalgraphrefmap(b) {}
};

struct CollectRefsFunc {
    TESObjectCELL* self;
    PortalGraphRefMap* portalgraphrefmap;
    ExtraCombinedRefs** pextra;
    CollectedGeomMap* collectedgeommap;
    CollectedObjectArena* collectedObjectArena;
};

struct ProcessArrayFunc {
    TESObjectCELL* self;
    void** pThreadLocal;
    hknpMaterial* defaultPhysicsStaticMaterial;
    CombinedBodiesArena* combinedStaticBodies;
    ExtraCombinedRefs** pextra;
};

struct ForEachLambda {
    CollectedGeomMap* collectedgeommap;
    void** pobjdata;
    AddedScrapSet* addedset;
    ProcessArrayFunc* processarrayfunc;
    ForEachLambda(CollectedGeomMap* a, void** b, AddedScrapSet* c, ProcessArrayFunc* d)
        : collectedgeommap(a), pobjdata(b), addedset(c), processarrayfunc(d) {}
};

struct IterateInteriorLambda {
    AddedScrapSet* addedset;
    ProcessArrayFunc* processarrayfunc;
    TESObjectCELL* self;
    IterateInteriorLambda(AddedScrapSet* a, ProcessArrayFunc* b, TESObjectCELL* c) : addedset(a), processarrayfunc(b), self(c) {}
};

struct IterateExteriorLambda {
    ProcessArrayFunc* processarrayfunc;
    TESObjectCELL* self;
    IterateExteriorLambda(ProcessArrayFunc* a, TESObjectCELL* b) : processarrayfunc(a), self(b) {}
};

extern void FUN_141c91e10(const Setting& arSetting);
extern int FUN_1403ca6b0(const Lambda1* self, TESObjectREFR* ref);
extern void FUN_1403b4830(TESObjectCELL* self);
extern void FUN_1403b3600(TESObjectCELL* self);
extern ExtraCombinedRefs* FUN_1400a8fe0(void* self, unsigned int a, unsigned int b);
extern void FUN_1400b2150(ExtraCombinedRefs* self);
extern int FUN_1403ca960(const CollectRefsFunc* self, TESObjectREFR* ref);
extern TESObjectCELL* FUN_1404968a0(TESWorldSpace* self);
extern void FUN_1403cf810(const PortalGraphRefTable* self, const ForEachLambda& fn);
extern int FUN_1403d0db0(const CollectedBTreeNode* pNode, const IterateInteriorLambda& fn);
extern int FUN_1403d0ee0(const CollectedBTreeNode* pNode, const IterateExteriorLambda& fn);
extern hknpCompressedMeshShape* FUN_141d8c7b0(const CombinedBodiesArena& arCombinedBodies, hkVector4f& arCombinedBodyPosOUT);
extern hknpPhysicsSystemData* FUN_14005de80(void* mem);
extern bhkPhysicsSystem* FUN_141d83b60(void* mem, hknpPhysicsSystemData& data);
extern bhkNPCollisionObject* FUN_141d7eff0(void* mem, unsigned int idx, bhkPhysicsSystem& sys);
extern NiNode* FUN_141b98920(void* mem, unsigned int childCount);
extern void FUN_14005f600(NiAVObject* self, NiCollisionObject* pkCollisionObject);
extern BSXFlags* FUN_141cade80(void* mem, int flags);
extern bool FUN_141b978c0(NiObjectNET* self, NiExtraData* pkExtra);
extern int FUN_1400431d0(char* apDest, unsigned __int64 auiSize, const char* apFormat, ...);
extern void FUN_141b97820(NiObjectNET* self, BSFixedString&& amName);
extern void FUN_141d81150(NiAVObject* apObject, bool abFlag);
extern bhkWorld* FUN_140094f80(const ExtraDataList* self);
extern bool FUN_141d70a50(bhkWorld* self, NiAVObject* apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce, const bhkIAddToWorld* apAddToWorld);
extern void FUN_141ba3be0(NiAVObject* self, NiUpdateData& arData);
extern void FUN_1403b46b0(TESObjectCELL* self);

extern void FUN_1403d4730(CombinedBodiesArena* self);
extern void FUN_1403d4fe0(PortalGraphRefTable* self);
extern void FUN_1403d45f0(CollectedObjectArena* self);

template <>
inline BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>::~BSTObjectArena() {
    FUN_1403d45f0(this);
}

template <>
inline BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena() {
    FUN_1403d4730(this);
}

template <>
inline PortalGraphRefTable::~BSTScatterTableBase() {
    FUN_1403d4fe0(this);
}

static __forceinline float GetMaskedComponent(const hkVector4f& v, const float* mask) {
    __m128 selected = _mm_and_ps(_mm_load_ps(mask), v.m_quad);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
    return _mm_cvtss_f32(selected);
}

// Q14: ternary floor form (as in 0x140497320) emits comiss xmm0, xmm7; jae and matches the gx/gy (r8d/ecx) register roles.
static __forceinline int FloorToGrid(float f) {
    float fi = static_cast<float>(static_cast<int>(f));
    return static_cast<int>(f - fi >= 0.0f ? fi : fi - 1.0f) >> 12;
}

// Our helper name: visits the cell's references under its lock until the functor stops.
static __forceinline void ForEachPortalRef(TESObjectCELL* apCell, const Lambda1& arFunctor) {
    BSAutoLock<BSSpinLock> lock(apCell->SpinLock);
    int i = static_cast<int>(apCell->ReferencesA.size) - 1;
    int res = 1;
    for (; i >= 0 && res == 1; --i) {
        res = FUN_1403ca6b0(&arFunctor, apCell->ReferencesA[i]);
    }
}

// Our helper name: walks the collected-geometry tree when it has a root.
static __forceinline void IterateNodes(const CollectedGeomMap& arMap, const IterateInteriorLambda& arFunctor) {
    if (arMap.pRoot)
        FUN_1403d0db0(arMap.pRoot, arFunctor);
}
static __forceinline void IterateNodes(const CollectedGeomMap& arMap, const IterateExteriorLambda& arFunctor) {
    if (arMap.pRoot)
        FUN_1403d0ee0(arMap.pRoot, arFunctor);
}

// src: PC_PDB_2019 0x1403b6cb0
void TESObjectCELL::BuildCollectedObjectsForRefs() {
    CollectedObjectArena collectedObjectArena;
    CollectedGeomMap collectedgeommap;

    bool bInterior = (ucCellFlags & 1) != 0;
    bool warnIfCombineFailure = bRenamePropertiesOnMaterialSwap.uValue.b;
    bRenamePropertiesOnMaterialSwap.uValue.b = true;
    FUN_141c91e10(bRenamePropertiesOnMaterialSwap);

    PortalGraphRefMap portalgraphrefmap(64);
    if (bInterior) {
        ForEachPortalRef(this, Lambda1(this, &portalgraphrefmap));
    }

    FUN_1403b4830(this);
    pLoadedData->combinedObjectNodes.Clear();
    FUN_1403b3600(this);

    ExtraCombinedRefs* pextra = static_cast<ExtraCombinedRefs*>(pExtraList->GetByType(0xc5));
    if (!pextra) {
        void* mem = MemoryManager::Instance().Allocate(0x90, 0, false);
        pextra = mem ? FUN_1400a8fe0(mem, 0x80, 4) : 0;
        pExtraList->Add(pextra);
    } else {
        FUN_1400b2150(pextra);
    }

    CollectRefsFunc collectrefsfunc = { this, &portalgraphrefmap, &pextra, &collectedgeommap, &collectedObjectArena };
    {
        BSAutoLock<BSSpinLock> lock(SpinLock);
        int i = static_cast<int>(ReferencesA.size) - 1;
        int res = 1;
        for (; i >= 0 && res == 1; --i) {
            res = FUN_1403ca960(&collectrefsfunc, ReferencesA[i]);
        }
    }

    if (!(ucCellFlags & 1)) {
        TESObjectCELL* pSkyCell = FUN_1404968a0(pWorldSpace);
        BSAutoLock<BSSpinLock> lock(pSkyCell->SpinLock);
        for (int i = static_cast<int>(pSkyCell->ReferencesA.size) - 1; i >= 0; --i) {
            TESObjectREFR* ref = pSkyCell->ReferencesA[i];
            if (ref) {
                int gx = FloorToGrid(ref->data.Location.x);
                int gy = FloorToGrid(ref->data.Location.y);
                if (gx == GetGridX() && gy == GetGridY()) {
                    FUN_1403ca960(&collectrefsfunc, ref);
                }
            }
        }
    }

    CombinedBodiesArena combinedStaticBodies;
    hknpMaterial defaultPhysicsStaticMaterial;
    defaultPhysicsStaticMaterial.m_staticFriction.setReal<true>(0.4f);

    void* pTlsVal = DAT_146a8d548;
    ProcessArrayFunc processarrayfunc = { this, &pTlsVal, &defaultPhysicsStaticMaterial, &combinedStaticBodies, &pextra };

    if (bInterior) {
        AddedScrapSet addedset;
        void* pobjdata;
        FUN_1403cf810(&portalgraphrefmap.table,
                      ForEachLambda(&collectedgeommap, &pobjdata, &addedset, &processarrayfunc));

        IterateNodes(collectedgeommap, IterateInteriorLambda(&addedset, &processarrayfunc, this));
    } else {
        IterateNodes(collectedgeommap, IterateExteriorLambda(&processarrayfunc, this));
    }

    if (combinedStaticBodies.Size != 0) {
        hkVector4f combinedBodyPos;
        hknpCompressedMeshShape* pShape = FUN_141d8c7b0(combinedStaticBodies, combinedBodyPos);
        if (pShape) {
            void* sysDataMem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hknpPhysicsSystemData));
            hknpPhysicsSystemData* pSysData = sysDataMem ? FUN_14005de80(sysDataMem) : 0;

            hknpBodyCinfo& cinfo = pSysData->m_bodyCinfos.expandOne();
            cinfo.m_shape = pShape;
            cinfo.m_collisionFilterInfo = 1;
            pShape->addReference();
            pSysData->m_referencedObjects.pushBackRef(pShape);
            pShape->removeReference();
            pShape->removeReference();

            pSysData->m_materials.expandOne() = defaultPhysicsStaticMaterial;

            void* physSysMem = MemoryManager::Instance().Allocate(sizeof(bhkPhysicsSystem), 0, false);
            bhkPhysicsSystem* pPhysSys = physSysMem ? FUN_141d83b60(physSysMem, *pSysData) : 0;
            pSysData->removeReference();

            void* colObjMem = MemoryManager::Instance().Allocate(sizeof(bhkNPCollisionObject), 0, false);
            NiPointer<NiCollisionObject> spColObj(colObjMem ? FUN_141d7eff0(colObjMem, 0, *pPhysSys) : 0);

            void* nodeMem = MemoryManager::Instance().Allocate(sizeof(NiNode), 16, true);
            NiPointer<NiNode> spNode(nodeMem ? FUN_141b98920(nodeMem, 0) : 0);
            FUN_14005f600(spNode, spColObj);

            void* flagsMem = MemoryManager::Instance().Allocate(0x20, 0, false);
            FUN_141b978c0(spNode, reinterpret_cast<NiExtraData*>(flagsMem ? FUN_141cade80(flagsMem, 2) : 0));

            NiPoint3 pos;
            pos.x = GetMaskedComponent(combinedBodyPos, DAT_142c86950) * DAT_1436e9bbc;
            pos.y = GetMaskedComponent(combinedBodyPos, DAT_142c86960) * DAT_1436e9bbc;
            pos.z = GetMaskedComponent(combinedBodyPos, DAT_142c86980) * DAT_1436e9bbc;
            spNode->m_translate = pos;

            char pname[260];
            FUN_1400431d0(pname, sizeof(pname), "%08X_%s", iFormID & 0xffffff, DAT_1436e9ac8);
            FUN_141b97820(spNode, BSFixedString(pname));
            FUN_141d81150(spNode, true);

            pLoadedData->combinedObjectNodes.Add(spNode);

            bhkWorld* pWorld = (ucCellFlags & 1) ? FUN_140094f80(pExtraList) : *DAT_1458d0a90;
            FUN_141d70a50(pWorld, spNode, true, false, 7, false, 0);

            NiUpdateData ud;
            FUN_141ba3be0(spNode, ud);
        }

        CombinedBodiesArena::Iterator it = combinedStaticBodies.begin();
        CombinedBodiesArena::Iterator end = combinedStaticBodies.end();
        for (; it != end; ++it) {
            (*it).m_shape->removeReference();
        }
    }

    FUN_1403b46b0(this);
    bRenamePropertiesOnMaterialSwap.uValue.b = warnIfCombineFailure;
    FUN_141c91e10(bRenamePropertiesOnMaterialSwap);
}
