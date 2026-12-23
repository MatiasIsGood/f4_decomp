// src/f4staging/f4blk_1402e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1402e60c0
namespace f4m_1402e60c0 {
// The texture collection's virtual table and the table stored in its 0x60 slot.
extern const void* const DAT_142c6f038[];
extern const void* const DAT_142c6f0f0[];

struct UnkCollectionEntry_1402e60c0
{
    uint64_t unk00;
};

struct UnkCollection_1402e60c0
{
    const void* const* vtable; // 0x00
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
    const void* const* unk60;  // 0x60
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;            // 0x88
    uint32_t unk8C;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    UnkCollectionEntry_1402e60c0 unkA8; // 0xA8
    uint32_t unkB0;            // 0xB0
};

void FUN_141ca8880(UnkCollection_1402e60c0* object);
void* FUN_141b10d00(uint32_t*);

void* FUN_1402e60c0(UnkCollection_1402e60c0* object)
{
    FUN_141ca8880(object);

    object->vtable = DAT_142c6f038;
    object->unk60 = DAT_142c6f0f0;
    object->unk88 = 0x80000000;
    FUN_141b10d00((uint32_t*)&object->unkA8);
    object->unkB0 = 0xffffffff;

    return object;
}
}   // namespace f4m_1402e60c0

