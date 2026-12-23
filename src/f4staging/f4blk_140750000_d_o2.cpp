// src/f4staging/f4blk_140750000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <new>

// @f4 0x14075d160
namespace f4m_14075d160 {
// A reference-counted object: the count at +0x08, the release slot at +0x08.
// src: reasoned name
class RefObject {
public:
    virtual void slot0();     // +0x00
    virtual void slot1();     // +0x08
    long m_iRefCount;         // +0x08
};

// Takes a temporary reference for the length of the scope.  src: reasoned name
class ObjectPtr {
public:
    ObjectPtr(RefObject* pObject) : m_pObject(pObject)
    {
        if (m_pObject != NULL)
            _InterlockedIncrement(&m_pObject->m_iRefCount);
    }

    ~ObjectPtr()
    {
        if (m_pObject != NULL &&
            _InterlockedDecrement(&m_pObject->m_iRefCount) == 0)
            m_pObject->slot1();
    }

    RefObject* m_pObject;
};

// One queued element: the kind at +0x10 and the object at +0x18.
// src: reasoned name
struct Element {
    uint8_t m_pad00[0x10];
    uint32_t m_ui10;       // +0x10
    uint8_t m_pad14[0x04];
    RefObject* m_pObject18; // +0x18
};

// The owner of the element array.  src: reasoned name
struct Holder {
    uint8_t m_pad000[0x128];
    Element** m_ppElements128;  // +0x128
    uint8_t m_pad130[0x08];
    uint32_t m_uiCount138;      // +0x138
};

// Drops the temporary reference of every queued element of the given kind.
// src: reasoned name
void FUN_14075d160(void* unused, Holder** ppHolder)
{
    for (uint32_t i = 0; i < (*ppHolder)->m_uiCount138; ++i)
    {
        Element* pElement = (*ppHolder)->m_ppElements128[i];
        if (pElement->m_ui10 == 1)
        {
            RefObject* pObject = pElement->m_pObject18;
            if (pObject != NULL)
            {
                ObjectPtr reference(pObject);
            }
        }
    }
}
}   // namespace f4m_14075d160

// @f4 0x14075d1d0
namespace f4m_14075d1d0 {
extern unsigned char DAT_145a06010[];
void FUN_141b10930(void*);

void* FUN_14075d1d0(void* apArg1)
{
    FUN_141b10930(DAT_145a06010);
    return apArg1;
}
}   // namespace f4m_14075d1d0

// @f4 0x14075d200
namespace f4m_14075d200 {
extern uint8_t DAT_145a06010;
void* FUN_141b10bf0(void*);

void* FUN_14075d200(void) {
    return FUN_141b10bf0(&DAT_145a06010);
}
}   // namespace f4m_14075d200

// @f4 0x14075d220
namespace f4m_14075d220 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }


private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMap<K, V, BSTDefaultScatterTable> {
};

class BSNavmesh {
public:
    virtual void DeleteThis(unsigned int flags);
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    void Reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
    }

    T* pPtr;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const;

    unsigned int GetID() const { return NavMeshID; }

    unsigned int NavMeshID;
};

class ObstacleTaskData {
public:
    bool GetNewNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh);
};

namespace {

// src: PC_PDB_2019 0x14075d220
bool GetCurrentOrPendingNavmeshAndTask(BSNavmeshInfo* apNavmeshInfo, BSTScrapHashMap<unsigned int, ObstacleTaskData*>& arMeshToTaskMap, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspOutNavmesh, ObstacleTaskData*& arpOutTask)
{
    arspOutNavmesh.Reset();
    arpOutTask = 0;
    unsigned int id = apNavmeshInfo->NavMeshID;
    if (arMeshToTaskMap.GetAt(id, arpOutTask) && arpOutTask)
        arpOutTask->GetNewNavMesh(arspOutNavmesh);
    else
        apNavmeshInfo->GetNavMesh(arspOutNavmesh);
    return arspOutNavmesh.pPtr != 0;
}

}
}   // namespace f4m_14075d220

