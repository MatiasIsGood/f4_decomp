// src/f4staging/f4blk_1402e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1402e5020
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e5020 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAimModel;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSAimModel, 141>* FUN_1402e5020(ConcreteFormFactory<BGSAimModel, 141>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAimModel, 141>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e5020
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e5090
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e5090 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAimModel;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSAimModel, 141>* FUN_1402e5090(ConcreteFormFactory<BGSAimModel, 141>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAimModel, 141>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e5090
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e5100
namespace f4m_1402e5100 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140152030(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402e5100(void* object, uint32_t flags)
{
    FUN_140152030(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402e5100

// @f4 0x1402e5160
namespace f4m_1402e5160 {
class MemoryManager;
class BGSAimModel;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAimModel* FUN_1402e4940(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSAimModel, static_cast<ENUM_FORM_ID>(141)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSAimModel* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSAimModel* ConcreteFormFactory<BGSAimModel, static_cast<ENUM_FORM_ID>(141)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x60;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1402e4940(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402e5160

// @f4 0x1402e51b0
namespace f4m_1402e51b0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAimModel factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAimModelFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8d);
}
}   // namespace f4m_1402e51b0

// @f4 0x1402e51c0
namespace f4m_1402e51c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e51c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e51c0

// @f4 0x1402e51d0
namespace f4m_1402e51d0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAimModel factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAimModelFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402e51d0

// @f4 0x1402e51e0
namespace f4m_1402e51e0 {
struct Object_1402e51e0
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_1402e51e0(const Object_1402e51e0* object)
{
    return object->value;
}
}   // namespace f4m_1402e51e0

// @f4 0x1402e51f0
namespace f4m_1402e51f0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAimModel factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAimModelFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x6c);
}
}   // namespace f4m_1402e51f0

// @f4 0x1402e5200
namespace f4m_1402e5200 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1402e5200(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402e5200

// @f4 0x1402e5210
namespace f4m_1402e5210 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e5210(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e5210

// @f4 0x1402e5260
namespace f4m_1402e5260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e5260(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402e5260

// @f4 0x1402e52b0
namespace f4m_1402e52b0 {
uint64_t FUN_140324310();
uint64_t FUN_140140f00(uint64_t);
uint64_t FUN_140052c50(uint64_t);

extern unsigned char DAT_142c6ec28[];
extern unsigned char DAT_142c6ef68[];
extern unsigned char DAT_142c6efb0[];
extern unsigned char DAT_142c6efd8[];

uint64_t FUN_1402e52b0(uint64_t arg1)
{
    FUN_140324310();
    FUN_140140f00(arg1 + 0x68);
    FUN_140052c50(arg1 + 0x88);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6ec28);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x81;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c6ef68);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x70) = reinterpret_cast<uintptr_t>(DAT_142c6efb0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = reinterpret_cast<uintptr_t>(DAT_142c6efd8);
    return arg1;
}
}   // namespace f4m_1402e52b0

// @f4 0x1402e5340
namespace f4m_1402e5340 {
struct Object
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
	void** pVtable70;
	char pad78[0x10];
	void** pVtable88;
};
extern void* DAT_142c6ec28[];
extern void* DAT_142c6ef68[];
extern void* DAT_142c6efb0[];
extern void* DAT_142c6efd8[];
void FUN_140152220(Object* apThis);
void FUN_140052c90(void* apThis);
void FUN_140140f30(void* apThis);
void FUN_140324400(Object* apThis);

void FUN_1402e5340(Object* apThis)
{
	apThis->pVtable = DAT_142c6ec28;
	apThis->pVtable68 = DAT_142c6ef68;
	apThis->pVtable70 = DAT_142c6efb0;
	apThis->pVtable88 = DAT_142c6efd8;
	FUN_140152220(apThis);
	FUN_140052c90(&apThis->pVtable88);
	FUN_140140f30(&apThis->pVtable68);
	FUN_140324400(apThis);
}
}   // namespace f4m_1402e5340

// @f4 0x1402e57d0
namespace f4m_1402e57d0 {
// src: reasoned name
struct Object {
    char unknown000[0x34];
    uint32_t state;
    char unknown038[0x88];
    void* owner;

    bool FUN_1402e57d0() const;
};

// True when the object has an owner and is in state 5.
bool Object::FUN_1402e57d0() const
{
    return owner && state == 5;
}
}   // namespace f4m_1402e57d0

// @f4 0x1402e57f0
namespace f4m_1402e57f0 {
// The clone task created here is a reference-counted engine object whose first virtual
// slot disposes of it when the last reference goes away.
struct CloneTask {
    virtual void dispose(int) = 0;

    unsigned char reserved[0x28];
    volatile long refCount;  // +0x30
};

struct CloneTaskSlot {
    CloneTask* task;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980;
void FUN_141b0f450(void* object, uint32_t* state);
void* FUN_141b0efd0(void* allocator, uint32_t size, uint32_t alignment, bool aligned);
void* FUN_1402e56a0(void* object, void* source);
void* FUN_141ca7d50(void* object);
}

// Creates a fresh clone task for source and installs it in the slot, releasing the
// previous task when its last reference is dropped.  // src: RTTI (BGSArtObjectCloneTask)
void* FUN_1402e57f0(CloneTaskSlot* slot, void* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* created = FUN_141b0efd0(&DAT_1438cc980, 0xd0, 0, false);
    if (created)
        created = FUN_1402e56a0(created, source);

    CloneTask* previous = slot->task;
    if (previous != created) {
        if (created)
            _InterlockedIncrement(&reinterpret_cast<CloneTask*>(created)->refCount);
        slot->task = static_cast<CloneTask*>(created);
        if (previous) {
            long remaining = _InterlockedDecrement(&previous->refCount);
            if (remaining == 0)
                previous->dispose(1);
        }
    }
    return FUN_141ca7d50(slot->task);
}
}   // namespace f4m_1402e57f0

// @f4 0x1402e5890
namespace f4m_1402e5890 {
// addr: 0x1402e5890
// src: public symbol name BGSArtObjectCloneTask::DoRequestHandles, PC_PDB_2019 0x1402e5890

struct EntryBase_1402e5890 {
    char unknown000[1];
};

struct EntryBase_1402e5890;
struct EntryQueue_1402e5890 {
    char unknown000[0x18];
    void FUN_14000e6f0(EntryBase_1402e5890* entry);
};

struct ModelDB_1402e5890 {
    char unknown000[0x88700];
    EntryQueue_1402e5890 queues[512];
    volatile uint32_t queueIndex;
};

struct BSFixedString_1402e5890 {
    char unknown000[8];
};

struct ModelArgs_1402e5890 {
    uint64_t unknown000;
    uint8_t flags;
};

struct ModelHandle_1402e5890 {
    EntryBase_1402e5890* entry;
};

struct ArtObject_1402e5890 {
    char unknown000[0x88];
    char model[1];
};

struct CloneTask_1402e5890;

extern "C" BSFixedString_1402e5890* FUN_141b41ca0(BSFixedString_1402e5890* s);
extern "C" void FUN_141b41e60(BSFixedString_1402e5890* s);
extern ModelDB_1402e5890* DAT_1458cd0a0;
extern "C" int FUN_1401374d0(void* model, ModelHandle_1402e5890* handle, CloneTask_1402e5890* file, const ModelArgs_1402e5890* args);
extern "C" void FUN_1402e6710(CloneTask_1402e5890* task, ModelHandle_1402e5890* handle, bool pending, BSFixedString_1402e5890* name);
extern "C" bool FUN_141b6e100(EntryBase_1402e5890* entry);

struct CloneTask_1402e5890 {
    char unknown000[0xb8];
    ArtObject_1402e5890* pArtObject;
    void FUN_1402e5890();
};

void CloneTask_1402e5890::FUN_1402e5890()
{
    ModelHandle_1402e5890 handle;
    ModelArgs_1402e5890 args;
    handle.entry = 0;
    ArtObject_1402e5890* art = pArtObject;
    void* model = art ? art->model : 0;
    args.unknown000 = 0;
    args.flags = (args.flags & 0xfd) | 0x3d;
    int result = FUN_1401374d0(model, &handle, this, &args);
    if (result == 6 || result == 0) {
        BSFixedString_1402e5890 name;
        FUN_1402e6710(this, &handle, result == 6, FUN_141b41ca0(&name));
        FUN_141b41e60(&name);
    }
    EntryBase_1402e5890* entry = handle.entry;
    if (entry) {
        ModelDB_1402e5890* db = DAT_1458cd0a0;
        if (FUN_141b6e100(entry)) {
            uint32_t prev = db->queueIndex;
            prev += 511;
            prev = ((prev & 511) ? prev : prev) & 511;
            db->queues[prev].FUN_14000e6f0(entry);
        }
    }
}
}   // namespace f4m_1402e5890

// @f4 0x1402e5970
namespace f4m_1402e5970 {
extern "C" void* DAT_1458cee90;
extern "C" void FUN_1400e37a0(void* self, void* arg);

struct FUN_1402e5970_Struct {
    uint8_t unk00[0x34];
    uint32_t unk34;
    uint8_t unk38[0x50];
    uint32_t unk88;
    uint8_t unk8c[0x4];
    void* unk90;
    uint8_t unk98[0x10];
    uint32_t unka8;
};

extern "C" void FUN_1402e5970(FUN_1402e5970_Struct* self)
{
    if (self->unka8 == 0)
        return;
    void** slot;
    if ((self->unk88 & 0x80000000U) != 0)
        slot = reinterpret_cast<void**>(&self->unk90);
    else
        slot = reinterpret_cast<void**>(self->unk90);
    if (*slot == nullptr)
        return;
    if (self->unk34 == 6)
        return;
    void* global = DAT_1458cee90;
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0x1300);
    FUN_1400e37a0(obj, self);
}
}   // namespace f4m_1402e5970

// @f4 0x1402e59c0
namespace f4m_1402e59c0 {
struct RefObject
{
    void** vtable;
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(T* p) throw() : m_pObject(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p)
        {
            long count0 = _InterlockedDecrement(&p->refCount);
            if (count0 == 0)
                ((void (*)(T*))p->vtable[1])(p);
        }
    }
    NiPointer& operator=(NiPointer const& other) throw()
    {
        T* old = m_pObject;
        T* p = other.m_pObject;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            m_pObject = p;
            if (old)
            {
                long prev = _InterlockedExchangeAdd(&old->refCount, -1);
                --prev;
                if (prev == 0)
                    ((void (*)(T*))old->vtable[1])(old);
            }
        }
        _mm_mfence();
        return *this;
    }
};

