// src/f4staging/f4blk_1407e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1407e5040
namespace f4m_1407e5040 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1407e5040(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407e5040

// @f4 0x1407e5090
namespace f4m_1407e5090 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1407e5090(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407e5090

// @f4 0x1407e50e0
namespace f4m_1407e50e0 {
// src: PC_PDB_2019 0x1407e50e0 (declaration types; members are read and written at byte offsets)

void FUN_1407e50e0(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    if (((uint16_t)0x0 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)(0 + 0x1);
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        v0 = 0;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8)) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
        v0 = *(uint64_t*)(self + 0xb8);
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8)) = (uint8_t)(0 + 0x1);
    if (((uint16_t)(0 + 0x1) >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x2;
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x1) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x1) = (uint8_t)(0 + 0x1);
    if (((uint16_t)0x2 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x3;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x2) != (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0xffff);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x2) = (uint8_t)0x0;
    if (((uint16_t)0x3 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x4;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x3) != (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0xffff);
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x3) = (uint8_t)0x0;
    if (((uint16_t)0x4 >= *(uint16_t*)(self + 0xc2))) {
        *(uint16_t*)(self + 0xc2) = (uint16_t)0x5;
        *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        v1 = 5;
    } else {
        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x4) == (uint8_t)0x0)) {
            *(uint16_t*)(self + 0xc4) = (uint16_t)(*(uint16_t*)(self + 0xc4) + (uint16_t)0x1);
        }
        v1 = *(uint64_t*)(self + 0xb8);
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xb8) + 0x4) = (uint8_t)0x1;
    *(uint8_t*)(self + 0x168) = (uint8_t)0x1;
}
}   // namespace f4m_1407e50e0

// @f4 0x1407e5200
namespace f4m_1407e5200 {
struct FlagState_1407e5200
{
    uint8_t unk000[0xb8];      
    uint8_t* flags;            
    uint16_t unkC0;            
    uint16_t lastSet;          
    uint16_t count;            
    uint8_t unkC6[0x168 - 0xc6];
    uint8_t unk168;            
};

static inline void SetFlag_1407e5200(FlagState_1407e5200* state, uint16_t index)
{
    if (index >= state->lastSet) {
        state->lastSet = index + 1;
        ++state->count;
    } else if (state->flags[index] == 0) {
        ++state->count;
    }
    state->flags[index] = 1;
}

static inline void ClearFlag_1407e5200(FlagState_1407e5200* state, uint16_t index)
{
    if (index >= state->lastSet) {
        state->lastSet = index + 1;
    } else if (state->flags[index] != 0) {
        --state->count;
    }
    state->flags[index] = 0;
}

void FUN_1407e5200(FlagState_1407e5200* state)
{
    SetFlag_1407e5200(state, 0);
    SetFlag_1407e5200(state, 1);
    SetFlag_1407e5200(state, 2);
    ClearFlag_1407e5200(state, 3);
    ClearFlag_1407e5200(state, 4);
    state->unk168 = 0;
}
}   // namespace f4m_1407e5200

// @f4 0x1407e5340
namespace f4m_1407e5340 {
// A holder whose 32-bit field at 0x60 is read here.
struct UnkHolder_1407e5340
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
};

// Returns the holder's field at 0x60.
uint32_t FUN_1407e5340(const UnkHolder_1407e5340* object)
{
    return object->unk60;
}
}   // namespace f4m_1407e5340

// @f4 0x1407e5350
namespace f4m_1407e5350 {
// FUN_1407e5350: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1407e5350 {
    uint64_t* data;  // 00

    uint64_t* FUN_1407e5350(uint32_t a_index);
};

