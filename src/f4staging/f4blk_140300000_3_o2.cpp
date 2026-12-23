// src/f4staging/f4blk_140300000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <functional>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140303090
namespace f4m_140303090 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned char u18;
	unsigned char u19;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x1];
	unsigned short u26;
	unsigned short u28;
	unsigned short u2a;
	unsigned char u2c;
	char pad2d[0x3];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x6];
	unsigned __int64 u40;
	unsigned char u48;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned char u18;
	unsigned char u19;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x1];
	unsigned short u26;
	unsigned short u28;
	unsigned short u2a;
	unsigned char u2c;
	char pad2d[0x3];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x6];
	unsigned __int64 u40;
	unsigned char u48;
};

void FUN_1414b0210();

Object* FUN_140303090(Object* apThis, Arg1* apArg1)
{
	FUN_1414b0210();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = (unsigned char)apArg1->u10;
	apThis->u11 = (unsigned char)apArg1->u11;
	apThis->u12 = (unsigned short)apArg1->u12;
	apThis->u14 = (unsigned short)apArg1->u14;
	apThis->u16 = (unsigned short)apArg1->u16;
	apThis->u18 = (unsigned char)apArg1->u18;
	apThis->u19 = (unsigned char)apArg1->u19;
	apThis->u1a = (unsigned short)apArg1->u1a;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = (unsigned char)apArg1->u24;
	apThis->u26 = (unsigned short)apArg1->u26;
	apThis->u28 = (unsigned short)apArg1->u28;
	apThis->u2a = (unsigned short)apArg1->u2a;
	apThis->u2c = (unsigned char)apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u38 = (unsigned short)apArg1->u38;
	apThis->u40 = apArg1->u40;
	apThis->u48 = (unsigned char)apArg1->u48;
	return apThis;
}
}   // namespace f4m_140303090

// @f4 0x140303170
namespace f4m_140303170 {
extern "C" {
    int32_t FUN_142936d3e(const void* param1, const void* param2, size_t param3);
}

bool FUN_140303170(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x1c;
    int32_t result = FUN_142936d3e(param_rdi, param_rsi, compare_size);

    return (result == 0);
}
}   // namespace f4m_140303170

// @f4 0x140303190
namespace f4m_140303190 {
struct Holder_140303190
{
    uint64_t bits;      // low bit is a flag
};

int FUN_141654840(const char* a, const char* b) throw();

static inline int Compare_140303190(const char* a, const char* b)
{
    int order;
    if (a)
    {
        if (b)
            order = FUN_141654840(a, b);
        else
            order = 1;
    }
    else
        order = b ? -1 : 0;
    return order;
}

int FUN_140303190(Holder_140303190* holder, const char* key)
{
    const char* text = (const char*)(holder->bits & ~(uint64_t)1);
    return Compare_140303190(text, key) == 0;
}
}   // namespace f4m_140303190

// @f4 0x1403031e0
namespace f4m_1403031e0 {
int32_t FUN_141654840(void* a_lhs, void* a_rhs);
int32_t FUN_141655100(const void* a_lhs, const void* a_rhs, uint32_t a_size);

struct TaggedPointer
{
	void* Get() const { return reinterpret_cast<void*>(bits & ~static_cast<uint64_t>(1)); }

	uint64_t bits;  // 00
};

inline int32_t Compare(const TaggedPointer& a_lhs, const TaggedPointer& a_rhs)
{
	void* rhs = a_rhs.Get();
	void* lhs = a_lhs.Get();
	if (lhs) {
		if (rhs)
			return FUN_141654840(lhs, rhs);
		return 1;
	}
	return rhs ? -1 : 0;
}

struct NamedKey
{
	bool FUN_1403031e0(const NamedKey& a_rhs) const;

