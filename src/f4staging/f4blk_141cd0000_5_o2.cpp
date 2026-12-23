// src/f4staging/f4blk_141cd0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141cd5100
namespace f4m_141cd5100 {
extern "C" void FUN_141d0d920(void* self, void* ptr);
extern "C" void* DAT_1461e0900;

struct FUN_141cd5100_Struct {
    uint8_t unk00[0x178];
    void* unk178;
    uint32_t unk180;
};

extern "C" void FUN_141cd5100(FUN_141cd5100_Struct* self)
{
    void* ptr = self->unk178;
    if (ptr != nullptr) {
        FUN_141d0d920(&DAT_1461e0900, ptr);
        self->unk178 = nullptr;
        self->unk180 = 0;
    }
}
}   // namespace f4m_141cd5100

// @f4 0x141cd5140
namespace f4m_141cd5140 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x170];
    Object3* m170;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_14609be70[];
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*, int, int);
Object2* FUN_141b9c4b0(Object2*);
void* FUN_141b9c710(Object2*, void*);
void* FUN_141b9c940(Object2*, int, int, int, unsigned char);
void* FUN_141cd54e0(Object*, void*, void*);

void FUN_141cd5140(Object* apArg1, int apArg2, int apArg3, int apArg4, unsigned char apArg5)
{
    Object2* value7;
    if (apArg1->m170 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3, apArg4);
        }
        Object2* result2 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0));
        if (result2 != 0)
        {
            value7 = FUN_141b9c4b0(result2);
            if (value7 != 0)
            {
                _InterlockedIncrement((long*)&value7->m8);
            }
        }
        else
        {
            value7 = 0;
        }
        FUN_141b9c710(value7, apArg1->m170);
        FUN_141b9c940(value7, apArg2, apArg3, apArg4, apArg5);
        void* tmp = apArg1;
        FUN_141cd54e0(apArg1, DAT_14609be70, &tmp);
        if ((void*)apArg1->m170 != (void*)value7)
        {
            Object3* value12 = apArg1->m170;
            if (value7 != 0)
            {
                void* value11 = apArg1->m170;
                _InterlockedIncrement((long*)&value7->m8);
                value12 = (Object3*)value11;
            }
            apArg1->m170 = (Object3*)value7;
            if (value12 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value12->m8);
                if (count0 == 0)
                {
                    value12->vf1();
                }
            }
        }
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m8) == 0)
            {
                value7->vf1();
            }
        }
    }
}
}   // namespace f4m_141cd5140

// @f4 0x141cd5260
namespace f4m_141cd5260 {
// Global allocator/registry object used by both helpers below.
extern char DAT_1461e0900;

// Releases the reference held on a previously installed block.
extern "C" void FUN_141d0d920(void* allocator, void* block);
// Installs a block described by a count and a payload pointer; returns the block.
extern "C" void* FUN_141d0d8c0(void* allocator, uint32_t count, void* payload);

struct Target {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    void* block;
    uint32_t count;
};

struct Source {
    uint64_t unk00;
    void* payload;
    uint64_t unk10;
    uint32_t count;
};

void FUN_141cd5260(Target* target, Source* source) {
    if (target->block) {
        FUN_141d0d920(&DAT_1461e0900, target->block);
        target->block = 0;
        target->count = 0;
    }
    target->block = FUN_141d0d8c0(&DAT_1461e0900, source->count, source->payload);
    target->count = source->count;
}
}   // namespace f4m_141cd5260

// @f4 0x141cd52d0
namespace f4m_141cd52d0 {
struct Object;

struct Object
{
	char pad00[0x178];
	unsigned __int64 u178;
	unsigned int u180;
};

extern char DAT_1461e0900[];
void FUN_141d0d920(void*, unsigned __int64);
unsigned __int64 FUN_141d0d910(void*, unsigned __int64);

void FUN_141cd52d0(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 v0 = apThis->u178;
	if (v0)
	{
	FUN_141d0d920(DAT_1461e0900, v0);
	apThis->u178 = 0;
	apThis->u180 = 0;
	}
	apThis->u178 = auiArg2;
	unsigned __int64 r1 = FUN_141d0d910(DAT_1461e0900, auiArg2);
	unsigned __int64 v1 = r1;
	apThis->u180 = (unsigned int)auiArg1;
}
}   // namespace f4m_141cd52d0

