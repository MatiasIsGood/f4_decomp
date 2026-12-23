// src/f4staging/f4blk_140f80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x140f8e0f0
namespace f4m_140f8e0f0 {
// Loads a list of (reference, animated object, flag) records from a save stream into the owner;
// the old list block is released first, and the version decides if a leading value is read.

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* initState);

static inline void FreeHeap(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

class TESForm {
public:
    virtual ~TESForm();
};

class TESObjectREFR : public TESForm {
public:
    uint8_t unk08[0x20];
    uint32_t flags;
};

class TESObjectANIO : public TESForm {
};

struct Handle_FUN_14000a8a0 {
    Handle_FUN_14000a8a0() {}
    explicit Handle_FUN_14000a8a0(uint32_t value) : id(value) {}
    Handle_FUN_14000a8a0(const Handle_FUN_14000a8a0& other) : id(other.id) {}
    uint32_t id;
};

extern Handle_FUN_14000a8a0 DAT_1438cce04;

class LoadBuffer_FUN_140f8e0f0 {
public:
    virtual void Unk00();
    virtual uint8_t GetVersion();
};

int FUN_141b22460(void* block);
void FUN_140d06e20(LoadBuffer_FUN_140f8e0f0* buffer, void* out, uint32_t size, uint32_t elementSize);
void FUN_140d06bc0(LoadBuffer_FUN_140f8e0f0* buffer, Handle_FUN_14000a8a0* formID);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_14000a8a0(Handle_FUN_14000a8a0* out, TESObjectREFR* ref);

class Owner_FUN_140f8e0f0 {
public:
    void Load(LoadBuffer_FUN_140f8e0f0* buffer);

    uint8_t unk00[0x20];
    void* block;
    uint32_t value;
};

void FUN_140f8cce0(Owner_FUN_140f8e0f0* owner, const Handle_FUN_14000a8a0& key, TESObjectANIO* object);
void FUN_140f8cfb0(Owner_FUN_140f8e0f0* owner, const Handle_FUN_14000a8a0& key, TESObjectANIO* object);

void Owner_FUN_140f8e0f0::Load(LoadBuffer_FUN_140f8e0f0* buffer)
{
    void* old = block;
    if (old) {
        block = 0;
        if (!FUN_141b22460(old))
            FreeHeap(old);
    }
    value = 0x7fffffff;
    if (buffer->GetVersion() >= 0x28)
        FUN_140d06e20(buffer, &value, 4, 4);
    uint32_t count;
    FUN_140d06e20(buffer, &count, 4, 4);
    for (uint32_t i = 0; i < count; ++i) {
        uint8_t flag = 0;
        Handle_FUN_14000a8a0 formID(0);
        FUN_140d06bc0(buffer, &formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(FUN_140152c90(formID.id));
        Handle_FUN_14000a8a0 handle;
        uint32_t key;
        if (ref && !(ref->flags & 0x3ff))
            key = handle.id = DAT_1438cce04.id;
        else {
            FUN_14000a8a0(&handle, ref);
            key = handle.id;
        }
        formID.id = 0;
        FUN_140d06bc0(buffer, &formID);
        TESForm* form = FUN_140152c90(formID.id);
        TESObjectANIO* object = dynamic_cast<TESObjectANIO*>(form);
        FUN_140d06e20(buffer, &flag, 1, 1);
        if (object) {
            FUN_140f8cce0(this, Handle_FUN_14000a8a0(key), object);
            if (flag) {
                formID.id = key;
                FUN_140f8cfb0(this, formID, object);
            }
        }
    }
}
}   // namespace f4m_140f8e0f0

// @f4 0x140f8e2f0
namespace f4m_140f8e2f0 {
extern "C" bool FUN_140f8d5d0(void* self, void* a, uint8_t b);

struct Cls_140f8e2f0 {
    uint8_t unk00[8];
    void** data;
    uint8_t unk10[8];
    uint32_t count;
};

extern "C" void FUN_140f8e2f0(Cls_140f8e2f0* self)
{
    uint32_t i = 0;
    if (self->count <= i) {
        return;
    }
    do {
        void* rdx = self->data[i];
        bool skip = true;
        if (rdx != nullptr &&
            *reinterpret_cast<void**>(static_cast<uint8_t*>(rdx) + 0x30) != nullptr &&
            *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rdx) + 0x41) != 0) {
            *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rdx) + 0x41) = 0;
            void* rcx = self->data[i];
            void* arg = *reinterpret_cast<void**>(static_cast<uint8_t*>(rcx) + 0x30);
            skip = !FUN_140f8d5d0(self, arg, 1);
        }
        if (skip) {
            ++i;
        }
    } while (i < self->count);
}
}   // namespace f4m_140f8e2f0

