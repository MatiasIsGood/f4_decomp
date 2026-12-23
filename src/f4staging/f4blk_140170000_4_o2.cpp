// src/f4staging/f4blk_140170000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140174040
namespace f4m_140174040 {
// The object asked; only the slot called here is named.
class Target_140174040
{
public:
	virtual void Slot00();  // 00
	virtual bool Slot01();  // 08
};

// Stand-in for BGSAttachTechniquesUtil::AttachTechniquesFunctor (the pack names this function as its virtual slot 1).
class AttachTechniquesFunctor_140174040
{
public:
	bool FUN_140174040(void* a_first, Target_140174040* a_target);
};

// Asks the target's slot 1, false when there is none.
bool AttachTechniquesFunctor_140174040::FUN_140174040(void* a_first, Target_140174040* a_target)
{
	if (a_target)
		return a_target->Slot01();
	return false;
}
}   // namespace f4m_140174040

// @f4 0x140174060
namespace f4m_140174060 {
// The object asked; only the slot called here is named.
class Target_140174060
{
public:
	virtual void Slot00();  // 00
	virtual void Slot01();  // 08
	virtual bool Slot02();  // 10
};

// Stand-in for BGSAttachTechniquesUtil::DetachTechniquesFunctor (the pack names this function as its virtual slot 1).
class DetachTechniquesFunctor_140174060
{
public:
	bool FUN_140174060(void* a_first, Target_140174060* a_target);
};

// Asks the target's slot 2, false when there is none.
bool DetachTechniquesFunctor_140174060::FUN_140174060(void* a_first, Target_140174060* a_target)
{
	if (a_target)
		return a_target->Slot02();
	return false;
}
}   // namespace f4m_140174060

