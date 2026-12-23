// src/f4staging/f4blk_140c90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140c99010
namespace f4m_140c99010 {
extern "C" void FUN_141ac8a60(void* self, uint32_t value);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140c99010 {
    void* ptr;
};

struct RefCounted_140c99010 {
    volatile long refCount;
    uint32_t unk04;
};

extern "C" Cls_140c99010* FUN_140c99010(Cls_140c99010* self, RefCounted_140c99010* value)
{
    RefCounted_140c99010* old = static_cast<RefCounted_140c99010*>(self->ptr);
    if (value != old) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->ptr = value;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                if (old->unk04 != 0xFFFFFFFFU) {
                    FUN_141ac8a60(&old->unk04, 0x1f4);
                }
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_140c99010

// @f4 0x140c99410
namespace f4m_140c99410 {
// The handle reference count part of a reference.  src: modding community (BSHandleRefObject)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class TESObjectREFR : public TESForm, public HandleRefObject {
};

void FUN_14000ab60(const uint32_t* handle, TESObjectREFR** ref);
void FUN_140412cb0(TESObjectREFR* ref, uint8_t mode, void* unused);

struct ModeVisitor {
    uint8_t** mode;
};

// Visitor: applies the mode to the reference behind handle; always continues.
uint32_t FUN_140c99410(ModeVisitor* visitor, const uint32_t* handlePointer) {
    uint8_t** mode = visitor->mode;
    uint32_t handle = *handlePointer;
    TESObjectREFR* found = 0;
    FUN_14000ab60(&handle, &found);
    TESObjectREFR* ref = found;
    if (ref) {
        FUN_140412cb0(ref, **mode, 0);
        ref->DecRefHandle();
    }
    return 1;
}
}   // namespace f4m_140c99410

// @f4 0x140c99500
namespace f4m_140c99500 {
struct Arg1;
struct Object;
struct Type2_0;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned char u0;
};

struct Local8
{
	char pad00[0x8];
};

void FUN_141aee0e0(void*, unsigned __int64);
void FUN_141aee0f0(void*, unsigned char, unsigned int);
void FUN_141aee160(void*, unsigned char, unsigned int);

unsigned int FUN_140c99500(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	unsigned __int64 v0 = apArg1->u0;
	Type2_0* v1 = apThis->p0;
	unsigned __int64 v2;
	v2 = v0;
	if (v0)
	{
	v2 = v0 + 0x30;
	}
	unsigned char v3 = v1->u0;
	if (v2)
	{
	FUN_141aee0e0(&kLocal8, v2);
	if ((unsigned char)v3)
	{
	FUN_141aee0f0(&kLocal8, 1, 0);
	return 1;
	}
	FUN_141aee160(&kLocal8, 1, 0);
	}
	return 1;
}
}   // namespace f4m_140c99500

// @f4 0x140c995c0
namespace f4m_140c995c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141ac8a60(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c995c0(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        uint8_t value1 = *reinterpret_cast<uint8_t*>(arg0);
        if (value1 != 0) {
            FUN_141ac8a60(arg2, 0x12C);
        }
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg2, false);
    }
}
}   // namespace f4m_140c995c0

// @f4 0x140c99620
namespace f4m_140c99620 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSSoundHandle
{
public:
    bool FadeOutAndRelease(unsigned short ausFadeTime);

    unsigned int iSoundID;      // 0x00
    bool bAssumeSuccess;        // 0x04
    unsigned char eState;       // 0x05
};

namespace BSAudioUtil
{
unsigned short ClampFadeTimeSeconds(float afSeconds);
}

class TESForm
{
public:
    char pad00[0x14];
    uint32_t formID;            // 0x14
};

// region sound entry: first member is the sound form
struct RegionSoundEntry_140c99620
{
    TESForm* pSound;            // 0x00
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) const { return ((T*)data)[i]; }
};

class BSScrapArrayAllocator
{
public:
    void* pHeap;                // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

struct NotInRegionFinder_140c99620
{
    BSTArray<unsigned int, BSScrapArrayAllocator> NotFoundA;               // 0x00
    BSTArray<RegionSoundEntry_140c99620*, BSTArrayHeapAllocator>* pSounds; // 0x20