// @f4 0x1402e6110
namespace f4m_1402e6110 {
void FUN_141b10d00(void*);

void* FUN_1402e6110(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1402e6110

// @f4 0x1402e6140
namespace f4m_1402e6140 {
void FUN_141b10d00(void*);

void* FUN_1402e6140(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1402e6140

// @f4 0x1402e6170
namespace f4m_1402e6170 {
class TESForm;
class BGSArtObject;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSArtObject, 129>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(129, this);
}
}   // namespace f4m_1402e6170

// @f4 0x1402e61e0
namespace f4m_1402e61e0 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void FUN_141b41e40(uint8_t* destination, uint8_t* source);

Object* FUN_1402e61e0(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    FUN_141b41e40(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_1402e61e0

// @f4 0x1402e6230
namespace f4m_1402e6230 {
void FUN_141b41e40(void* apThis, void* apArg);

void** FUN_1402e6230(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	FUN_141b41e40(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_1402e6230

// @f4 0x1402e6270
namespace f4m_1402e6270 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void FUN_1402e6910(Member88* member, bool freeBlock) throw();
void FUN_141b10fc0(ArrayCount* count) throw();
void FUN_141b6d090(Member60* member) throw();
void FUN_141ca7c70(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { FUN_141b6d090(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { FUN_141b10fc0(this); }
};

// A block owner whose array count sits at +0x20.  src: reasoned name
struct Member88 {
    char unknown000[0x20];
    ArrayCount count;
    ~Member88() { FUN_1402e6910(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { FUN_141ca7c70(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner1402e6270 : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner1402e6270();
};

// The members and the base are torn down.
Owner1402e6270::~Owner1402e6270()
{
}
}   // namespace f4m_1402e6270

// @f4 0x1402e62c0
namespace f4m_1402e62c0 {
void FUN_1402e6910(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1402e62c0(void* apArg1)
{
    FUN_1402e6910(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace f4m_1402e62c0

// @f4 0x1402e62e0
namespace f4m_1402e62e0 {
void FUN_1402e6910(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_1402e62e0(void* apArg1)
{
    FUN_1402e6910(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace f4m_1402e62e0

// @f4 0x1402e6300
namespace f4m_1402e6300 {
class TESForm;
class BGSArtObject;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory()
{
    FUN_140151c30(129);
    FUN_140151af0(this);
}
}   // namespace f4m_1402e6300

// @f4 0x1402e6360
namespace f4m_1402e6360 {
// addr: 0x1402e6360
// src: PC_PDB_2019 0x1402e6360
// src: reasoned layout

struct EntryBase_1402e6360 {
    char unknown000[1];
};

// One ring queue of pending entries.
struct EntryQueue_1402e6360 {
    char unknown000[0x18];
};

// Model database with a ring of 512 release queues and the current queue index.
struct ModelDB_1402e6360 {
    char unknown000[0x88700];
    EntryQueue_1402e6360 queues[512];
    volatile uint32_t queueIndex;
};

struct BSFixedString_1402e6360 {
    char unknown000[8];
};

extern ModelDB_1402e6360* DAT_1458cd0a0;
void FUN_141b41e60(BSFixedString_1402e6360* str);
bool FUN_141b6e100(EntryBase_1402e6360* entry);
void FUN_14000e6f0(EntryQueue_1402e6360* queue, EntryBase_1402e6360* entry);

// Handle entry: resource handle, name, next busy index.
struct HandleEntry_1402e6360 {
    EntryBase_1402e6360* handle;
    BSFixedString_1402e6360 name;
    uint32_t nextBusy;

    void FUN_1402e6360();
};

// Releases the name, then pushes the entry onto the previous release queue when requested.
void HandleEntry_1402e6360::FUN_1402e6360()
{
    FUN_141b41e60(&name);
    EntryBase_1402e6360* entry = handle;
    if (entry) {
        ModelDB_1402e6360* db = DAT_1458cd0a0;
        if (FUN_141b6e100(entry)) {
            uint32_t prev = db->queueIndex;
            prev += 511;
            prev = ((prev & 511) ? prev : prev) & 511;
            FUN_14000e6f0(&db->queues[prev], entry);
        }
    }
}
}   // namespace f4m_1402e6360

// @f4 0x1402e63d0
namespace f4m_1402e63d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_1402e63d0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1402e63d0

// @f4 0x1402e6470
namespace f4m_1402e6470 {
// src: PC_PDB_2019 0x1402e6470
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::scalar deleting destructor

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState) throw();
void FUN_141b0f2e0(void* allocator, void* block, bool aligned) throw();
void FUN_1402e6910(void* state, bool flag) throw();
void FUN_141b10fc0(void* array) throw();
void FUN_141b6d090(void* subObject) throw();
void FUN_141ca7c70(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { FUN_141ca7c70(this); }
    void* vtable;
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
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { FUN_141b6d090(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA, a one-slot small array of handle entries
struct HandleArray {
    ~HandleArray() throw() {
        FUN_1402e6910(this, true);
        FUN_141b10fc0(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint32_t count;
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>
struct ModelQueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~ModelQueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
ModelQueuedCollection* FUN_1402e6470(ModelQueuedCollection* self, unsigned int flags) {
    self->~ModelQueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_1402e6470

// @f4 0x1402e6500
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e6500 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSArtObject;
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

ConcreteFormFactory<BGSArtObject, 129>* FUN_1402e6500(ConcreteFormFactory<BGSArtObject, 129>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e6500
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e6570
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e6570 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSArtObject;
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

ConcreteFormFactory<BGSArtObject, 129>* FUN_1402e6570(ConcreteFormFactory<BGSArtObject, 129>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e6570
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e65e0
namespace f4m_1402e65e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402e5340(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402e65e0(void* object, uint32_t flags)
{
    FUN_1402e5340(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402e65e0

// @f4 0x1402e6640
namespace f4m_1402e6640 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402e5740(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402e6640(void* object, uint32_t flags)
{
    FUN_1402e5740(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402e6640

// @f4 0x1402e66a0
namespace f4m_1402e66a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402e6360(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402e66a0(void* object, uint32_t flags)
{
    FUN_1402e6360(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402e66a0

// @f4 0x1402e68d0
namespace f4m_1402e68d0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t FUN_1402e68d0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1402e68d0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_1402e68d0

// @f4 0x1402e69f0
namespace f4m_1402e69f0 {
class MemoryManager;
class BGSArtObject;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSArtObject* FUN_1402e52b0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSArtObject, static_cast<ENUM_FORM_ID>(129)> {
public:
    virtual BGSArtObject* FUN_1402e69f0();
};

// src: RTTI identifies the form factory specialization.
BGSArtObject* ConcreteFormFactory<BGSArtObject, static_cast<ENUM_FORM_ID>(129)>::FUN_1402e69f0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xd0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402e52b0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402e69f0

// @f4 0x1402e6af0
namespace f4m_1402e6af0 {
void FUN_1402e6910(void*, bool);

void FUN_1402e6af0(void* apArg1)
{
    FUN_1402e6910((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_1402e6af0

// @f4 0x1402e6b00
namespace f4m_1402e6b00 {
void FUN_1402e5f40(void* apThis, void* apOut);

void FUN_1402e6b00(char* apThis)
{
	char acBuffer[8];
	FUN_1402e5f40(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_1402e6b00

// @f4 0x1402e6b20
namespace f4m_1402e6b20 {
// addr: 0x1402e6b20
// src: public symbol PC_PDB_2019 0x1402e6b20
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::DoGetBusyHandleCount()

struct QueuedEntry_1402e6b20 {
    char pad00[0xC];
    volatile uint32_t uiFlags;
};

struct QueuedElement_1402e6b20 {
    QueuedEntry_1402e6b20* pEntry;
    void* pData;
    uint32_t uiNext;
    uint32_t pad14;
};

struct QueuedElementArray_1402e6b20 {
    uint32_t uiCapacity;
    uint32_t pad04;
    union {
        QueuedElement_1402e6b20* pHeap;
        char kLocal[sizeof(QueuedElement_1402e6b20)];
    };
};

struct BSQueuedResourceCollection_1402e6b20 {
    void* vtable;
    char pad08[0x70];
    uint32_t uiBusyCount;
    char pad7C[0xC];
    QueuedElementArray_1402e6b20 kElements;
    char padA8[0x8];
    uint32_t BusyList;
};

unsigned int FUN_1402e6b20(BSQueuedResourceCollection_1402e6b20* self)
{
    uint32_t* pLink = &self->BusyList;
    uint32_t index;
    while ((index = *pLink) != 0xFFFFFFFFu) {
        QueuedElement_1402e6b20* pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
        QueuedEntry_1402e6b20* pEntry = pData[index].pEntry;
        bool bBusy = false;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            bBusy = state == 0x10000000u || state == 0x20000000u;
        }
        if (bBusy) {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
            pLink = &pData[index].uiNext;
        } else {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement_1402e6b20*)self->kElements.kLocal : self->kElements.pHeap;
            *pLink = pData[index].uiNext;
            --self->uiBusyCount;
        }
    }
    return self->uiBusyCount;
}
}   // namespace f4m_1402e6b20

// @f4 0x1402e6bc0
namespace f4m_1402e6bc0 {
void FUN_1402e5e20(void* apThis, int* apValue);

void FUN_1402e6bc0(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_1402e5e20(apThis, &iValue);
}
}   // namespace f4m_1402e6bc0

// @f4 0x1402e6be0
namespace f4m_1402e6be0 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458cd0a0;

void FUN_141b6d1c0(void* manager, void* field, uint8_t flag);

void FUN_1402e6be0(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    FUN_141b6d1c0(DAT_1458cd0a0, field, object->unknown00f);
}
}   // namespace f4m_1402e6be0

// @f4 0x1402e6c00
namespace f4m_1402e6c00 {
void FUN_1402e5f40(void* apThis, void* apOut);

void FUN_1402e6c00(char* apThis)
{
	char acBuffer[8];
	FUN_1402e5f40(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_1402e6c00

// @f4 0x1402e6c20
namespace f4m_1402e6c20 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSModelDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1402e6c20
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1402e6c20

// @f4 0x1402e6c70
namespace f4m_1402e6c70 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSArtObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSArtObjectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x81);
}
}   // namespace f4m_1402e6c70

// @f4 0x1402e6c80
namespace f4m_1402e6c80 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e6c80(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e6c80

// @f4 0x1402e6c90
namespace f4m_1402e6c90 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSArtObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSArtObjectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402e6c90

// @f4 0x1402e6ca0
namespace f4m_1402e6ca0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e6ca0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e6ca0

// @f4 0x1402e6cb0
namespace f4m_1402e6cb0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSArtObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSArtObjectFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x54);
}
}   // namespace f4m_1402e6cb0

// @f4 0x1402e6cc0
namespace f4m_1402e6cc0 {
// Does nothing (an empty override or callback).
void FUN_1402e6cc0()
{
}
}   // namespace f4m_1402e6cc0

// @f4 0x1402e6cd0
namespace f4m_1402e6cd0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402e6cd0(Obj* self) { return (Obj*)((char*)self + 0x88); }
}   // namespace f4m_1402e6cd0

// @f4 0x1402e6ce0
namespace f4m_1402e6ce0 {
class ReferencedObject {
public:
  virtual ~ReferencedObject();
};
// src: reasoned — releases an intrusive reference and deletes the last owner.
void ReleaseReferencedObject(void *context, ReferencedObject *object) {
  (void)context;
  if (object && _InterlockedDecrement(reinterpret_cast<long *>(
                    reinterpret_cast<uint8_t *>(object) + 0x30)) == 0) {
    delete object;
  }
}
}   // namespace f4m_1402e6ce0

// @f4 0x1402e6d00
namespace f4m_1402e6d00 {
extern "C" {
extern const unsigned char DAT_142c6f2b8[];
extern float DAT_1436e1610;
extern float DAT_1436e1628;
extern float DAT_1436e1640;
extern float DAT_1436e1658;
extern float DAT_1436e1670;
}

struct VftableWriter
{
    const void** slot;
    explicit VftableWriter(const void** s) : slot(s)
    {
        *slot = DAT_142c6f2b8;
    }
};

struct FloatWriter
{
    float* slot;
    explicit FloatWriter(float* s) : slot(s)
    {
        *slot = DAT_1436e1670;
    }
};

struct TESBoundObject
{
    TESBoundObject();
};

struct BGSBendableSpline : TESBoundObject
{
    BGSBendableSpline();
};

// src: PC_PDB_2019 0x1402e6d00
BGSBendableSpline::BGSBendableSpline()
{
    VftableWriter writer((const void**)this);
    char* self = (char*)this;
    *(unsigned __int64*)(self + 0x6C) = 4;
    *(float*)(self + 0x68) = 1.0f;
    *(unsigned __int64*)(self + 0x74) = 0;
    *(float*)(self + 0x70) = DAT_1436e1610;
    *(float*)(self + 0x74) = DAT_1436e1628;
    *(float*)(self + 0x78) = DAT_1436e1640;
    *(float*)(self + 0x7C) = DAT_1436e1658;
    FloatWriter lastFloat((float*)(self + 0x80));
    *(void**)(self + 0x88) = nullptr;
    *(unsigned char*)(self + 0x1A) = 0x35;
}
}   // namespace f4m_1402e6d00

// @f4 0x1402e6db0
namespace f4m_1402e6db0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_TNAM = 0x4D414E54,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


class BGSTextureSet;

// DNAM of a bendable spline.  src: reasoned name (0x1c bytes; plugins before form version 0x83 store the first
// 0x14 bytes only)
struct SplineData
{
    uint32_t m_values[0x1c / 4];
};

// src: RTTI (BGSBendableSpline)
class BGSBendableSpline : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    uint8_t pad20[0x68 - 0x20];
    SplineData m_data;              // 68 DNAM
    BGSTextureSet* m_textureSet;    // 88 TNAM
};

// src: symbol map (BGSBendableSpline::Load)
bool BGSBendableSpline::Load(TESFile* file)
{
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_DNAM:
            if (file->m_formVersion < 0x83)
                file->FUN_1401317f0(&m_data, 0x14);
            else
                file->FUN_1401317f0(&m_data, sizeof(m_data));
            break;
        case CHUNK_TNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_textureSet = (BGSTextureSet*)(uintptr_t)formID;
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1402e6db0

// @f4 0x1402e6fe0
namespace f4m_1402e6fe0 {
class TESFile;
class BGSTextureSet;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

class BGSTextureSet : public TESForm
{
};

TESForm* FUN_140152c90(uint32_t formId);
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

// src: RTTI (class name), virtual function slot 22
class BGSBendableSpline : public TESForm
{
public:
    void FUN_1402e6fe0();

    char pad08[0x88 - 0x08];
    union
    {
        uint32_t textureSetId;      // 0x88
        BGSTextureSet* textureSet;
    };
};

void BGSBendableSpline::FUN_1402e6fe0()
{
    if (textureSet)
    {
        uint32_t id = textureSetId;
        if (id)
        {
            AddCompileIndex(id, GetFile(-1));
            textureSet = dynamic_cast<BGSTextureSet*>(FUN_140152c90(id));
        }
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace f4m_1402e6fe0
