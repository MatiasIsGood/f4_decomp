// src/f4staging/f4blk_140f10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"

// @f4 0x140f107f0
namespace f4m_140f107f0 {
// FUN_140f107f0: releases the referenced objects held by an array wrapper,
// then forwards the remaining state to FUN_140f17050.

struct SubObj {
    void** vtable;
    volatile long refCount;
};

struct Elem {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    SubObj sub;
};

struct ArrayWrap {
    void* unk00;
    Elem** data;
    void* unk10;
    unsigned int count;
};

static inline bool HasItems(const ArrayWrap& a) { return a.count != 0; }

void FUN_140f17050(void* a1, char* a2, float a3, ArrayWrap** a4);

void FUN_140f107f0(void* pThis, char* a2, float a3, ArrayWrap& a4)
{
    if (!a2)
        return;

    Elem** arr = a4.data;
    if (arr) {
        unsigned int count = a4.count;
        for (unsigned int i = 0; i < count; ++i) {
            Elem* node = *arr;
            if (node) {
                SubObj* s = &node->sub;
                if ((_InterlockedDecrement(&s->refCount) & 0x3FF) == 0)
                    ((void (**)(SubObj*))s->vtable)[1](s);
            }
            ++arr;
        }
        a4.count = 0;
    }

    ArrayWrap* wrap = &a4;
    FUN_140f17050(pThis, a2 + 0xd0, a3, &wrap);
}
}   // namespace f4m_140f107f0

// @f4 0x140f108a0
namespace f4m_140f108a0 {
// FUN_140f108a0: empties a scrap array of counted reference pointers (each element destroyed, releasing its
// reference; the buffer is kept) and hands it, together with the fifth argument, to FUN_140f172f0 along with the
// first three arguments. References keep their BSHandleRefObject part at +0x20 (CommonLibF4 TESObjectREFRs.h: the
// count in the low 10 bits); the array follows CommonLibF4 BSTArray.h (BSScrapArrayAllocator by RTTI); the pointer,
// the array, the pair and the remaining arguments are private stand-ins in own words.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class Reference : public FormPart, public BSHandleRefObject
{
};

class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

struct ReferenceArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ArrayAndValue
{
    ReferenceArray* array;
    void* value;
};

void FUN_140f172f0(void* first, void* second, float third, ArrayAndValue* arrayAndValue);

void FUN_140f108a0(void* first, void* second, float third, ReferenceArray& array, void* value)
{
    if (array.allocator._data)
    {
        ReferencePointer* elements = static_cast<ReferencePointer*>(array.allocator._data);
        uint32_t size = array.base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~ReferencePointer();
        array.base.size = 0;
    }
    ArrayAndValue arrayAndValue = { &array, value };
    FUN_140f172f0(first, second, third, &arrayAndValue);
}
}   // namespace f4m_140f108a0

// @f4 0x140f10960
namespace f4m_140f10960 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    long count;

    void Release()
    {
        if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    void* dispatch;
    uint64_t objectFlags;
    void* owner;
    void* extraData;
    ReferenceCount referenceCount;
};

struct ReferencePointer
{
    ObjectReference* object;

    ~ReferencePointer()
    {
        if (object)
        {
            object->referenceCount.Release();
        }
    }
};

struct ReferenceArray
{
    void* allocator;
    ReferencePointer* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    __forceinline void Clear()
    {
        ReferencePointer* entry = entries;
        if (entry)
        {
            const uint32_t size = count;
            if (size)
            {
                size_t remaining = size;
                do
                {
                    entry->~ReferencePointer();
                    ++entry;
                } while (--remaining);
            }
            count = 0;
        }
    }
};

struct ReferenceSearch;
struct Point3;
struct ReferenceFilter;
struct CollectReferences
{
    ReferenceArray* results;
    ReferenceFilter* filter;
};

void FUN_140f16e30(ReferenceSearch* search, const Point3& center, float radius,
                  const CollectReferences& visitor);

void FUN_140f10960(ReferenceSearch* search, const Point3& center, float radius,
                  ReferenceArray* results, ReferenceFilter* filter)
{
    results->Clear();
    const CollectReferences visitor = { results, filter };
    FUN_140f16e30(search, center, radius, visitor);
}
}   // namespace f4m_140f10960

