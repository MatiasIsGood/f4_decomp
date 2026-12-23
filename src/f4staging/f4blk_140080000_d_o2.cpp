// src/f4staging/f4blk_140080000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14008d110
namespace f4m_14008d110 {
class TBO_InstanceData;
class TESObjectCELL;

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    static bool GetIsPlayableDroppedWeapon(const class TESObjectREFR& arDroppedItem);
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x1a - 0x08];
    uint8_t cFormType;
};

enum FORM_TYPE {
    kFormType_WEAP = 0x2b
};

// src: PC_PDB_2019 (class names).  Reasoned layout: the weapon's own instance data and its animation type.
class TESObjectWEAP : public TESForm {
public:
    enum {
        kFlag_NotPlayable = 1 << 20
    };
    enum WEAPON_TYPE {
        kType_Grenade = 8
    };

    struct InstanceData {
        bool IsNotPlayable() const { return ((uiFlags >> 20) & 1) != 0; }

        uint8_t unk00[0x110];
        uint32_t uiFlags;
    };

    uint8_t unk20[0x198 - 0x20];
    InstanceData kWeaponData;
    uint8_t unk2ac[0x2cf - 0x2ac];
    uint8_t cType;
};

// src: PC_PDB_2019 (class and field names).  Reasoned layout.
class TESObjectREFR {
public:
    uint8_t unk00[0xe0];
    TESForm* pBaseObject;
    uint8_t unke8[0x100 - 0xe8];
    ExtraDataList* pExtraList;
};

// src: PC_PDB_2019 0x14008d110
bool ExtraDataList::GetIsPlayableDroppedWeapon(const TESObjectREFR& arDroppedItem)
{
    TESForm* pBase = arDroppedItem.pBaseObject;
    if (pBase && pBase->cFormType == kFormType_WEAP) {
        const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(pBase);
        if (pWeapon->cType != TESObjectWEAP::kType_Grenade) {
            const TESObjectWEAP::InstanceData* pData =
                reinterpret_cast<const TESObjectWEAP::InstanceData*>(arDroppedItem.pExtraList->GetInstanceData());
            const bool bNotPlayable = pData ? pData->IsNotPlayable() : pWeapon->kWeaponData.IsNotPlayable();
            if (!bNotPlayable) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14008d110

// @f4 0x14008d170
namespace f4m_14008d170 {
// src: PC_PDB_2019 (memory manager and singleton state)
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* block, bool aligned) throw();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence) throw();
};

// src: PC_PDB_2019 (reference, form, and pointer types)
class TESFile;
class TESObjectREFR;

enum FormType {
    kArmor = 0x1d,
    kLight = 0x22,
    kWeapon = 0x2b
};

enum WeaponType {
    kStaff = 8
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {
};

// src: reasoned partial layout of the weapon's form components and instance data.
class TESObjectWEAP : public TESBoundObject {
public:
    std::aligned_storage<0x2af, 1>::type weaponDataPrefix;
    uint8_t weaponType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

struct OBJ_REFR {
    float angles[3];
    float position[3];
    TESBoundObject* objectReference;
};

// src: reasoned partial layout of the reference's secondary interfaces and state.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    std::aligned_storage<0x98, 8>::type referenceState;
    OBJ_REFR data;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}

    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        T* oldObject = m_pObject;
        if (oldObject != other.m_pObject) {
            if (other.m_pObject) {
                other.m_pObject->IncRefCount();
            }
            m_pObject = other.m_pObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }

    void Acquire(T* const& other) throw()
    {
        other->IncRefCount();
        m_pObject = other;
    }

    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }

private:
    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& result) throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSSimpleList<ObjectRefHandle> DroppedItemList;
bool FUN_14000ac90(const ObjectRefHandle& handle, TESObjectREFR*& result) throw();

typedef void (*RemoveHandleCallback)(DroppedItemList*, void*);

void FUN_1400b4c40(DroppedItemList* list, RemoveHandleCallback callback, void* context) throw();

