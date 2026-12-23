// src/f4staging/f4blk_142560000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142562030
namespace f4m_142562030 {
uint16_t FUN_1424f9e70(float value);

// Stores FUN_1424f9e70's 16-bit encoding of the value into entry `index` of the object's 16-bit table.
void FUN_142562030(uint16_t* table, uint32_t index, float value)
{
    table[index] = FUN_1424f9e70(value);
}
}   // namespace f4m_142562030

// @f4 0x1425620a0
namespace f4m_1425620a0 {
void FUN_14248b260(void* object, void* target);

struct Target_1425620a0 {
    virtual void Unused0();
    virtual void Apply(float value);
};

// Runs FUN_14248b260 for the object and the target, then hands the object's float at +0x30 to the target's second
// virtual function.
void FUN_1425620a0(char* object, Target_1425620a0* target)
{
    FUN_14248b260(object, target);
    target->Apply(*reinterpret_cast<float*>(object + 0x30));
}
}   // namespace f4m_1425620a0

// @f4 0x1425620e0
namespace f4m_1425620e0 {
void FUN_14248b130(void* object, void* target);

struct Target_1425620e0 {
    virtual void Unused0();
    virtual void Apply(void* member);
};

// Runs FUN_14248b130 for the object and the target, then hands the object's member at +0x30 to the target's second
// virtual function.
void FUN_1425620e0(char* object, Target_1425620e0* target)
{
    FUN_14248b130(object, target);
    target->Apply(object + 0x30);
}
}   // namespace f4m_1425620e0

// @f4 0x142562110
namespace f4m_142562110 {
class SaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void WriteBool(bool value);
    virtual void v09();
    virtual void v0a();
    virtual void EndBlock(uint32_t flags);
};

class Saveable {
public:
    virtual void v00();
    virtual uint32_t GetType();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void Save(SaveStream* stream);
};

struct PointRecord {
    void FUN_142562110(SaveStream* stream);

    float x;
    float y;
    float z;
    uint32_t unk0c;
    Saveable* attachment;
    uint32_t flags;
    bool active;
};

// Writes the record to the stream.
void PointRecord::FUN_142562110(SaveStream* stream) {
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
    stream->WriteUInt32(flags);
    stream->WriteBool(active);
    if (attachment) {
        uint32_t type = attachment->GetType();
        stream->WriteUInt32(type);
        attachment->Save(stream);
    } else {
        stream->WriteUInt32(0);
    }
    stream->EndBlock(0);
}
}   // namespace f4m_142562110

// @f4 0x1425621c0
namespace f4m_1425621c0 {
class DispatchInterface1425621c0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425621c0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425621c0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425621c0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425621c0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_14254d320(uint64_t, uint64_t);
class DispatchInterface1425621c0_6f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_1425621c0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface1425621c0_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface1425621c0_26*>(arg2)->Invoke(arg1 + 0x4);
    reinterpret_cast<DispatchInterface1425621c0_33*>(arg2)->Invoke(arg1 + 0x8);
    reinterpret_cast<DispatchInterface1425621c0_40*>(arg2)->Invoke(arg1 + 0x18);
    reinterpret_cast<DispatchInterface1425621c0_4d*>(arg2)->Invoke(arg1 + 0x1c);
    FUN_14254d320(arg2, arg1 + 0x10);
    outputValue1 = 0;
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface1425621c0_6f*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult7;
}
}   // namespace f4m_1425621c0

// @f4 0x142562240
namespace f4m_142562240 {
struct BSFixedString;

// src: PDB 1.10.155
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// src: PDB 1.10.155
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t m_uiRefCount;
};

// src: PDB 1.10.155
struct BSPathingStreamWrite {
    virtual bool DoWrite(const BSFixedString* value) = 0;
    virtual bool DoWrite_2(float value) = 0;
    virtual bool DoWrite_3(uint64_t value) = 0;
    virtual bool DoWrite_4(int64_t value) = 0;
    virtual bool DoWrite_5(uint32_t value) = 0;
};

struct BSPathingAvoidNode;

// src: PDB 1.10.155
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

extern void FUN_142519600(BSPathingAvoidNode* node, BSPathingStreamWrite* arStream);
extern void FUN_14256bc60(BSPathingSearchAreaRestrictions* area, BSPathingStreamWrite* arStream);

