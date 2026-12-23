// src/f4staging/f4blk_142500000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1425020a0
namespace f4m_1425020a0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementPathManagerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* FUN_1424fef00(void* memory);  // MovementPathManagerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementPathManagerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
    if (memory) {
        return FUN_1424fef00(memory);
    }
    return 0;
}
}   // namespace f4m_1425020a0

// @f4 0x1425020f0
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace f4m_1425020f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void FUN_1425020f0(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace f4m_1425020f0
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x142502110
namespace f4m_142502110 {
// Does nothing (an empty override or callback).
void FUN_142502110()
{
}
}   // namespace f4m_142502110

// @f4 0x142502120
namespace f4m_142502120 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

struct PathLocation;
extern void FUN_1424891c0(PathLocation* location);

struct PathLocation {
    float position[3];
    unsigned char locationData[36];
    ~PathLocation() { FUN_1424891c0(this); }
};

struct MovementPathManagerAgentReturnData {
    unsigned char agentData[8];
    PathLocation location;
    unsigned char resultData[8];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x142502120
void BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    MovementPathManagerAgentReturnData* first = static_cast<MovementPathManagerAgentReturnData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~MovementPathManagerAgentReturnData();
}
}   // namespace f4m_142502120

// @f4 0x142502160
namespace f4m_142502160 {
extern int DAT_145ac67f8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142502160()
{
    if (DAT_145ac67f8 == 0)
    {
        FUN_141b10470(&DAT_145ac67f8, "MovementMessageNewPath", 0, 0);
    }
    return DAT_145ac67f8;
}
}   // namespace f4m_142502160

// @f4 0x1425021a0
namespace f4m_1425021a0 {
extern int DAT_145ac67fc;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1425021a0()
{
    if (DAT_145ac67fc == 0)
    {
        FUN_141b10470(&DAT_145ac67fc, "MovementMessageNewPathImmediate", 0, 0);
    }
    return DAT_145ac67fc;
}
}   // namespace f4m_1425021a0

// @f4 0x1425021e0
namespace f4m_1425021e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1425021e0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1425021e0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 64);
}
}   // namespace f4m_1425021e0

// @f4 0x142502220
namespace f4m_142502220 {
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

class ScrapArray_142502220 : public BSScrapArrayAllocator
{
public:
    bool FUN_142502220(uint32_t minCount, uint32_t count);
    void FUN_142502030(uint32_t first, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool ScrapArray_142502220::FUN_142502220(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t n = minCount > count ? minCount : count;
    bool ok = FUN_141b10d50(&base, functor, n, 0x40);
    if (ok && count != 0) {
        FUN_142502030(0, count);
        base.size = count;
    }
    return ok;
}
}   // namespace f4m_142502220

// @f4 0x1425022b0
namespace f4m_1425022b0 {
struct IMovementPathManagerAgent;  // IMovementPathManagerAgent

// BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator>
struct IMovementPathManagerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementPathManagerAgentPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IMovementPathManagerAgent*));
}
}   // namespace f4m_1425022b0

// @f4 0x142502320
namespace f4m_142502320 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_14659485c;
extern uint32_t DAT_146594868;
extern StaticObject DAT_146594860;
extern char DAT_143030168;
extern void DAT_142c02780();

void FUN_142936bcc(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* FUN_142502320()
{
    int state = BeginInit(&DAT_14659485c);
    if ((DAT_146594868 & 1) == 0) {
        DAT_146594868 |= 1;
        DAT_146594860.vtable = &DAT_143030168;
        FUN_142936bcc(DAT_142c02780);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_14659485c = 2;
    }
    return &DAT_146594860;
}
}   // namespace f4m_142502320

// @f4 0x1425024e0
namespace f4m_1425024e0 {
void FUN_1425024e0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1425024e0

// @f4 0x142502540
namespace f4m_142502540 {
struct Object;
struct Object2;
struct Object3;

struct Object3
{
    void* volatile m0;
};

struct Object
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    void* m20;
    void* m28;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    int m44;
    __int64 m48;
    void* m50;
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    unsigned char m68;
    uint8_t pad69[0x7];
    int m70;