// src: reasoned name for the extra data that holds dropped item handles.
enum ExtraDataType {
    kDroppedItemList = 0x39
};

struct BSExtraData {
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraDroppedItemList : public BSExtraData {
public:
    DroppedItemList items;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& aspDroppedShieldTorchStaffOut);
};

// src: PC_PDB_2019 0x14008d170
void ExtraDataList::GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& aspDroppedShieldTorchStaffOut)
{
    NiPointer<TESObjectREFR> sptemp;
    ExtraDroppedItemList* extra = static_cast<ExtraDroppedItemList*>(GetByType(kDroppedItemList));
    if (extra) {
        DroppedItemList* item = &extra->items;
        while (!sptemp && item && (item->m_pkNext || item->m_item.handle)) {
            TESObjectREFR* reference = nullptr;
            FUN_14000ac90(item->m_item, reference);
            if (reference) {
                TESBoundObject* base = reference->data.objectReference;
                unsigned int formType = base->formType;
                if (formType == kArmor || formType == kLight ||
                    (formType == kWeapon && static_cast<TESObjectWEAP*>(base)->weaponType == kStaff)) {
                    sptemp.Acquire(reference);
                }
                item = item->m_pkNext;
                reference->DecRefCount();
            } else {
                DroppedItemList* next = item->m_pkNext;
                if (next) {
                    item->m_pkNext = next->m_pkNext;
                    item->m_item = next->m_item;
                    next->m_pkNext = nullptr;
                    FUN_1400b4c40(next, nullptr, nullptr);
                    MemoryManager::GetSingleton().Deallocate(next, false);
                } else {
                    item->m_item.handle = 0;
                }
                continue;
            }
            if (sptemp) {
                break;
            }
        }
    }
    aspDroppedShieldTorchStaffOut = sptemp;
}
}   // namespace f4m_14008d170