// BSPathingRestrictions::Write  // src: PDB 1.10.155
void FUN_142562240(BSPathingRestrictions* restrictions, BSPathingStreamWrite* arStream)
{
    __int64 byteOffset = 0;
    uint32_t count;

    if (restrictions->spAvoidNodeArray != nullptr)
        count = restrictions->spAvoidNodeArray->size;
    else
        count = 0;

    arStream->DoWrite_5(count);

    if (count != 0) {
        size_t remaining = count;
        do {
            BSPathingAvoidNode* node = (BSPathingAvoidNode*)((char*)restrictions->spAvoidNodeArray->data + byteOffset);
            FUN_142519600(node, arStream);
            byteOffset += 36;
            --remaining;
        } while (remaining != 0);
    }

    FUN_14256bc60(&restrictions->AreaRestrictions, arStream);
}
}   // namespace f4m_142562240

// @f4 0x1425623e0
namespace f4m_1425623e0 {
struct Counted_1425623e0 {
    char unused0[0x18];
    volatile long refCount;
};

void FUN_1406d84d0(Counted_1425623e0* object);  // drops one reference

// Assigns a reference-counted pointer to the holder: takes a reference on the new object and drops the old one;
// returns the holder.
Counted_1425623e0** FUN_1425623e0(Counted_1425623e0** holder, Counted_1425623e0* object)
{
    Counted_1425623e0* old = *holder;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        *holder = object;
        if (old) {
            FUN_1406d84d0(old);
        }
    }
    return holder;
}
}   // namespace f4m_1425623e0

// @f4 0x142562420
namespace f4m_142562420 {
// The two floats and the word below come from shared game data; the trailing
// word is a fixed discriminator value of eight.
extern float DAT_1438ad448;
extern float DAT_1438ad460;
extern uint16_t DAT_1438ad430;

struct InitRecord {
    float first;
    float second;
    uint16_t tag;
    uint16_t discriminator;
};

InitRecord* FUN_142562420(InitRecord* record) {
    record->first = DAT_1438ad448;
    record->second = DAT_1438ad460;
    record->tag = DAT_1438ad430;
    record->discriminator = 8;
    return record;
}
}   // namespace f4m_142562420

// @f4 0x142562460
namespace f4m_142562460 {
struct Cls_142562460 {
    float f00;
    float f04;
    uint16_t u08;
    uint16_t u0a;
};

extern "C" void FUN_142562460(Cls_142562460* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn8)(void*, float);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->f00);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->f04);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn30)(void*, uint16_t);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->u08);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->u0a);
}
}   // namespace f4m_142562460

// @f4 0x1425624c0
namespace f4m_1425624c0 {
struct Cls_1425624c0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" void FUN_1425624c0(Cls_1425624c0* self, void* reader)
{
    void** vtable = *reinterpret_cast<void***>(reader);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    reinterpret_cast<Fn8>(vtable[1])(reader, self);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtable[1])(reader, &self->unk04);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtable[6])(reader, &self->unk08);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtable[6])(reader, &self->unk0a);
}
}   // namespace f4m_1425624c0

// @f4 0x142562510
namespace f4m_142562510 {
void FUN_141b10d00(void* array);  // the array base's constructor

// Sets the first field to 0x80000000, constructs the array at +0x10 and sets the 32-bit value at +0x18 to 12.
char* FUN_142562510(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    FUN_141b10d00(object + 0x10);
    *reinterpret_cast<uint32_t*>(object + 0x18) = 0xC;
    return object;
}
}   // namespace f4m_142562510

// @f4 0x142562540
namespace f4m_142562540 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_142562540();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_142562540()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_142562540

// @f4 0x142562580
namespace f4m_142562580 {
struct ActorPriority
{
    uint32_t uiPriority;
    uint32_t uiSubPriority;

    bool operator>(const ActorPriority& aOther) const
    {
        return uiPriority > aOther.uiPriority ||
               (uiPriority == aOther.uiPriority && uiSubPriority > aOther.uiSubPriority);
    }
};

struct ActorSmallArray
{
    uint32_t uiFlags;
    uint32_t uiReserved04;
    union
    {
        uint32_t* pHeap;
        uint32_t aInline[1];
    };
    uint32_t uiSize;
    uint32_t uiReserved14;

