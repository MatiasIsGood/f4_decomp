// src/f4staging/f4blk_141140000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x14114d000
namespace f4m_14114d000 {
struct TESForm; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct BGSLoadGameBuffer; // src: PDB 1.10.155

// Load a uint32 form ID from the save buffer // src: PDB 1.10.155
int8_t FUN_140d06bc0(void *apLoadGameBuffer, uint32_t *outFormID);

// Look up a TESForm pointer by numeric form ID // src: PDB 1.10.155
TESForm * FUN_140152c90(uint32_t formID);

// Runtime dynamic cast helper // src: reasoned
TESObjectREFR * FUN_142936c62(void *obj, void *unused1, void *srcType, void *dstType, uint32_t unused2);

// The blackboard value holds the referenced object followed by its AITimeStamp // src: PDB 1.10.155
struct CombatBlackboardValue
{
    TESObjectREFR *object;
    float timeStamp;
};

// Load an AITimeStamp from the save buffer // src: PDB 1.10.155
void FUN_140e8f200(void *thisPtr, void *apLoadGameBuffer);

// RTTI type descriptors
extern void * DAT_1436cb140; // TESForm RTTI Type Descriptor
extern void * DAT_1436cb328; // TESObjectREFR RTTI Type Descriptor

// CombatBlackboardMember<CombatBlackboardMemberBase,BSTTuple<TESObjectREFR*,AITimeStamp>>::LoadObject  // src: PDB 1.10.155
void CombatBlackboardMember_LoadObject(void *thisPtr, void *apLoadGameBuffer, CombatBlackboardValue *apObject)
{
    TESForm *form;
    {
        uint32_t formID = 0;
        FUN_140d06bc0(apLoadGameBuffer, &formID);
        form = FUN_140152c90(formID);
    }
    apObject->object = FUN_142936c62(form, 0, (void *)&DAT_1436cb140, (void *)&DAT_1436cb328, 0);
    return FUN_140e8f200(&apObject->timeStamp, apLoadGameBuffer);
}
}   // namespace f4m_14114d000