// @f4 0x140f8e750
namespace f4m_140f8e750 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern float DAT_145b5b6d0;

struct QuerySettings
{
    float distance;
    const void* filter;
    const void* context;
    uint32_t flags;
    bool includeStatic;
    bool includeDynamic;

    QuerySettings()
        : distance(DAT_145b5b6d0), filter(0), context(0), flags(0x1000000),
          includeStatic(true), includeDynamic(true)
    {}
};

struct PhysicsResource
{
    virtual ~PhysicsResource();
    volatile long references;
};

void FUN_1416080d0(PhysicsResource* resource, const QuerySettings* settings);

struct ResourceSource
{
    virtual ~ResourceSource();
    virtual void Reset();
    virtual void Activate();
    virtual void Deactivate();
    virtual bool GetResource(PhysicsResource** resource);
};

struct ResourceReference
{
    PhysicsResource* resource;

    ResourceReference() : resource(0) {}

    bool Get(ResourceSource* source)
    {
        if (source)
            return source->GetResource(&resource);
        return false;
    }

    void Release()
    {
        PhysicsResource* current = resource;
        if (current && !_InterlockedDecrement(&current->references))
            delete current;
    }
};

struct ResourceLock
{
    volatile long state;

    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0))
        {
            if (attempts < 10000)
            {
                ++attempts;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }
};

struct ResourceList
{
    void* dispatch;
    ResourceSource** sources;
    uint32_t capacity;
    uint32_t generation;
    uint32_t count;
    void* owner;
    uint32_t flags;
    ResourceLock lock;

    void FUN_140f8e750();
};

void ResourceList::FUN_140f8e750()
{
    ResourceLock* heldLock = &lock;
    heldLock->Lock();
    uint32_t index = 0;
    QuerySettings settings;
    if (count > index)
    {
        do
        {
            ResourceReference reference;
            ResourceSource* source = sources[index];
            if (reference.Get(source) && reference.resource)
                FUN_1416080d0(reference.resource, &settings);
            reference.Release();
            ++index;
        } while (index < count);
    }
    if (heldLock)
        heldLock->Unlock();
}
}   // namespace f4m_140f8e750

// @f4 0x140f8e870
namespace f4m_140f8e870 {
extern "C" void FUN_14280fd90(void* a, void* b);

struct Cls_140f8e870 {
    void* unk00;
};

struct Cls_140f8e870_arg {
    void* unk00;
};

extern "C" void* FUN_140f8e870(Cls_140f8e870* self, Cls_140f8e870_arg* obj)
{
    Cls_140f8e870_arg* rbx = obj;
    Cls_140f8e870_arg* rcx = obj;
    void* result = reinterpret_cast<void*(__fastcall*)(void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rcx)) + 0xa0))(rcx);
    if (result != nullptr) {
        void* result2 = reinterpret_cast<void*(__fastcall*)(void*)>(
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rbx)) + 0xa0))(rbx);
        void* p = *reinterpret_cast<void**>(self->unk00);
        FUN_14280fd90(p, result2);
    }
    return nullptr;
}
}   // namespace f4m_140f8e870

// @f4 0x140f8e8c0
namespace f4m_140f8e8c0 {
// src: PC_PDB_2019 0x140f8e8c0
// <lambda>::operator() (Game/AI/Animation/AnimationObjects.cpp): a scenegraph visitor. For a node (RTTI DAT_145fff100)
// that has a controller of the RTTI DAT_145c0a948 kind, it walks that node's subtree with a second visitor (the
// GraphVisitor of the shared symbol map). Always continues.

// src: PC_PDB_2019 (NiRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // +00
    const NiRTTI* m_pkBaseRTTI;    // +08
};

extern const NiRTTI DAT_145fff100;   // node RTTI
extern const NiRTTI DAT_145c0a948;   // controller RTTI

class NiTimeController;

// src: PC_PDB_2019 (NiObjectNET / NiAVObject, reduced)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkCurrent = GetRTTI(); pkCurrent; pkCurrent = pkCurrent->GetBaseRTTI()) {
            if (pkCurrent == pkRTTI) {
                return true;
            }
        }
        return false;
    }

    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (BSVisitControl)
enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

