// src/f4staging/f4blk_141cd0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141cd7150
namespace f4m_141cd7150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cd7060(void*, void*);

int FUN_141cd7150(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_141cd7060(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_141cd7150

// @f4 0x141cd71a0
namespace f4m_141cd71a0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;

    const char* FUN_141b41fe0() const;  // c_str
};

const char* FUN_140053f30(const char* text, const char* pattern);

// Scene-graph object: name at 0x10, visibility setter in slot 45.
class SceneObject
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void SetMarkerState(bool state);  // slot 45

    void* unk08;
    FixedString name;  // 0x10
};

// Visitor that applies one state to every marker object.
struct MarkerVisitor
{
    bool state;

    uint32_t FUN_141cd71a0(SceneObject* object);
};

// Applies the state when the object's name marks it as an editor, LRT, interaction or furniture marker.
uint32_t MarkerVisitor::FUN_141cd71a0(SceneObject* object)
{
    if (object) {
        const char* name = object->name.FUN_141b41fe0();
        if (name && *name &&
            (FUN_140053f30(name, "EditorMarker") || FUN_140053f30(name, "LRTMarker") ||
             FUN_140053f30(name, "AnimInteractionMarker") || FUN_140053f30(name, "FurnitureMarker")))
            object->SetMarkerState(state);
    }
    return 0;
}
}   // namespace f4m_141cd71a0

// @f4 0x141cd7260
namespace f4m_141cd7260 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    unsigned char m140; // +0x140
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e31888[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object2*);
void* FUN_141b11250(Object2*);
void* FUN_141b989c0(Object*);
void* FUN_141cd6c20(void*, unsigned char);

Object* FUN_141cd7260(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e31888;
    FUN_141cd6c20(&apArg1->m140, 1);
    Object2* sub = (Object2*)&apArg1->m140;
    if (sub->m0 != 0)
    {
        FUN_141b111f0(sub);
        sub->m10 = 0;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_141b989c0(apArg1);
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
}   // namespace f4m_141cd7260

// @f4 0x141cd7310
namespace f4m_141cd7310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cd7060(void*, int);

void* FUN_141cd7310(void* apArg1, int apArg2)
{
    FUN_141cd7060(apArg1, apArg2);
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
}   // namespace f4m_141cd7310

// @f4 0x141cd7380
namespace f4m_141cd7380 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141cd7380(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141cd7380(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141cd7380

// @f4 0x141cd73f0
namespace f4m_141cd73f0 {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleSystemManager_QueuedMPSPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSParticleSystemManager_QueuedMPS*));
}
}   // namespace f4m_141cd73f0

// @f4 0x141cd7430
namespace f4m_141cd7430 {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSParticleSystemManager_QueuedMPSPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cd7430

// @f4 0x141cd7470
namespace f4m_141cd7470 {
class Inner_141cd7470 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual unsigned short Slot41();
};

struct Object_141cd7470 {
    char unk000[0x160];
    Inner_141cd7470* inner;  // 160
};

// src: reasoned; the inner object slot 41 value, widened. Name unknown.
unsigned int FUN_141cd7470(const Object_141cd7470* object)
{
    return object->inner->Slot41();
}
}   // namespace f4m_141cd7470

// @f4 0x141cd74a0
namespace f4m_141cd74a0 {
class Inner_141cd74a0
{
public:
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual uint16_t GetCount();
};

struct Element_141cd74a0
{
    char pad00[0x160];
    Inner_141cd74a0* inner;     // 0x160
};

struct Owner_141cd74a0
{
    char pad00[0x158];
    Element_141cd74a0** elements;   // 0x158
    uint32_t capacity;              // 0x160
    uint32_t pad164;
    uint32_t count;                 // 0x168

    uint32_t FUN_141cd74a0();
};

uint32_t Owner_141cd74a0::FUN_141cd74a0()
{
    uint32_t total = 0;
    for (uint32_t i = 0; i < count; ++i)
        total += elements[i]->inner->GetCount();
    return total;
}
}   // namespace f4m_141cd74a0