uint64_t* Object_1407e5350::FUN_1407e5350(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1407e5350

// @f4 0x1407e5360
namespace f4m_1407e5360 {
// FUN_1407e5360: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1407e5360 {
    uint64_t* data;  // 00

    uint64_t* FUN_1407e5360(uint32_t a_index);
};

uint64_t* Object_1407e5360::FUN_1407e5360(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1407e5360

// @f4 0x1407e5370
namespace f4m_1407e5370 {
// FUN_1407e5370: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1407e5370 {
    uint64_t* data;  // 00

    uint64_t* FUN_1407e5370(uint32_t a_index);
};

uint64_t* Object_1407e5370::FUN_1407e5370(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1407e5370

// @f4 0x1407e5380
namespace f4m_1407e5380 {
// FUN_1407e5380: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1407e5380 {
    uint64_t* data;  // 00

    uint64_t* FUN_1407e5380(uint32_t a_index);
};

uint64_t* Object_1407e5380::FUN_1407e5380(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1407e5380

// @f4 0x1407e5390
namespace f4m_1407e5390 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint8_t FUN_1407e5390(int64_t *argument1,uint32_t *argument2,uint64_t *argument3)
{
  uint64_t *value1;
  uint64_t value2;
  uint64_t value3;
  uint32_t buffer8 [2];
  uint32_t buffer10 [2];

  buffer8[0] = *argument2;
  value3 = ((Callback2R)(*(uint64_t *)(*argument1 + 8)))((uint64_t)(argument1), (uint64_t)(buffer8));
  value1 = *(uint64_t **)(argument1[2] + (value3 & 0xffffffff) * 8);
  while( true ) {
    if (value1 == (uint64_t *)0x0) {
      return (uint8_t)(value3 & 0xffffffffffffff00);
    }
    buffer8[0] = *(uint32_t *)(value1 + 1);
    buffer10[0] = *argument2;
    value3 = ((Callback3R)(*(uint64_t *)(*argument1 + 0x10)))((uint64_t)(argument1), (uint64_t)(buffer10), (uint64_t)(buffer8));
    if ((char)value3 != '\0') break;
    value1 = (uint64_t *)*value1;
  }
  value2 = value1[2];
  *argument3 = value2;
  return (1);
}
}   // namespace f4m_1407e5390

// @f4 0x1407e54f0
namespace f4m_1407e54f0 {
struct TreeNode_1407e54f0 {
    TreeNode_1407e54f0* next;      
    uint32_t key;                  
    uint32_t unk0C;                
    void* value;                   
    uint64_t unk18;                
};

struct FreeNodeList_1407e54f0 {
    virtual void unk00();
    virtual void* unk08(uint32_t* key);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();

    uint32_t capacity;             
    uint32_t unk04;                
    TreeNode_1407e54f0** buckets;  
};

void FUN_1407e54f0(FreeNodeList_1407e54f0* list, TreeNode_1407e54f0** cursorSlot, uint32_t* outKey, void** outValue)
{
    TreeNode_1407e54f0* node = *cursorSlot;
    *outKey = node->key;
    *outValue = node->value;

    TreeNode_1407e54f0* next = node->next;
    if (next != 0)
    {
        *cursorSlot = next;
        return;
    }

    uint32_t key = node->key;
    uint32_t index = (uint32_t)list->unk08(&key) + 1;
    uint32_t capacity = list->capacity;

    for (; index < capacity; ++index)
    {
        TreeNode_1407e54f0* bucket = list->buckets[index];
        if (bucket != 0)
        {
            *cursorSlot = bucket;
            return;
        }
    }

    *cursorSlot = 0;
}
}   // namespace f4m_1407e54f0

// @f4 0x1407e5670
namespace f4m_1407e5670 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a57a20;
extern SingletonSource DAT_145a57b40;
Singleton* FUN_1407d3150(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407e5670()
{
    if (!DAT_145a57a20)
        DAT_145a57a20 = FUN_1407d3150(&DAT_145a57b40);
}
}   // namespace f4m_1407e5670

// @f4 0x1407e56a0
namespace f4m_1407e56a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a57a20;
extern SingletonSource DAT_145a57b40;
Singleton* FUN_1407d3150(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407e56a0()
{
    if (!DAT_145a57a20)
        DAT_145a57a20 = FUN_1407d3150(&DAT_145a57b40);
}
}   // namespace f4m_1407e56a0

// @f4 0x1407e56d0
namespace f4m_1407e56d0 {
bool FUN_1407e56d0(const uint32_t& first, const uint32_t& second, const uint32_t& third)
{
    return second == third;
}
}   // namespace f4m_1407e56d0

// @f4 0x1407e56e0
namespace f4m_1407e56e0 {
// FUN_1407e56e0: returns the byte at +0xB2.
// src: reasoned (name unknown)
struct Object_1407e56e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint16_t unkB0;  // B0
    uint8_t  value;  // B2

    uint8_t FUN_1407e56e0();
};

uint8_t Object_1407e56e0::FUN_1407e56e0()
{
    return value;
}
}   // namespace f4m_1407e56e0

// @f4 0x1407e56f0
namespace f4m_1407e56f0 {
// Reasoned: the bucket of a 32-bit key (key modulo the bucket count at 0x08).
struct FUN_1407e56f0_Table
{
    uint32_t FUN_1407e56f0(const uint32_t& key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t FUN_1407e56f0_Table::FUN_1407e56f0(const uint32_t& key) const
{
    return (uint32_t)((uint64_t)key % (uint64_t)bucketCount);
}
}   // namespace f4m_1407e56f0

// @f4 0x1407e5700
namespace f4m_1407e5700 {
extern void* DAT_145a57a20;
void FUN_1407d3210(void*);

void FUN_1407e5700()
{
    if (DAT_145a57a20 != 0)
    {
        FUN_1407d3210(DAT_145a57a20);
        DAT_145a57a20 = 0;
    }
}
}   // namespace f4m_1407e5700

// @f4 0x1407e5730
namespace f4m_1407e5730 {
extern void* DAT_145a57a20;
void FUN_1407d3210(void*);

void FUN_1407e5730()
{
    if (DAT_145a57a20 != 0)
    {
        FUN_1407d3210(DAT_145a57a20);
        DAT_145a57a20 = 0;
    }
}
}   // namespace f4m_1407e5730

// @f4 0x1407e5760
namespace f4m_1407e5760 {
struct NiPointerTESWaterDisplacement;  // NiPointer<TESWaterDisplacement>

// BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator>
struct NiPointerTESWaterDisplacementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterDisplacementArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESWaterDisplacement>) */);
}
}   // namespace f4m_1407e5760

// @f4 0x1407e5790
namespace f4m_1407e5790 {
struct NiPointerTESWaterNormals;  // NiPointer<TESWaterNormals>

// BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator>
struct NiPointerTESWaterNormalsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterNormalsArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESWaterNormals>) */);
}
}   // namespace f4m_1407e5790

