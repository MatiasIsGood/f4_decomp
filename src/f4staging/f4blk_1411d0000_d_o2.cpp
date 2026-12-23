// src/f4staging/f4blk_1411d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1411dd000
namespace f4m_1411dd000 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
};

void FUN_1411e1d30();
void FUN_140009f10(unsigned __int64, void*);
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1411dd000(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411e1d30();
	FUN_140009f10(auiArg1, &apThis->k8);
	FUN_140d06e20(auiArg1, &apThis->kc, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k10, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k14, 4, 4);
}
}   // namespace f4m_1411dd000

// @f4 0x1411dd070
namespace f4m_1411dd070 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A combat path request for an actor that hovers.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathRequestHover {
public:
    CombatPathRequestHover();

    void* actor;
    BSTArray goals;
};

// src: modding community (Buffout 4 PDB)
CombatPathRequestHover::CombatPathRequestHover() : actor(0)
{
}
}   // namespace f4m_1411dd070

// @f4 0x1411dd0b0
namespace f4m_1411dd0b0 {
extern "C" {
    void FUN_1411dfd50(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
};

TargetObject* FUN_1411dd0b0(TargetObject* self) {
    self->unk_field_0 = 0;
    FUN_1411dfd50(&self->unk_field_1);
    return self;
}
}   // namespace f4m_1411dd0b0

// @f4 0x1411dd0e0
namespace f4m_1411dd0e0 {
struct RefObject_1411dd0e0 {
    virtual void unk00(int flags) = 0;        
    long refCount;                              
    uint8_t unk0c[0x134];                       
    uint32_t value;                             
    uint8_t unk144[0x2c];                       
    uint8_t unk170;                             
};

struct Inner_1411dd0e0 {
    uint8_t unk00[0x168];                       
    RefObject_1411dd0e0* object;                
};

struct Item_1411dd0e0 {
    uint8_t unk00[0x50];                        
};

struct Self_1411dd0e0 {
    Inner_1411dd0e0* inner;                     
    Item_1411dd0e0* items;                      
    uint8_t unk10[8];                           
    uint32_t count;                             
};

struct Source_1411dd0e0 {
    uint8_t unk00[0x10];                        
    uint32_t value;                             
};

void FUN_140794940(void* target, void* item);

void FUN_1411dd0e0(Self_1411dd0e0* self, Source_1411dd0e0* source)
{
    RefObject_1411dd0e0* obj = self->inner->object;
    if (obj)
        _InterlockedIncrement(&obj->refCount);

    obj->value = source->value;

    for (uint32_t i = 0; i < self->count; i++)
        FUN_140794940(&obj->unk170, &self->items[i]);

    if (_InterlockedDecrement(&obj->refCount) == 0)
        obj->unk00(1);
}
}   // namespace f4m_1411dd0e0

// @f4 0x1411dd180
namespace f4m_1411dd180 {
struct PathBuffer;
struct PathingStream;
struct PathRoot;
struct PathRootRef;

struct PathRootDispatch
{
    void (*destroy)(PathRoot* root, uint32_t flags);
};

struct PathRoot
{
    const PathRootDispatch* dispatchTable;
    volatile long references;
};

struct PathRootRef
{
    PathRoot* root;

    void Attach(const PathRootRef& source)
    {
        root = source.root;
        if (root)
            _InterlockedIncrement(&root->references);
    }

