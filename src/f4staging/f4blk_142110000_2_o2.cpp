// src/f4staging/f4blk_142110000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x142112080
namespace f4m_142112080 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	void** pVtable30;
};

extern void* DAT_142eb9108[];
extern void* DAT_142eb9148[];
void FUN_141b93740(Object*, unsigned __int64, unsigned int, unsigned int, unsigned char);

Object* FUN_142112080(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b93740(apThis, auiArg1, 0, 0, 0);
	apThis->pVtable = DAT_142eb9108;
	apThis->pVtable30 = DAT_142eb9148;
	return apThis;
}
}   // namespace f4m_142112080

// @f4 0x1421120c0
namespace f4m_1421120c0 {
extern const void* const DAT_142eb8f08;
extern const void* const DAT_142eb9308;
extern const void* const DAT_142eb92c8;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_146577f10;

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0efd0(void* pool, size_t size, uint32_t flags, bool zero);
void* FUN_1422eef60(void* mapper, void* sysMemMapper, size_t granularity, size_t heapSize, bool autoAlign);

struct ScaleformSysAllocPaged {
    const void* vtable;
};

struct BSScaleformAllocatorPaged {
    const void* vtable;
    uint8_t pad08[8];
    const void* sysMemMapperVtable;
    void* mapper;

    BSScaleformAllocatorPaged();
};

// src: PC_PDB_2019 0x1421120c0
BSScaleformAllocatorPaged::BSScaleformAllocatorPaged()
{
    ScaleformSysAllocPaged* base = (ScaleformSysAllocPaged*)this;
    base->vtable = &DAT_142eb8f08;

    ScaleformSysAllocPaged* afterBase = (ScaleformSysAllocPaged*)((uint8_t*)this + 8);
    if (afterBase) {
        DAT_146577f10 = (uint8_t*)afterBase - 8;
    } else {
        DAT_146577f10 = nullptr;
    }

    vtable = &DAT_142eb9308;
    sysMemMapperVtable = &DAT_142eb92c8;

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    void* block = FUN_141b0efd0(DAT_1438cc980, 0x358u, 0u, false);
    if (block) {
        mapper = FUN_1422eef60(block, (uint8_t*)this + 0x10, 0x8000000u, 0x10000u, true);
    } else {
        mapper = nullptr;
    }
}
}   // namespace f4m_1421120c0

// @f4 0x142112360
namespace f4m_142112360 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_142112360(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0x108)) = 0;
}
}   // namespace f4m_142112360

// @f4 0x142112390
namespace f4m_142112390 {
struct BSStreamParserData;

// Virtual function table of BSStreamParserData.  src: PDB 1.10.155
struct BSStreamParserData_vtbl
{
    void (__fastcall *dtr_BSStreamParserData)(BSStreamParserData *pData, __int64 flag);
    bool (__fastcall *Begin)(BSStreamParserData *pData);
    void (__fastcall *End)(BSStreamParserData *pData);
    void *(__fastcall *GetStream)(BSStreamParserData *pData);
};

// Parses characters out of a byte stream source.  src: PDB 1.10.155
struct BSStreamParserData
{
    BSStreamParserData_vtbl *__vftable;
};

// Reads characters from a BSStreamParserData.  src: PDB 1.10.155
template <typename T>
struct BSStreamParser
{
    T pReadBufferA[256];
    T *pReadPosition;
    BSStreamParserData *pData;
    unsigned __int64 StreamSizeInBytes;
};

// BSStreamParser<wchar_t>::~BSStreamParser<wchar_t> - releases the parser's backing data.
// src: PDB 1.10.155
void __fastcall FUN_142112390(BSStreamParser<wchar_t> *pParser)
{
    BSStreamParserData *pData = pParser->pData;
    if (pData != nullptr)
    {
        pData->__vftable->dtr_BSStreamParserData(pData, 1);
    }
    pParser->pData = nullptr;
}
}   // namespace f4m_142112390

// @f4 0x142112450
namespace f4m_142112450 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b42c00(Object* obj);