// @f4 0x1407e57c0
namespace f4m_1407e57c0 {
struct NiPointerTESWaterObject;  // NiPointer<TESWaterObject>

// BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>
struct NiPointerTESWaterObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterObjectArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESWaterObject>) */);
}
}   // namespace f4m_1407e57c0

// @f4 0x1407e57f0
namespace f4m_1407e57f0 {
struct NiPointerTESWaterReflections;  // NiPointer<TESWaterReflections>

// BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator>
struct NiPointerTESWaterReflectionsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESWaterReflectionsArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<TESWaterReflections>) */);
}
}   // namespace f4m_1407e57f0

// @f4 0x1407e5820
namespace f4m_1407e5820 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void* FUN_141bb7450(void*) throw();

void FUN_1407e5820(Object* apArg1)
{
    FUN_141bb7450(&apArg1->m18);
}
}   // namespace f4m_1407e5820

// @f4 0x1407e5830
namespace f4m_1407e5830 {
// Holds the value this accessor returns.
struct Holder_1407e5830
{
    uint64_t unk00; // 00
    uint32_t value; // 08
};

// Returns the held value.
uint32_t FUN_1407e5830(Holder_1407e5830* self)
{
    return self->value;
}
}   // namespace f4m_1407e5830

// @f4 0x1407e5840
namespace f4m_1407e5840 {
struct Flags
{
	char pad00[0x108];
	unsigned int uiFlags;
};

unsigned int FUN_1407e5840(const Flags* apThis)
{
	return static_cast<unsigned int>((static_cast<unsigned __int64>(apThis->uiFlags) >> 11) & 0x1);
}
}   // namespace f4m_1407e5840