    BSContainer::ForEachResult FUN_140c99620(unsigned int auiID, BSSoundHandle* apValue);
};

// `anonymous namespace'::NotInRegionFinder::operator() (Game/Audio/TESAudio.cpp); anonymous namespace type, so
// the target keeps its placeholder name.
// src: PC_PDB_2019 0x140c99620
BSContainer::ForEachResult NotInRegionFinder_140c99620::FUN_140c99620(unsigned int auiID, BSSoundHandle* apValue)
{
    if (pSounds) {
        uint32_t uiFound = 0xffffffff;
        for (uint32_t i = 0; i < pSounds->size && uiFound == 0xffffffff; ++i) {
            if ((*pSounds)[i]->pSound->formID == auiID)
                uiFound = i;
        }
        if (uiFound == 0xffffffff) {
            apValue->FadeOutAndRelease(BSAudioUtil::ClampFadeTimeSeconds(8.0f));
            uint32_t uiCapacity = NotFoundA.capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&NotFoundA);
            uint32_t uiIndex = NotFoundA.AddUninitialized(functor, uiCapacity, sizeof(unsigned int));
            if (uiIndex != 0xffffffff)
                new ((unsigned int*)NotFoundA.data + uiIndex) unsigned int(auiID);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c99620

// @f4 0x140c99750
namespace f4m_140c99750 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSActorDeathEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorDeathEvent@@@@)
template <>
class BSTEventSink<BGSActorDeathEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSActorDeathEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSActorDeathEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSActorDeathEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99750

// @f4 0x140c997a0
namespace f4m_140c997a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSHotloadCompletedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSHotloadCompletedEvent@@@@)
template <>
class BSTEventSink<BGSHotloadCompletedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSHotloadCompletedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSHotloadCompletedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSHotloadCompletedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c997a0

// @f4 0x140c997f0
namespace f4m_140c997f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BGSSoundCategoryUtils {
    struct MenuCategoryVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMenuCategoryVolumeChangedEvent@BGSSoundCategoryUtils@@@@)
template <>
class BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c997f0

// @f4 0x140c99840
namespace f4m_140c99840 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TESLoadGameEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESLoadGameEvent@@@@)
template <>
class BSTEventSink<TESLoadGameEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESLoadGameEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESLoadGameEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESLoadGameEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99840

// @f4 0x140c99890
namespace f4m_140c99890 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MenuModeCounterChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VMenuModeCounterChangedEvent@@@@)
template <>
class BSTEventSink<MenuModeCounterChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MenuModeCounterChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MenuModeCounterChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<MenuModeCounterChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99890

// @f4 0x140c998e0
namespace f4m_140c998e0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140c998e0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140c998e0