// @f4 0x14075d310
namespace f4m_14075d310 {
class NiNode;
class NiCollisionObject;
class NiExtraData;
class NiTimeController;
struct NiRTTI;

// src: RTTI for the scene graph smart pointer.
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void ReservedVirtual();
    virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraData* m_pkExtraData;
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

// src: PC_PDB_2019 0x14075d310
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: RTTI for the scene graph child array and its allocator.
template <class T>
class NiTNewInterface;

template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    uint16_t GetSize() const { return m_usSize; }
    const T& GetAt(uint32_t index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

// src: Modding community child array layout.
class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

// src: Reasoned name for the packed collision filter.
class CFilter {
public:
    uint32_t GetLayer() const { return filterInfo & 0x7f; }

private:
    uint32_t filterInfo;
};

// src: PC_PDB_2019 0x141d7f370
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
    CFilter GetCollisionFilterInfo() const; // src: PC_PDB_2019 0x141d80640
};

class TESDescription {
public:
    virtual ~TESDescription();

    uint32_t fileOffset;
    uint32_t stringID;
};

// src: Modding community collision layer form layout.
class BGSCollisionLayer : public TESForm, public TESDescription {
public:
    static const BGSCollisionLayer* GetCollisionLayerFromIndex(uint32_t index); // src: PC_PDB_2019 0x1404a7310

    const char* layerName;
    uint32_t layerIndex;
    uint32_t debugColor;
    uint32_t isTrigger : 1;
    uint32_t isSensor : 1;
    uint32_t isNavmeshObstacle : 1;

    bool IsNavmeshObstacle() const { return isNavmeshObstacle != 0; }
};

namespace {

// src: PC_PDB_2019 0x14075d310
bool HasNavmmeshObstacleCollider_Recursive(NiAVObject* const ap3D)
{
    bool found = false;
    bhkNPCollisionObject* collision = bhkNPCollisionObject::GetbhkNPCollisionObject(ap3D);
    if (collision) {
        const BGSCollisionLayer* layer =
            BGSCollisionLayer::GetCollisionLayerFromIndex(collision->GetCollisionFilterInfo().GetLayer());
        if (layer && layer->IsNavmeshObstacle()) {
            found = true;
        }
    }

    if (!found && ap3D) {
        NiNode* node = ap3D->IsNode();
        if (node) {
            // src: Reasoned values from child visitation.
            enum class VisitResult { Stop, Continue };
            VisitResult visitResult = VisitResult::Continue;
            for (uint32_t index = 0; visitResult == VisitResult::Continue && index < node->m_kChildren.GetSize();
                 ++index) {
                const NiPointer<NiAVObject>& child = node->m_kChildren.GetAt(index);
                if (child) {
                    found = HasNavmmeshObstacleCollider_Recursive(child);
                    visitResult = found ? VisitResult::Stop : VisitResult::Continue;
                }
            }
        }
    }

    return found;
}

} // namespace
}   // namespace f4m_14075d310

// @f4 0x14075d3f0
namespace f4m_14075d3f0 {
// Target of this unit.  src: address in the executable (placeholder name, Q9).
bool FUN_14075d310(void* obj);

// FUN_14075d3f0: evaluate the object, cache the boolean result through the
// out-pointer, and report whether the cached value is false.
bool FUN_14075d3f0(bool** out, void* obj)
{
    bool result = FUN_14075d310(obj);
    **out = result;
    return **out == false;
}
}   // namespace f4m_14075d3f0

// @f4 0x14075d420
namespace f4m_14075d420 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14075d420Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14075d420Functor {
    const void* const* vtable;
    Unknown14075d420Allocator* allocator;
};

// src: PC_PDB_2019 (class NiPoint3)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

class TESWorldSpace;

// A cell; only the fields used here.  src: PC_PDB_2019 (TESObjectCELL layout: cCellState at 0x44)
class TESObjectCELL {
public:
    TESWorldSpace* GetWorldSpace() const;

    void* vtable;
    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    void* unk20;
    void* unk28;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
};

// src: f4decomp_symbols.json
class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(uint32_t aiKey) const;
};

// src: f4decomp_symbols.json
class TES {
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* DAT_145aa4288;

// src: f4decomp_symbols.json
class BSPathing {
public:
    bool DoAABBsOverlap(const NiPoint3& arMinA, const NiPoint3& arMaxA, const NiPoint3& arMinB, const NiPoint3& arMaxB) const;
};

extern BSPathing* DAT_1458cd038;

// The width of an exterior cell, 4096 units.
extern float DAT_142c86928;

// A BSScrapArray<TESObjectCELL*>.
class Unknown14075d420CellArray {
public:
    Unknown14075d420Allocator allocator;
    BSTArrayBase base;
};

// A NiPoint3 padded to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class NiPoint3A : public NiPoint3 {
public:
    float w;
};