// @f4 0x1407e5850
namespace f4m_1407e5850 {
// src: reasoned name

extern unsigned char DAT_145a57b40[];

void* FUN_1407e5850()
{
    return DAT_145a57b40;
}
}   // namespace f4m_1407e5850

// @f4 0x1407e5860
namespace f4m_1407e5860 {
extern uint32_t DAT_14378e3a8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the 32-bit global 0x14378e3a8.
uint32_t FUN_1407e5860()
{
    return DAT_14378e3a8;
}
}   // namespace f4m_1407e5860

// @f4 0x1407e5870
namespace f4m_1407e5870 {
// src: reasoned - reads an indexed float after thirty-two leading elements.
float GetIndexedFloat32(const float* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 32];
}
}   // namespace f4m_1407e5870

// @f4 0x1407e5880
namespace f4m_1407e5880 {
extern void* DAT_1458d0ab0;

bool FUN_1407e5880()
{
    return DAT_1458d0ab0 != 0;
}
}   // namespace f4m_1407e5880

// @f4 0x1407e5890
namespace f4m_1407e5890 {
extern void* DAT_145a57a20;

void* FUN_1407e5890()
{
    return DAT_145a57a20;
}
}   // namespace f4m_1407e5890

// @f4 0x1407e58a0
namespace f4m_1407e58a0 {
extern void* DAT_145a57a20;

void* FUN_1407e58a0()
{
    return DAT_145a57a20;
}
}   // namespace f4m_1407e58a0

// @f4 0x1407e58b0
namespace f4m_1407e58b0 {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* FUN_1407e58b0(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e58b0

// @f4 0x1407e58c0
namespace f4m_1407e58c0 {
uintptr_t FUN_1407e58c0(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_1407e58c0

// @f4 0x1407e58d0
namespace f4m_1407e58d0 {
// FUN_1407e58d0: returns the float at +0x130.
// src: reasoned (name unknown)
struct Object_1407e58d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    float    value;  // 130

    float FUN_1407e58d0();
};

float Object_1407e58d0::FUN_1407e58d0()
{
    return value;
}
}   // namespace f4m_1407e58d0

// @f4 0x1407e58e0
namespace f4m_1407e58e0 {
// FUN_1407e58e0: returns the float at +0x134.
// src: reasoned (name unknown)
struct Object_1407e58e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint32_t unk130;  // 130
    float    value;  // 134

    float FUN_1407e58e0();
};

float Object_1407e58e0::FUN_1407e58e0()
{
    return value;
}
}   // namespace f4m_1407e58e0

// @f4 0x1407e58f0
namespace f4m_1407e58f0 {
// FUN_1407e58f0: returns the float at +0x138.
// src: reasoned (name unknown)
struct Object_1407e58f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    float    value;  // 138

    float FUN_1407e58f0();
};

float Object_1407e58f0::FUN_1407e58f0()
{
    return value;
}
}   // namespace f4m_1407e58f0

// @f4 0x1407e5900
namespace f4m_1407e5900 {
// FUN_1407e5900: returns the float at +0x13C.
// src: reasoned (name unknown)
struct Object_1407e5900 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint32_t unk138;  // 138
    float    value;  // 13C