    void Release()
    {
        PathRoot* value = root;
        if (value && !_InterlockedDecrement(&value->references))
            value->dispatchTable->destroy(value, 1);
    }
};

struct PathingStreamDispatch
{
    void* priorSlots[12];
    void (*writeRoot)(PathingStream* stream, PathRootRef* root);
};

struct PathingStream
{
    const PathingStreamDispatch* dispatchTable;
    PathBuffer* buffer;
};

struct PathEntry
{
    uint8_t pathData[0x50];
};

struct PathEntries
{
    PathEntry* entries;
    uint64_t capacity;
    uint32_t count;
};

struct PathSnapshot
{
    PathRootRef root;
    PathEntries entries;
};

PathingStream* FUN_140f3fe10(PathingStream* stream, PathBuffer* buffer);
void FUN_140f3fe30(PathingStream* stream);
void FUN_140d09c70(PathBuffer* buffer, uint32_t count);
void FUN_142503970(const PathEntry* entry, PathingStream* stream);

void FUN_1411dd180(const PathSnapshot* snapshot, PathBuffer* buffer)
{
    {
        PathingStream stream;
        FUN_140f3fe10(&stream, buffer);
        PathRootRef root;
        root.Attach(snapshot->root);
        stream.dispatchTable->writeRoot(&stream, &root);
        root.Release();
        FUN_140f3fe30(&stream);
    }

    PathingStream stream;
    FUN_140f3fe10(&stream, buffer);
    const PathEntries* entries = &snapshot->entries;
    const uint32_t count = entries ? snapshot->entries.count : 0;
    FUN_140d09c70(buffer, count);
    if (count)
    {
        size_t index = 0;
        size_t remaining = count;
        do
        {
            FUN_142503970(&entries->entries[index++], &stream);
        } while (--remaining);
    }
    FUN_140f3fe30(&stream);
}
}   // namespace f4m_1411dd180

// @f4 0x1411dd260
namespace f4m_1411dd260 {
// CombatPathRequestHover::LoadGame  // src: PDB 1.10.155

struct BGSLoadGameBuffer;

// Pathing stream reader over a load-game buffer  // src: PDB 1.10.155
struct PathingStreamLoadGame {
    void* _vftable;
    BGSLoadGameBuffer* pLoadGameBuffer;
};

// One goal of a pathing solution  // src: PDB 1.10.155
struct BSPathingGoal {
    char pad[0x50];
};

// The dynamic array of goals  // src: PDB 1.10.155
struct DestinationArray_t : BSTArrayHeapAllocator, BSTArrayBase {
};

struct CombatPathRequestHover {
    void* spRequest;
    DestinationArray_t DestinationArray;
};

extern void FUN_1411e1d30(CombatPathRequestHover* aThis, BGSLoadGameBuffer* apLoadGameBuffer);
extern void FUN_140f3fa20(PathingStreamLoadGame* aStream, BGSLoadGameBuffer* apLoadGameBuffer);
extern unsigned int FUN_140d06dc0(BGSLoadGameBuffer* apLoadGameBuffer);
extern void FUN_140794d20(DestinationArray_t* aArray, unsigned int aCount);
extern void FUN_142503a00(BSPathingGoal* aGoal, PathingStreamLoadGame* aStream);
extern void FUN_140f3fa40(PathingStreamLoadGame* aStream);

void FUN_1411dd260(CombatPathRequestHover* aThis, BGSLoadGameBuffer* apLoadGameBuffer)
{
    FUN_1411e1d30(aThis, apLoadGameBuffer);
    PathingStreamLoadGame stream;
    FUN_140f3fa20(&stream, apLoadGameBuffer);
    unsigned int count = FUN_140d06dc0(apLoadGameBuffer);
    FUN_140794d20(&aThis->DestinationArray, count);
    if (count != 0) {
        __int64 offset = 0;
        __int64 i = count;
        do {
            FUN_142503a00((BSPathingGoal*)((char*)aThis->DestinationArray.data + offset), &stream);
            offset += 0x50;
        } while (--i != 0);
    }
    FUN_140f3fa40(&stream);
}
}   // namespace f4m_1411dd260

// @f4 0x1411dd2f0
namespace f4m_1411dd2f0 {
void** FUN_1411dd2f0(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_1411dd2f0

// @f4 0x1411dd310
namespace f4m_1411dd310 {
// A pair of a pointer and a 32-bit value copied from another record.
// src: reasoned name
struct Slot {
    void* object;    // +0x00
    uint32_t value;  // +0x08
};

// Clears the pointer and copies the value from the source.  src: reasoned name
extern "C" Slot* FUN_1411dd310(Slot* self, const uint32_t* source)
{
    self->object = NULL;
    self->value = *source;
    return self;
}
}   // namespace f4m_1411dd310

// @f4 0x1411dd330
namespace f4m_1411dd330 {
struct ActionEvent
{
    void* source;
    void* context;
    uint32_t value;
};

struct ActionState
{
    virtual ~ActionState();

    long references;

    void SetEventValue(const uint32_t& value)
    {
        const size_t eventValueOffset = 0x140;
        uint8_t* fields = reinterpret_cast<uint8_t*>(this);
        *reinterpret_cast<uint32_t*>(fields + eventValueOffset) = value;
    }
    void SetEventTag(const uint32_t& sourceId)
    {
        struct Tag
        {
            uint32_t type;
            uint32_t sourceId;

            void Set(const uint32_t& id)
            {
                type = 0x3b;
                sourceId = id;
            }
        };
        const size_t tagOffset = 0x160;
        reinterpret_cast<Tag*>(reinterpret_cast<uint8_t*>(this) + tagOffset)->Set(sourceId);
    }

};

struct ActionOwner
{
    ActionState* GetState() const
    {
        const size_t stateOffset = 0x168;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<ActionState* const*>(fields + stateOffset);
    }
};

struct ActionHandler
{
    ActionOwner* owner;
    uint32_t sourceId;

    void FUN_1411dd330(const ActionEvent& event);
};

void ActionHandler::FUN_1411dd330(const ActionEvent& event)
{
    ActionState* state = owner->GetState();
    if (state)
    {
        _InterlockedIncrement(&state->references);
    }
    state->SetEventValue(event.value);
    state->SetEventTag(sourceId);
    if (_InterlockedDecrement(&state->references) == 0)
    {
        delete state;
    }
}
}   // namespace f4m_1411dd330

// @f4 0x1411dd440
namespace f4m_1411dd440 {
struct Reference;
struct ReferenceSource;
struct ReferencePtr
{
    Reference* value;
};

struct ReferenceSelection
{
    ReferencePtr reference;
    uint32_t handle;
};

void FUN_1411e1d30(ReferencePtr* reference);
bool FUN_140009f10(ReferenceSource* source, uint32_t* handle);

bool FUN_1411dd440(ReferenceSelection* selection, ReferenceSource* source)
{
    FUN_1411e1d30(&selection->reference);
    return FUN_140009f10(source, &selection->handle);
}
}   // namespace f4m_1411dd440

// @f4 0x1411dd480
namespace f4m_1411dd480 {
class DispatchInterface1411dd480_a {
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
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1411dd480(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1411dd480_a*>(arg2)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x144);
    if ((static_cast<uint8_t>((value3 >> 1)) & 1) != 0) {
        return callResult1;
    }
    *reinterpret_cast<uint8_t*>(callResult1 + 0x82) = (*reinterpret_cast<const uint8_t*>(callResult1 + 0x82) | 2);
    return callResult1;
}
}   // namespace f4m_1411dd480

// @f4 0x1411dd4b0
namespace f4m_1411dd4b0 {
// FUN_1411dd4b0: applies this package's data to the actor's process: rebuilds the actor's
// data block from the template (keeping its flag byte), then sets the radius: this one when
// non-negative (else the current one), replaced by the maximum float when not positive.

extern void* DAT_1458cd038;
extern float DAT_142c48d68;

struct ProcessBlock
{
    void FUN_1424891f0(const ProcessBlock* a_other) throw();
    void FUN_1424891c0() throw();

    unsigned char data[0x2b];
};

struct ActorProcess
{
    unsigned char pad00[0x58];
    ProcessBlock block;
    unsigned char blockFlags;
    unsigned char pad84[0x8];
    float radius;
};

class ProcessOwner
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual ActorProcess* GetProcess();
};

struct ProcessTemplateData;

ProcessBlock* FUN_1407688e0(void* a_manager, ProcessBlock* a_out, ProcessTemplateData* a_template) throw();

struct ProcessTemplateData
{
    void FUN_1411dd4b0(ProcessOwner* a_owner);

    unsigned char pad00[0x18];
    float radius;
};

void ProcessTemplateData::FUN_1411dd4b0(ProcessOwner* a_owner)
{
    ActorProcess* process = a_owner->GetProcess();
    ProcessBlock built;
    ProcessBlock* source = FUN_1407688e0(DAT_1458cd038, &built, this);
    unsigned char flags = process->blockFlags;
    process->block.FUN_1424891f0(source);
    process->blockFlags = flags;
    built.FUN_1424891c0();
    float value = radius;
    if (!(value >= 0.0f)) {
        value = process->radius;
    }
    if (!(value > 0.0f)) {
        value = DAT_142c48d68;
    }
    process->radius = value;
}
}   // namespace f4m_1411dd4b0

// @f4 0x1411dd550
namespace f4m_1411dd550 {
extern "C" void FUN_140390f00(void* self);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct BSSimpleList_140853710 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Target_140853710 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
};

extern "C" void FUN_1411dd550(Target_140853710* self, BSSimpleList_140853710* list)
{
    FUN_140390f00(self);
    float value = self->unk18;
    uint32_t newSize = list->unk14 + 4;
    if (newSize > list->unk10) {
        FUN_140d0a110(list, newSize);
    }
    uint32_t index = list->unk14;
    uint8_t* data = reinterpret_cast<uint8_t*>(list->unk08);
    *reinterpret_cast<float*>(data + index) = value;
    list->unk14 = newSize;
}
}   // namespace f4m_1411dd550

// @f4 0x1411dd5b0
namespace f4m_1411dd5b0 {
struct RecordReader;
struct TESForm;

struct FormReference
{
    uint32_t formId;
    uint32_t flags;
    uint32_t revision;
    TESForm* form;
};

struct IndexedFormReference : FormReference
{
    uint32_t index;
};

void FUN_140390fa0(FormReference* reference, RecordReader* reader);
void FUN_140d06e20(RecordReader* reader, void* destination, uint32_t size, uint32_t chunkSize);

void FUN_1411dd5b0(IndexedFormReference* reference, RecordReader* reader)
{
    FUN_140390fa0(reference, reader);
    return FUN_140d06e20(reader, &reference->index, sizeof(reference->index), sizeof(uint32_t));
}
}   // namespace f4m_1411dd5b0

// @f4 0x1411dd5f0
namespace f4m_1411dd5f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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
    virtual void vf12();
    virtual void vf11();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual Object2* vf17();
};