// src: PC_PDB_2019 hkQuaternionf
struct hkQuaternionf {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    float entry[3][4];
};

class bhkNPCollisionObject;
class BSNavmeshObstacleCoverData;

// An obstacle on the navmeshes; only the fields up to the bounds.  src: PC_PDB_2019 BSNavmeshObstacleData
class BSNavmeshObstacleData : public NiRefObject {
public:
    bhkNPCollisionObject* pColObj;
    BSNavmeshObstacleCoverData* spCoverData;
    NiPoint3A Center;
    hkQuaternionf hkRot;
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin;
    NiPoint3A OriginalMax;
    NiPoint3A BoxMin;
    NiPoint3A BoxMax;
    NiPoint3A aabbMin;
    NiPoint3A aabbMax;
};

// A NiPointer<BSNavmeshObstacleData>.
class Unknown14075d420ObstaclePtr {
public:
    BSNavmeshObstacleData* operator->() const { return object; }

    BSNavmeshObstacleData* object;
};

// The largest whole number not above afValue.
inline float Floor(float afValue)
{
    float fResult = static_cast<float>(static_cast<int32_t>(afValue));
    if (!(afValue - fResult >= 0.0f)) {
        fResult -= 1.0f;
    }
    return fResult;
}

// The key of the exterior cell at grid position (aX, aY).
inline uint32_t CellKey(int16_t aX, int16_t aY)
{
    return (aX << 16) | static_cast<uint16_t>(aY);
}