// @f4 0x14008d320
namespace f4m_14008d320 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14008d320(void* a)
{
    void* p = FUN_1400436a0(a, 3);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_14008d320

// @f4 0x14008d350
namespace f4m_14008d350 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* FUN_1400436a0(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d350 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d350* FUN_14007f3a0(void* memory);
void FUN_140042fa0(void* owner, TagEntry_14008d350* entry);
void FUN_140043ea0(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d350 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_14008d350(void* owner, void* payload)
{
    AllocationContext_14008d350 scope;
    scope.Enter(0x5e);
    if (payload) {
        TagEntry_14008d350* entry = (TagEntry_14008d350*)FUN_1400436a0(owner, 3);
        if (entry) {
            entry->payload = payload;
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_14008d350* created = memory ? FUN_14007f3a0(memory) : 0;
            created->payload = payload;
            FUN_140042fa0(owner, created);
        }
    } else {
        FUN_140043ea0(owner, 3);
    }
    scope.Leave();
}
}   // namespace f4m_14008d350

// @f4 0x14008d430
namespace f4m_14008d430 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14008d430(void* a)
{
    void* p = FUN_1400436a0(a, 0xa2);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_14008d430

// @f4 0x14008d590
namespace f4m_14008d590 {
// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
const BSExtraData* FUN_1400436a0(const class ExtraDataList* apList, uint8_t aeType);

class BGSLocationRefType;

// The engine's array as these extras hold it: data, capacity, size.  src: PC_PDB_2019 (class name)
template <class T>
struct ExtraArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    // The index of the first element whose key is akKey, or -1.
    template <class K>
    int Find(const K& akKey) const
    {
        int iIndex = -1;
        for (uint32_t i = 0; i < size && iIndex == -1; ++i) {
            const bool cond326 = static_cast<const T*>(data)[i] == akKey;
            if (cond326) {
                iIndex = static_cast<int>(i);
            }
        }
        return iIndex;
    }

};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraLocationRefType : public BSExtraData {
public:
    ExtraArray<const BGSLocationRefType*> kTypes;
};

enum EXTRA_DATA_TYPE {
    kExtraData_LocationRefType = 0x8b
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    bool HasLocationRefType(const BGSLocationRefType* apType) const;
};

// src: PC_PDB_2019 0x14008d590
bool ExtraDataList::HasLocationRefType(const BGSLocationRefType* apType) const
{
    const ExtraLocationRefType* pExtra = static_cast<const ExtraLocationRefType*>(FUN_1400436a0(this, kExtraData_LocationRefType));
    if (pExtra) {
        if (apType) {
            const int iIndex = pExtra->kTypes.Find(apType);
            const bool bResult = iIndex != -1;
            return bResult;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14008d590

// @f4 0x14008d600
namespace f4m_14008d600 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) uint32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct ContextSave
{
    void Enter(uint32_t context)
    {
        old = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct BSExtraData
{
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// Extra data holding a list of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ExtraPointerList : BSExtraData
{
    PointerArray array;
};

struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type);
};

void FUN_1400a3ae0(PointerArray* list, void** item);
ExtraPointerList* FUN_1400b9d40(void* memory);
void FUN_140042fa0(ExtraDataList* list, BSExtraData* data);

void FUN_14008d600(ExtraDataList* list, void* item)
{
    if (!item)
        return;
    void* value = item;
    ContextSave save;
    save.Enter(0x5e);
    ExtraPointerList* extra = static_cast<ExtraPointerList*>(list->GetByType(0x8b));
    if (extra)
    {
        FUN_1400a3ae0(&extra->array, &item);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = DAT_1438cc980.Allocate(0x30, 0, false);
        if (memory)
            extra = FUN_1400b9d40(memory);
        else
            extra = 0;
        PointerArray* array = &extra->array;
        uint32_t capacity = extra->array.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
        uint32_t index = array->AddUninitialized(functor, capacity, sizeof(void*));
        if (index != 0xFFFFFFFF)
        {
            void** slot = &static_cast<void**>(array->data)[index];
            if (slot)
                *slot = value;
        }
        FUN_140042fa0(list, extra);
    }
    save.Restore();
}
}   // namespace f4m_14008d600

// @f4 0x14008d730
namespace f4m_14008d730 {
class BGSLocationRefType;

struct BSExtraData
{
    void* vtable;
    BSExtraData* next;
    uint8_t type;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
    void Remove(uint32_t index, uint32_t count);

    uint32_t Find(const BGSLocationRefType* value) const
    {
        uint32_t count = size;
        uint32_t found = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < count && found == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<T*>(data)[i] == value)
            {
                found = i;
            }
        }
        return found;
    }
};

struct ExtraLocationRefType : BSExtraData
{
    BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> locRefTypes;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

class ExtraDataList;
void FUN_140046150(ExtraDataList* list, BSExtraData* extra, bool freeExtra);

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type);
    void RemoveLocationRefType(BGSLocationRefType const* apType);
};

// src: PC_PDB_2019 0x14008d730
void ExtraDataList::RemoveLocationRefType(BGSLocationRefType const* apType)
{
    if (!apType)
    {
        return;
    }

    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraLocationRefType* extra = static_cast<ExtraLocationRefType*>(GetByType(0x8b));
    if (extra)
    {
        uint32_t found = extra->locRefTypes.Find(apType);
        if (found != static_cast<uint32_t>(-1))
        {
            extra->locRefTypes.Remove(found, 1);
            if (extra->locRefTypes.GetSize() == 0)
            {
                FUN_140046150(this, extra, true);
            }
        }
    }

    scope.Leave();
}
}   // namespace f4m_14008d730

// @f4 0x14008d810
namespace f4m_14008d810 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14008d810(void* a)
{
    void* p = FUN_1400436a0(a, 0x3a);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_14008d810

// @f4 0x14008d840
namespace f4m_14008d840 {
struct TagEntry_14008d350;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* FUN_1400436a0(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d840 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d840* FUN_1400b9cc0(void* memory);
void FUN_140042fa0(void*,TagEntry_14008d350*);
void FUN_140043ea0(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d840 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_14008d840(void* owner, void* payload)
{
    AllocationContext_14008d840 scope;
    scope.Enter(0x5e);
    if (payload) {
        TagEntry_14008d840* entry = (TagEntry_14008d840*)FUN_1400436a0(owner, 0x3a);
        if (entry) {
            entry->payload = payload;
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_14008d840* created = memory ? FUN_1400b9cc0(memory) : 0;
            created->payload = payload;
            FUN_140042fa0(owner, (TagEntry_14008d350*)created);
        }
    } else {
        FUN_140043ea0(owner, 0x3a);
    }
    scope.Leave();
}
}   // namespace f4m_14008d840

// @f4 0x14008d920
namespace f4m_14008d920 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14008d920(void* a)
{
    void* p = FUN_1400436a0(a, 0x90);
    if (p)
        return *(void**)((char*)p + 0x18);
    return nullptr;
}
}   // namespace f4m_14008d920

// @f4 0x14008d950
namespace f4m_14008d950 {
struct TagEntry_14008d350;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // src: symbol map (MemoryManager::Allocate)

struct TaggedRecord;
TaggedRecord* FUN_1400436a0(void* owner, char tag);

// The 0x20-byte entry kept for the tag: its payload pointer sits at 0x18.
struct TagEntry_14008d950 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* payload;
};

TagEntry_14008d950* FUN_1400b9e40(void* memory);
void FUN_140042fa0(void*,TagEntry_14008d350*);
void FUN_140043ea0(void* owner, char tag);

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext_14008d950 {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void FUN_14008d950(void* owner, void* payload)
{
    AllocationContext_14008d950 scope;
    scope.Enter(0x5e);
    if (payload) {
        TagEntry_14008d950* entry = (TagEntry_14008d950*)FUN_1400436a0(owner, (char)0x90);
        if (entry) {
            entry->payload = payload;
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            TagEntry_14008d950* created = memory ? FUN_1400b9e40(memory) : 0;
            created->payload = payload;
            FUN_140042fa0(owner, (TagEntry_14008d350*)created);
        }
    } else {
        FUN_140043ea0(owner, (char)0x90);
    }
    scope.Leave();
}
}   // namespace f4m_14008d950

// @f4 0x14008da30
namespace f4m_14008da30 {
struct MemoryManager;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c52748[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b10d00(BSTArrayBase* arrayBase);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

class BSExtraData
{
public:
    const void* const* vtable;
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

struct ActivateParentArray
{
    uint32_t uiCapacity;
    uint64_t ullLocalOrHeap;
    BSTArrayBase base;

    inline void Construct()
    {
        uiCapacity = 0x80000000u;
        FUN_141b10d00(&base);
    }
};

class ExtraMissingRefIDs : public BSExtraData
{
public:
    ActivateParentArray ActivateParentA;
    uint32_t uiEnableParentID;
    uint32_t uiAttachRefID;

    inline ExtraMissingRefIDs* Construct()
    {
        pNext = 0;
        usFlags = 0;
        ucType = 0xb3;
        vtable = DAT_142c52748;
        ActivateParentA.Construct();
        uiEnableParentID = 0;
        uiAttachRefID = 0;
        return this;
    }
};

class ExtraDataList
{
public:
    ExtraMissingRefIDs* GetOrCreateMissingIDExtra();
};

BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);
BSExtraData* FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);

// src: PC_PDB_2019 0x14008da30
ExtraMissingRefIDs* ExtraDataList::GetOrCreateMissingIDExtra()
{
    AllocationContextScope scope;
    scope.Enter(0x5e);

    ExtraMissingRefIDs* extra = static_cast<ExtraMissingRefIDs*>(FUN_1400436a0(this, 0xb3));
    if (!extra)
    {
        ExtraMissingRefIDs* memory = static_cast<ExtraMissingRefIDs*>(AllocateExtra(sizeof(ExtraMissingRefIDs)));
        extra = memory ? memory->Construct() : 0;
        FUN_140042fa0(this, extra);
    }

    scope.Leave();
    return extra;
}
}   // namespace f4m_14008da30

// @f4 0x14008db30
namespace f4m_14008db30 {
extern "C" {
    void* FUN_1400436a0(void* a1, uint8_t type);
}

uint32_t* FUN_14008db30(void* a1, uint32_t* out)
{
    *out = 0;
    void* p = FUN_1400436a0(a1, 0x85);
    if (p) *out = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace f4m_14008db30

// @f4 0x14008db60
namespace f4m_14008db60 {
// src: PC_PDB_2019 0x14008db60

extern "C" {
    extern unsigned int _tls_index;
    extern char         DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    bool   FUN_14000ab60(void* handle, void* out);
    void*  FUN_1400436a0(void* self, unsigned char type);
    void*  FUN_140042fa0(void* self, void* extra);
    bool   FUN_140043ea0(void* self, unsigned char type);
    void   FUN_141b0f450(char* buffer, unsigned int* fence);
    void*  FUN_141b0efd0(char* manager, size_t size, int align, bool init);
    void*  FUN_1400b9d10(void* extra);
}

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};
class TESObjectREFR {
public:
    char pad0[0x20];
    BSHandleRefObject m_refObject;
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle { public: unsigned int m_handle; };

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(BSPointerHandle const& other) : H(other) {}
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
};

struct BSExtraData {
    void* vtbl;
    BSExtraData* next;
    unsigned short flags;
    unsigned char type;
    char pad13[5];
};

class ExtraAshPileRef {
public:
    char pad0[0x18];
    unsigned int ref;
};

class ExtraDataList {
public:
    char pad0[8];
    void* ExtraData;
    char pad10[0x18];
    void SetAshPileRef(BSPointerHandle<TESObjectREFR> ahRef) throw();
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct AutoAllocContext {
    unsigned int prev;
    explicit AutoAllocContext(unsigned int ctx) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

static inline void releaseRef(TESObjectREFR* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

void ExtraDataList::SetAshPileRef(BSPointerHandle<TESObjectREFR> ahRef) throw() // src: PC_PDB_2019 0x14008db60
{
    AutoAllocContext ctx(0x5e);
    NiPointer<TESObjectREFR> spref;
    FUN_14000ab60(&ahRef, &spref);
    struct RefW { TESObjectREFR* p; };
    RefW refw = { spref };
    if (refw.p) {
        BSExtraData* extra = (BSExtraData*)FUN_1400436a0(this, 0x85);
        if (!extra) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* mem = FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
            if (mem) {
                extra = (BSExtraData*)FUN_1400b9d10(mem);
            } else {
                extra = 0;
            }
            FUN_140042fa0(this, extra);
        }
        ((ExtraAshPileRef*)extra)->ref = *(unsigned int*)&ahRef;
        releaseRef(refw.p);
    } else {
        FUN_140043ea0(this, 0x85);
    }
}
}   // namespace f4m_14008db60

// @f4 0x14008dc80
namespace f4m_14008dc80 {
struct Ref;
struct Obj;

extern void* DAT_142c52c80;

Obj* FUN_1400436a0(Ref* self, uint8_t type);
void FUN_1400bf330(Obj* obj, void* finder);
Ref* FUN_1400b9f20(Obj* obj, Ref* key, uint8_t flag);

struct LinkedRefFinder
{
    void* vtable;
    Ref* found;
    Ref* key;
};

Ref* FUN_14008dc80(Ref* self, Ref* key, bool flag)
{
    Ref* result = nullptr;
    Obj* a = FUN_1400436a0(self, 0x88);
    if (a)
    {
        LinkedRefFinder finder;
        finder.vtable = &DAT_142c52c80;
        finder.found = nullptr;
        finder.key = key;
        FUN_1400bf330(a, &finder);
        result = finder.found;
        if (result)
        {
            return result;
        }
    }
    Obj* b = FUN_1400436a0(self, 0x50);
    if (b)
    {
        return FUN_1400b9f20(b, key, flag);
    }
    return result;
}
}   // namespace f4m_14008dc80

// @f4 0x14008dd20
namespace f4m_14008dd20 {
uint64_t FUN_1400436a0(uint64_t, uint8_t);
uint64_t FUN_1400a58c0(uint64_t, uint64_t);

uint32_t FUN_14008dd20(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint8_t localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState2 localState2;
    struct LocalHelperState3 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState3 localState3;
    uint8_t localState4;
    localState4 = 0;
    const uint64_t callResult1 = FUN_1400436a0(arg1, 0x50);
    if (callResult1 == 0) {
        const uint8_t value3 = localState4;
        return static_cast<uint32_t>(value3);
    }
    localState2.value2 = arg2;
    localState2.value1 = reinterpret_cast<uintptr_t>(&localState4);
    localState2.value3 = arg3;
    localState3.value1 = reinterpret_cast<uintptr_t>(&localState2);
    localState1 = 1;
    localState3.value3 = reinterpret_cast<uintptr_t>(&localState1);
    localState3.value2 = callResult1;
    FUN_1400a58c0(callResult1 + 0x18, reinterpret_cast<uintptr_t>(&localState3));
    const uint8_t value11 = localState4;
    return static_cast<uint32_t>(value11);
}
}   // namespace f4m_14008dd20

// @f4 0x14008df50
namespace f4m_14008df50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    bool operator==(const BSPointerHandle& o) const throw() { return this->uiHandle == o.uiHandle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BGSKeyword;

template <uint32_t Bytes> class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;
    uint32_t bLocal : 1;
    union {
        void* heap;
        char local[Bytes];
    };

    void* GetData() const throw() { return bLocal ? (void*)local : heap; }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline T* GetData() const throw() { return (T*)Allocator::GetData(); }

    T& operator[](uint32_t i) const throw() { return GetData()[i]; }

    void RemoveAtSwap(uint32_t index) throw()
    {
        uint32_t count = 1;
        if (size - index - 1 < count)
            count = size - index - 1;
        uint32_t src = size - count;
        MoveItems(GetData(), index, src, count, sizeof(T));
        --size;
    }
};

struct BSExtraData
{
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        BGSKeyword* pKeyword;
        ObjectRefHandle hChild;
    };

    BSTArray<LinkedRefChild, BSTSmallArrayHeapAllocator<16> > LinkedChildren;   // 0x18
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void RemoveLinkedRefChild(ObjectRefHandle ahChild, BGSKeyword* apKeyword);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* FUN_140080530(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra

// src: PC_PDB_2019 0x14008df50
void ExtraDataList::RemoveLinkedRefChild(ObjectRefHandle ahChild, BGSKeyword* apKeyword)
{
    if (!ahChild.uiHandle)
        return;
    ScopedMemoryContext scope(0x5e);
    ExtraLinkedRefChildren* pExtra = (ExtraLinkedRefChildren*)GetByType(0x51);
    if (!pExtra)
        return;
    for (uint32_t i = 0; i < pExtra->LinkedChildren.size;)
    {
        if (pExtra->LinkedChildren[i].hChild == ahChild && (!apKeyword || pExtra->LinkedChildren[i].pKeyword == apKeyword))
            pExtra->LinkedChildren.RemoveAtSwap(i);
        else
            ++i;
    }
    if (!pExtra->LinkedChildren.size)
    {
        BSAutoWriteLock lock(&kExtraRWLock);
        BSExtraData* pOld = FUN_140080530(&kExtraData, pExtra->ucType);
        if (pOld)
            pOld->DeleteThis();
    }
}
}   // namespace f4m_14008df50