// @f4 0x141cd7520
namespace f4m_141cd7520 {
struct NiRTTI;
extern const NiRTTI DAT_14609a020;

class BSParticleSystemManager {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSParticleSystemManager::GetRTTI() const
{
    return &DAT_14609a020;
}
}   // namespace f4m_141cd7520

// @f4 0x141cd7530
namespace f4m_141cd7530 {
// movzx eax, byte ptr [rcx + 0x19e]. // src: reasoned name

unsigned char FUN_141cd7530(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x19e);
}
}   // namespace f4m_141cd7530

// @f4 0x141cd7540
namespace f4m_141cd7540 {
struct BSParticleSystemManager_QueuedMPS;  // BSParticleSystemManager::QueuedMPS

// BSTArray<BSParticleSystemManager::QueuedMPS*, BSTArrayHeapAllocator>
struct BSParticleSystemManager_QueuedMPSPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSParticleSystemManager_QueuedMPSPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSParticleSystemManager_QueuedMPS*));
}
}   // namespace f4m_141cd7540

// @f4 0x141cd75a0
namespace f4m_141cd75a0 {
void FUN_141cd75a0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141cd75a0

// @f4 0x141cd7600
namespace f4m_141cd7600 {
typedef uint64_t (*MemberCallback141cd7600_15)(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd7600_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141cd7600(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult211 = (*reinterpret_cast<const MemberCallback141cd7600_15*>(value41 + 0x1e0))(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value271 = outputValue1;
    if (value271 == 0) {
        return callResult211;
    } else {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value271)->value));
        if (atomicValue371 != 0) {
            return callResult211;
        } else {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value271);
            const uint64_t callResult461 = reinterpret_cast<DispatchInterface141cd7600_2e*>(value271)->Invoke();
            return callResult461;
        }
    }
}
}   // namespace f4m_141cd7600

// @f4 0x141cd76e0
namespace f4m_141cd76e0 {
class BSBound;

BSBound* FUN_141cd76e0(BSBound* self)
{
    return self;
}
}   // namespace f4m_141cd76e0

// @f4 0x141cd76f0
namespace f4m_141cd76f0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

void FUN_141b963c0();

void FUN_141cd76f0(Object* apThis, Arg1* apArg1)
{
	FUN_141b963c0();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	apArg1->u24 = apThis->u24;
	apArg1->u28 = apThis->u28;
	unsigned int v0 = apThis->u2c;
	apArg1->u2c = v0;
}
}   // namespace f4m_141cd76f0

// @f4 0x141cd7740
namespace f4m_141cd7740 {
// Reads a bound extra data: its base data, then its center and its dimensions.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void FUN_141b8f960(NiStream& stream);   // reads the point

    float x;
    float y;
    float z;
};

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (BSBound); its fields as the NIF format names them (NifTools nif.xml).
class BSBound : public NiExtraData
{
public:
    void FUN_141cd7740(NiStream& stream);

    NiPoint3 center;
    NiPoint3 dimensions;
};

void BSBound::FUN_141cd7740(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    center.FUN_141b8f960(stream);
    dimensions.FUN_141b8f960(stream);
}
}   // namespace f4m_141cd7740