struct Object2
{
    bool pad0[0x82];
    unsigned char m82;
    uint8_t pad83[0xc1];
    unsigned int m144;
    uint8_t pad148[32];
    unsigned char m168;
};

struct Object3
{
    void* m0;
    char pad8[0x8];
    int m10;
};

struct Object4
{
    uint8_t pad0[0x18];
    float m18;
};

extern void* DAT_1458cd038;
void* FUN_1407688e0(void*, void*, void*);
void* FUN_1411dfdf0(void*, void*, float, float) throw();
void* FUN_142488de0(void*, void*);
void* FUN_1424891c0(void*);

void FUN_1411dd5f0(Object3* apArg1, Object* apArg2)
{
    unsigned char tmp[48];
    unsigned char tmp2[48];
    Object2* result = (Object2*)apArg2->vf17();
    if ((((uint8_t)(result->m144 >> 1) & 1)) == 0)
    {
        void* value3 = 0;
        void* value2 = 0;
        if (apArg1->m10 != 0)
        {
            value2 = apArg1->m0;
            value3 = (uint8_t*)value2 + (((unsigned __int64)(uint32_t)apArg1->m10) << 5);
        }
        Object4* cur = (Object4*)value2;
        if ((void*)value2 != (void*)value3)
        {
            do
            {
                float weight;
                weight = cur->m18;
                FUN_1411dfdf0(&result->m168, (FUN_142488de0(tmp2, (FUN_1407688e0(DAT_1458cd038, tmp, cur)))), weight, 0.0f);
                FUN_1424891c0(tmp);
                auto t1 = (uint8_t*)cur;
                cur = (Object4*)(t1 + 0x20);
            } while ((void*)value3 != ((void*)cur));
        }
        (&result->m82)[0] |= 2;
    }
}
}   // namespace f4m_1411dd5f0