// @f4 0x141cd5340
namespace f4m_141cd5340 {
extern uint8_t DAT_142e314e8[];
void FUN_141bb6640();

uint64_t * FUN_141cd5340(uint64_t *argument1)

{
  FUN_141bb6640();
  *argument1 = (uint64_t)DAT_142e314e8;
  argument1[0x2e] = 0;
  argument1[0x2f] = 0;
  *(uint32_t *)(argument1 + 0x30) = 0;
  *(uint8_t *)(argument1 + 0x2b) = 8;
  return argument1;
}
}   // namespace f4m_141cd5340

// @f4 0x141cd5440
namespace f4m_141cd5440 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cd4e50();

void FUN_141cd5440(void)
{
    FUN_141cd4e50();
    return;
}
}   // namespace f4m_141cd5440

// @f4 0x141cd54e0
namespace f4m_141cd54e0 {
struct SubMap_141cd54e0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_141cd54e0* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_141cd54e0* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_141cd5450(SubMap_141cd54e0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_141cd54e0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_141cd54e0 {
    void* lock;
    AutoWriteLock_141cd54e0(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_141cd54e0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_141cd54e0 {
    uint32_t prev;
    AutoTag_141cd54e0(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_141cd54e0() {
        DAT_146a8c9c0 = prev;
    }
};

struct Handler_141cd54e0 {
    uint64_t unk00[4];
    SubMap_141cd54e0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_141cd54e0::Dispatch(void* a2, void* a3) {
    AutoTag_141cd54e0 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_141cd54e0(), sizeof(SubMap_141cd54e0), 0, false);
        SubMap_141cd54e0* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_141cd54e0 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_141cd54e0(), created, false);
        }
    }
    FUN_141cd5450(subMap, a2, a3);
}
}   // namespace f4m_141cd54e0

// @f4 0x141cd5620
namespace f4m_141cd5620 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    volatile long refCount;
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    NiPointer(T* pointer) : object(pointer)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    T* object;
};

struct BSFixedString;
class NiExtraData;
void FUN_141b96610(NiExtraData* data, const BSFixedString* name);

// The name segment data is stored under.
extern const BSFixedString DAT_14609be70;

// Named data attached to a scene object.  src: Gamebryo naming
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiExtraData {
public:
    NiExtraData(const BSFixedString& name) { FUN_141b96610(this, &name); }
    virtual ~NiExtraData();

    uint64_t unk08;
    uint64_t unk10;
};

// Extra data that keeps a mesh's segment data alive.  src: RTTI
class BSSegmentDataStorage : public NiExtraData {
public:
    BSSegmentDataStorage(NiRefObject* data);
    virtual ~BSSegmentDataStorage();

    NiPointer<NiRefObject> segmentData;
};

// Takes a reference on the segment data and stores it under the fixed name.
BSSegmentDataStorage::BSSegmentDataStorage(NiRefObject* data) : NiExtraData(DAT_14609be70), segmentData(data)
{
}
}   // namespace f4m_141cd5620

// @f4 0x141cd5670
namespace f4m_141cd5670 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142e31708[];
void FUN_141b96670(Object* apThis);

void FUN_141cd5670(Object* apThis)
{
	apThis->pVtable = DAT_142e31708;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	FUN_141b96670(apThis);
}
}   // namespace f4m_141cd5670