// @f4 0x140f10a20
namespace f4m_140f10a20 {
uint64_t FUN_140f175b0(float, uint64_t, uint64_t, uint64_t);

extern float DAT_142c48d68;

uint64_t FUN_140f10a20(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
    };
    LocalHelperState1 localState1;
    const float value1 = DAT_142c48d68;
    localState1.value1 = arg4;
    localState1.value2 = value1;
    const uint64_t callResult1 = FUN_140f175b0(value1, arg2, arg3, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_140f10a20

// @f4 0x140f10a50
namespace f4m_140f10a50 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiPoint3;
class ScrapHeap;

template <class T> class NiPointer {
public:
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace {
template <class Allocator> struct GetActorsbyPtrFunctor;
template <> struct GetActorsbyPtrFunctor<BSScrapArrayAllocator> {
    BSScrapArray<NiPointer<Actor> >& actors;
};
}

class ProcessLists {
public:
    void GetActorsWithinRangeOfPoint(const NiPoint3& center, float radius, BSScrapArray<NiPointer<Actor> >& actors) const;

private:
    void FUN_140f17050(const NiPoint3& center, float radius, GetActorsbyPtrFunctor<BSScrapArrayAllocator>& functor) const;
};

// src: PC_PDB_2019 0x140f10a50
void ProcessLists::GetActorsWithinRangeOfPoint(const NiPoint3& center, float radius, BSScrapArray<NiPointer<Actor> >& actors) const
{
    NiPointer<Actor>* actor = actors.GetData();
    if (actor) {
        if (uint32_t count = actors.size) {
            size_t remaining = count;
            do {
                actor->~NiPointer<Actor>();
                ++actor;
            } while (--remaining);
        }
        actors.size = 0;
    }
    GetActorsbyPtrFunctor<BSScrapArrayAllocator> functor = { actors };
    FUN_140f17050(center, radius, functor);
}
}   // namespace f4m_140f10a50

// @f4 0x140f10af0
namespace f4m_140f10af0 {
class RefBase_140f10af0
{
public:
	virtual void v0();
	virtual void Destroy();

	volatile long refCount;     // 0x08
};

struct Object_140f10af0
{
	char pad00[0x1a];
	uint8_t type;               // 0x1a
	char pad1b[0x20 - 0x1b];
	RefBase_140f10af0 ref;      // 0x20
	char pad30[0x128 - 0x30];
	char payload[1];            // 0x128
};

Object_140f10af0* FUN_140152c90(uint32_t id) throw();

void* FUN_140f10af0(void* self, uint32_t id)
{
	void* result = 0;
	Object_140f10af0* object = FUN_140152c90(id);
	if (object && object->type == 0x41)
	{
		_InterlockedIncrement((long*)&object->ref.refCount);
		result = object->payload;
		RefBase_140f10af0* ref = &object->ref;
		if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
			ref->Destroy();
	}
	return result;
}
}   // namespace f4m_140f10af0

// @f4 0x140f10b50
namespace f4m_140f10b50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object* FUN_140152c90(int, int, void*);
Object2* FUN_140dadbf0(Object*);

void FUN_140f10b50(void* apArg1, int apArg2, Object4* apArg3)
{
    Object* result = (Object*)(FUN_140152c90(apArg2, apArg2, apArg3));
    if (result != 0 && result->m1a == 0x41)
    {
        _InterlockedIncrement((long*)&result->m28);
        Object2* result2 = (Object2*)FUN_140dadbf0(result);
        Object3* value4 = result2->m0;
        if (result2->m0 != 0)
        {
            void* value3 = result2->m0;
            _InterlockedIncrement((long*)&result2->m0->m8);
            value4 = (Object3*)value3;
        }
        if (value4 != 0)
        {
            apArg3->vf1(value4);
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf0(-1 + 2);
            }
        }
        Object5* sub = (Object5*)&result->m20;
        long result5 = _InterlockedDecrement((long*)&sub->m8);
        if (((result5) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_140f10b50

// @f4 0x140f10bf0
namespace f4m_140f10bf0 {
extern const void* const DAT_142d46b10[];
struct MovementControllerAIAdapter_140f10bf0 { const void* const* vtable; void* controller; };
void FUN_140f10c20(void* self, MovementControllerAIAdapter_140f10bf0* adapter);
void RunWithAIAdapter_140f10bf0(void* self, void* controller) { MovementControllerAIAdapter_140f10bf0 a; a.vtable = DAT_142d46b10; a.controller = controller; FUN_140f10c20(self, &a); }
}   // namespace f4m_140f10bf0

// @f4 0x140f10c20
namespace f4m_140f10c20 {
struct MovementControllerNPC;

struct IMovementControllerNPCFunctor
{
    virtual void unknown();
    virtual void operator()(MovementControllerNPC* controller);
};

struct MovementControllerNPC
{
    virtual void Destroy(int flag);
    long refCount;
};

struct HandleRefObject
{
    virtual void unknown();
    virtual void DeleteThis();
    long refCount;
};

struct Actor
{
    char pad[0x20];
    HandleRefObject handleRef;
};

struct MovementControllerResult
{
    MovementControllerNPC* pPtr;
};

struct ActorHandle
{
    uint32_t bits;
};

struct ActorSmartPointer
{
    Actor* object;
};

ActorSmartPointer* FUN_140023740(ActorHandle* handle, ActorSmartPointer* out);
MovementControllerResult* FUN_140dadbf0(Actor* actor);

struct HandleCursor
{
    uint32_t* ptr;
};

struct ActorHandleArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    uint32_t* begin() const { return empty() ? 0 : static_cast<uint32_t*>(allocator.data); }
    uint32_t* end() const { return empty() ? 0 : static_cast<uint32_t*>(allocator.data) + base.size; }
};

struct ProcessLists
{
    char pad[0x40];
    ActorHandleArray HighActorHandleArray;

    void ForEachMovementController(IMovementControllerNPCFunctor& arFunctor) const; // src: PC_PDB_2019 0x140f10c20
};

void ProcessLists::ForEachMovementController(IMovementControllerNPCFunctor& arFunctor) const
{
    HandleCursor cursor;
    cursor.ptr = HighActorHandleArray.begin();
    uint32_t* v6 = HighActorHandleArray.end();
    for (; cursor.ptr != v6; ++cursor.ptr)
    {
        ActorHandle hactor;
        ActorSmartPointer spotherActor;
        hactor.bits = *cursor.ptr;
        spotherActor.object = nullptr;
        FUN_140023740(&hactor, &spotherActor);
        if (spotherActor.object != nullptr)
        {
            MovementControllerResult* result = FUN_140dadbf0(spotherActor.object);
            MovementControllerNPC* pPtr = result->pPtr;
            if (result->pPtr != nullptr)
                _InterlockedIncrement(&pPtr->refCount);
            if (pPtr != nullptr)
            {
                arFunctor.operator()(pPtr);
                if (_InterlockedDecrement(&pPtr->refCount) == 0)
                    pPtr->Destroy(1);
            }
            HandleRefObject* ref = &spotherActor.object->handleRef;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace f4m_140f10c20