struct NiAVObject : RefObject
{
};

struct FaceGenSubobject
{
    void** vtable;
};

struct BGSArtObject
{
    void** vtable;
    char pad70[0x68];
    FaceGenSubobject faceGen;
    char pad78[0x10];
    void* materialSwap;
};

extern "C" void FUN_140053080(void*, void*, void*, void*, void*);
extern "C" void FUN_14068cec0(void*);
extern void* DAT_1459dadd0;

class BGSArtObjectCloneTask
{
protected:
    virtual bool Process() throw();
    char pad0[0xb0];
    BGSArtObject* pArtObject;
    NiPointer<NiAVObject> spClone;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1402e59c0
bool BGSArtObjectCloneTask::Process() throw()
{
    if (pArtObject)
    {
        NiPointer<NiAVObject> sp3d;
        ((void (*)(BGSArtObject*, void*, NiPointer<NiAVObject>*, void*))
            pArtObject->vtable[0x270 / 8])(pArtObject, 0, &sp3d, 0);
        NiAVObject* p3d = sp3d.m_pObject;

        NiAVObject* clone = (NiAVObject*)
            ((void* (*)(NiAVObject*))p3d->vtable[0x20 / 8])(p3d);
        if (clone)
            _InterlockedIncrement(&clone->refCount);

        void* swap = pArtObject ? &pArtObject->materialSwap : 0;
        FUN_140053080(clone, swap, 0, 0, 0);

        void** faceVtbl = *(void***)((char*)pArtObject + 0x70);
        bool hasFaceGen = ((bool (*)(void*, void*, void*))faceVtbl[1])(
            (char*)pArtObject + 0x70, DAT_1459dadd0, 0);
        if (hasFaceGen)
            FUN_14068cec0(clone);

        NiPointer<NiAVObject>* dst = &spClone;
        NiAVObject* old = dst->m_pObject;
        if (old != clone)
        {
            if (clone)
                _InterlockedIncrement(&clone->refCount);
            dst->m_pObject = clone;
            if (old)
            {
                long prev = _InterlockedExchangeAdd(&old->refCount, -1);
                --prev;
                if (prev == 0)
                    ((void (*)(NiAVObject*))old->vtable[1])(old);
            }
        }
        _mm_mfence();

        if (clone)
        {
            long prev = _InterlockedExchangeAdd(&clone->refCount, -1);
            --prev;
            if (prev == 0)
                ((void (*)(NiAVObject*))clone->vtable[1])(clone);
        }
    }
    return false;
}
}   // namespace f4m_1402e59c0