// @f4 0x141cd56b0
namespace f4m_141cd56b0 {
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
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142e31708[];
void FUN_141b96670(Object* apThis);

Object* FUN_141cd56b0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142e31708;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	FUN_141b96670(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141cd56b0

// @f4 0x141cd5730
namespace f4m_141cd5730 {
struct FUN_141cd5730_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct FUN_141cd5730_Object {
    void** vtable;
    uint8_t base[0x168];
    FUN_141cd5730_RefObject* shared;
    void* segments;
    uint32_t segmentCount;
};

void FUN_141d0d920(void* pool, void* segments);
void FUN_141bb6680(FUN_141cd5730_Object* object);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, bool aligned);

extern void* DAT_142e314e8[];
extern char DAT_1461e0900;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor of the sub-index shape: frees its segment data and shared reference, then the base shape.
FUN_141cd5730_Object* FUN_141cd5730(FUN_141cd5730_Object* object, uint32_t flags)
{
    object->vtable = DAT_142e314e8;
    if (object->segments) {
        FUN_141d0d920(&DAT_1461e0900, object->segments);
        object->segments = 0;
        object->segmentCount = 0;
    }
    FUN_141cd5730_RefObject* shared = object->shared;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->Destroy();
    }
    FUN_141bb6680(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141cd5730

// @f4 0x141cd57e0
namespace f4m_141cd57e0 {
// src: PC_PDB_2019 0x141cd57e0 (BSMain/BSSubIndexTriShape.cpp)

template <class T>
inline T NiMin(T a, T b)
{
    return a < b ? a : b;
}

// src: PC_PDB_2019 (BSGeometrySegmentData, reduced)
class BSGeometrySegmentData
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;       // 00
        unsigned int uiNumPrimitives;    // 04
        unsigned int uiParentArrayIndex; // 08
        unsigned int uiNumSubSegments;   // 0c
        unsigned int uiFirstSubSegment;  // 10
    };

    bool ClampTotalNumPrimitives(unsigned int auiTriShapePrimitives);

    char pad00[0x18];
    Segment* pSegments;                  // 18
    void* pSegmentDrawData;              // 20
    unsigned int uiNumDraws;             // 28
    unsigned int uiNumSegments;          // 2c
    unsigned int uiTotalNumSegments;     // 30
    unsigned int uiTotalNumPrimitives;   // 34
};

bool BSGeometrySegmentData::ClampTotalNumPrimitives(unsigned int auiTriShapePrimitives)
{
    bool bClamped = false;
    if (uiTotalNumPrimitives > auiTriShapePrimitives)
    {
        bClamped = true;
        uiTotalNumPrimitives = NiMin(uiTotalNumPrimitives, auiTriShapePrimitives);
    }
    for (unsigned int i = 0; i < uiTotalNumSegments; ++i)
    {
        Segment& kSegment = pSegments[i];
        unsigned int uiEnd = kSegment.uiStartIndex + kSegment.uiNumPrimitives * 3;
        unsigned int uiMaxIndex = auiTriShapePrimitives * 3;
        if (uiEnd > uiMaxIndex)
        {
            bClamped = true;
            kSegment.uiNumPrimitives -= (uiEnd - uiMaxIndex) / 3;
        }
    }
    return bClamped;
}
}   // namespace f4m_141cd57e0

// @f4 0x141cd5860
namespace f4m_141cd5860 {
struct Obj {
    char m_pad_0x0[0x178];
    void* m_value;
};

void* FUN_141cd5860(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd5860

// @f4 0x141cd5870
namespace f4m_141cd5870 {
struct NiRTTI;
extern const NiRTTI DAT_14609be60;

class BSSegmentDataStorage {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSegmentDataStorage::GetRTTI() const
{
    return &DAT_14609be60;
}
}   // namespace f4m_141cd5870

// @f4 0x141cd5880
namespace f4m_141cd5880 {
struct NiRTTI;
extern const NiRTTI DAT_14609a010;

class BSSubIndexTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSubIndexTriShape::GetRTTI() const
{
    return &DAT_14609a010;
}
}   // namespace f4m_141cd5880

// @f4 0x141cd5890
namespace f4m_141cd5890 {
struct Obj {
    char m_pad_0x0[0x170];
    void* m_value;
};

void* FUN_141cd5890(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd5890

// @f4 0x141cd58a0
namespace f4m_141cd58a0 {
class BSSubIndexTriShape;

BSSubIndexTriShape* FUN_141cd58a0(BSSubIndexTriShape* self)
{
    return self;
}
}   // namespace f4m_141cd58a0

// @f4 0x141cd58b0
namespace f4m_141cd58b0 {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* FUN_141cd58b0(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace f4m_141cd58b0

// @f4 0x141cd58c0
namespace f4m_141cd58c0 {
struct RefCountedObject
{
    void* vtable;
    volatile long refCount;
    uint32_t unk0C;
    
    void* unk168;
    void* next; 
};

extern "C" void FUN_140fce860_VirtualMethod(RefCountedObject* self);

extern "C" void FUN_141cd58c0(RefCountedObject* self, RefCountedObject* target)
{
    RefCountedObject* rax = self;
    RefCountedObject* current = *(RefCountedObject**)((uint8_t*)self + 0x170);

    if (current != target)
    {
        if (target != nullptr)
        {
            _InterlockedIncrement(&target->refCount);
        }

        *(RefCountedObject**)((uint8_t*)rax + 0x170) = target;

        if (current != nullptr)
        {
            if (_InterlockedDecrement(&current->refCount) == 0)
            {
                void** vtable_ptr = (void**)current->vtable;
                void* destructor_ptr = vtable_ptr[1];
                ((void (*)(RefCountedObject*))destructor_ptr)(current);
            }
        }
    }
}
}   // namespace f4m_141cd58c0

// @f4 0x141cd5900
namespace f4m_141cd5900 {
extern char DAT_14609be70;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cd5900() const;
};

const void* BGSProcedureRangeExecState::FUN_141cd5900() const
{
    return &DAT_14609be70;
}
}   // namespace f4m_141cd5900

// @f4 0x141cd5910
namespace f4m_141cd5910 {
struct PointerPair141cd5910 {
    PointerPair141cd5910(void* a_first, void* a_second);
    void* first;
    void* second;
};

// src: reasoned name (two-pointer pair constructor)
PointerPair141cd5910::PointerPair141cd5910(void* a_first, void* a_second) : first(a_first), second(a_second)
{
}
}   // namespace f4m_141cd5910

// @f4 0x141cd5930
namespace f4m_141cd5930 {
extern "C" void FUN_141b45660();

extern "C" bool FUN_141cd5930(void** self, void** node)
{
    void* a = *self;
    void* fn = reinterpret_cast<void*>(&FUN_141b45660);
    void* r8 = (*reinterpret_cast<void**>(a) == nullptr) ? nullptr : fn;
    void* r9 = (*node == nullptr) ? nullptr : fn;
    if (r9 == r8) {
        void** slot = reinterpret_cast<void**>(self[1]);
        *slot = node;
    }
    void** slot2 = reinterpret_cast<void**>(self[1]);
    return *slot2 == nullptr;
}
}   // namespace f4m_141cd5930

// @f4 0x141cd5ac0
namespace f4m_141cd5ac0 {
struct Object_141cd5ac0;
struct Object2_141cd5ac0;

struct Object_141cd5ac0
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    unsigned char m140; // +0x140
};

struct Object2_141cd5ac0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142e31888[];
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object2_141cd5ac0*);
void* FUN_141b11250(Object2_141cd5ac0*);
void FUN_141b989c0(Object_141cd5ac0*);
void* FUN_141cd6c20(void*, unsigned char);

void FUN_141cd5ac0(Object_141cd5ac0* apArg1)
{
    apArg1->m0 = DAT_142e31888;
    FUN_141cd6c20(&apArg1->m140, 1);
    Object2_141cd5ac0* sub = (Object2_141cd5ac0*)&apArg1->m140;
    if (sub->m0 != 0)
    {
        FUN_141b111f0(sub);
        sub->m10 = 0;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_141b989c0(apArg1);
}
}   // namespace f4m_141cd5ac0

// @f4 0x141cd5b30
namespace f4m_141cd5b30 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    virtual void* vf2();
    int m8;
    uint8_t padc[0x164];
    int m170;
};

struct Array
{
    uint8_t pad0[0x10];
    unsigned short m10;
    uint8_t pad12[0x4];
    unsigned short m16;
    void SetSize(unsigned int);
    void SetAt(unsigned int, void* const&);
    void SetAtAndGrow(unsigned int idx, void* const& val)
    {
        if (idx >= m10)
        {
            SetSize(m16 + idx);
        }
        SetAt(idx, val);
    }
};

struct Object2
{
    uint8_t pad0[0x120];
    Array arr;
};

extern unsigned char DAT_14609a038[];
extern unsigned char DAT_14609be78[];
void FUN_1403de4c0(void*, unsigned int);
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);
void FUN_141b9a460(void*, unsigned int, void*);
void FUN_141ba46d0(void*, void*);

static inline void SetAtAndGrow2(Array* arr, unsigned int idx, void* const& val)
{
    if (idx >= arr->m10)
    {
        FUN_1403de4c0(arr, arr->m16 + idx);
    }
    FUN_141b9a460(arr, idx, (void*)&val);
}

void FUN_141cd5b30(Object2* apArg1, Object* apArg2)
{
    FUN_141b109b0(DAT_14609a038);
    if (apArg2 != 0)
    {
        if (apArg2->vf2() == DAT_14609be78)
        {
            unsigned int idx = apArg2->m170;
            if (idx != (unsigned int)-1)
            {
                FUN_141ba46d0(apArg2, apArg1);
                void* tmp = apArg2;
                _InterlockedIncrement((long*)&apArg2->m8);
                SetAtAndGrow2(&apArg1->arr, idx, tmp);
                if (_InterlockedDecrement((long*)&apArg2->m8) == 0)
                {
                    apArg2->vf1();
                }
            }
        }
    }
    FUN_141b10c00(DAT_14609a038);
}
}   // namespace f4m_141cd5b30

// @f4 0x141cd5c00
namespace f4m_141cd5c00 {
typedef uint64_t (*MemberCallback141cd5c00_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd5c00_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141cd5c00(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141cd5c00_15*>(value41 + 0x1e0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141cd5c00_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141cd5c00

// @f4 0x141cd5c40
namespace f4m_141cd5c40 {
class NiAVObject;
class NiNode;
class BSParticleSystemManager;
class BSReadWriteLock;

extern BSReadWriteLock DAT_14609a038;

void FUN_141b109b0(BSReadWriteLock* lock);
void FUN_141b10c00(BSReadWriteLock* lock);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* object;
};

class NiAVObject : public NiRefObject
{
public:
    uint8_t pad08[0x118];
};

class NiNode : public NiAVObject
{
public:
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result);
};

class BSParticleSystemManager : public NiNode
{
public:
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
};

// src: PC_PDB_2019 0x141cd5c40
void BSParticleSystemManager::DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject)
{
    FUN_141b109b0(&DAT_14609a038);

    NiPointer<NiAVObject> spChild;
    spChild.object = 0;
    NiNode::DetachChild(pkChild, spChild);

    NiAVObject* oldObject = aspAVObject.object;
    NiAVObject* newObject = spChild.object;
    if (oldObject != newObject)
    {
        NiAVObject* retained = newObject;
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        aspAVObject.object = retained;
        if (oldObject)
        {
            long count0 = _InterlockedDecrement(&oldObject->refCount);
            if (count0 == 0)
                oldObject->DeleteThis();
        }
    }

    NiAVObject* local = spChild.object;
    if (local)
    {
        if (_InterlockedDecrement(&local->refCount) == 0)
            local->DeleteThis();
    }

    FUN_141b10c00(&DAT_14609a038);
}
}   // namespace f4m_141cd5c40

// @f4 0x141cd5cf0
namespace f4m_141cd5cf0 {
typedef uint64_t (*MemberCallback141cd5cf0_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd5cf0_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141cd5cf0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141cd5cf0_15*>(value41 + 0x1f0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141cd5cf0_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141cd5cf0

// @f4 0x141cd5d30
namespace f4m_141cd5d30 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct NodeHolder {
    NiAVObject* m_pObject;
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

extern BSReadWriteLock DAT_14609a038;     // ParticleSystemManagerLock

struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class BSParticleSystemManager {
public:
    virtual ~BSParticleSystemManager();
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
    virtual void Unk14();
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
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void DetachChild(NiAVObject* apChild, NodeHolder& aspChild);
    virtual void Unk61();
    virtual void DetachChildAt(unsigned int auiIndex, NiPointer<NiAVObject>&);

    uint8_t unk08[0x118];
    const void* const* childrenVtable;      // 0x120
    NiAVObject** m_pBase;                   // 0x128
    uint16_t m_usMaxSize;                   // 0x130
    uint16_t m_usSize;                      // 0x132

};

// src: PC_PDB_2019 0x141cd5d30
void BSParticleSystemManager::DetachChildAt(unsigned int auiIndex, NiPointer<NiAVObject>&)
{
    NiAVObject* child;
    {
        BSAutoReadLock lock(&DAT_14609a038);
        child = 0;
        if (auiIndex < m_usMaxSize)
            child = m_pBase[auiIndex];
    }
    if (child) {
        NodeHolder spChild;
        spChild.m_pObject = 0;
        DetachChild(child, spChild);
        NiAVObject* object = spChild.m_pObject;
        if (object)
            object->DecRefCount();
    }
}
}   // namespace f4m_141cd5d30

// @f4 0x141cd5dd0
namespace f4m_141cd5dd0 {
typedef uint64_t (*MemberCallback141cd5dd0_15)(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd5dd0_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141cd5dd0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141cd5dd0_15*>(value41 + 0x200))(arg1, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141cd5dd0_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141cd5dd0

// @f4 0x141cd5e10
namespace f4m_141cd5e10 {
class Counted_141cd5e10 {
public:
    virtual void Slot00();
    virtual void Release();
    volatile long refCount;  // 08
};

// src: reasoned; clears the pointer the fourth argument holds and drops its reference. Name unknown.
void FUN_141cd5e10(void* unused0, void* unused1, void* unused2, Counted_141cd5e10** pointer)
{
    Counted_141cd5e10* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->Release();
        }
    }
}
}   // namespace f4m_141cd5e10

// @f4 0x141cd5e40
namespace f4m_141cd5e40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long) throw();

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
  void LockForRead() throw();
  void UnlockRead() throw();
};
struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() { lock->UnlockWrite(); }
};
struct BSAutoReadLock {
  BSReadWriteLock *lock;
  explicit BSAutoReadLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForRead(); }
  ~BSAutoReadLock() throw() { lock->UnlockRead(); }
};

struct BSNonReentrantSpinLock {
  long value;
  void Lock() throw() {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    _mm_mfence();
  }
  void Unlock() throw() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
struct BSAutoSpinLock {
  BSNonReentrantSpinLock *lock;
  explicit BSAutoSpinLock(BSNonReentrantSpinLock &arLock) throw() : lock(&arLock) { lock->Lock(); }
  ~BSAutoSpinLock() throw() {
    if (lock)
      lock->Unlock();
  }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

extern BSReadWriteLock DAT_14609a038;
extern BSNonReentrantSpinLock DAT_14609a040;

class NiAVObject {
public:
  virtual ~NiAVObject();
  long refCount;
};

template <class T> struct NiPointer {
  T *ptr;
  NiPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
};

template <class T> class NiTObjectArray {
public:
  virtual ~NiTObjectArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  NiAVObject *GetAt(unsigned i) const throw() {
    NiAVObject *pObject = 0;
    if (i < m_usMaxSize)
      pObject = m_pBase[i].ptr;
    return pObject;
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(this->data)[i]; }
  template <class U> __forceinline void Add(const U &item) throw() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != -1)
      new (&(*this)[index]) T(item);
  }
};

class BSMasterParticleSystem {
public:
  void AddEmitterObj(NiAVObject *apEmitterObj) throw();
};

class NiNode {
public:
  virtual ~NiNode();
  char avData[0x120 - 8];
  NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
  char nodeData[0x140 - 0x138];
};

class BSParticleSystemManager : public NiNode {
public:
  struct QueuedMPS {
    BSTArray<NiPointer<NiAVObject> > EmitterA;
    char pad[0x2c - 0x18];
    unsigned uiIndex;
  };
  BSTArray<QueuedMPS *> AddQueue;
  char pad[352 - 0x158];

  void AddEmitter(unsigned auiMasterParticleSystemIndex, NiAVObject *apEmitter);
};

// src: PC_PDB_2019 0x141cd5e40
void BSParticleSystemManager::AddEmitter(unsigned auiMasterParticleSystemIndex, NiAVObject *apEmitter) {
  BSAutoWriteLock writeLock(DAT_14609a038);
  BSAutoSpinLock spinLock(DAT_14609a040);
  MemoryContextScope context(0x5c);
  BSMasterParticleSystem *pMPS;
  {
    BSAutoReadLock readLock(DAT_14609a038);
    pMPS = reinterpret_cast<BSMasterParticleSystem *>(m_kChildren.GetAt(auiMasterParticleSystemIndex));
  }
  if (pMPS) {
    pMPS->AddEmitterObj(apEmitter);
  } else {
    for (unsigned i = 0; i < AddQueue.size; ++i) {
      if (AddQueue[i]->uiIndex == auiMasterParticleSystemIndex) {
        AddQueue[i]->EmitterA.Add(apEmitter);
        break;
      }
    }
  }
}
}   // namespace f4m_141cd5e40

// @f4 0x141cd5ff0
namespace f4m_141cd5ff0 {
void FUN_141cfa520(void* entry);

struct EntryTable_141cd5ff0
{
    void** unk000;
    uint8_t unk008[0x120];
    void** entries;
    uint8_t unk130[0x2];
    uint16_t count;
};

void FUN_141cd5ff0(EntryTable_141cd5ff0* table)
{
    uint16_t count = table->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        void* entry = table->entries[i];
        if (entry != 0)
            FUN_141cfa520(entry);
    }
}
}   // namespace f4m_141cd5ff0