// @f4 0x1411dd6f0
namespace f4m_1411dd6f0 {
class BGSSaveGameBuffer;
class BGSWorldLocation;
class CombatPathDestinationLocations;
class BGSSaveGameBuffer {
    friend class CombatPathDestinationLocations;
public:
    void SaveVariableSizedValue(unsigned int);
protected:
    void ExpandBuffer(unsigned int);
};
class BGSWorldLocation {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class CombatPathDestinationLocations {
public:
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411dd6f0
void CombatPathDestinationLocations::SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    float v1;
    int64_t v2;
    uint32_t v3;
    uint64_t v4;
    int64_t v5;

    v5 = 0;
    if (self != (uint8_t *)0x0) {
        v3 = *(uint32_t *)(self + 0x10);
    }
    else {
        v3 = 0;
    }
    ((BGSSaveGameBuffer *)(a1))->SaveVariableSizedValue(v3);
    if (v3 != 0) {
        v4 = (uint64_t)v3;
        do {
            v2 = *(int64_t *)self;
            ((BGSWorldLocation *)((uint8_t *)(v2 + v5)))->SaveGame((BGSSaveGameBuffer *)(a1));
            v1 = *(float *)((uint8_t *)(v2 + v5) + 0x18);
            v3 = *(int *)(a1 + 0x14) + 4;
            if (v3 > *(uint32_t *)(a1 + 0x10)) {
                ((BGSSaveGameBuffer *)(a1))->ExpandBuffer(v3);
            }
            v5 = v5 + 0x20;
            *(float *)((uint64_t)*(uint32_t *)(a1 + 0x14) + *(int64_t *)(a1 + 8)) = v1;
            *(uint32_t *)(a1 + 0x14) = v3;
            v4 = v4 - 1;
        } while (v4 != 0);
    }
    return;
}
}   // namespace f4m_1411dd6f0

// @f4 0x1411dd7a0
namespace f4m_1411dd7a0 {
class BGSLoadGameBuffer;

struct BGSWorldLocation {
    void LoadGame(BGSLoadGameBuffer* buffer);