// (anonymous namespace)::GetCellListForObstacle: the current cell when it is an interior; otherwise the attached
// cells of the 3x3 block around the obstacle whose bounds overlap the obstacle's.  src: PC_PDB_2019 0x14075d420
void FUN_14075d420(const Unknown14075d420ObstaclePtr& apData, Unknown14075d420CellArray& arReturnCellArray)
{
    TESObjectCELL* pCurrentCell = DAT_145aa4288->GetCurrentCell();
    if (pCurrentCell) {
        if (pCurrentCell->sCellFlags & 1) {
            Unknown14075d420Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &arReturnCellArray.allocator;
            uint32_t index = arReturnCellArray.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arReturnCellArray.allocator.capacity, sizeof(TESObjectCELL*));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                TESObjectCELL** slot = static_cast<TESObjectCELL**>(arReturnCellArray.allocator.data) + index;
                if (slot) {
                    *slot = pCurrentCell;
                }
            }
        } else {
            int32_t iCellX = static_cast<int32_t>(Floor(apData->Center.x)) >> 12;
            int32_t iCellY = static_cast<int32_t>(Floor(apData->Center.y)) >> 12;
            for (int32_t x = iCellX - 1; x <= iCellX + 1; ++x) {
                for (int32_t y = iCellY - 1; y <= iCellY + 1; ++y) {
                    TESWorldSpace* pWorld = pCurrentCell->GetWorldSpace();
                    TESObjectCELL* pCell = pWorld->GetCellFromKey(CellKey(static_cast<int16_t>(x), static_cast<int16_t>(y)));
                    if (pCell && pCell->cCellState == 8) {
                        NiPoint3 cellMin(static_cast<float>(x << 12), static_cast<float>(y << 12), -FLT_MAX);
                        NiPoint3 cellMax(DAT_142c86928 + cellMin.x, DAT_142c86928 + cellMin.y, FLT_MAX);
                        if (DAT_1458cd038->DoAABBsOverlap(cellMin, cellMax, apData->aabbMin, apData->aabbMax)) {
                            Unknown14075d420Functor functor;
                            functor.vtable = DAT_142c49db8;
                            functor.allocator = &arReturnCellArray.allocator;
                            uint32_t index = arReturnCellArray.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arReturnCellArray.allocator.capacity, sizeof(TESObjectCELL*));
                            functor.vtable = DAT_142c496c8;
                            if (index != 0xffffffff) {
                                TESObjectCELL** slot = static_cast<TESObjectCELL**>(arReturnCellArray.allocator.data) + index;
                                if (slot) {
                                    *slot = pCell;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14075d420

// @f4 0x14075d910
namespace f4m_14075d910 {
// <lambda_ba8eb63499612935aea6af78ca4414e6>::operator()
// src: PC_PDB_2019 0x14075d910
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class CFilter
{
public:
    CFilter() {}
    unsigned int uiFilter;
    unsigned int GetLayer() const { return uiFilter & 0x7f; }
};

class BGSCollisionLayer
{
public:
    static const BGSCollisionLayer* GetCollisionLayerFromIndex(unsigned int auiIndex);
    char pad[0x40];
    unsigned int uiFlags; // +0x40
    bool IsBit2() const { return (uiFlags >> 2) & 1; }
};

class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    CFilter GetCollisionFilterInfo() const;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&m_uiRefCount) == 0) DeleteThis(); }
};

template <class T> class NiPointer
{
public:
    NiPointer& operator=(T* p)
    {
        T* old = m_pObject;
        if (old != p)
        {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class BSNavmeshObstacleData
{
public:
    char pad00[0x10];
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +0x10
    char pad18[0x100];
    unsigned int iIndex; // +0x118
    float fScale;    // +0x11c
    char pad120[2];
    bool bForce;     // +0x122
};

class NavMeshObstacleManager
{
    friend struct Lambda_14075d910;
private:
    static bool UpdateObstacleData(BSNavmeshObstacleData* apData);
};

struct Lambda_14075d910
{
    BSNavmeshObstacleData* pData;
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* apObject) const;
};

BSContainer::ForEachResult Lambda_14075d910::operator()(bhkNPCollisionObject* apObject) const
{
    const BGSCollisionLayer* pLayer = BGSCollisionLayer::GetCollisionLayerFromIndex(apObject->GetCollisionFilterInfo().GetLayer());
    if ((pLayer && pLayer->IsBit2()) || pData->bForce)
    {
        pData->iIndex = 0xffffffff;
        pData->fScale = 1.0f;
        pData->spCollisionObject = apObject;
        NavMeshObstacleManager::UpdateObstacleData(pData);
        return BSContainer::kContinue;
    }
    return BSContainer::kStop;
}
}   // namespace f4m_14075d910

// @f4 0x14075d9f0
namespace f4m_14075d9f0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14075d9f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A position in a BSTArray.
template <class T>
class Unknown14075d9f0Iterator {
public:
    explicit Unknown14075d9f0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14075d9f0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14075d9f0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown14075d9f0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14075d9f0Iterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown14075d9f0Iterator<T>(first);
    }
    Unknown14075d9f0Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown14075d9f0Iterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t i = 0;
        uint32_t index = (uint32_t)-1;
        for (; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14075d9f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Free()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BSNavmeshInfo;

// src: f4decomp_symbols.json
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    // BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
    BSNavmeshInfo* FUN_1424acdf0();
};

// The form part of a navmesh.  src: PC_PDB_2019 (TESForm layout)
class Unknown14075d9f0Form {
public:
    virtual ~Unknown14075d9f0Form();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
};

// A NavMesh: a form whose navmesh part, at 0x28, holds the reference count.
class Unknown14075d9f0NavMesh : public Unknown14075d9f0Form {
public:
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            delete this;
        }
    }

    BSNavmesh navmesh;
    uint32_t refCount;
};

// A BSTSmartPointer<NavMesh>.
class Unknown14075d9f0NavMeshPtr {
public:
    ~Unknown14075d9f0NavMeshPtr()
    {
        Unknown14075d9f0NavMesh* pObject = object;
        if (pObject) {
            pObject->DecRef();
        }
    }
    Unknown14075d9f0NavMesh* operator->() const { return object; }

    Unknown14075d9f0NavMesh* object;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14075d9f0ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSScrapArray<BSTSmartPointer<NavMesh> >.
class Unknown14075d9f0NavMeshList {
public:
    Unknown14075d9f0Iterator<Unknown14075d9f0NavMeshPtr> begin()
    {
        Unknown14075d9f0NavMeshPtr* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown14075d9f0NavMeshPtr*>(allocator.data);
        }
        return Unknown14075d9f0Iterator<Unknown14075d9f0NavMeshPtr>(first);
    }
    Unknown14075d9f0Iterator<Unknown14075d9f0NavMeshPtr> end()
    {
        Unknown14075d9f0NavMeshPtr* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown14075d9f0NavMeshPtr*>(allocator.data) + base.size;
        }
        return Unknown14075d9f0Iterator<Unknown14075d9f0NavMeshPtr>(last);
    }

    void Clear()
    {
        if (allocator.data) {
            Unknown14075d9f0NavMeshPtr* item = static_cast<Unknown14075d9f0NavMeshPtr*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Unknown14075d9f0NavMeshPtr();
                ++item;
            }
            base.size = 0;
        }
    }

    Unknown14075d9f0ScrapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 NiPoint3A
struct NiPoint3A {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 hkQuaternionf
struct hkQuaternionf {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    float entry[3][4];
};

class bhkNPCollisionObject;
class BSNavmeshObstacleCoverData;
class BSDynamicTriShape;

// An obstacle on the navmeshes.  src: PC_PDB_2019 BSNavmeshObstacleData
class BSNavmeshObstacleData : public NiRefObject {
public:
    bhkNPCollisionObject* pColObj;
    BSNavmeshObstacleCoverData* spCoverData;
    NiPoint3A Center;
    hkQuaternionf hkRot;
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin;
    NiPoint3A OriginalMax;
    NiPoint3A BoxMin;
    NiPoint3A BoxMax;
    NiPoint3A aabbMin;
    NiPoint3A aabbMax;
    NiPoint3A Rotation;
    uint64_t iLastUpdateTime;
    uint32_t SourceFormID;
    float SourceScale;
    bool bActive;
    bool bExterior;
    bool bExternallyControlled;
    Unknown14075d9f0Array<BSNavmeshInfo*> Navmeshes;
    BSDynamicTriShape* sp3DNode;
};

// src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The obstacles placed by one reference.  src: PC_PDB_2019 BSNavmeshReferenceObstacleArray
class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint32_t SourceFormID;
    float SourceScale;
    Unknown14075d9f0Array<NiPointer<BSNavmeshObstacleData> > Obstacles;
};

// src: PC_PDB_2019 OBSTACLE_TASK_TYPE (the enumerator names are descriptive, not the real ones)
enum OBSTACLE_TASK_TYPE {
    OBSTACLE_TASK_ENTER_NAVMESH = 0x30,
    OBSTACLE_TASK_LEAVE_NAVMESH = 0x40
};

// src: f4decomp_symbols.json
class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

// (anonymous namespace)::GetNavMeshListForObstacle.  src: PC_PDB_2019 0x14075d6b0
bool FUN_14075d6b0(const NiPointer<BSNavmeshObstacleData>& apData, Unknown14075d9f0NavMeshList& arReturnNavMeshArray);

// src: PC_PDB_2019 NavMeshObstacleManager
class NavMeshObstacleManager {
private:
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apInfo);
    static bool UpdateObstacleData(BSNavmeshObstacleData* apData);

public:
    // What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum Unknown14075d9f0Result {
        kUnknown14075d9f0Stop = 0,
        kUnknown14075d9f0Continue = 1
    };

    // The lambda that moves every obstacle of a reference onto the navmeshes it now overlaps.
    struct Unknown14075d9f0Lambda {
        // src: PC_PDB_2019 0x14075d9f0
        Unknown14075d9f0Result FUN_14075d9f0(const uint32_t& __formal, NiPointer<BSNavmeshReferenceObstacleArray>& arObstaclesA) const;

        NavMeshObstacleManager* pManager;
        Unknown14075d9f0NavMeshList* pNavMeshList;
    };
};