	TaggedPointer name;      // 00
	uint8_t       data[0x40];  // 08
};

bool NamedKey::FUN_1403031e0(const NamedKey& a_rhs) const
{
	return Compare(name, a_rhs.name) == 0 && FUN_141655100(data, a_rhs.data, sizeof(data)) == 0;
}
}   // namespace f4m_1403031e0

// @f4 0x140303270
namespace f4m_140303270 {
extern "C" {
    int32_t FUN_142936d3e(const void* param1, const void* param2, size_t param3);
}

extern "C" bool FUN_140303270(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x1c;
    int32_t result = FUN_142936d3e(param_rdi, param_rsi, compare_size);

    return (result != 0);
}
}   // namespace f4m_140303270

// @f4 0x1403032d0
namespace f4m_1403032d0 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd8 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* FUN_140301ea0(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner3032d0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& FUN_1403032d0();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner3032d0::FUN_1403032d0()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd8, 0, false);
		RefObjectCountAt30* object = memory ? FUN_140301ea0(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_1403032d0

// @f4 0x140303400
namespace f4m_140303400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140302120(void*, void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_140303400(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_140302120(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_140303400

// @f4 0x140303450
namespace f4m_140303450 {
// addr: 0x140303450
// src: reasoned name
void FUN_140303450(void* self, void* arg)
{
    void* impl = *reinterpret_cast<void**>(static_cast<char*>(self) + 0x18);
    if (!impl)
        std::_Xbad_function_call();
    void** vt = *reinterpret_cast<void***>(impl);
    typedef void (*Invoker)(void*, void*);
    (reinterpret_cast<Invoker>(vt[2]))(impl, &arg);
}
}   // namespace f4m_140303450

// @f4 0x1403034a0
namespace f4m_1403034a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

namespace
{
    class QueuedBGSStaticCollection
    {
    public:
        virtual ~QueuedBGSStaticCollection();

        long& ReferenceCount()
        {
            const size_t referenceCountOffset = 0x30;
            return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + referenceCountOffset);
        }
    };
}

void FUN_141ca7d50(QueuedBGSStaticCollection* collection);

struct StaticCollectionOperations;
extern const StaticCollectionOperations DAT_142c73600;

struct StaticCollectionRequest
{
    const StaticCollectionOperations* operations;
    QueuedBGSStaticCollection* queued;

    void Destroy()
    {
        operations = &DAT_142c73600;
        if (queued)
            FUN_141ca7d50(queued);

        QueuedBGSStaticCollection* collection = queued;
        if (collection && _InterlockedDecrement(&collection->ReferenceCount()) == 0)
            delete collection;
    }
};

StaticCollectionRequest* FUN_1403034a0(StaticCollectionRequest* request, unsigned int flags)
{
    request->Destroy();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, request, false);
    }
    return request;
}
}   // namespace f4m_1403034a0