    float FUN_1407e5900();
};

float Object_1407e5900::FUN_1407e5900()
{
    return value;
}
}   // namespace f4m_1407e5900

// @f4 0x1407e5910
namespace f4m_1407e5910 {
// FUN_1407e5910: returns the float at +0x140.
// src: reasoned (name unknown)
struct Object_1407e5910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    float    value;  // 140

    float FUN_1407e5910();
};

float Object_1407e5910::FUN_1407e5910()
{
    return value;
}
}   // namespace f4m_1407e5910

// @f4 0x1407e5920
namespace f4m_1407e5920 {
// FUN_1407e5920: returns the float at +0x144.
// src: reasoned (name unknown)
struct Object_1407e5920 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t unk140;  // 140
    float    value;  // 144

    float FUN_1407e5920();
};

float Object_1407e5920::FUN_1407e5920()
{
    return value;
}
}   // namespace f4m_1407e5920

// @f4 0x1407e5930
namespace f4m_1407e5930 {
struct Obj {
    char m_pad_0x0[0x158];
    void* m_value;
};

void* FUN_1407e5930(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e5930

// @f4 0x1407e5940
namespace f4m_1407e5940 {
// FUN_1407e5940: returns the byte at +0x200.
// src: reasoned (name unknown)
struct Object_1407e5940 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint8_t  value;  // 200

    uint8_t FUN_1407e5940();
};

uint8_t Object_1407e5940::FUN_1407e5940()
{
    return value;
}
}   // namespace f4m_1407e5940

// @f4 0x1407e5950
namespace f4m_1407e5950 {
// FUN_1407e5950: returns the byte at +0xCC.
// src: reasoned (name unknown)
struct Object_1407e5950 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint32_t unkC8;  // C8
    uint8_t  value;  // CC

    uint8_t FUN_1407e5950();
};

uint8_t Object_1407e5950::FUN_1407e5950()
{
    return value;
}
}   // namespace f4m_1407e5950

// @f4 0x1407e5960
namespace f4m_1407e5960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_1407e5960(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1407e5960

// @f4 0x1407e5970
namespace f4m_1407e5970 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t unk68;
};

void* FUN_1407e5970(UnkObject* self) {
    return &self->unk68;
}
}   // namespace f4m_1407e5970

// @f4 0x1407e5980
namespace f4m_1407e5980 {
struct Record_1407e5980
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    float value;
};
float FUN_1407e5980(const Record_1407e5980* record)
{
    return record->value;
}
}   // namespace f4m_1407e5980

// @f4 0x1407e5990
namespace f4m_1407e5990 {
// FUN_1407e5990: returns the float at +0xE0.
// src: reasoned (name unknown)
struct Object_1407e5990 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    float    value;  // E0

    float FUN_1407e5990();
};

float Object_1407e5990::FUN_1407e5990()
{
    return value;
}
}   // namespace f4m_1407e5990

// @f4 0x1407e59a0
namespace f4m_1407e59a0 {
float FUN_1407e59a0(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}
}   // namespace f4m_1407e59a0

// @f4 0x1407e59b0
namespace f4m_1407e59b0 {
// FUN_1407e59b0: returns the byte at +0x138.
// src: reasoned (name unknown)
struct Object_1407e59b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint8_t  value;  // 138

    uint8_t FUN_1407e59b0();
};

uint8_t Object_1407e59b0::FUN_1407e59b0()
{
    return value;
}
}   // namespace f4m_1407e59b0

// @f4 0x1407e59c0
namespace f4m_1407e59c0 {
struct Obj {
    char m_pad_0x0[0x1f8];
    void* m_value;
};

void* FUN_1407e59c0(Obj* self) { return self->m_value; }
}   // namespace f4m_1407e59c0