// The inner visitor (the compiler-named lambda; the shared symbol map calls it GraphVisitor). Its closure is one
// byte, value-initialised where it is created.
class GraphVisitor
{
public:
    bool bState;
};

namespace BSVisit
{
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, const Visitor* apVisitor);
}

// Stand-in for the compiler-named lambda closure (it captures nothing).
struct NodeControllerVisitor
{
    BSVisitControl operator()(NiAVObject* apObject) const;
};

BSVisitControl NodeControllerVisitor::operator()(NiAVObject* apObject) const
{
    if (apObject && apObject->IsKindOf(&DAT_145fff100) && apObject->GetController(&DAT_145c0a948)) {
        GraphVisitor kVisitor = GraphVisitor();
        BSVisit::TraverseScenegraphAVObjects(apObject, &kVisitor);
    }
    return BSVISIT_CONTINUE;
}
}   // namespace f4m_140f8e8c0

// @f4 0x140f8e930
namespace f4m_140f8e930 {
struct NiRTTI {
    const char* name;
    const NiRTTI* baseRTTI;
};

extern const NiRTTI DAT_145fff100;
extern BSFixedString DAT_145c0a948;

class NiObject {
public:
    virtual void v00();
    virtual void v01();
    virtual const NiRTTI* GetRTTI() const;
};

void* FUN_141b97e00(NiObject* object, const BSFixedString& name);
struct UpdateFlags {
    bool flag;
};
void FUN_140f8f190(NiObject* object, UpdateFlags& flags);

__forceinline bool IsKindOf(const NiRTTI* rtti, const NiRTTI* target) {
    while (rtti) {
        if (rtti == target) {
            return true;
        }
        rtti = rtti->baseRTTI;
    }
    return false;
}

// Applies the update to nodes that carry the extra data.
uint32_t FUN_140f8e930(NiObject* object) {
    if (object && IsKindOf(object->GetRTTI(), &DAT_145fff100)) {
        if (FUN_141b97e00(object, DAT_145c0a948)) {
            UpdateFlags flags = {};
            FUN_140f8f190(object, flags);
        }
    }
    return 0;
}
}   // namespace f4m_140f8e930

// @f4 0x140f8e9b0
namespace f4m_140f8e9b0 {
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void* Get3D();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Update3D(bool force);
};

// Visitor: refreshes each reference that has 3D; always continues.
uint32_t FUN_140f8e9b0(void* unused, TESObjectREFR* ref) {
    if (ref && ref->Get3D()) {
        ref->Update3D(true);
    }
    return 0;
}
}   // namespace f4m_140f8e9b0

// @f4 0x140f8e9f0
namespace f4m_140f8e9f0 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void* unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint8_t flag);
};

int FUN_140f8e9f0(Object* object)
{
    if (object)
    {
        if (object->unknown0a0())
            object->unknown168(1);
    }
    return 0;
}
}   // namespace f4m_140f8e9f0

// @f4 0x140f8ea60
namespace f4m_140f8ea60 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;
class IAnimationStreamWrite
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38(uint8_t* flag);
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_kHandle(other.m_kHandle) {}

    Handle m_kHandle;
};

class BGSSaveGameBuffer
{
public:
    template <class T, class Handle>
    void SaveFormID(BSPointerHandle<T, Handle> aHandle, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);
};

struct ExtraAnimData_140f8ea60
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t uiFormID;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSave) const;
};

class BSAnimObject : public IAnimationGraphManagerHolder
{
public:
    void* unk08;
    void* unk10;
    uint32_t unk18;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHandle;
    ExtraAnimData_140f8ea60* pExtra;
};

struct SaveAnimObjectFunctor_140f8ea60
{
    IAnimationStreamWrite* pStream;
    BGSSaveGameBuffer** ppBuffer;

    // src: PC_PDB_2019 0x140f8ea60
    BSContainer::ForEachResult FUN_140f8ea60(BSAnimObject* const& aspAnimObject) const;
};