    uint64_t world;
    uint64_t cell;
    uint64_t position;
};

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* data, unsigned int size, unsigned int count);
};

struct BSTTupleBGSWorldLocationFloatArray {
    struct Element {
        BGSWorldLocation location;
        float value;
    };

    bool SetSize(unsigned int count);

    Element* data;
};

struct CombatPathDestinationLocations : BSTTupleBGSWorldLocationFloatArray {
    void LoadGame(BGSLoadGameBuffer* buffer);
};

// src: PC_PDB_2019 1411dd7a0
void CombatPathDestinationLocations::LoadGame(BGSLoadGameBuffer* buffer)
{
    unsigned int count = buffer->LoadVariableSizedValue();
    SetSize(count);
    for (unsigned int i = 0; i < count; ++i) {
        Element& element = data[i];
        element.location.LoadGame(buffer);
        buffer->LoadDataEndian(&element.value, 4, 4);
    }
}
}   // namespace f4m_1411dd7a0

// @f4 0x1411dd830
namespace f4m_1411dd830 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& pt) throw() : x(pt.x), y(pt.y), z(pt.z) {}
    float x;
    float y;
    float z;
};

class TESWorldSpace;

class BGSWorldLocation
{
public:
    NiPoint3 Location;
    TESWorldSpace* pWorldSpace;
};

template <class T, class U> class BSPointerHandle
{
public:
    BSPointerHandle() throw() : handle(0) {}
    uint32_t handle;
};
template <int A, int B> class BSUntypedPointerHandle {};

class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class AITimer
{
public:
    AITimer() throw() : t0(-3.402823466e+38f), t1(-3.402823466e+38f) {}
    float t0;
    float t1;
};

class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation(const BGSWorldLocation& aLocation, float afRadius) throw() : Location(aLocation), fRadius(afRadius) {}
    BGSWorldLocation Location;
    float fRadius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef(TESObjectREFR* apRef, float afRadius) throw();
    virtual ~CombatPathDestinationRef();
    RefHandle hRef;
    AITimer UpdateRefTimer;
};

// src: PC_PDB_2019 0x1411dd830
CombatPathDestinationRef::CombatPathDestinationRef(TESObjectREFR* apRef, float afRadius) throw()
    : CombatPathDestinationLocation(apRef->GetWorldLocation(), afRadius)
{
    hRef = apRef->GetHandle();
}
}   // namespace f4m_1411dd830