    const uint32_t* GetData() const
    {
        return (uiFlags & 0x80000000u) ? aInline : pHeap;
    }
};

class IMovementAvoidanceManager
{
public:
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void GetActorPriority(uint32_t aiActorID, ActorPriority& arOut) = 0;
    virtual bool CanAvoidActor(uint32_t aiThisActorID, uint32_t aiOtherActorID) = 0;
};

extern IMovementAvoidanceManager* DAT_145ad2fc0;

enum AvoidanceMode
{
    AVOIDANCE_MODE_PRIORITY = 0,
    AVOIDANCE_MODE_NEVER = 1,
    AVOIDANCE_MODE_INCLUDE = 2,
    AVOIDANCE_MODE_EXCLUDE = 3
};

class MovementActorAvoidanceParameters
{
public:
    bool ShouldAvoidActor(unsigned int aiThisActorID, unsigned int aiOtherActorID) const;

    ActorSmallArray Actors;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x142562580
bool MovementActorAvoidanceParameters::ShouldAvoidActor(unsigned int aiThisActorID, unsigned int aiOtherActorID) const
{
    ActorPriority otherPriority;
    ActorPriority thisPriority;
    thisPriority.uiPriority = 0xffffffffu;
    thisPriority.uiSubPriority = 0;
    DAT_145ad2fc0->GetActorPriority(aiThisActorID, thisPriority);

    otherPriority.uiPriority = 0xffffffffu;
    otherPriority.uiSubPriority = 0;
    DAT_145ad2fc0->GetActorPriority(aiOtherActorID, otherPriority);

    bool bAvoid = DAT_145ad2fc0->CanAvoidActor(aiThisActorID, aiOtherActorID);
    if (bAvoid) {
        switch (static_cast<AvoidanceMode>(uiFlags & 3)) {
        case AVOIDANCE_MODE_INCLUDE: {
            uint32_t uiFound = 0xffffffffu;
            for (uint32_t i = 0; i < Actors.uiSize && uiFound == 0xffffffffu; ++i) {
                if (Actors.GetData()[i] == aiOtherActorID)
                    uiFound = i;
            }
            if (uiFound != 0xffffffffu) {
                bAvoid = true;
                break;
            }
        }
        case AVOIDANCE_MODE_PRIORITY:
            bAvoid = (otherPriority > thisPriority);
            break;
        case AVOIDANCE_MODE_NEVER:
            bAvoid = false;
            break;
        case AVOIDANCE_MODE_EXCLUDE: {
            uint32_t uiFound = 0xffffffffu;
            for (uint32_t i = 0; i < Actors.uiSize && uiFound == 0xffffffffu; ++i) {
                if (Actors.GetData()[i] == aiOtherActorID)
                    uiFound = i;
            }
            if (uiFound != 0xffffffffu) {
                bAvoid = false;
                break;
            }
            bAvoid = (otherPriority > thisPriority);
            break;
        }
        }
    }
    return bAvoid;
}
}   // namespace f4m_142562580

// @f4 0x1425626d0
namespace f4m_1425626d0 {
class MovementAvoidancePriority
{
public:
    bool operator>(const MovementAvoidancePriority& arOther) const
    {
        return iPriority > arOther.iPriority || (iPriority == arOther.iPriority && iTieBreaker > arOther.iTieBreaker);
    }

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager();
    virtual void Update();
    virtual void GetNClosestActorsWithinRangeOfPoint();
    virtual void GetAvoidancePriority();
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiActorID, unsigned int aiOtherActorID) const;
};

// BSTSingletonExplicit<IMovementAvoidanceManager>::pInstanceS
extern IMovementAvoidanceManager* DAT_145ad2fc0;

template <class T, int N>
class BSTSmallArray
{
public:
    __forceinline const T* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? kBuffer.aLocal : kBuffer.pHeap;
    }

    unsigned int GetSize() const { return uiSize; }

    __forceinline unsigned int Find(const T& arValue) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
        {
            if (QBuffer()[i] == arValue)
                uiIndex = i;
        }
        return uiIndex;
    }

    unsigned int uiAllocSize;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kBuffer;
    unsigned int uiSize;
};

class MovementActorAvoidanceParameters
{
public:
    enum ACTOR_AVOIDANCE_TYPE
    {
        kAvoidByPriority = 0,
        kNeverAvoid = 1,
        kAlwaysAvoidListed = 2,
        kNeverAvoidListed = 3
    };