// src: PC_PDB_2019 0x140f8ea60
BSContainer::ForEachResult SaveAnimObjectFunctor_140f8ea60::FUN_140f8ea60(BSAnimObject* const& aspAnimObject) const
{
    if (aspAnimObject != 0 && aspAnimObject->pExtra != 0)
    {
        BGSSaveGameBuffer* buffer = *ppBuffer;
        buffer->SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(aspAnimObject->hHandle, 0);
        (*ppBuffer)->SaveFormID(aspAnimObject->pExtra->uiFormID, 0);
        aspAnimObject->SaveAnimationGraphManager(*pStream, true);
    }
    else
    {
        (*ppBuffer)->SaveFormID(0, 0);
        (*ppBuffer)->SaveFormID(0, 0);
        uint8_t flag = 0;
        pStream->vf38(&flag);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f8ea60

// @f4 0x140f8eb50
namespace f4m_140f8eb50 {
// A queued work item with a type code and an optional payload.
struct WorkItem {
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18;
    int typeCode;
    void* payload;
};

// The object that owns the item list and a completion flag.
struct WorkQueue {
    void* owner;
    bool* completed;
    int wantedType;
};

struct WorkBatch {
    WorkItem* item;
};

void FUN_14081d120(WorkItem* item, void* owner);

// FUN_140f8eb50: dispatch a matching queued item, then report whether the
// queue has not yet been completed.
bool FUN_140f8eb50(WorkQueue* queue, WorkBatch* batch)
{
    WorkItem* item = batch->item;
    if (item != nullptr && item->typeCode == queue->wantedType && item->payload != nullptr) {
        FUN_14081d120(item, queue->owner);
        *queue->completed = true;
    }
    return *queue->completed == false;
}
}   // namespace f4m_140f8eb50

// @f4 0x140f8ebb0
namespace f4m_140f8ebb0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f8ebb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f8ebb0

// @f4 0x140f8ec30
namespace f4m_140f8ec30 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f8ec30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f8ec30

// @f4 0x140f8ecc0
namespace f4m_140f8ecc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f8ecc0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f8ecc0

// @f4 0x140f8ed10
namespace f4m_140f8ed10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f8ed10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f8ed10

// @f4 0x140f8ed90
namespace f4m_140f8ed90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f8ed90(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f8ed90

// @f4 0x140f8edb0
namespace f4m_140f8edb0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f8edb0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f8edb0

// @f4 0x140f8ede0
namespace f4m_140f8ede0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_140f8ede0 {
    void* dispatch;
    uint64_t unk08[2];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_140f8ede0 {
    ReferencedObject_140f8ede0* object;

    explicit ObjectPointer_140f8ede0(ReferencedObject_140f8ede0* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_140f8ede0 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_140f8ede0(ObjectPointerArray_140f8ede0* array, ReferencedObject_140f8ede0* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_140f8ede0));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_140f8ede0*>(array->data) + index) ObjectPointer_140f8ede0(object);
    return index;
}
}   // namespace f4m_140f8ede0

// @f4 0x140f8ee80
namespace f4m_140f8ee80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140f8ea60(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140f8ee80(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140f8ea60(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140f8ee80

// @f4 0x140f8eef0
namespace f4m_140f8eef0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BSFixedString;

class IAnimationGraphManagerHolder {
public:
    bool FUN_14081d120(const BSFixedString& projectName);
};

class AnimationObject : public IAnimationGraphManagerHolder {
public:
    uint8_t pad00[0x1c];
    uint32_t objectID;
    void* graphSource;
};

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }

    T* ptr;
};

// The functor of the load pass: loads the graph of every object with the given ID that has a source.
struct LoadMatchingGraphs {
    const BSFixedString& projectName;
    bool& loaded;
    uint32_t objectID;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<AnimationObject>& object) const
    {
        AnimationObject* animObject = object.get();
        if (animObject && animObject->objectID == objectID && animObject->graphSource) {
            animObject->FUN_14081d120(projectName);
            loaded = true;
        }
        return loaded ? BSContainer::kStop : BSContainer::kContinue;
    }
};

class AnimationObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTSmartPointer<AnimationObject> value_type;

    value_type* begin() const { return !size ? 0 : static_cast<value_type*>(data); }
    value_type* end() const { return !size ? 0 : static_cast<value_type*>(data) + size; }

    BSContainer::ForEachResult FUN_140f8eef0(const LoadMatchingGraphs& functor) const;
};

// src: PC_PDB_2019 0x140f8eef0
BSContainer::ForEachResult AnimationObjectArray::FUN_140f8eef0(const LoadMatchingGraphs& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (value_type* it = begin(), *last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140f8eef0

// @f4 0x140f8ef90
namespace f4m_140f8ef90 {
// src: RTTI
class TESObjectANIO : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESObjectANIO; returns whether the read worked.
bool FUN_140f8ef90(Reader* reader, TESObjectANIO** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESObjectANIO*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140f8ef90