// @f4 0x1411ddaf0
namespace f4m_1411ddaf0 {
class BGSSaveGameBuffer;
class TESObjectREFR;
void FUN_140d0a110(BGSSaveGameBuffer* buffer, uint32_t newSize);

struct BGSWorldLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct AITimer {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSHandleRefObject_1411ddaf0 {
    virtual ~BSHandleRefObject_1411ddaf0();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject_1411ddaf0 handleRef;
};

struct RefHolder_1411ddaf0 {
    TESObjectREFR* ptr;
    void Release() {
        if (ptr) {
            BSHandleRefObject_1411ddaf0* handleObj = &ptr->handleRef;
            if ((_InterlockedDecrement(&handleObj->refCount) & 0x3FF) == 0) {
                handleObj->DeleteThis();
            }
        }
    }
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    uint8_t* buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void SaveFloat(float value) {
        uint32_t newPosition = iBufferPosition + 4;
        if (newPosition > iBufferSize) {
            FUN_140d0a110(this, newPosition);
        }
        *reinterpret_cast<float*>(buffer + iBufferPosition) = value;
        iBufferPosition = newPosition;
    }
};

void FUN_140390f00(const BGSWorldLocation* location, BGSSaveGameBuffer* buffer);
bool FUN_14000ab60(uint32_t* handle, TESObjectREFR** outRef);
void FUN_140d09aa0(BGSSaveGameBuffer* buffer, const TESObjectREFR* form, uint32_t flags);
void FUN_140e8f060(const AITimer* timer, BGSSaveGameBuffer* buffer);


inline void GetRef(uint32_t handle, TESObjectREFR*& outRef) {
    FUN_14000ab60(&handle, &outRef);
}


class CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationRef();
    BGSWorldLocation location;
    float radius;
    uint32_t pad24;
    uint32_t hRef;
    AITimer updateRefTimer;

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411ddaf0
void CombatPathDestinationRef::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {

    FUN_140390f00(&location, apSaveGameBuffer);
    apSaveGameBuffer->SaveFloat(radius);
    {
        __declspec(align(16)) TESObjectREFR* refPtr = 0;
        GetRef(hRef, refPtr);
        RefHolder_1411ddaf0 holder = { refPtr };
        FUN_140d09aa0(apSaveGameBuffer, holder.ptr, 0);
        holder.Release();
    }
    FUN_140e8f060(&updateRefTimer, apSaveGameBuffer);

}
}   // namespace f4m_1411ddaf0

// @f4 0x1411ddbc0
namespace f4m_1411ddbc0 {
// Minimal stand-ins for engine classes not yet provided by include/.
class BGSLoadGameBuffer;
extern "C" void FUN_140390fa0(void* self, BGSLoadGameBuffer* buffer);
extern "C" void FUN_140d06e20(BGSLoadGameBuffer* buffer, void* data, unsigned int size, unsigned int count);
extern "C" bool FUN_140009f10(BGSLoadGameBuffer* buffer, void* handle);
extern "C" void FUN_140e8f110(void* timer, BGSLoadGameBuffer* buffer);

class BGSWorldLocation {
public:
    uint32_t fields[6];          // +0x00 .. +0x18
    uint32_t serializedData;     // +0x18
    uint32_t reserved;           // +0x1c
};

struct CombatPathDestinationLocation : BGSWorldLocation {};

struct AITimer {
    uint32_t fields[3];          // +0x00 .. +0x0c
};

struct BSPointerHandleST {
    uint32_t handle;             // +0x00
};

struct CombatPathDestinationRef {
    void* vtable;                             // +0x00
    CombatPathDestinationLocation location;   // +0x08
    BSPointerHandleST hRef;                   // +0x28
    AITimer UpdateRefTimer;                   // +0x2c
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

void CombatPathDestinationRef::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) // src: PC_PDB_2019 0x1411ddbc0
{
    CombatPathDestinationLocation* loc = &this->location;
    FUN_140390fa0(loc, apLoadGameBuffer);
    FUN_140d06e20(apLoadGameBuffer, &loc->serializedData, 4, 4);
    FUN_140009f10(apLoadGameBuffer, &this->hRef);
    FUN_140e8f110(&this->UpdateRefTimer, apLoadGameBuffer);
}
}   // namespace f4m_1411ddbc0

// @f4 0x1411ddc20
namespace f4m_1411ddc20 {
extern "C" float DAT_14371cc10;
extern "C" void FUN_1410b2710(void* self, float scale, void* out);
extern "C" uint64_t FUN_14040f1d0(void* self);

struct Out_1411ddc20 {
    float x;
    float y;
    float z;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" void FUN_1411ddc20(void* a, float b, void* c, Out_1411ddc20* out)
{
    float tmp[3];
    FUN_1410b2710(c, DAT_14371cc10, tmp);
    uint64_t v = FUN_14040f1d0(c);
    out->x = tmp[0];
    out->y = tmp[1];
    out->z = tmp[2];
    out->unk10 = v;
}
}   // namespace f4m_1411ddc20

// @f4 0x1411dddd0
namespace f4m_1411dddd0 {
// src: modding community
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: modding community
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}
    operator T*() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x1411dddd0
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle; // src: reasoned name for the encoded handle
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Storage
{
};

// src: PC_PDB_2019 0x14000ac90
class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& reference) throw();
};