// @f4 0x140303530
namespace f4m_140303530 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140302120(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140303530(void* object, uint32_t flags)
{
    FUN_140302120(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140303530

// @f4 0x140303590
namespace f4m_140303590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_140302740(void*, int);

void* FUN_140303590(void* apArg1, int apArg2)
{
    FUN_140302740((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140303590

// @f4 0x1403035f0
namespace f4m_1403035f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1403035f0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1403035f0

// @f4 0x140303640
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140303640 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSStaticCollection;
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

ConcreteFormFactory<BGSStaticCollection, 37>* FUN_140303640(ConcreteFormFactory<BGSStaticCollection, 37>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140303640
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403036b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403036b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSStaticCollection;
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

ConcreteFormFactory<BGSStaticCollection, 37>* FUN_1403036b0(ConcreteFormFactory<BGSStaticCollection, 37>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403036b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140303720
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140303720 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_140303720(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140303720
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303790
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140303790 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_140303790(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140303790
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303800
namespace f4m_140303800 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1458cd0a0;

struct HandleBucket_1401c7e90
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct HandleRegistry_1401c7e90
{
    unsigned char pad[0x88700];
    HandleBucket_1401c7e90 buckets[512];
    unsigned uiStep;
};

struct HandleList_1401c7e90
{
    void* hHandle;
    HandleList_1401c7e90* pNext;
};

bool FUN_141b6e100(void* entry);
void FUN_14000e6f0(HandleBucket_1401c7e90* bucket, void* entry);
void FUN_141b0f450(void* cbuffer, unsigned* fence);
void FUN_141b0f2e0(void* cbuffer, void* self, bool freeMemory);

// BSModelDB::HandleListHead::HandleList::`scalar deleting destructor'  // src: PC_PDB_2019 0x1401c7e90
// src: PC_PDB_2019 0x140303800 (BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> > scalar deleting destructor)
void* RHandleType_CArgs_ScalarDeletingDestructor(HandleList_1401c7e90* self, unsigned int flags)
{
    void* entry = self->hHandle;
    if (entry != nullptr)
    {
        HandleRegistry_1401c7e90* registry =
            (HandleRegistry_1401c7e90*)DAT_1458cd0a0;
        if (FUN_141b6e100(entry))
        {
            unsigned current = registry->uiStep;
            const unsigned* pCurrent = &current;
            const unsigned& queueStep = *pCurrent + 0x1ff;
            unsigned index = queueStep & 0x1ff;
            FUN_14000e6f0(&registry->buckets[index], entry);
        }
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140303800

// @f4 0x1403038b0
namespace f4m_1403038b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402fc870(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403038b0(void* object, uint32_t flags)
{
    FUN_1402fc870(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403038b0

// @f4 0x140303910
namespace f4m_140303910 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140302b90(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140303910(void* object, uint32_t flags)
{
    FUN_140302b90(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140303910

// @f4 0x140303970
namespace f4m_140303970 {
extern "C" void FUN_140304270(void* self, uint8_t flag);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_140303970(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140304270(p + 8, 1);
    FUN_141b10fc0(p + 0x18);
    FUN_141b11250(p + 8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140303970

// @f4 0x1403039f0
namespace f4m_1403039f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140302c50(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403039f0(void* object, uint32_t flags)
{
    FUN_140302c50(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403039f0

// @f4 0x140303a50
namespace f4m_140303a50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140302cf0(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_140303a50(void* apArg1, int apArg2)
{
    FUN_140302cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140303a50

// @f4 0x140303ab0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140303ab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_140303ab0(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140303ab0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303b40
namespace f4m_140303b40 {
extern void FUN_1401961c0(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141b41ca0(uint64_t);
extern void FUN_141b41e60(uint64_t);

void FUN_140303b40(uint64_t argument1,int64_t *argument2)
{
  uint64_t value1;
  bool value2;
  uint8_t buffer10 [8];
  uint32_t kind;

  value2 = false;
  if (*argument2 != 0) {
    kind = *(uint32_t *)(*argument2 + 0xc) & 0x70000000;
    value2 = (kind == 0x10000000 || kind == 0x20000000);
  }
  value1 = FUN_141b41ca0((uint64_t)(buffer10));
  FUN_1401961c0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(value1));
  FUN_141b41e60((uint64_t)(buffer10));
  return;
}
}   // namespace f4m_140303b40

// @f4 0x140303bb0
namespace f4m_140303bb0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};



unsigned int FUN_140303bb0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	apArg1->u0 = 0;
	}
	return r0;
}
}   // namespace f4m_140303bb0

// @f4 0x140303c10
namespace f4m_140303c10 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_140305650(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_140303c10(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_140305650(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140303c10

// @f4 0x140303c40
namespace f4m_140303c40 {
struct SourceObject
{
    void* unknown000;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct ResultObject
{
    void* unknown000;
};

struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

extern "C" long _InterlockedIncrement(long* addend);

extern "C" ResultObject* FUN_1403056e0();

uint32_t FUN_140303c40(TargetObject* object, SourceObject* source)
{
    ResultObject* result = FUN_1403056e0();
    if (result != NULL)
    {
        result->unknown000 = source->unknown000;
        RefCounted* value = (RefCounted*)source->unknown000;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        result->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_140303c40

// @f4 0x140303c80
namespace f4m_140303c80 {
struct Obj_140303c80
{
    long long pad;
    volatile long refCount;   // 0x8
};

struct Ptr_140303c80
{
    Obj_140303c80* ptr;
};

struct Array_140303c80
{
    char pad[0x38];
    uint32_t size;  // 0x38

    uint32_t FUN_140303c80(Ptr_140303c80* src);
};

Ptr_140303c80* FUN_140305770(Array_140303c80* self);

uint32_t Array_140303c80::FUN_140303c80(Ptr_140303c80* src)
{
    Ptr_140303c80* slot = FUN_140305770(this);
    if (slot)
    {
        slot->ptr = src->ptr;
        Obj_140303c80* o = src->ptr;
        if (o)
            _InterlockedIncrement(&o->refCount);
        slot->ptr = o;
    }
    return size - 1;
}
}   // namespace f4m_140303c80

// @f4 0x140303cc0
namespace f4m_140303cc0 {
void* FUN_140305800(void*, void*);

int FUN_140303cc0(void* apArg1, void* apArg2)
{
    void* result = FUN_140305800(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140303cc0

// @f4 0x140303cf0
namespace f4m_140303cf0 {
// FUN_140303cf0: appends an owning pointer to the array at +0x08, taking it over from a_item
// and leaving a_item empty.

class BSTArrayHeapAllocator
{
public:
    void* data;
    unsigned int capacity;
};

class BSTArrayBase
{
public:
    class IAllocatorFunctor
    {
    public:
        virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);
    };

    unsigned int size;
};

template <class Allocator>
class BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
{
public:
    BSTArrayAllocatorFunctor(Allocator* a_allocator) : allocator(a_allocator) {}

    virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);

    Allocator* allocator;
};

unsigned int FUN_141b10d80(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor,
                           unsigned int a_capacity, unsigned int a_valueSize);

struct OwnedPtr
{
    OwnedPtr(OwnedPtr& a_rhs) : ptr(a_rhs.ptr)
    {
        a_rhs.ptr = 0;
    }

    void* ptr;
};

struct OwnedPtrArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ArrayOwner
{
    void* unk00;
    OwnedPtrArray items;
};

void FUN_140303cf0(ArrayOwner* a_owner, OwnedPtr* a_item)
{
    OwnedPtrArray& items = a_owner->items;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&items.allocator);
    unsigned int index = FUN_141b10d80(&items.base, &functor, items.allocator.capacity, sizeof(OwnedPtr));
    OwnedPtr* slot = static_cast<OwnedPtr*>(items.allocator.data) + index;
    new (slot) OwnedPtr(*a_item);
}
}   // namespace f4m_140303cf0

// @f4 0x140303d50
namespace f4m_140303d50 {
struct ItemArray {
    uint8_t m_pad00[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct ArrayOwner { uint8_t m_pad000[0x1c0]; ItemArray* m_array; };

void MoveIntoArray(ArrayOwner* self, void** item)
{
    ItemArray* array = self->m_array;
    BSTArrayHeapAllocator* allocator = &array->allocator;
    uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    BSTArrayBase* base = (BSTArrayBase*)((char*)allocator + 0x10);

    uint32_t index = base->AddUninitialized(functor, capacity, 8);

    void** slot = (void**)allocator->data + index;
    if (slot != NULL) {
        *slot = *item;
        *item = NULL;
    }
}
}   // namespace f4m_140303d50

// @f4 0x140303fc0
namespace f4m_140303fc0 {
struct BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraits;  // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>

// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>
struct BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraitsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraitsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>) */);
}
}   // namespace f4m_140303fc0