// For each obstacle: removes it from the navmeshes it was on, updates it, and adds it to the navmeshes it overlaps now.
// src: PC_PDB_2019 0x14075d9f0
NavMeshObstacleManager::Unknown14075d9f0Result NavMeshObstacleManager::Unknown14075d9f0Lambda::FUN_14075d9f0(const uint32_t& __formal, NiPointer<BSNavmeshReferenceObstacleArray>& arObstaclesA) const
{
    for (auto& spObstacle : arObstaclesA->Obstacles) {
        for (auto pNavInfo : spObstacle->Navmeshes) {
            pManager->GetTaskForNavMesh(pNavInfo)->AddOperation(spObstacle, OBSTACLE_TASK_LEAVE_NAVMESH);
        }
        spObstacle->Navmeshes.Free();
        UpdateObstacleData(spObstacle.m_pObject);
        FUN_14075d6b0(spObstacle, *pNavMeshList);
        for (auto& spNavMesh : *pNavMeshList) {
            pManager->GetTaskForNavMesh(spNavMesh->navmesh.FUN_1424acdf0())->AddOperation(spObstacle, OBSTACLE_TASK_ENTER_NAVMESH);
            BSNavmeshInfo* pInfo = spNavMesh->navmesh.FUN_1424acdf0();
            Unknown14075d9f0Array<BSNavmeshInfo*>& navmeshes = spObstacle->Navmeshes;
            if (navmeshes.GetItemIndex(pInfo) == (uint32_t)-1) {
                navmeshes.Add(pInfo);
            }
        }
        pNavMeshList->Clear();
    }
    return kUnknown14075d9f0Continue;
}
}   // namespace f4m_14075d9f0

