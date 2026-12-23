// src/f4staging/f4blk_140e80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140e8f180
namespace f4m_140e8f180 {
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiCount);

    void SaveData(const float* apData, uint32_t auiSize, uint32_t auiCount)
    {
        if (auiSize == sizeof(float)) {
            const float fValue = *apData;
            const uint32_t uiNewPosition = uiPosition + auiSize;
            if (uiNewPosition > uiCapacity) {
                ExpandBuffer(uiNewPosition);
            }
            *reinterpret_cast<float*>(pBuffer + uiPosition) = fValue;
            uiPosition = uiNewPosition;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(float), auiCount);
        }
    }

protected:
    void ExpandBuffer(uint32_t auiMinSize);

public:
    char* pBuffer;        // 08
    uint32_t uiCapacity;  // 10
    uint32_t uiPosition;  // 14
};

extern float DAT_145ac7a08;

// Converts the absolute AI time stamp into an offset from the current AI time before saving it.
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTimeStamp;
};

// src: PC_PDB_2019 0x140e8f180
void AITimeStamp::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    float foffsetTimeStamp = fTimeStamp;
    if (!(foffsetTimeStamp >= FLT_MAX) && foffsetTimeStamp > -FLT_MAX) {
        foffsetTimeStamp -= DAT_145ac7a08;
    }
    apSaveGameBuffer->SaveData(&foffsetTimeStamp, sizeof(foffsetTimeStamp), 1);
}
}   // namespace f4m_140e8f180

// @f4 0x140e8f480
namespace f4m_140e8f480 {
// The engine's thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t DAT_146a8c9c0; }

// The footstep reset.  src: traced callee
extern "C" void FUN_140e8f510();

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// Runs the reset under a temporary thread-local state.  src: reasoned name
int FUN_140e8f480(void* self, uint32_t* a2)
{
    TlsState state;
    state.m_uSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x2e;

    if (*a2 == 2)
        FUN_140e8f510();

    DAT_146a8c9c0 = state.m_uSaved;
    return 0;
}
}   // namespace f4m_140e8f480

// @f4 0x140e8f4d0
namespace f4m_140e8f4d0 {
extern char DAT_143795268[];
void FUN_140bc0830(void*, unsigned __int64);

void FUN_140e8f4d0(void*, unsigned __int64 auiArg1)
{
	FUN_140bc0830(DAT_143795268, auiArg1 + 8);
}
}   // namespace f4m_140e8f4d0

// @f4 0x140e8f4f0
namespace f4m_140e8f4f0 {
extern uint8_t DAT_143795298;
void* FUN_140bc0830(void*);

void* FUN_140e8f4f0(void) {
    return FUN_140bc0830(&DAT_143795298);
}
}   // namespace f4m_140e8f4f0

// @f4 0x140e8f950
namespace f4m_140e8f950 {
uint64_t FUN_141b42170(uint64_t);
uint64_t FUN_140551010(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_143795270[];

uint32_t FUN_140e8f950(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((static_cast<uint8_t>((value41 >> 5)) & 1) != 0)) {
        const uint64_t callResult261 = FUN_141b42170(arg2 + 0x20);
        if (!(static_cast<uint32_t>(callResult261) == 0)) {
            FUN_140551010(reinterpret_cast<uintptr_t>(DAT_143795270), arg2 + 0x20, arg2 + 0x20);
        }
    }
    return 1;
}
}   // namespace f4m_140e8f950

// @f4 0x140e8f9b0
namespace f4m_140e8f9b0 {
uint64_t FUN_141b42170(uint64_t);
uint64_t FUN_140551010(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_143795270[];

uint32_t FUN_140e8f9b0(uint64_t arg1)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value41 >> 5)) & 1) != 0)) {
        const uint64_t callResult261 = FUN_141b42170(arg1 + 0x20);
        if (!(static_cast<uint32_t>(callResult261) == 0)) {
            FUN_140551010(reinterpret_cast<uintptr_t>(DAT_143795270), arg1 + 0x20, arg1 + 0x20);
        }
    }
    return 1;
}
}   // namespace f4m_140e8f9b0

// @f4 0x140e8fa30
namespace f4m_140e8fa30 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e8fa30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e8fa30

// @f4 0x140e8fac0
namespace f4m_140e8fac0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e8fac0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e8fac0

// @f4 0x140e8fae0
namespace f4m_140e8fae0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e8fae0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e8fae0

// @f4 0x140e8fb10
namespace f4m_140e8fb10 {
struct TESForm {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0xc];
    uint8_t extra[0x10];
};

struct ExtraList;
int32_t FUN_141b42170(ExtraList* list);
extern uint8_t DAT_143795270;
void FUN_140551010(uint8_t* registry, ExtraList* first, ExtraList* second);

struct FormArray {
    struct iterator {
        explicit iterator(TESForm** p) : current(p) {}
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++() { ++current; return *this; }
        TESForm* operator*() const { return *current; }
        TESForm** current;
    };
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    TESForm** data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct FormGroups {
    void FUN_140e8fb10(int32_t group);

    uint8_t unk00[0x68];
    FormArray groups[1];
};

// Registers the extra data of every live form in the group.
void FormGroups::FUN_140e8fb10(int32_t group) {
    FormArray& forms = groups[group];
    for (FormArray::iterator it = forms.begin(), last = forms.end(); it != last; ++it) {
        TESForm* form = *it;
        if (form && !form->IsDeleted()) {
            ExtraList* extra = reinterpret_cast<ExtraList*>(form->extra);
            if (FUN_141b42170(extra)) {
                FUN_140551010(&DAT_143795270, extra, extra);
            }
        }
    }
}
}   // namespace f4m_140e8fb10

// @f4 0x140e8fba0
namespace f4m_140e8fba0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140e8fba0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e8fba0

// @f4 0x140e8fbc0
namespace f4m_140e8fbc0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E8FBC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E8FBC0();
};

// Starts unlocked with empty lists.
LockedLists140E8FBC0::LockedLists140E8FBC0() : flag(false)
{
}
}   // namespace f4m_140e8fbc0

// @f4 0x140e8fca0
namespace f4m_140e8fca0 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e8fca0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSFootstepEventPtrArray::FUN_140e8fca0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e8fca0

// @f4 0x140e8fce0
namespace f4m_140e8fce0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140e8fce0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140e8fce0

// @f4 0x140e8fdb0
namespace f4m_140e8fdb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGSFootstepManager;

void FUN_140e8f300(BGSFootstepManager* object);  // BGSFootstepManager's destructor

// src: RTTI (slot 0 of BGSFootstepManager's vtable, .?AVBGSFootstepManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BGSFootstepManager* object, unsigned int flags)
{
    FUN_140e8f300(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e8fdb0

// @f4 0x140e8fe80
namespace f4m_140e8fe80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e8fe80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e8fe80

// @f4 0x140e8fed0
namespace f4m_140e8fed0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e8fed0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e8fed0