void FUN_142112450(Object* obj)
{
    FUN_141b42c00(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b42c00(obj);
}
}   // namespace f4m_142112450

// @f4 0x142112470
namespace f4m_142112470 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u10;
};
void FUN_141b42c00(void* apThis);

void FUN_142112470(Object* apThis)
{
	apThis->u10 = 0;
	FUN_141b42c00(&apThis->k8);
	FUN_141b42c00(apThis);
}
}   // namespace f4m_142112470

// @f4 0x142112570
namespace f4m_142112570 {
extern "C" void* DAT_142eb9308;
extern "C" void* DAT_142eb8f88;
extern "C" void* DAT_142c54c78;
extern "C" void* DAT_146577f10;

struct Cls_142112570 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    void* ptr18;
};

extern "C" void FUN_142112570(Cls_142112570* self)
{
    self->vtable = &DAT_142eb9308;
    void* p = self->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
        self->ptr18 = nullptr;
    }
    self->vtable10 = &DAT_142eb8f88;
    DAT_146577f10 = nullptr;
    self->vtable = &DAT_142c54c78;
}
}   // namespace f4m_142112570

// @f4 0x142112690
namespace f4m_142112690 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142112690(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142112690(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142112690

// @f4 0x1421126d0
namespace f4m_1421126d0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1421126d0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1421126d0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1421126d0

// @f4 0x142112710
namespace f4m_142112710 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142112710(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142112710(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_142112710

// @f4 0x142112750
namespace f4m_142112750 {
extern "C" void FUN_14210ecb0(void* self);

struct RefCounted_142050850 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted_142050850* FUN_142112750(RefCounted_142050850** self, RefCounted_142050850** other)
{
    RefCounted_142050850* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142050850* current = *self;
    if (current != nullptr) {
        FUN_14210ecb0(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted_142050850*>(self);
}
}   // namespace f4m_142112750

// @f4 0x142112790
namespace f4m_142112790 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142112790(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142112790

// @f4 0x1421127e0
namespace f4m_1421127e0 {
struct Object;
void FUN_142107210(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1421127e0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1421127e0(Object* other)
{
    if (object)
        FUN_142107210(object);
    object = other;
    return this;
}
}   // namespace f4m_1421127e0

// @f4 0x142112820
namespace f4m_142112820 {
void FUN_14210ebf0(void* object);
void FUN_142107210(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142112820(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_142107210(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142112820

// @f4 0x142112860
namespace f4m_142112860 {
struct Object;
void FUN_142128e20(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142112860(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142112860(Object* other)
{
    if (object)
        FUN_142128e20(object);
    object = other;
    return this;
}
}   // namespace f4m_142112860

// @f4 0x1421128a0
namespace f4m_1421128a0 {
void FUN_1421281b0(void* object);
void FUN_142128e20(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421128a0(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_1421281b0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_142128e20(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421128a0

// @f4 0x142112980
namespace f4m_142112980 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct SFRendererInitializedEvent;

// src: RTTI (BSTEventSink<SFRendererInitializedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_142112980(unsigned int flags);
};

template <>
void* BSTEventSink<SFRendererInitializedEvent>::FUN_142112980(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142112980

// @f4 0x1421129d0
namespace f4m_1421129d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u10;
};
void FUN_141b42c00(void* apThis);

Object* FUN_1421129d0(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	FUN_141b42c00(&apThis->k8);
	FUN_141b42c00(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1421129d0

// @f4 0x142112a40
namespace f4m_142112a40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142112a40(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112a40

// @f4 0x142112a80
namespace f4m_142112a80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSResourceStreamParser;

void FUN_142977150(BSResourceStreamParser* object);  // BSResourceStreamParser's destructor

// src: RTTI (slot 0 of BSResourceStreamParser's vtable, .?AVBSResourceStreamParser@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResourceStreamParser* object, unsigned int flags)
{
    FUN_142977150(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142112a80

// @f4 0x142112ae0
namespace f4m_142112ae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c54c78[];
extern unsigned char DAT_142eb8f88[];
extern unsigned char DAT_142eb9308[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_146577f10;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142112ae0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb9308;
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
        apArg1->m18 = 0;
    }
    apArg1->m10 = DAT_142eb8f88;
    DAT_146577f10 = 0;
    apArg1->m0 = DAT_142c54c78;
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
}   // namespace f4m_142112ae0

// @f4 0x142112b80
namespace f4m_142112b80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142110970(void*, int);

void* FUN_142112b80(void* apArg1, int apArg2)
{
    FUN_142110970(apArg1, apArg2);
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
}   // namespace f4m_142112b80

// @f4 0x142112be0
namespace f4m_142112be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14204d5b0(void*, int);

void* FUN_142112be0(void* apArg1, int apArg2)
{
    FUN_14204d5b0(apArg1, apArg2);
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
}   // namespace f4m_142112be0

// @f4 0x142112c40
namespace f4m_142112c40 {
// The event sink's virtual table.
extern const void* const DAT_142eb8f88[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_142112c40(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142eb8f88;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142112c40

// @f4 0x142112c90
namespace f4m_142112c90 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1422e72f0(void*, int);

void* FUN_142112c90(void* apArg1, int apArg2)
{
    FUN_1422e72f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112c90

// @f4 0x142112cd0
namespace f4m_142112cd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSStreamParserData;

void FUN_142971890(BSStreamParserData* object);  // BSStreamParserData's destructor

// src: RTTI (slot 0 of BSStreamParserData's vtable, .?AVBSStreamParserData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSStreamParserData* object, unsigned int flags)
{
    FUN_142971890(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142112cd0

// @f4 0x142112d30
namespace f4m_142112d30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1421af8f0(void*, int);

void* FUN_142112d30(void* apArg1, int apArg2)
{
    FUN_1421af8f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112d30

// @f4 0x142112d70
namespace f4m_142112d70 {
extern "C" void FUN_1421af8f0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142112d70(unsigned int flag);
};

void *ObjectStub::FUN_142112d70(unsigned int flag)
{
    FUN_1421af8f0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142112d70

// @f4 0x142112db0
namespace f4m_142112db0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142eb8f88[];
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142112db0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eb8f88;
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
}   // namespace f4m_142112db0

// @f4 0x142112e00
namespace f4m_142112e00 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_142112e00(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112e00

// @f4 0x142112e50
namespace f4m_142112e50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_142112e50(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112e50

// @f4 0x142112ea0
namespace f4m_142112ea0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_142112ea0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112ea0

// @f4 0x142112ef0
namespace f4m_142112ef0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void FUN_142112ef0(Object* apArg1)
{
    apArg1->m18->vf4();
}
}   // namespace f4m_142112ef0

// @f4 0x142112f00
namespace f4m_142112f00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    Object2* m108; // +0x108
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void FUN_142112f00(Object* apArg1)
{
    apArg1->m100 = apArg1;
    apArg1->m108->vf1();
}
}   // namespace f4m_142112f00

// @f4 0x142112f20
namespace f4m_142112f20 {
struct Source_142112f20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18();     
};

struct Sink_142112f20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18();     
    virtual void unk20();
    virtual void* unk28(void* owner, uint64_t count);  
    uint64_t offset;             
};

struct Owner_142112f20 {
    uint8_t unk00[0x100];
    Owner_142112f20* self;       
    Source_142112f20* source;    
    uint64_t limit;              
};

bool FUN_142112f20(Owner_142112f20* owner)
{
    Source_142112f20* source = owner->source;
    void* result = 0;

    void* data = source->unk18();
    Sink_142112f20* sink = (Sink_142112f20*)data;
    if (sink != 0)
    {
        uint64_t base = (uint64_t)sink->unk18();
        uint64_t remaining = owner->limit - base;
        if (remaining > 0xff)
            remaining = 0xff;

        result = sink->unk28(owner, remaining);
        sink->offset += (uint64_t)result;
        ((uint8_t*)result)[(uint64_t)owner] = 0;
        owner->self = owner;
    }

    return result != 0;
}
}   // namespace f4m_142112f20