    ACTOR_AVOIDANCE_TYPE GetActorAvoidanceType() const { return (ACTOR_AVOIDANCE_TYPE)(uiFlags & 3); }

    bool ShouldAvoidActor(unsigned int aiThisActorID, const MovementAvoidancePriority& arThisActorPriority, unsigned int aiOtherActorID, const MovementAvoidancePriority& arOtherActorPriority) const;

    BSTSmallArray<unsigned int, 1> Actors;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1425626d0
bool MovementActorAvoidanceParameters::ShouldAvoidActor(unsigned int aiThisActorID, const MovementAvoidancePriority& arThisActorPriority, unsigned int aiOtherActorID, const MovementAvoidancePriority& arOtherActorPriority) const
{
    bool bShouldAvoid = DAT_145ad2fc0->CanActorDetectActorForAvoidance(aiThisActorID, aiOtherActorID);
    if (bShouldAvoid)
    {
        switch (GetActorAvoidanceType())
        {
        case kAvoidByPriority:
            bShouldAvoid = arOtherActorPriority > arThisActorPriority;
            break;
        case kNeverAvoid:
            bShouldAvoid = false;
            break;
        case kAlwaysAvoidListed:
            bShouldAvoid = Actors.Find(aiOtherActorID) != (unsigned int)-1 || arOtherActorPriority > arThisActorPriority;
            break;
        case kNeverAvoidListed:
            bShouldAvoid = Actors.Find(aiOtherActorID) == (unsigned int)-1 && arOtherActorPriority > arThisActorPriority;
            break;
        }
    }
    return bShouldAvoid;
}
}   // namespace f4m_1425626d0

// @f4 0x1425627e0
namespace f4m_1425627e0 {
extern "C" void FUN_141b11be0(void* self);

extern "C" void FUN_1425627e0(void* self, uint32_t mode)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (mode <= 1) {
        uint32_t flags = *reinterpret_cast<uint32_t*>(p);
        void* data;
        if ((flags & 0x80000000U) != 0) {
            data = p + 8;
        } else {
            data = *reinterpret_cast<void**>(p + 8);
        }
        if (data != nullptr) {
            FUN_141b11be0(self);
            *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
        }
    }
    *reinterpret_cast<uint32_t*>(p + 0x18) &= 0xFFFFFFFCU;
    *reinterpret_cast<uint32_t*>(p + 0x18) |= mode;
}
}   // namespace f4m_1425627e0

// @f4 0x142562830
namespace f4m_142562830 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t localData[Size];
    };

    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }

    uint32_t Find(const T& item) {
        uint32_t result = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && result == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == item) {
                result = i;
            }
        }
        return result;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N * sizeof(T)> > functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            new (&(*this)[index]) T(item);
        }
        return index;
    }
};

class MovementActorAvoidanceParameters {
public:
    void AddActor(unsigned int aiActorID);

    BSTSmallArray<unsigned int, 1> actors;
};

// src: PC_PDB_2019 0x142562830
void MovementActorAvoidanceParameters::AddActor(unsigned int aiActorID) {
    if (actors.Find(aiActorID) == 0xFFFFFFFFu) {
        actors.Add(aiActorID);
    }
}
}   // namespace f4m_142562830

// @f4 0x1425628e0
namespace f4m_1425628e0 {
struct Uint32Array_1425628e0
{
    uint32_t capacityAndStorage;
    union
    {
        uint32_t inlineEntries[2];
        uint32_t* heapEntries;
    };
    BSTArrayBase base;
};

void FUN_141b10d10(BSTArrayBase* array, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

__forceinline uint32_t* Entries_1425628e0(Uint32Array_1425628e0* array)
{
    return array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
}

void FUN_1425628e0(Uint32Array_1425628e0* array, uint32_t value)
{
    uint32_t count = array->base.size;
    uint32_t found = ~0u;
    for (uint32_t index = 0; index < count && found == ~0u; ++index)
    {
        if (Entries_1425628e0(array)[index] == value)
            found = index;
    }

    if (found != ~0u)
    {
        uint32_t moveCount = 1;
        uint32_t tail = array->base.size - found - 1;
        if (tail < moveCount)
            moveCount = tail;
        uint32_t source = array->base.size - moveCount;
        FUN_141b10d10(&array->base, Entries_1425628e0(array), found, source, moveCount, sizeof(uint32_t));
        --array->base.size;
    }
}
}   // namespace f4m_1425628e0

// @f4 0x142562980
namespace f4m_142562980 {
struct Stream_142562980 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

void FUN_142562d20(Stream_142562980* stream, void* object);

// Writes the object's common part with FUN_142562d20, then its 32-bit value at +0x18 (the stream's fifth virtual function).
void FUN_142562980(char* object, Stream_142562980* stream)
{
    FUN_142562d20(stream, object);
    stream->Write(*reinterpret_cast<uint32_t*>(object + 0x18));
}
}   // namespace f4m_142562980

// @f4 0x1425629c0
namespace f4m_1425629c0 {
struct Stream_1425629c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(void* value);
};

void FUN_142562ca0(Stream_1425629c0* stream, void* object);

// Writes the object's common part with FUN_142562ca0, then its member at +0x18 (the stream's fifth virtual function).
void FUN_1425629c0(char* object, Stream_1425629c0* stream)
{
    FUN_142562ca0(stream, object);
    stream->Write(object + 0x18);
}
}   // namespace f4m_1425629c0