// @f4 0x1407e59d0
namespace f4m_1407e59d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_1407e59d0(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1407e59d0

// @f4 0x1407e59e0
namespace f4m_1407e59e0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1407e59e0(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1407e59e0

// @f4 0x1407e5a00
namespace f4m_1407e5a00 {
// FUN_1407e5a00: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a00 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a00 {
    uint64_t unk00;  // 00

    void FUN_1407e5a00(Inner_1407e5a00* a_object);
};

void Object_1407e5a00::FUN_1407e5a00(Inner_1407e5a00* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a00

// @f4 0x1407e5a20
namespace f4m_1407e5a20 {
// FUN_1407e5a20: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a20 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a20 {
    uint64_t unk00;  // 00

    void FUN_1407e5a20(Inner_1407e5a20* a_object);
};

void Object_1407e5a20::FUN_1407e5a20(Inner_1407e5a20* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a20

// @f4 0x1407e5a40
namespace f4m_1407e5a40 {
// FUN_1407e5a40: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a40 {
    uint64_t unk00;  // 00

    void FUN_1407e5a40(Inner_1407e5a40* a_object);
};

void Object_1407e5a40::FUN_1407e5a40(Inner_1407e5a40* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a40

// @f4 0x1407e5a60
namespace f4m_1407e5a60 {
// FUN_1407e5a60: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a60 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a60 {
    uint64_t unk00;  // 00

    void FUN_1407e5a60(Inner_1407e5a60* a_object);
};

void Object_1407e5a60::FUN_1407e5a60(Inner_1407e5a60* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a60

// @f4 0x1407e5a80
namespace f4m_1407e5a80 {
// FUN_1407e5a80: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1407e5a80 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1407e5a80 {
    uint64_t unk00;  // 00

    void FUN_1407e5a80(Inner_1407e5a80* a_object);
};

void Object_1407e5a80::FUN_1407e5a80(Inner_1407e5a80* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1407e5a80

// @f4 0x1407e5aa0
namespace f4m_1407e5aa0 {
struct HashEntry
{
    HashEntry* next;
};

struct HashTable
{
    virtual void Destroy(uint32_t flags);
    virtual uint32_t Hash(const void* key);
    virtual bool KeysEqual(const void* first, const void* second);
    virtual void SetEntry(HashEntry* entry);
    virtual void ClearEntry(HashEntry* entry);
    virtual HashEntry* CreateEntry();
    virtual void DeleteEntry(HashEntry* entry);

    uint32_t bucketCount;
    HashEntry** buckets;
    uint32_t entryCount;

    void FUN_1407e5aa0();
};

void HashTable::FUN_1407e5aa0()
{
    for (uint32_t bucket = 0; bucket < bucketCount; ++bucket)
    {
        while (buckets[bucket])
        {
            HashEntry* entry = buckets[bucket];
            buckets[bucket] = entry->next;
            ClearEntry(entry);
            DeleteEntry(entry);
        }
    }
    entryCount = 0;
}
}   // namespace f4m_1407e5aa0

// @f4 0x1407e5b50
namespace f4m_1407e5b50 {
// Stand-in for the node and owner (Q5 flagged until include/ has the classes).
struct Node1407e5b50 {
    Node1407e5b50* next;   // +0x00
    void* unk08;           // +0x08
    uint32_t f10;          // +0x10
};

class Owner1407e5b50 {
public:
    Node1407e5b50* head;    // +0x00
    void* f08;              // +0x08
    uint32_t f10;           // +0x10

    void FUN_1407e5b50();
};

extern void FUN_141bb7480(uint32_t*, Node1407e5b50*);

void Owner1407e5b50::FUN_1407e5b50()
{
    Node1407e5b50* node = head;
    while (node) {
        Node1407e5b50* cur = node;
        node = node->next;
        cur->f10 = 0;
        FUN_141bb7480(&f10, cur);
    }
    f10 = 0;
    head = 0;
    f08 = 0;
}
}   // namespace f4m_1407e5b50

// @f4 0x1407e5bb0
namespace f4m_1407e5bb0 {
// FUN_1407e5bb0: 276 bytes.
// Real name (PC_PDB_2019): NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData * __ptr64>::RemoveAt
// Declaration: bool NiTMapBase<NiTPointerAllocator<unsigned __int64>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData*>::RemoveAt(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > key)
// Decorated: ?RemoveAt@?$NiTMapBase@V?$NiTPointerAllocator@_K@@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@PEAVWadingWaterData@@@@QEAA_NV?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@@Z
// Original source file: Shared/Water/TESWater.cpp
// Tag it: // src: PC_PDB_2019 0x1407e5bb0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1407e5bb0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

template <class T>
class NiTPointerAllocator {
};

template <int IndexBits, int RefBits>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;

    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
};

class Actor;

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class WadingWaterData;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

template <class Allocator, class Key, class Value>
class NiTMapBase {
public:
    typedef NiTMapItem<Key, Value> value_type;

    class AntiBloatAllocator : public Allocator {
    public:
        unsigned int size;
    };

    virtual ~NiTMapBase() {}
    virtual unsigned int hash_function(Key key) const = 0;
    virtual bool key_eq(Key lhs, Key rhs) const = 0;
    virtual void assign_value(value_type* value, Key key, Value mapped) = 0;
    virtual void clear_value(value_type* value) = 0;
    virtual value_type* malloc_value() = 0;
    virtual void free_value(value_type* value) = 0;

    bool FUN_1407e5bb0(Key key);

private:
    unsigned int m_uiHashSize;
    value_type** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef NiTMapBase<NiTPointerAllocator<unsigned __int64>, ActorHandle, WadingWaterData*> WadingWaterMap;

// src: PC_PDB_2019 0x1407e5bb0
template <>
bool WadingWaterMap::FUN_1407e5bb0(ActorHandle key)
{
    unsigned int bucket = hash_function(key);
    value_type* item = m_ppkHashTable[bucket];
    if (item == 0)
        return false;

    if (key_eq(key, item->first)) {
        m_ppkHashTable[bucket] = item->next;
        clear_value(item);
        free_value(item);
        --m_kAllocator.size;
        return true;
    }

    value_type* previous = item;
    item = item->next;
    while (item != 0) {
        if (key_eq(key, item->first)) {
            previous->next = item->next;
            clear_value(item);
            free_value(item);
            --m_kAllocator.size;
            return true;
        }
        previous = item;
        item = item->next;
    }
    return false;
}
}   // namespace f4m_1407e5bb0

// @f4 0x1407e5cd0
namespace f4m_1407e5cd0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

// A BSTArray of counted pointers.
struct PointerArray_1407e5cd0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_1407e5cd0(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1407e5cd0::FUN_1407e5cd0(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1407e5cd0

// @f4 0x1407e5d70
namespace f4m_1407e5d70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

// A BSTArray of counted pointers.
struct PointerArray_1407e5d70 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_1407e5d70(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1407e5d70::FUN_1407e5d70(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1407e5d70

// @f4 0x1407e5e10
namespace f4m_1407e5e10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

// A BSTArray of counted pointers.
struct PointerArray_1407e5e10 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_1407e5e10(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1407e5e10::FUN_1407e5e10(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1407e5e10

// @f4 0x1407e5eb0
namespace f4m_1407e5eb0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

// A BSTArray of counted pointers.
struct PointerArray_1407e5eb0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_1407e5eb0(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_1407e5eb0::FUN_1407e5eb0(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_1407e5eb0

// @f4 0x1407e5f70
namespace f4m_1407e5f70 {
struct NiPointerBSMultiBoundAABB;  // NiPointer<BSMultiBoundAABB>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>
struct NiPointerBSMultiBoundAABBArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiPointerBSMultiBoundAABBArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(NiPointer<BSMultiBoundAABB>) */);
}
}   // namespace f4m_1407e5f70