// @f4 0x1402e5b00
namespace f4m_1402e5b00 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e5b00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e5b00

// @f4 0x1402e5b80
namespace f4m_1402e5b80 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e5b80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e5b80

// @f4 0x1402e5bf0
namespace f4m_1402e5bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e5bf0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402e5bf0

// @f4 0x1402e5c40
namespace f4m_1402e5c40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e5c40(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402e5c40

// @f4 0x1402e5cc0
namespace f4m_1402e5cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e5cc0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402e5cc0

// @f4 0x1402e5d10
namespace f4m_1402e5d10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402e5d10(ManagedObject* const& object)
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
}   // namespace f4m_1402e5d10

// @f4 0x1402e5e20
namespace f4m_1402e5e20 {
struct ResourceEntry_1402e5e20 {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry_1402e5e20 {
    ResourceEntry_1402e5e20* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray_1402e5e20 {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry_1402e5e20* pHeap;
        HandleEntry_1402e5e20 Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry_1402e5e20* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor_1402e5e20 {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* DAT_1458cd0a0;
void FUN_14000eea0(void* apStreamer, ResourceEntry_1402e5e20* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection_1402e5e20 {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray_1402e5e20 HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor_1402e5e20& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x1402e5e20
uint32_t BSQueuedResourceCollection_1402e5e20::ProcessBusyHandles(const RescheduleFunctor_1402e5e20& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry_1402e5e20* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry_1402e5e20* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    FUN_14000eea0(DAT_1458cd0a0 + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace f4m_1402e5e20

// @f4 0x1402e5f40
namespace f4m_1402e5f40 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    } HandlesA;
    uint32_t BusyList;

    uint32_t FUN_1402e5f40();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* FUN_14000e590(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool FUN_14000e330(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (FUN_14000e590(&streamer, resource, args)) {
                    FUN_14000e330(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* DAT_1458cd0a0;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::FUN_1402e5f40()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = DAT_1458cd0a0;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace f4m_1402e5f40