// @f4 0x14075dcd0
namespace f4m_14075dcd0 {
// addr: 0x14075dcd0
// src: public symbol PC_PDB_2019 0x14075dcd0
// NavMeshObstacleManager lambda operator()(apColObj)

class TESForm;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

class Pathing_14075dcd0
{
public:
    TESForm* FUN_14076c940(unsigned int auiFormID) const throw();   // GetFormByNumericID
};

extern Pathing_14075dcd0* DAT_1458cd038;

class BSScrapArrayAllocator;

struct Obstacle_14075dcd0
{
    virtual void Unk00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long iNewCount = _InterlockedDecrement(&iRefCount);
        if (iNewCount == 0)
            DeleteThis();
    }

    volatile long iRefCount;
    char pad0c[0x118 - 0xc];
    unsigned int uiFormID;
};

struct ObstacleEntry_14075dcd0
{
    void* key;
    Obstacle_14075dcd0* value;
    ObstacleEntry_14075dcd0* next;
};

struct ObstacleMap_14075dcd0
{
    char pad00[0xbc];
    unsigned int uiCapacity;
    char padc0[0x8];
    ObstacleEntry_14075dcd0* pSentinel;
    char padd0[0x8];
    ObstacleEntry_14075dcd0* pEntries;

    ObstacleEntry_14075dcd0* Find(unsigned int auiHash, void* const& arKey) const
    {
        ObstacleEntry_14075dcd0* result = 0;
        if (pEntries)
        {
            ObstacleEntry_14075dcd0* entry = &pEntries[auiHash & (uiCapacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == arKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pSentinel);
            }
        }
        return result;
    }

    bool GetAt(void* const& arKey, Obstacle_14075dcd0*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        ObstacleEntry_14075dcd0* pEntry = Find(uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
        {
            Obstacle_14075dcd0* pValue = pEntry->value;
            if (pValue)
            {
                arValue = pValue;
                _InterlockedIncrement(&pValue->iRefCount);
            }
        }
        return bFound;
    }
};

struct FormArray_14075dcd0
{
    void* vtbl;
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    BSTArrayBase kBase;

    unsigned int Add(TESForm* const& arItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kAllocator((BSScrapArrayAllocator*)this);
        unsigned int uiIndex = kBase.AddUninitialized(kAllocator, uiCapacity, sizeof(TESForm*));
        if (uiIndex != (unsigned int)-1)
            ::new (&pData[uiIndex]) TESForm*(arItem);
        return uiIndex;
    }
};

class Lambda_14075dcd0
{
public:
    int FUN_14075dcd0(void* apColObj) const;

    ObstacleMap_14075dcd0* pManager;
    FormArray_14075dcd0* pForms;
};

int Lambda_14075dcd0::FUN_14075dcd0(void* apColObj) const
{
    Obstacle_14075dcd0* spObstacle = 0;
    if (pManager->GetAt(apColObj, spObstacle))
    {
        TESForm* pForm = DAT_1458cd038->FUN_14076c940(spObstacle->uiFormID);
        if (pForm)
        {
            pForms->Add(pForm);
        }
        spObstacle->DecRefCount();
    }
    return 1;
}
}   // namespace f4m_14075dcd0