// src: PC_PDB_2019 0x1411dddd0
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: reasoned name for the array iterator
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* entry) : entry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& rhs) : entry(rhs.entry) {}

    bool operator!=(const BSTArrayIterator& rhs) const { return entry != rhs.entry; }
    BSTArrayIterator& operator++() { ++entry; return *this; }
    T* operator->() const { return entry; }

private:
    T* entry;
};

// src: PC_PDB_2019 0x1411dfdf0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* first = 0;
        if (size)
            first = static_cast<T*>(this->data);
        return iterator(first);
    }
    iterator end()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return iterator(last);
    }

    template <class A1, class A2, class A3>
    uint32_t Add(A1 first, A2 second, A3 third) throw();
};

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 0x142488da0
class BSPathingLocation
{
public:
    BSPathingLocation() throw();
    BSPathingLocation(const BSPathingLocation& location) throw();
    ~BSPathingLocation() throw();

    // src: reasoned names for position, navmesh data, and location flags
    NiPoint3 position;
    const BSNavmeshInfo* navmesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* navmeshes;
    BSPathingCell* cell;
    uint16_t triangle;
    uint8_t flags;
};

// src: PC_PDB_2019 0x1425035e0
class BSPathingGoal
{
public:
    // src: reasoned names for the facing parameters and goal location
    NiPoint3 pointToFace;
    float angleToFace;
    BSPathingLocation location;
};

class CombatPathingLocationWeightedGoal;

// src: PC_PDB_2019 0x1411ed6e0
class CombatPathingRequest
{
public:
    // Unresolved request fields precede the primary goal.
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    BSPathingGoal goal; // src: reasoned name for the primary goal
    // Unresolved request fields between the goal and request flags.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint32_t : 32;
    // src: reasoned name for the flag that selects the base destination request
    uint32_t flags;

    bool UsesSingleDestination() const
    {
        enum { SingleDestinationBit = 1 };
        return static_cast<uint8_t>(flags >> SingleDestinationBit) & 1;
    }
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;

    // src: reasoned name for the weighted locations
    BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator> weightedGoals;

    // src: reasoned name for adding a weighted goal
    void AddGoal(const BSPathingLocation& location, float weight)
    {
        weightedGoals.Add(location, weight, 0.0f);
    }
};

// src: PC_PDB_2019 0x1411dddd0
class CombatPath
{
public:
    // Unresolved virtual slots preceding the pathing request accessor.
    virtual void Unresolved00(), Unresolved01(), Unresolved02(), Unresolved03(), Unresolved04();
    virtual void Unresolved05(), Unresolved06(), Unresolved07(), Unresolved08(), Unresolved09();
    virtual void Unresolved10(), Unresolved11(), Unresolved12(), Unresolved13(), Unresolved14();
    virtual void Unresolved15(), Unresolved16();
    virtual CombatPathingRequest* GetRequest(); // src: reasoned name for the request accessor
};

// src: PC_PDB_2019 0x140768620
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* reference) throw();
};

extern Pathing* DAT_1458cd038;

// src: PC_PDB_2019 0x1411dd8d0
class CombatPathDestinationRef
{
public:
    void SetupRequest(CombatPath* apPath);

private:
    // Unresolved members of the single-reference destination.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
};

// src: PC_PDB_2019 0x1411dddd0
class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    void SetupRequest(CombatPath* apPath);

private:
    typedef BSTTuple<BSPointerHandle<TESObjectREFR>, float> WeightedReference;
    typedef BSTArray<WeightedReference, BSTArrayHeapAllocator> References;
    References ReferenceArray;
};

// src: PC_PDB_2019 0x1411dddd0
void CombatPathDestinationRefs::SetupRequest(CombatPath* apPath)
{
    CombatPathingRequest* request = apPath->GetRequest();
    if (!request->UsesSingleDestination())
    {
        References::iterator&& entry = ReferenceArray.begin();
        const References::iterator end = ReferenceArray.end();
        for (; entry != end; ++entry)
        {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(entry->first, spref);
            if (TESObjectREFR* reference = spref)
            {
                const float weight = entry->second;
                request->AddGoal(DAT_1458cd038->MakePathingLocation(reference), weight);
                reference->DecRefCount();
            }
            else
            {
                request->AddGoal(BSPathingLocation(), -1.0f);
            }
        }
        request->goal.location.flags |= 2;
    }
    else
    {
        CombatPathDestinationRef::SetupRequest(apPath);
    }
}
}   // namespace f4m_1411dddd0