// @f4 0x141cd7780
namespace f4m_141cd7780 {
void FUN_141b96440();

void FUN_141cd7780(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141cd7780

// @f4 0x141cd7790
namespace f4m_141cd7790 {
unsigned char FUN_141b96450();

bool FUN_141cd7790()
{
    unsigned char result = FUN_141b96450();
    return result == 0;
}
}   // namespace f4m_141cd7790

// @f4 0x141cd77b0
namespace f4m_141cd77b0 {
uint64_t FUN_141b964a0();
uint64_t FUN_141b8f9f0(uint64_t, uint64_t);

uint64_t FUN_141cd77b0(uint64_t arg1, uint64_t arg2)
{
    FUN_141b964a0();
    FUN_141b8f9f0(arg1 + 0x18, arg2);
    return FUN_141b8f9f0(arg1 + 0x24, arg2);
}
}   // namespace f4m_141cd77b0

// @f4 0x141cd7880
namespace f4m_141cd7880 {
extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b966c0(void*, void*);
void* FUN_141cd79b0(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_141cd7880()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x30, 0, 0);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = FUN_141cd79b0(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b966c0(value5, DAT_1458d4170);
    return value5;
}
}   // namespace f4m_141cd7880

// @f4 0x141cd7920
namespace f4m_141cd7920 {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cd7920 (BSBound* BSBound::Find(const NiObjectNET*))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry DAT_14609a048;
extern NiFixedName DAT_14609a058;

struct ListOwner
{
    virtual void*      Unknown0();
    virtual void*      Unknown1() throw();
    virtual RTTIEntry* GetList();
};

ListOwner* FUN_141b97a10(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(ListOwner* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &DAT_14609a048)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline ListOwner* DynamicCast(ListOwner* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

ListOwner* FUN_141cd7920(NiObjectNET* object)
{
    ListOwner* result = 0;

    if (object)
        result = DynamicCast(FUN_141b97a10(object, &DAT_14609a058));

    return result;
}
}   // namespace f4m_141cd7920

// @f4 0x141cd79a0
namespace f4m_141cd79a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cd7880();

void FUN_141cd79a0(void)
{
    FUN_141cd7880();
    return;
}
}   // namespace f4m_141cd79a0

// @f4 0x141cd79b0
namespace f4m_141cd79b0 {
// The bounding volume constructed here.  src: RTTI (BSBound)
struct BSBound {
    void* vtable;      // +0x00
    char pad08[0x10];
    float minX;        // +0x18
    float minY;        // +0x1c
    float minZ;        // +0x20
    float maxX;        // +0x24
    float maxY;        // +0x28
    float maxZ;        // +0x2c
};

// BSBound vtable.  src: RTTI
extern "C" void* DAT_142e31ac8[];

// The bound name passed to the base constructor.  src: reasoned name
extern "C" char DAT_14609a058[];

// The unit-extent values.  src: reasoned name
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

void FUN_141b96610(void* self, void* name);

// Constructs a unit bounding box.  src: reasoned name
BSBound* FUN_141cd79b0(BSBound* self)
{
    FUN_141b96610(self, DAT_14609a058);
    self->vtable = DAT_142e31ac8;

    self->minX = DAT_145c08da0;
    self->minY = DAT_145c08da4;
    self->minZ = DAT_145c08da8;
    self->maxX = DAT_145c08da0;
    self->maxY = DAT_145c08da4;
    self->maxZ = DAT_145c08da8;
    return self;
}
}   // namespace f4m_141cd79b0

// @f4 0x141cd7a40
namespace f4m_141cd7a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b96670(void*, int);

void* FUN_141cd7a40(void* apArg1, int apArg2)
{
    FUN_141b96670(apArg1, apArg2);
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
}   // namespace f4m_141cd7a40

// @f4 0x141cd7ac0
namespace f4m_141cd7ac0 {
struct NiRTTI;
extern const NiRTTI DAT_14609a048;

class BSBound {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBound::GetRTTI() const
{
    return &DAT_14609a048;
}
}   // namespace f4m_141cd7ac0

// @f4 0x141cd7ad0
namespace f4m_141cd7ad0 {
class BSBound;

bool FUN_141cd7ad0(const BSBound*)
{
    return true;
}
}   // namespace f4m_141cd7ad0

// @f4 0x141cd7ae0
namespace f4m_141cd7ae0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void FUN_141cd7ae0(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}
}   // namespace f4m_141cd7ae0

// @f4 0x141cd7b00
namespace f4m_141cd7b00 {
// src: REASONED copies the observed fields in order.
void CopyDword0To24And4To28And8To2C(uint32_t* dest, const uint32_t* src) {
    dest[9] = src[0];
    dest[10] = src[1];
    dest[11] = src[2];
}
}   // namespace f4m_141cd7b00

// @f4 0x141cd7c60
namespace f4m_141cd7c60 {
uint64_t FUN_141bb6090();
uint64_t FUN_141d0daf0(uint64_t, uint64_t);
uint64_t FUN_141d0e930(uint64_t, uint64_t);

extern unsigned char DAT_1461e0900[];

uint64_t FUN_141cd7c60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141bb6090();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
        if (value3 == 0) {
            return callResult1;
        }
        const uint64_t callResult2 = FUN_141d0daf0(reinterpret_cast<uintptr_t>(DAT_1461e0900), value3);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
        *reinterpret_cast<uint64_t*>(arg2 + 0x178) = value5;
        return value5;
    }
    const uint64_t callResult2 = FUN_141d0e930(reinterpret_cast<uintptr_t>(DAT_1461e0900), value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    *reinterpret_cast<uint64_t*>(arg2 + 0x170) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
    if (value6 == 0) {
        return value4;
    }
    FUN_141d0daf0(reinterpret_cast<uintptr_t>(DAT_1461e0900), value6);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
    *reinterpret_cast<uint64_t*>(arg2 + 0x178) = value8;
    return value8;
}
}   // namespace f4m_141cd7c60

// @f4 0x141cd7ce0
namespace f4m_141cd7ce0 {
class BSMergeInstancedTriShape;

void FUN_141cd7ce0(BSMergeInstancedTriShape*)
{
}
}   // namespace f4m_141cd7ce0

// @f4 0x141cd7cf0
namespace f4m_141cd7cf0 {
void FUN_141bb6340();

void FUN_141cd7cf0(void)
{
    FUN_141bb6340();
    return;
}
}   // namespace f4m_141cd7cf0

// @f4 0x141cd7d00
namespace f4m_141cd7d00 {
void FUN_141bb6350();

void FUN_141cd7d00(void)
{
    FUN_141bb6350();
    return;
}
}   // namespace f4m_141cd7d00

// @f4 0x141cd7d10
namespace f4m_141cd7d10 {
class BSMergeInstancedTriShape;

void FUN_141cd7d10(BSMergeInstancedTriShape*)
{
}
}   // namespace f4m_141cd7d10

// @f4 0x141cd7d20
namespace f4m_141cd7d20 {
class BSMergeInstancedTriShape;

bool FUN_141cd7d20(const BSMergeInstancedTriShape*)
{
    return false;
}
}   // namespace f4m_141cd7d20

// @f4 0x141cd7e00
namespace f4m_141cd7e00 {
struct Object
{
	void** pVtable;
	char pad08[0x168];
	unsigned __int64 u170;
	unsigned __int64 u178;
};
extern void* DAT_142e31c58[];
void FUN_141bb6640(Object* apThis);

Object* FUN_141cd7e00(Object* apThis)
{
	FUN_141bb6640(apThis);
	apThis->pVtable = DAT_142e31c58;
	apThis->u170 = 0;
	apThis->u178 = 0;
	return apThis;
}
}   // namespace f4m_141cd7e00

// @f4 0x141cd7e40
namespace f4m_141cd7e40 {
extern char DAT_142e31c58;
extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;
extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;
extern uint32_t DAT_145c08ea0;
extern uint8_t DAT_1438488fc;

struct ShapeObject_141cd7e40
{
    void* vtable;                  
    uint8_t unk08[0x168];          
    void* unk170;                  
    void* unk178;                  
};

struct Local1_141cd7e40
{
    uint32_t unk00;                
    uint32_t unk04;                
    uint32_t unk08;                
    uint32_t unk0c;                
    void* unk10;                   
    uint64_t unk18;                
    void* unk20;                   
    uint64_t unk28;                
};

struct Local2_141cd7e40
{
    uint32_t unk00;                
    uint32_t unk04;                
    uint32_t unk08;                
    uint32_t unk0c;                
    void* unk10;                   
    uint64_t unk18;                
    void* unk20;                   
    uint32_t unk28;                
    uint8_t unk2c;                 
    float unk30;                   
    float unk34;                   
    float unk38;                   
};

struct StackData_141cd7e40
{
    void* scratch;                 
    Local1_141cd7e40 local1;       
    Local2_141cd7e40 local2;       
};

extern "C" void FUN_141bb6640(ShapeObject_141cd7e40* shape, void* record);
extern "C" void FUN_141bb6090(void* record, ShapeObject_141cd7e40* shape, void* scratch);
extern "C" void FUN_1401952f0(Local2_141cd7e40* data);
extern "C" void FUN_140195230(Local1_141cd7e40* data);

ShapeObject_141cd7e40* FUN_141cd7e40(ShapeObject_141cd7e40* shape, void* record)
{
    FUN_141bb6640(shape, record);
    shape->vtable = &DAT_142e31c58;
    shape->unk170 = 0;
    shape->unk178 = 0;

    StackData_141cd7e40 data;
    data.local1.unk04 = 0;
    data.local1.unk08 = 0;
    data.local1.unk0c = 0;
    data.local2.unk30 = DAT_1438487d0;
    data.local2.unk34 = DAT_1438487d4;
    data.local2.unk38 = DAT_1438487d8;
    data.local1.unk10 = &DAT_1436d8ca8;
    data.local1.unk20 = 0;
    data.local2.unk10 = &DAT_1436d8cac;
    data.local2.unk04 = 0;
    data.local2.unk08 = 0;
    data.local2.unk28 = DAT_145c08ea0;
    data.local2.unk0c = 0;
    data.local2.unk20 = 0;
    data.local2.unk2c = DAT_1438488fc;

    FUN_141bb6090(record, shape, &data.scratch);
    FUN_1401952f0(&data.local2);
    FUN_140195230(&data.local1);
    return shape;
}
}   // namespace f4m_141cd7e40

// @f4 0x141cd7f40
namespace f4m_141cd7f40 {
// The object owning the two heap blocks.  src: reasoned name
struct Object {
    void*    vtable;     // +0x000
    uint8_t  pad008[0x168];
    void*    field170;   // +0x170
    void*    field178;   // +0x178
};

// The vtable restored by the destructor.  src: reasoned name
extern "C" char DAT_142e31c58[];

// The two block allocators.  src: reasoned name
extern "C" char DAT_1461e0900[];
extern "C" char DAT_1461e0900[];

extern "C" void FUN_141d0e940(void* allocator, void* block);
extern "C" void FUN_141d0db00(void* allocator, void* block);
extern "C" void FUN_141bb6680(Object* self);

// Releases the two blocks and runs the base destructor.  src: reasoned name
void FUN_141cd7f40(Object* self)
{
    self->vtable = DAT_142e31c58;

    if (self->field170 != NULL)
    {
        FUN_141d0e940(DAT_1461e0900, self->field170);
        self->field170 = NULL;
    }

    if (self->field178 != NULL)
    {
        FUN_141d0db00(DAT_1461e0900, self->field178);
        self->field178 = NULL;
    }

    FUN_141bb6680(self);
}
}   // namespace f4m_141cd7f40

// @f4 0x141cd7fb0
namespace f4m_141cd7fb0 {
struct Counter {
    int32_t FUN_141cd7fb0(uint32_t flags) const;

    uint8_t unk000[0x1a0];
    int32_t counts[32];
};

// Returns three times the sum of the first counts when bit 7 is set.
int32_t Counter::FUN_141cd7fb0(uint32_t flags) const {
    int32_t total = 0;
    if ((flags & 0x80) > 0) {
        uint32_t count = flags & ~0x80u;
        for (uint32_t i = 0; i < count; ++i) {
            total += counts[i];
        }
    }
    return total * 3;
}
}   // namespace f4m_141cd7fb0