// @f4 0x142562a00
namespace f4m_142562a00 {
extern "C" {
    void FUN_142562a70(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

void FUN_142562a00(TargetObject* self, SourceObject* source) {
    FUN_142562a70(self);
    uint32_t val = self->unk_field_24;
    source->unk_field_24 = val;
}
}   // namespace f4m_142562a00

// @f4 0x142562be0
namespace f4m_142562be0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex_142562be0(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? reinterpret_cast<const uint32_t*>(fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_142562be0

// @f4 0x142562c40
namespace f4m_142562c40 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int FUN_142562c40(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_142562c40

// @f4 0x142562ca0
namespace f4m_142562ca0 {
struct SmallIdArray
{
    uint32_t capacity;
    uint32_t size;
    union
    {
        uint32_t* heap;
        uint32_t local[1];
    };

    void FUN_142563100(uint32_t count);
};

class LoadStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void ReadCount(uint32_t* count);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void ReadValue(uint32_t* value);

    bool FUN_142562ca0(SmallIdArray* array);
};

// Reads the element count, resizes the array, then reads each element.
bool LoadStream::FUN_142562ca0(SmallIdArray* array)
{
    uint32_t count;
    ReadCount(&count);
    array->FUN_142563100(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t* items = (array->capacity & 0x80000000) ? array->local : array->heap;
        ReadValue(&items[i]);
    }
    return true;
}
}   // namespace f4m_142562ca0

// @f4 0x142562d20
namespace f4m_142562d20 {
struct Writer_142562d20
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t count) = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58(uint32_t value) = 0;
};

struct ValueArray_142562d20
{
    uint32_t flags;                  
    uint32_t unk04;                  
    union
    {
        uint32_t* values;            
        uint32_t inlineValues[2];    
    };
    uint32_t count;                  
};

bool FUN_142562d20(Writer_142562d20* writer, ValueArray_142562d20* array)
{
    uint32_t count = array->count;
    writer->unk20(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t* data = (array->flags & 0x80000000u) ? array->inlineValues : array->values;
        writer->unk58(data[i]);
    }
    return true;
}
}   // namespace f4m_142562d20

// @f4 0x142562db0
namespace f4m_142562db0 {
void FUN_141b10d00(void*);

void* FUN_142562db0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_142562db0

// @f4 0x142562de0
namespace f4m_142562de0 {
void FUN_141b10d00(void*);

void* FUN_142562de0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_142562de0

// @f4 0x142562e10
namespace f4m_142562e10 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_142562e10();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_142562e10()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_142562e10

// @f4 0x142562e50
namespace f4m_142562e50 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_142562e50();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_142562e50()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_142562e50

// @f4 0x142562ef0
namespace f4m_142562ef0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray142562ef0 {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t FUN_142562ef0(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray142562ef0::FUN_142562ef0(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_142562ef0

// @f4 0x142562f70
namespace f4m_142562f70 {
extern const void* const DAT_142cbbb98[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4_142562f70(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142cbbb98, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_142562f70

// @f4 0x142562fb0
namespace f4m_142562fb0 {
// FUN_142562fb0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_142562fb0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_142562fb0 {
    void FUN_142562fb0(bool a_freeMemory);

    SmallArrayAllocator_142562fb0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_142562fb0::FUN_142562fb0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_142562fb0