// @f4 0x140174080
namespace f4m_140174080 {
struct NiRTTI { const char* name; const NiRTTI* parent; };
extern NiRTTI DAT_145c0bd50;
extern NiRTTI DAT_146098cd8;
struct NiAVObject
{
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI() const;
    char unk08[0x168];
    struct Node { Node* next; void* unk08; NiAVObject* obj; };
    Node* m_list;
};
struct EmitterPolicy
{
    virtual void v0();
    virtual void Attach(NiAVObject* o);
};
struct EmitterVisitor
{
    EmitterPolicy* pPolicy;
    int FUN_140174080(NiAVObject* apObject);
};
// src: PC_PDB_2019 0x140174080
int EmitterVisitor::FUN_140174080(NiAVObject* apObject)
{
    if (apObject)
    {
        for (const NiRTTI* r = apObject->GetRTTI(); r; r = r->parent)
        {
            if (r == &DAT_145c0bd50)
            {
                for (NiAVObject::Node* n = apObject->m_list; n;)
                {
                    NiAVObject** pp = &n->obj;
                    n = n->next;
                    NiAVObject* o = *pp;
                    if (o)
                    {
                        for (const NiRTTI* q = o->GetRTTI(); q; q = q->parent)
                        {
                            if (q == &DAT_146098cd8)
                            {
                                pPolicy->Attach(o);
                                break;
                            }
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 0;
}
}   // namespace f4m_140174080

// @f4 0x140174150
namespace f4m_140174150 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140173900(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140174150(void* object, uint32_t flags)
{
    FUN_140173900(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140174150

// @f4 0x1401741b0
namespace f4m_1401741b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};


Object* FUN_1401741b0(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1401741b0

// @f4 0x140174220
namespace f4m_140174220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140174220(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_140174220

// @f4 0x140174280
namespace f4m_140174280 {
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

void* FUN_140174280(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140174280

// @f4 0x1401742f0
namespace f4m_1401742f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5aaa0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401742f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5aaa0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401742f0

// @f4 0x140174340
namespace f4m_140174340 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5abb0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140174340(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5abb0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174340

// @f4 0x140174390
namespace f4m_140174390 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5ab20;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140174390(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5ab20;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174390

// @f4 0x1401743e0
namespace f4m_1401743e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5aaa0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401743e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5aaa0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401743e0

// @f4 0x140174430
namespace f4m_140174430 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

namespace BGSMultiTechniqueAttach
{
    class ActionPolicy
    {
    public:
        virtual ~ActionPolicy() {}
        ActionPolicy* FUN_140174430(uint32_t deleteFlags);
    };
}

BGSMultiTechniqueAttach::ActionPolicy* BGSMultiTechniqueAttach::ActionPolicy::FUN_140174430(uint32_t deleteFlags)
{
    this->ActionPolicy::~ActionPolicy();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140174430

// @f4 0x140174480
namespace f4m_140174480 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5ab20;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140174480(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5ab20;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174480

// @f4 0x1401744d0
namespace f4m_1401744d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class BGSAttachTechniquesUtil
{
public:
    class ProcessTechniquesFunctor
    {
    public:
        virtual ~ProcessTechniquesFunctor() {}
        virtual bool Process();
    };

    class AttachTechniquesFunctor : public ProcessTechniquesFunctor
    {
    };
};

BGSAttachTechniquesUtil::AttachTechniquesFunctor* FUN_1401744d0(
    BGSAttachTechniquesUtil::AttachTechniquesFunctor* functor, unsigned int flags)
{
    functor->BGSAttachTechniquesUtil::ProcessTechniquesFunctor::~ProcessTechniquesFunctor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, functor, false);
    }
    return functor;
}
}   // namespace f4m_1401744d0

// @f4 0x140174520
namespace f4m_140174520 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141cc0af0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140174520(void* object, uint32_t flags)
{
    FUN_141cc0af0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140174520

// @f4 0x140174580
namespace f4m_140174580 {
extern "C" void FUN_140173a10(void *holder);
extern "C" void FUN_141cc0af0(void *self);
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

// Stand-in for the object this unit builds: its two parts are set up by the calls below, so no table of its own here.
// src: reasoned name - it registers itself with the same pool and the same mode bit as BSExtraData does.
struct ExtraDataStub
{
    ExtraDataStub(unsigned int mode);
};

// Builds the object and its two parts; mode bit 0 also registers it with the pool.
ExtraDataStub::ExtraDataStub(unsigned int mode)
{
    FUN_140173a10((char *)this + 0x10);
    FUN_141cc0af0(this);

    if (mode & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_140174580

// @f4 0x1401745f0
namespace f4m_1401745f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141cc0af0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401745f0(void* object, uint32_t flags)
{
    FUN_141cc0af0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401745f0

// @f4 0x140174650
namespace f4m_140174650 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141cc0af0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140174650(void* object, uint32_t flags)
{
    FUN_141cc0af0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140174650

// @f4 0x1401746b0
namespace f4m_1401746b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141cc0af0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401746b0(void* object, uint32_t flags)
{
    FUN_141cc0af0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401746b0

// @f4 0x140174710
namespace f4m_140174710 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5a9c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140174710(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5a9c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174710

// @f4 0x140174760
namespace f4m_140174760 {
namespace CollectEmitterPolicy
{
    class BGSParticleArrayAttach;
}

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140173d50(CollectEmitterPolicy::BGSParticleArrayAttach* attachment);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

CollectEmitterPolicy::BGSParticleArrayAttach* FUN_140174760(
    CollectEmitterPolicy::BGSParticleArrayAttach* attachment, uint32_t deleteFlags)
{
    FUN_140173d50(attachment);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, attachment, false);
    }
    return attachment;
}
}   // namespace f4m_140174760

// @f4 0x1401747c0
namespace f4m_1401747c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5aaa0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401747c0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5aaa0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401747c0

// @f4 0x140174810
namespace f4m_140174810 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5abb0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140174810(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5abb0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174810

// @f4 0x140174860
namespace f4m_140174860 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5ab20;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140174860(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5ab20;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174860

// @f4 0x1401748b0
namespace f4m_1401748b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5a980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401748b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5a980;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401748b0

// @f4 0x140174900
namespace f4m_140174900 {
struct MemoryManager;

struct EmitterPolicy
{
    const void* dispatch;
};

extern const void* const DAT_142c5a9c8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

EmitterPolicy* FUN_140174900(EmitterPolicy* policy, uint32_t deletionFlags)
{
    policy->dispatch = DAT_142c5a9c8;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, policy, false);
    }
    return policy;
}
}   // namespace f4m_140174900

// @f4 0x140174950
namespace f4m_140174950 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5a980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140174950(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5a980;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140174950

// @f4 0x1401749b0
namespace f4m_1401749b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1401749b0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1401749b0

// @f4 0x140174a10
namespace f4m_140174a10 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::Add(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_140174a10

// @f4 0x140174a80
namespace f4m_140174a80 {
// Stores the item into an array element.  src: reasoned name
extern "C" void FUN_141b41e40(void** element, void* item);

// The derived and base vtables of the allocator functor.
// src: RTTI (BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>)
extern "C" char DAT_142c4a948[];
extern "C" char DAT_142c496c8[];

// The stack functor handed to the array.  src: reasoned name
struct StackFunctor {
    void* vtable;                     // 0x00
    BSTArrayHeapAllocator* allocator; // 0x08
};

// The heap-backed array of object pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Appends the item and returns its index.
// src: reasoned name
uint32_t ElementArray_Append(ElementArray* self, void* item)
{
    uint32_t capacity = self->allocator.capacity;

    StackFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &self->allocator;

    uint32_t index = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, sizeof(void*));
    functor.vtable = DAT_142c496c8;

    void** element = (void**)((char*)self->allocator.data + (uint64_t)index * sizeof(void*));
    if (element != NULL)
        FUN_141b41e40(element, item);

    return index;
}
}   // namespace f4m_140174a80

// @f4 0x140174b00
namespace f4m_140174b00 {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPSysArrayEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPSysArrayEmitter*));
}
}   // namespace f4m_140174b00

// @f4 0x140174b40
namespace f4m_140174b40 {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiPointerNiAVObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace f4m_140174b40

// @f4 0x140174b80
namespace f4m_140174b80 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>>
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140174b80(uint32_t count);
};

// Allocates the entry block for count entries.
void* NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryAllocator::FUN_140174b80(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_140174b80

// @f4 0x140174bd0
namespace f4m_140174bd0 {
struct Element
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

class VirtualObject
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
    virtual void unknown0a0();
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
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0(Element* element, bool flag);
};

struct SearchContext
{
    uint8_t unknown000[0x8];
    VirtualObject* object;
    uint64_t unknown010;
};

struct ElementArray
{
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_140174bd0(ElementArray* object, SearchContext* context)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        Element* element = *current;
        if (element != 0)
        {
            if (element->unknown028 == context->unknown010)
            {
                context->object->unknown1d0(element, true);
            }
        }
    }
}
}   // namespace f4m_140174bd0

// @f4 0x140174c40
namespace f4m_140174c40 {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPSysArrayEmitterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140174c40

// @f4 0x140174c70
namespace f4m_140174c70 {
struct RefBase_140174c70 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140174c70 {
    RefBase_140174c70* obj;
};
struct Elem16_140174c70 {
    RefBase_140174c70* obj;
    uint64_t unk08;
};

struct ScrapArr_140174c70 {
    Elem8_140174c70* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140174c70(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140174c70::FUN_140174c70(bool freeMem) {
    Elem8_140174c70* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_140174c70

// @f4 0x140174d50
namespace f4m_140174d50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140174d50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140174d50

// @f4 0x140174d90
namespace f4m_140174d90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140174d90(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140174d90

// @f4 0x140174e10
namespace f4m_140174e10 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140174e10(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140174e10

// @f4 0x140174e80
namespace f4m_140174e80 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = nullptr;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != endOfChain);
            }
        }
    }
};

HashEntry* FUN_140174e80(const HashTable* table, HashEntry* buckets, uint32_t hash, const uint64_t& key)
{
    HashEntry* entry;
    table->Find(entry, buckets, hash, key);
    return entry;
}
}   // namespace f4m_140174e80

// @f4 0x140174ef0
namespace f4m_140174ef0 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    uint32_t occupiedCount;
    uint32_t freeIndex;
    HashEntry* end;
    void* allocator;
    HashEntry* entries;

    void Find(HashEntry*& found, uint32_t hash, const uint64_t& key) const
    {
        HashEntry* buckets = entries;
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool FUN_140174ef0(const uint64_t& key, void*& value) const;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

bool HashTable::FUN_140174ef0(const uint64_t& key, void*& value) const
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    HashEntry* entry;
    Find(entry, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140174ef0

// @f4 0x140174fe0
namespace f4m_140174fe0 {
// BSTScatterTableEntry<NiPointer<NiAVObject>, BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys NiPointer<NiAVObject> and values BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* FUN_140174fe0(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntryKernel::FUN_140174fe0(NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entries)
{
    NiPointerNiAVObjectBSTArrayNiPointerNiAVObjectBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140174fe0