    void* FUN_142502540();
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    float m10;
    float m14;
    float m18;
    int m1c;
    int m20;
    int m24;
    int m28;
};

extern float DAT_1438487e0;
extern float DAT_1438487e4;
extern float DAT_1438487e8;
extern float DAT_1438a5d98;
extern float DAT_1438a5d9c;
extern float DAT_1438a5da0;
extern int DAT_1438cce00;
extern unsigned char DAT_142c4ad08[];
extern unsigned char DAT_1430302b8[];
extern unsigned char DAT_143030330[];
extern unsigned char DAT_143030358[];
extern unsigned char DAT_143030378[];
extern unsigned char DAT_1438cc980[];
Object2* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
Object3* FUN_141b10910(void*);
void* FUN_14253ccd0(void*);

void* Object::FUN_142502540()
{
    Object* apArg1 = this;
    FUN_14253ccd0(apArg1);
    apArg1->m0 = DAT_1430302b8;
    apArg1->m18 = DAT_143030330;
    apArg1->m20 = DAT_143030358;
    apArg1->m28 = DAT_143030378;
    (&apArg1->m30)[0] = 0;
    apArg1->m34 = DAT_1438487e0;
    apArg1->m38 = DAT_1438487e4;
    (&apArg1->m3c)[0] = DAT_1438487e8;
    apArg1->m40 = 0;
    apArg1->m44 = 0x7f7fffff;
    apArg1->m48 = 0x7f7fffff;
    apArg1->m50 = 0;
    apArg1->m58 = 1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result3 = (Object2*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x30, 0, 0));
    Object2* value4;
    if (result3 != 0)
    {
        result3->m8 = 0;
        result3->m0 = DAT_142c4ad08;
        result3->m10 = DAT_1438a5d98;
        result3->m14 = DAT_1438a5d9c;
        (&result3->m18)[0] = DAT_1438a5da0;
        result3->m1c = 0;
        result3->m20 = 0x3f800000;
        result3->m24 = 0x3f800000;
        result3->m28 = 0x3f800000;
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    apArg1->m60 = value4;
    if (value4 != 0)
    {
        _InterlockedIncrement((long*)&value4->m8);
    }
    (void)*FUN_141b10910(&apArg1->m68);
    apArg1->m70 = 0;
    return apArg1;
}
}   // namespace f4m_142502540

// @f4 0x142502680
namespace f4m_142502680 {
extern "C" void FUN_1424ef0d0(void* self);
extern "C" void FUN_14253cd10(void* self);
extern "C" void* DAT_146594888;
extern "C" void* DAT_146594890;
extern "C" void* DAT_1430302b8;
extern "C" void* DAT_143030330;
extern "C" void* DAT_143030358;
extern "C" void* DAT_143030378;
extern "C" void* DAT_142d485b0;
extern "C" void* DAT_143030290;

struct Cls_142502680 {
    void* vtbl00;
    uint8_t unk08[0x10];
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    uint8_t unk30[0x20];
    void* unk50;
    uint8_t unk58[8];
    void* unk60;
};

struct RefCounted_142502680 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_142502680(Cls_142502680* self)
{
    self->vtbl00 = &DAT_1430302b8;
    self->vtbl18 = &DAT_143030330;
    self->vtbl20 = &DAT_143030358;
    self->vtbl28 = &DAT_143030378;

    void* p50 = self->unk50;
    if (p50 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p50);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[4])(p50, &DAT_146594888);
        void* p50b = self->unk50;
        void** vtbl2 = *reinterpret_cast<void***>(p50b);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[4])(p50b, &DAT_146594890);
        self->unk50 = nullptr;
    }

    void* p60 = self->unk60;
    if (p60 != nullptr) {
        RefCounted_142502680* rc = reinterpret_cast<RefCounted_142502680*>(p60);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p60);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p60, 1);
        }
    }

    self->vtbl28 = &DAT_142d485b0;
    FUN_1424ef0d0(&self->vtbl28);
    self->vtbl20 = &DAT_143030290;
    FUN_1424ef0d0(&self->vtbl20);
    FUN_14253cd10(self);
}
}   // namespace f4m_142502680

// @f4 0x142502750
namespace f4m_142502750 {
class MovementAgentActorState;

extern const void* DAT_146594888;  // an interface id
extern const void* DAT_146594890;  // an interface id

struct Registry_142502750 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentActorState's vtable); the function's name is not known. Keeps the registry at
// +0x50 and asks it for its two interfaces, stored at +0x20 and +0x28.
void FUN_142502750(MovementAgentActorState* object, Registry_142502750* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_142502750**>(bytes + 0x50) = registry;
    registry->Find(&DAT_146594888, bytes + 0x20);
    (*reinterpret_cast<Registry_142502750**>(bytes + 0x50))->Find(&DAT_146594890, bytes + 0x28);
}
}   // namespace f4m_142502750

// @f4 0x1425027a0
namespace f4m_1425027a0 {
class MovementAgentActorState;

extern const void* DAT_146594888;  // an interface id
extern const void* DAT_146594890;  // an interface id

struct Registry_1425027a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentActorState's vtable); the function's name is not known. Withdraws its two
// interfaces from the registry kept at +0x50 and forgets the registry.
void FUN_1425027a0(MovementAgentActorState* object)
{
    Registry_1425027a0*& registry = *reinterpret_cast<Registry_1425027a0**>(reinterpret_cast<char*>(object) + 0x50);
    if (registry) {
        registry->Remove(&DAT_146594888);
        registry->Remove(&DAT_146594890);
        registry = 0;
    }
}
}   // namespace f4m_1425027a0