// @f4 0x14114d090
namespace f4m_14114d090 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_14114d090(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14114d090

// @f4 0x14114d0a0
namespace f4m_14114d0a0 {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* FUN_14114d0a0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14114d0a0

// @f4 0x14114d0b0
namespace f4m_14114d0b0 {
struct FUN_141020900_Base {
    
    
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* FUN_14114d0b0(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace f4m_14114d0b0

// @f4 0x14114d0c0
namespace f4m_14114d0c0 {
struct FUN_141020900_Base {
    
    
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* FUN_14114d0c0(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace f4m_14114d0c0

// @f4 0x14114d0d0
namespace f4m_14114d0d0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14114d0d0(Obj* self) { return (Obj*)((char*)self + 0x168); }
}   // namespace f4m_14114d0d0

// @f4 0x14114d0e0
namespace f4m_14114d0e0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142bec4f0();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_14114d0e0 {
    SingletonArray_14114d0e0() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad95c8;
extern uint32_t DAT_145ad95f0;
extern SingletonArray_14114d0e0 DAT_145ad95d0;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_14114d0e0* GetSingletonArray_14114d0e0()
{
    long state = DAT_145ad95c8;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad95c8, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad95c8;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad95f0 & 1)) {
        DAT_145ad95f0 |= 1;
        DAT_145ad95d0.SingletonArray_14114d0e0::SingletonArray_14114d0e0();
        FUN_142936bcc(FUN_142bec4f0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad95c8 = 2;
    }
    return &DAT_145ad95d0;
}
}   // namespace f4m_14114d0e0

// @f4 0x14114d1f0
namespace f4m_14114d1f0 {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee,CombatPathingSearchPolicyStandard> >::Queue  // src: PDB 1.10.155

// The intrusive-refcounted pathing request; its first word is the vtable.  // src: PDB 1.10.155
struct CombatPathRequest
{
    void** __vftable;            // +0x00
    volatile long m_uiRefCount;  // +0x08
};

// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathRequestPtr
{
    CombatPathRequest* pPtr;     // +0x00
};

// The owning request whose first member is the smart pointer.  // src: PDB 1.10.155
struct CombatPathRequestOwner
{
    PathRequestPtr spRequest;    // +0x00
};

extern unsigned __int64 DAT_145a5c770;

// CombatPathManager::QueuePath  // src: PDB 1.10.155
bool __fastcall FUN_1411de900(unsigned __int64 manager, void* path, const PathRequestPtr* request);

// CombatPathRequest<...>::Queue  // src: PDB 1.10.155
bool __fastcall FUN_14114d1f0(CombatPathRequestOwner* self, void* apPath)
{
    PathRequestPtr request;
    request.pPtr = self->spRequest.pPtr;

    if (request.pPtr != nullptr)
        _InterlockedIncrement(&request.pPtr->m_uiRefCount);

    bool queued = FUN_1411de900(DAT_145a5c770, apPath, &request);

    CombatPathRequest* released = request.pPtr;
    if (released != nullptr && _InterlockedDecrement(&released->m_uiRefCount) == 0)
        ((void(__fastcall*)(CombatPathRequest*, int))released->__vftable[0])(released, 1);

    return queued;
}
}   // namespace f4m_14114d1f0

// @f4 0x14114d240
namespace f4m_14114d240 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_14114d240(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_14114d240

// @f4 0x14114d2a0
namespace f4m_14114d2a0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_14114d2a0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_14114d2a0

// @f4 0x14114d300
namespace f4m_14114d300 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_14114d300(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_14114d300

// @f4 0x14114d360
namespace f4m_14114d360 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_14114d360(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_14114d360

// @f4 0x14114d3f0
namespace f4m_14114d3f0 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_14114db20(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_14114d3f0(void* unused, LookupSource* source, void* arg)
{
    FUN_14114db20(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_14114d3f0

// @f4 0x14114d410
namespace f4m_14114d410 {
// Reasoned: a growable byte buffer a save writes into.
struct FUN_14114d410_Buffer
{
    void FUN_140d0a110(uint32_t capacity); // grows the buffer

    void WriteFloat(float value)
    {
        uint32_t newSize = size + 4;
        if (newSize > capacity)
            FUN_140d0a110(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint64_t unk00;
    uint8_t* data;     // 0x08
    uint32_t capacity; // 0x10
    uint32_t size;     // 0x14
};

// The current record (a float at 0x18).
struct FUN_14114d410_Record
{
    void FUN_14114db20(FUN_14114d410_Buffer* buffer);
    void FUN_140390f00(FUN_14114d410_Buffer* buffer);

    uint8_t unk00[0x18];
    float   value; // 0x18
};

struct FUN_14114d410_Records
{
    uint8_t* data;    // 0x00
    uint8_t  unk08[0x118];
    uint32_t current; // 0x120
};

// Reasoned: a save handler that does not use its own state: writes the current record, then its float.
struct FUN_14114d410_Handler
{
    void FUN_14114d410(FUN_14114d410_Records* records, FUN_14114d410_Buffer* buffer);
};

void FUN_14114d410_Handler::FUN_14114d410(FUN_14114d410_Records* records, FUN_14114d410_Buffer* buffer)
{
    FUN_14114d410_Record* record = reinterpret_cast<FUN_14114d410_Record*>(records->data + records->current);
    record->FUN_14114db20(buffer);
    record->FUN_140390f00(buffer);
    buffer->WriteFloat(record->value);
}
}   // namespace f4m_14114d410

// @f4 0x14114d480
namespace f4m_14114d480 {
// Per-node storage: the entry table base and the index of the selected entry.
struct CombatBehaviorNodeData {
    void* entries;          // +0x00
    char pad[0x118];
    uint32_t entryIndex;    // +0x120
};

extern "C" void FUN_14116d6a0(void* entry, void* array);

// FUN_14114d480: CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>
// virtual function slot 6.  Appends the node's selected entry to the given array.
void FUN_14114d480(void*, CombatBehaviorNodeData* node, void* array) {
    FUN_14116d6a0(reinterpret_cast<char*>(node->entries) + node->entryIndex, array);
}
}   // namespace f4m_14114d480

// @f4 0x14114d4a0
namespace f4m_14114d4a0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_14116d3c0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_14114d4a0(Context* context, Blob* blob, Arg* arg)
{
    FUN_14116d3c0(blob->base + blob->offset, arg);
}
}   // namespace f4m_14114d4a0

// @f4 0x14114d4c0
namespace f4m_14114d4c0 {
struct SavedObject;
struct SaveBuffer
{
    void* vtable;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;
};
struct SavedPair
{
    SavedObject* first;
    SavedObject* second;
    float weight;
};
struct SaveContext
{
    const uint8_t* data;
    uint8_t contextState[0x118];
    uint32_t recordOffset;
};
struct RecordSerializer;

void FUN_14108bbf0(SaveBuffer* buffer, const SavedObject* object);
void FUN_140d0a110(SaveBuffer* buffer, uint32_t requiredCapacity);

inline void AppendFloat(SaveBuffer* buffer, float value)
{
    const uint32_t newSize = buffer->size + sizeof(value);
    if (newSize > buffer->capacity)
        FUN_140d0a110(buffer, newSize);

    *reinterpret_cast<float __unaligned*>(buffer->bytes + buffer->size) = value;
    buffer->size = newSize;
}

void FUN_14114d4c0(RecordSerializer*, const SaveContext* context, SaveBuffer* buffer)
{
    const SavedPair* pair = reinterpret_cast<const SavedPair*>(context->data + context->recordOffset);
    FUN_14108bbf0(buffer, pair->first);
    FUN_14108bbf0(buffer, pair->second);
    AppendFloat(buffer, pair->weight);
}
}   // namespace f4m_14114d4c0

// @f4 0x14114d530
namespace f4m_14114d530 {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct FrameSaveStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void FUN_14108bbf0(FrameSaveStream* stream, void* first);    // saves the frame's first value
void FUN_14108bbf0(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void FUN_14114d530(void* owner, FrameSaveStack* stack, FrameSaveStream* stream)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(stack->data + stack->frame);
    FUN_14108bbf0(stream, entry->first);
    FUN_14108bbf0(stream, entry->second);
}
}   // namespace f4m_14114d530

// @f4 0x14114d570
namespace f4m_14114d570 {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct FrameSaveStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void FUN_14108bbf0(FrameSaveStream* stream, void* first);    // saves the frame's first value
void FUN_14108bbf0(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void FUN_14114d570(void* owner, FrameSaveStack* stack, FrameSaveStream* stream)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(stack->data + stack->frame);
    FUN_14108bbf0(stream, entry->first);
    FUN_14108bbf0(stream, entry->second);
}
}   // namespace f4m_14114d570

// @f4 0x14114d5b0
namespace f4m_14114d5b0 {
struct Item_14114d5b0;
struct Visitor_14114d5b0;

void FUN_14108bbf0(Visitor_14114d5b0* visitor, Item_14114d5b0* item); // visits one item

// The five items of a record.
struct Record_14114d5b0
{
    Item_14114d5b0* items[5];
};

// A growable byte buffer with the current record's offset.
struct Buffer_14114d5b0
{
    uint8_t* data;          // 0x00
    uint8_t  unk08[0x118];
    uint32_t recordOffset;  // 0x120
};

struct Walker_14114d5b0
{
    void FUN_14114d5b0(Buffer_14114d5b0* buffer, Visitor_14114d5b0* visitor);
};

// Visits the five items of the buffer's current record.
void Walker_14114d5b0::FUN_14114d5b0(Buffer_14114d5b0* buffer, Visitor_14114d5b0* visitor)
{
    Record_14114d5b0* record = reinterpret_cast<Record_14114d5b0*>(buffer->data + buffer->recordOffset);
    FUN_14108bbf0(visitor, record->items[0]);
    FUN_14108bbf0(visitor, record->items[1]);
    FUN_14108bbf0(visitor, record->items[2]);
    FUN_14108bbf0(visitor, record->items[3]);
    FUN_14108bbf0(visitor, record->items[4]);
}
}   // namespace f4m_14114d5b0

// @f4 0x14114d610
namespace f4m_14114d610 {
// Does nothing (an empty override or callback).
void FUN_14114d610()
{
}
}   // namespace f4m_14114d610

// @f4 0x14114d620
namespace f4m_14114d620 {
void FUN_140e8f060(void* apThis, void* apArg);

void FUN_14114d620(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	FUN_140e8f060(pValue, apArg);
	FUN_140e8f060(pValue + 8, apArg);
}
}   // namespace f4m_14114d620

// @f4 0x14114d660
namespace f4m_14114d660 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_14116e7a0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_14114d660(Context* context, Blob* blob, Arg* arg)
{
    FUN_14116e7a0(blob->base + blob->offset, arg);
}
}   // namespace f4m_14114d660

// @f4 0x14114d680
namespace f4m_14114d680 {
// Does nothing (an empty override or callback).
void FUN_14114d680()
{
}
}   // namespace f4m_14114d680

// @f4 0x14114d690
namespace f4m_14114d690 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_14116cec0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_14114d690(Context* context, Blob* blob, Arg* arg)
{
    FUN_14116cec0(blob->base + blob->offset, arg);
}
}   // namespace f4m_14114d690

// @f4 0x14114d6b0
namespace f4m_14114d6b0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_14114d6b0(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_14114d6b0

// @f4 0x14114d710
namespace f4m_14114d710 {
// Reference-counted object: vtable at +0x00, reference count at +0x08.
struct RefCounted {
    void** vtable;
    long referenceCount;
};

// Holder of one counted reference, copied in and released at scope end.
struct ReferenceHolder {
    RefCounted* object;
};

// Local scope object built from the key argument.
struct ScopeObject {
    void** vtable;
    uint8_t unk_08[0x8];
};

void FUN_140f3fe10(ScopeObject* scope, void* key);
void FUN_140f3fe30(ScopeObject* scope);
void FUN_1411fac20(void* member, void* key);
int FUN_1411ece80(void* member, void* key);

struct Owner {
    ReferenceHolder holder;      // +0x00
    uint8_t unk_08[0x18];        // +0x08
    uint8_t unk_20[0x10];        // +0x20
};

// Generic per-owner step: copies the held reference, calls the scope object's slot 12, then forwards.
int FUN_14114d710(Owner* owner, void* key)
{
    {
        ScopeObject scope;
        FUN_140f3fe10(&scope, key);

        ReferenceHolder copy;
        copy.object = owner->holder.object;
        if (copy.object != 0) {
            _InterlockedIncrement(&copy.object->referenceCount);
        }

        reinterpret_cast<void (*)(ScopeObject*, ReferenceHolder*)>(scope.vtable[12])(&scope, &copy);

        RefCounted* held = copy.object;
        if (held != 0) {
            if (_InterlockedDecrement(&held->referenceCount) == 0) {
                reinterpret_cast<void (*)(RefCounted*, int)>(held->vtable[0])(held, 1);
            }
        }

        FUN_140f3fe30(&scope);
    }
    FUN_1411fac20(&owner->unk_08, key);
    return FUN_1411ece80(&owner->unk_20, key);
}
}   // namespace f4m_14114d710

// @f4 0x14114d7a0
namespace f4m_14114d7a0 {
extern "C" {
void FUN_14087bfb0(void* p, void* arg);
void FUN_14114d710(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_14114d7a0(uint8_t* self, void* arg)
{
    FUN_14087bfb0(self, arg);
    FUN_14114d710(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_14114d7a0

// @f4 0x14114d870
namespace f4m_14114d870 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_14114d710(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_14114d870(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_14114d710(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_14114d870

// @f4 0x14114d940
namespace f4m_14114d940 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_14114d710(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_14114d940(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_14114d710(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_14114d940

// @f4 0x14114da10
namespace f4m_14114da10 {
struct SaveBuffer;
struct PathingManager;
struct MemoryManager;
struct PathingRequest;
struct PathingReference
{
    long references;
};

struct PathingStream;
struct PathingStreamDispatch
{
    const void* writeMethods[13];
    void (*writeReference)(PathingStream* stream, PathingReference* const& reference);
};

struct PathingStream
{
    const PathingStreamDispatch* dispatch;
    SaveBuffer* buffer;
};

struct PathingHandle
{
    void* object;
};

struct PathingRequest
{
    const void* dispatch;
    void* owner;
    uint32_t ownerHandle;
    uint32_t state;
    uint8_t requestState[0x40 - 0x18];
    PathingHandle handle;

    void FUN_14114da10(SaveBuffer* buffer);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern PathingManager* DAT_145a5c770;

void FUN_1411dad90(PathingRequest* request, SaveBuffer* buffer);
void FUN_14114d710(PathingHandle* handle, SaveBuffer* buffer);
PathingStream* FUN_140f3fe10(PathingStream* stream, SaveBuffer* buffer);
void FUN_140f3fe30(PathingStream* stream);
bool FUN_1411decc0(PathingManager* manager, PathingRequest* request, PathingReference** reference);
void FUN_14249c4f0(PathingReference* reference);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseReference(PathingReference* reference)
{
    if (reference && !_InterlockedDecrement(&reference->references))
    {
        FUN_14249c4f0(reference);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, reference, false);
    }
}

void PathingRequest::FUN_14114da10(SaveBuffer* buffer)
{
    FUN_1411dad90(this, buffer);
    FUN_14114d710(&handle, buffer);
    if (state == 8)
    {
        PathingStream stream;
        FUN_140f3fe10(&stream, buffer);
        PathingReference* reference = 0;
        FUN_1411decc0(DAT_145a5c770, this, &reference);
        stream.dispatch->writeReference(&stream, reference);
        ReleaseReference(reference);
        FUN_140f3fe30(&stream);
    }
}
}   // namespace f4m_14114da10

// @f4 0x14114dae0
namespace f4m_14114dae0 {
struct Object_14114dae0
{
    void* unk00;   
};

void FUN_1411ee360(Object_14114dae0* self);
void FUN_1411fac20(void* self, void* arg);
void FUN_1411ece80(void* self, void* arg);

void FUN_14114dae0(Object_14114dae0* self, void* arg)
{
    FUN_1411ee360(self);
    FUN_1411fac20((char*)self + 0x168, arg);
    FUN_1411ece80((char*)self + 0x180, arg);
}
}   // namespace f4m_14114dae0

// @f4 0x14114db20
namespace f4m_14114db20 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_14114d0e0(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_14114db20(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_14114d0e0(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_14114db20

// @f4 0x14114dbe0
namespace f4m_14114dbe0 {
// src: RTTI (BSTTuple<TESObjectREFR*, AITimeStamp>)
struct BlackboardTuple
{
    void* m_ref;                         // 0x00
    float m_time;                        // 0x08
};

// src: reasoned name — appends a reference and its timestamp to the arrays.
extern "C" void FUN_140d09aa0(void* array, void* ref, int32_t unused) throw();
extern "C" int32_t FUN_140e8f180(float* time, void* array) throw();

int32_t FUN_14114dbe0(void* self, void* array, BlackboardTuple* value)
{
    FUN_140d09aa0(array, value->m_ref, 0);
    return FUN_140e8f180(&value->m_time, array);
}
}   // namespace f4m_14114dbe0

// @f4 0x14114dc20
namespace f4m_14114dc20 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_1408b1760(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_1408b1760(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_1408b1760(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFlee {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14114dc20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_14114dc20

// @f4 0x14114dd90
namespace f4m_14114dd90 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_1408b1760(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_1408b1760(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_1408b1760(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFlee {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14114dd90
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_14114dd90