// @f4 0x140c99930
namespace f4m_140c99930 {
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

void* FUN_140c99930(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c99930

// @f4 0x140c99980
namespace f4m_140c99980 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

struct Object140c99980 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140c99980* FUN_140c99980(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140c99980* Object140c99980::FUN_140c99980(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140c99980

// @f4 0x140c999d0
namespace f4m_140c999d0 {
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

void* FUN_140c999d0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c999d0

// @f4 0x140c99a20
namespace f4m_140c99a20 {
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

void* FUN_140c99a20(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c99a20

// @f4 0x140c99a70
namespace f4m_140c99a70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140c2c9e0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

Object* FUN_140c99a70(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            FUN_140c2c9e0(&value->m10, apArg2);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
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
}   // namespace f4m_140c99a70

// @f4 0x140c99b20
namespace f4m_140c99b20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140c98790(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c99b20(void* apArg1, int apArg2)
{
    FUN_140c98790(apArg1, apArg2);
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
}   // namespace f4m_140c99b20

// @f4 0x140c99b80
namespace f4m_140c99b80 {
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

void* FUN_140c99b80(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c99b80

// @f4 0x140c99bd0
namespace f4m_140c99bd0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

Object* FUN_140c99bd0(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
        value2 = value;
    }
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
}   // namespace f4m_140c99bd0

// @f4 0x140c99c70
namespace f4m_140c99c70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2a2a8[];
extern uint8_t DAT_142d33ed0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c99c70(void** self, uint32_t flags) {
    self[1] = DAT_142d33ed0;
    self[0] = DAT_142d2a2a8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c99c70

// @f4 0x140c99cd0
namespace f4m_140c99cd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BGSSoundCategoryUtils {
    struct MenuCategoryVolumeChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UMenuCategoryVolumeChangedEvent@BGSSoundCategoryUtils@@@@)
template <>
class BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVCategoryPrefSettingApplier@?A0x001ea148@@; in an anonymous namespace in the original)
class CategoryPrefSettingApplier : public BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> {
public:
    virtual ~CategoryPrefSettingApplier() {}
};

// src: RTTI (slot 0 of CategoryPrefSettingApplier's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CategoryPrefSettingApplier* object, unsigned int flags)
{
    object->CategoryPrefSettingApplier::~CategoryPrefSettingApplier();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99cd0

// @f4 0x140c99d20
namespace f4m_140c99d20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSActorCellEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorCellEvent@@@@)
template <>
class BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVCellAcousticSpaceListener@?A0x001ea148@@; in an anonymous namespace in the original)
class CellAcousticSpaceListener : public BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~CellAcousticSpaceListener() {}
};

// src: RTTI (slot 0 of CellAcousticSpaceListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CellAcousticSpaceListener* object, unsigned int flags)
{
    object->CellAcousticSpaceListener::~CellAcousticSpaceListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99d20

// @f4 0x140c99d70
namespace f4m_140c99d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_140c2c9e0(void*);

void* FUN_140c99d70(void* apArg1, int apArg2)
{
    FUN_140c2c9e0((char*)apArg1 + 0x10);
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
}   // namespace f4m_140c99d70

// @f4 0x140c99dd0
namespace f4m_140c99dd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BGSHotloadCompletedEvent;

// src: RTTI (BSTEventSink<BGSHotloadCompletedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140c99dd0(unsigned int flags);
};

template <>
void* BSTEventSink<BGSHotloadCompletedEvent>::FUN_140c99dd0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140c99dd0

// @f4 0x140c99e20
namespace f4m_140c99e20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MenuModeCounterChangedEvent;

// src: RTTI (BSTEventSink<MenuModeCounterChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140c99e20(unsigned int flags);
};

template <>
void* BSTEventSink<MenuModeCounterChangedEvent>::FUN_140c99e20(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140c99e20

// @f4 0x140c99e70
namespace f4m_140c99e70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSISoundCategory@@)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory() {}
};

// src: RTTI (.?AUNonDialogSubCategory@?A0x001ea148@@; in an anonymous namespace in the original)
struct NonDialogSubCategory : public BSISoundCategory {
public:
    virtual ~NonDialogSubCategory() {}
};

// src: RTTI (slot 0 of NonDialogSubCategory's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NonDialogSubCategory* object, unsigned int flags)
{
    object->NonDialogSubCategory::~NonDialogSubCategory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99e70

// @f4 0x140c99ec0
namespace f4m_140c99ec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

struct Object2
{
    int m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141ac8a60(Object2*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c99ec0(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)&apArg1->m4;
    if (sub->m0 != -1)
    {
        FUN_141ac8a60(sub, 0x1f4);
    }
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
}   // namespace f4m_140c99ec0

// @f4 0x140c99f30
namespace f4m_140c99f30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace TESAudio {
    class ScriptedMusicState;
}

void FUN_140c8eed0(TESAudio::ScriptedMusicState* object);  // TESAudio::ScriptedMusicState's destructor

// src: RTTI (slot 0 of TESAudio::ScriptedMusicState's vtable, .?AVScriptedMusicState@TESAudio@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TESAudio::ScriptedMusicState* object, unsigned int flags)
{
    FUN_140c8eed0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99f30

// @f4 0x140c99f90
namespace f4m_140c99f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c99f90(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140c99f90

// @f4 0x140c99fe0
namespace f4m_140c99fe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace MainStatus {
    struct StageEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
template <>
class BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVTESAudioInitialLoadListener@?A0x001ea148@@; in an anonymous namespace in the original)
class TESAudioInitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~TESAudioInitialLoadListener() {}
};

// src: RTTI (slot 0 of TESAudioInitialLoadListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TESAudioInitialLoadListener* object, unsigned int flags)
{
    object->TESAudioInitialLoadListener::~TESAudioInitialLoadListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99fe0