// @f4 0x1425027f0
namespace f4m_1425027f0 {
class MovementAgentActorState;

struct Source_1425027f0 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementAgentActorState's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x4C.
void FUN_1425027f0(MovementAgentActorState* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x4C) = (*reinterpret_cast<Source_1425027f0**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1425027f0

// @f4 0x142502820
namespace f4m_142502820 {
struct Object
{
    uint8_t unknown000[0x58];
    uint32_t unknown058;
    uint8_t unknown05c[0x14];
    uint32_t unknown070;
};

struct Source
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t* value);
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050(uint8_t* flag);
};

void FUN_142502820(Object* object, Source* source)
{
    uint32_t value;
    source->unknown020(&value);
    object->unknown070 = value;
    uint8_t flag = 1;
    source->unknown050(&flag);
    object->unknown058 = flag ? 1 : 2;
}
}   // namespace f4m_142502820

// @f4 0x142502880
namespace f4m_142502880 {
struct FixedString;

extern FixedString DAT_1465948a0;
extern uint32_t DAT_1465948a8;
void DAT_142c02810();

void FUN_141b41d40(FixedString* text, const char* value);
int FUN_142936bcc(void (*callback)());

FixedString* FUN_142502880()
{
    FixedString* label = &DAT_1465948a0;
    if (!(DAT_1465948a8 & 1))
    {
        DAT_1465948a8 |= 1;
        FUN_141b41d40(label, "Actor State");
        FUN_142936bcc(DAT_142c02810);
    }
    return label;
}
}   // namespace f4m_142502880

// @f4 0x1425028e0
namespace f4m_1425028e0 {
extern int DAT_1465948a8;
extern unsigned char DAT_1465948a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c02810();

void* FUN_1425028e0()
{
    if ((DAT_1465948a8 & 1) == 0)
    {
        DAT_1465948a8 = DAT_1465948a8 | 1;
        FUN_141b41d40(DAT_1465948a0, "Actor State");
        FUN_142936bcc(FUN_142c02810);
    }
    return DAT_1465948a0;
}
}   // namespace f4m_1425028e0

// @f4 0x142502940
namespace f4m_142502940 {
// Reports the object's type tag.
char FUN_142502940()
{
    return 0x0A;
}
}   // namespace f4m_142502940

// @f4 0x142502950
namespace f4m_142502950 {
// Returns a small constant tag.
unsigned char FUN_142502950()
{
    return 0x0A;
}
}   // namespace f4m_142502950

// @f4 0x142502b60
namespace f4m_142502b60 {
class MovementAgentActorState;

void FUN_142502b60(MovementAgentActorState*)
{
}
}   // namespace f4m_142502b60

// @f4 0x142502b70
namespace f4m_142502b70 {
extern const float DAT_142c48d60;  // a float constant
extern const float DAT_1438a5da0;  // a float setting

struct Self_142502b70 {
    virtual void Unused0();
    virtual void Update(void* context, float first, float second);
};

// src: RTTI (slot 2 of MovementAgentActorState's vtable); the function's name is not known. Calls the object's second
// virtual function with the context it is given, DAT_1438a5da0 and DAT_142c48d60.
void FUN_142502b70(Self_142502b70* object, void* context)
{
    object->Update(context, DAT_1438a5da0, DAT_142c48d60);
}
}   // namespace f4m_142502b70

// @f4 0x142502c60
namespace f4m_142502c60 {
class MovementAgentActorState;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 1 of MovementAgentActorState's vtable); the function's name is not known. Takes and drops the read
// lock at +0x40 and returns the interface at +0x8.
char* FUN_142502c60(MovementAgentActorState* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    {
        BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x40));
    }
    return bytes + 8;
}
}   // namespace f4m_142502c60

// @f4 0x142502e00
namespace f4m_142502e00 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, slot 4 a 32-bit value)
class MovementSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
};

// src: reasoned layout from this function: the actor's movement data (a point at +0x10, a speed at +0x28)
struct MovementActorData {
    uint8_t unk00[0x10];
    float x;       // 10
    float y;       // 14
    float z;       // 18
    uint8_t unk1C[0xc];
    float speed;   // 28
};

// src: RTTI (.?AVMovementAgentActorState@@, a MovementAgent); fields from this function
struct MovementAgentActorStateView {
    uint8_t unk00[0x30];
    uint8_t unk30[0x28];       // 30
    uint32_t unk58;            // 58
    uint8_t unk5C[4];
    MovementActorData* data;   // 60
    uint8_t unk68[8];
    uint32_t unk70;            // 70
};

void FUN_1425345b0(void* value, MovementSaveStream* stream);   // saves the member at +0x30

// src: RTTI (slot 11 of MovementAgentActorState's vtable); the function's name is not known. Saves the member at
// +0x30, the data's point and speed, then the values at +0x58 and +0x70.
void FUN_142502e00(MovementAgentActorStateView* state, MovementSaveStream* stream)
{
    FUN_1425345b0(state->unk30, stream);
    MovementActorData* data = state->data;
    stream->WriteFloat(data->x);
    stream->WriteFloat(data->y);
    stream->WriteFloat(data->z);
    stream->WriteFloat(state->data->speed);
    stream->WriteUInt32(state->unk58);
    stream->WriteUInt32(state->unk70);
}
}   // namespace f4m_142502e00
