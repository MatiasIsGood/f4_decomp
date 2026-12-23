// src/f4staging/f4blk_140f50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <type_traits>
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140f57020
namespace f4m_140f57020 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f57020(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f57020

// @f4 0x140f570b0
namespace f4m_140f570b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f570b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f570b0

// @f4 0x140f570d0
namespace f4m_140f570d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f570d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f570d0

// @f4 0x140f57120
namespace f4m_140f57120 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f57120 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f57120 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f57120* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f57120* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f57120(void* context, Entry140f57120** item)
{
    EntryManager140f57120* manager = DAT_1438ccfd0;
    Entry140f57120* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f57120

// @f4 0x140f57170
namespace f4m_140f57170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f57170(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f57170

// @f4 0x140f57210
namespace f4m_140f57210 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f57210(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f57210

// @f4 0x140f57250
namespace f4m_140f57250 {
void FUN_1400115b0(void* apArg1);

int FUN_140f57250(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f57250

// @f4 0x140f57290
namespace f4m_140f57290 {
struct Form_140f57290
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f57290
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f57290** form);

struct Functor_140f57290
{
    const uint8_t* formType;
    Collector_140f57290** collector;

    uint32_t operator()(Form_140f57290** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f57290(Functor_140f57290* self, Form_140f57290** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f57290

// @f4 0x140f572c0
namespace f4m_140f572c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class GuardActorPackageData;

void FUN_140f56950(GuardActorPackageData* object);  // GuardActorPackageData's destructor

// src: RTTI (slot 0 of GuardActorPackageData's vtable, .?AVGuardActorPackageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GuardActorPackageData* object, unsigned int flags)
{
    FUN_140f56950(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f572c0

// @f4 0x140f57320
namespace f4m_140f57320 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVTESPackageData@@)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (.?AVGuardPackageData@@)
class GuardPackageData : public TESPackageData {
public:
    virtual ~GuardPackageData() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of GuardPackageData's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* GuardPackageData::ScalarDeletingDestructor(unsigned int flags)
{
    this->GuardPackageData::~GuardPackageData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f57320

// @f4 0x140f57370
namespace f4m_140f57370 {
class GuardActorPackageData;

unsigned int FUN_140f57370(const GuardActorPackageData*)
{
    return 0xeu;
}
}   // namespace f4m_140f57370

// @f4 0x140f57380
namespace f4m_140f57380 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140f57380(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f57380

// @f4 0x140f573a0
namespace f4m_140f573a0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f573a0(void **item);
};

bool HolderStub::FUN_140f573a0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f573a0

// @f4 0x140f573e0
namespace f4m_140f573e0 {
// FUN_140f573e0: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f573e0 { int value; };
Self140f573e0* FUN_140f573e0(Self140f573e0* self, Self140f573e0* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f573e0

// @f4 0x140f573f0
namespace f4m_140f573f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f573f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f573f0

// @f4 0x140f57440
namespace f4m_140f57440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f57440(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f57440

// @f4 0x140f57490
namespace f4m_140f57490 {
// The entry's vtable.  src: RTTI (??_7PatrolActorPackageData@@6B@)
extern "C" unsigned char DAT_142d4ad88[];

// The handle value that means "no object".  src: reasoned name
extern "C" uint32_t DAT_1438cce04;

// Allocator and count constructors of the shared array type; they are not part of
// the shared headers yet.  src: BSTArray.h (0x141b10fd0, 0x141b10d00)
extern "C" void* FUN_141b10fd0(void* p);
extern "C" void* FUN_141b10d00(void* p);

// A handle slot; starts out empty.  src: reasoned name
struct HandleSlot
{
    uint32_t value;   // 0x00
    HandleSlot() : value(0) {}
};

// One array of the package: the allocator block followed by the element count.
// src: reasoned name (BSTArray<T> layout)
struct PackageArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    PackageArray()
    {
        FUN_141b10fd0(&this->allocator);
        FUN_141b10d00(&this->base);
    }
};

// A patrol package: a flag word, a handle slot and the array of patrol data.
// src: RTTI (class key ??_7PatrolActorPackageData@@6B@)
struct PatrolActorPackageData
{
    void* vtable;        // 0x00
    uint32_t field08;    // 0x08
    uint32_t pad0c;      // 0x0c
    HandleSlot handle;   // 0x10
    uint32_t pad14;      // 0x14
    PackageArray array;  // 0x18

    PatrolActorPackageData();
};

// src: RTTI (class key ??_7PatrolActorPackageData@@6B@)
PatrolActorPackageData::PatrolActorPackageData()
    : vtable(DAT_142d4ad88)
{
    this->field08 = 0;
    this->handle.value = DAT_1438cce04;
}
}   // namespace f4m_140f57490

// @f4 0x140f574f0
namespace f4m_140f574f0 {
extern uint8_t DAT_142d4ad88[];
extern uint32_t DAT_1438cce04;
extern uint64_t DAT_1458cf080;
extern void FUN_140e228d0(uint64_t);
extern void FUN_140f58110(void);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);

void FUN_140f574f0(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d4ad88);
  if (*(char *)(DAT_1458cf080 + 0x100d) == '\0') {
    FUN_140f58110();
  }
  if (argument1[3] != 0) {
    *(uint32_t *)(argument1 + 5) = 0;
  }
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)(argument1 + 1) = 5;
  *(uint32_t *)(argument1 + 2) = DAT_1438cce04;
  if (argument1[3] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 3));
    *(uint32_t *)(argument1 + 5) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 5));
  FUN_141b11250((uint64_t)(argument1 + 3));
  FUN_140e228d0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140f574f0

// @f4 0x140f57590
namespace f4m_140f57590 {
struct ActionState_140f57590
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint32_t handle;     
    uint32_t unk14;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint32_t unk30;      
    uint8_t unk34;       
    uint8_t flag35;      
    uint8_t unk36;       
    uint8_t unk37;       
    uint32_t unk38;      
};

struct Reference_140f57590
{
    uint8_t unk00[0x28]; 
    uint32_t handleBits; 
    uint8_t unk2c[0xa4]; 
    uint8_t unkd0;       
};

struct Holder_140f57590
{
    uint32_t value;      
};

extern uint32_t DAT_1438cce04;

void FUN_1400229c0(uint32_t* handle, Reference_140f57590* reference);
uint8_t FUN_140f57f20(ActionState_140f57590* state, uint32_t* value, uint8_t flag1);
uint8_t FUN_140f58190(ActionState_140f57590* state, int mode, uint8_t flag3);
void FUN_140f582a0(ActionState_140f57590* state, uint8_t* detail, uint8_t flag1, uint8_t flag3);

uint8_t FUN_140f57590(ActionState_140f57590* state, Reference_140f57590* reference,
                      Holder_140f57590* holder, uint8_t flag1, uint8_t flag2, uint8_t flag3)
{
    uint32_t local;
    uint32_t handle;
    if (reference && (reference->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
    {
        FUN_1400229c0(&local, reference);
        handle = local;
    }
    state->handle = handle;

    state->flag35 = 1;
    state->unk38 = 0;
    state->unk30 = 0;

    local = holder->value;
    uint8_t result = FUN_140f57f20(state, &local, flag1);
    FUN_140f58190(state, 0, flag3);
    if (result && flag2)
        FUN_140f582a0(state, &reference->unkd0, flag1, flag3);
    return result;
}
}   // namespace f4m_140f57590

// @f4 0x140f57860
namespace f4m_140f57860 {
struct Self140f57860 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    int value;
};

// src: reasoned — tests a dword field for non-zero
bool FUN_140f57860(Self140f57860* self)
{
    return !(self->value == 0);
}
}   // namespace f4m_140f57860

// @f4 0x140f57870
namespace f4m_140f57870 {
class ReferenceHandle
{
public:
    uint32_t value;

    ReferenceHandle(const ReferenceHandle& source) : value(source.value) {}
};

extern const ReferenceHandle DAT_1438cce04;

struct HandleQueue
{
    std::aligned_storage<0x18, 8>::type queueState;
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
    std::aligned_storage<0xc, 4>::type cursorState;
    uint32_t head;

    ReferenceHandle FUN_140f57870() const;
};

ReferenceHandle HandleQueue::FUN_140f57870() const
{
    const ReferenceHandle* source;
    if (count)
        source = &entries[head];
    else
        source = &DAT_1438cce04;
    return *source;
}
}   // namespace f4m_140f57870

// @f4 0x140f578b0
namespace f4m_140f578b0 {
struct TESObjectREFR;

template <int IndexBits, int HandleBits>
struct BSUntypedPointerHandle
{
};

template <class T, class H>
struct BSPointerHandle
{
    uint32_t iBits;
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

class PatrolActorPackageData
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFutureReference(unsigned int auiNumberToLookAheadC, bool abAllowLoopC);

private:
    uint8_t pad00[0x18];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* pReferences;
    uint8_t pad20[8];
    unsigned int iSize;
    uint8_t pad2c[4];
    unsigned int iLoopAroundIndex;
    bool bCircularArray;
    bool bPatrolDirection;
    uint8_t pad36[2];
    unsigned int iCurrentReference;
    uint8_t pad3c[4];
};

// src: PC_PDB_2019 0x140f578b0
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PatrolActorPackageData::GetFutureReference(unsigned int auiNumberToLookAheadC, bool abAllowLoopC)
{
    unsigned int index = 0xffffffff;

    if (bCircularArray)
    {
        index = iCurrentReference + auiNumberToLookAheadC;
        if (index >= iSize)
        {
            if (abAllowLoopC)
                index = iLoopAroundIndex + (index - iSize) % (iSize - iLoopAroundIndex);
        }
    }
    else
    {
        bool forward = bPatrolDirection;
        int candidate = forward ? (int)(auiNumberToLookAheadC + iCurrentReference)
                                : (int)(iCurrentReference - auiNumberToLookAheadC);

        if (iSize == 1 && abAllowLoopC)
        {
            index = 0;
        }
        else if ((candidate < 0 || (unsigned int)candidate >= iSize) && abAllowLoopC)
        {
            if (candidate < 0)
                index = (unsigned int)(-1 - candidate);
            else
                index = (unsigned int)candidate - iSize;

            if (((index / (iSize - 1)) & 1) == 0)
                forward = !forward;
            index = index % (iSize - 1) + 1;
            if (!forward)
                index = iSize - index - 1;
        }
    }

    return index < iSize ? pReferences[index] : DAT_1438cce04;
}
}   // namespace f4m_140f578b0

// @f4 0x140f579c0
namespace f4m_140f579c0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class PatrolActorPackageData : public ActorPackageData
{
public:
    // src: PC_PDB_2019
    enum PATROL_STATE
    {
        PATROL_STATE_NONE = 0,
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PATROL_STATE eState;                                            // 08
    float fCurrentTimeAtReference;                                  // 0c
    ActorHandle hActor;                                             // 10
    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> References;    // 18
    uint32_t iLoopAroundIndex;                                      // 30
    bool bCircularArray;                                            // 34
    bool bPatrolDirection;                                          // 35
    uint32_t iCurrentReference;                                     // 38
};

// src: PC_PDB_2019 0x140f579c0
void PatrolActorPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->Write(fCurrentTimeAtReference);
    apSaveGameBuffer->Write(iCurrentReference);
    apSaveGameBuffer->Write(bPatrolDirection);
    apSaveGameBuffer->Write(bCircularArray);
    apSaveGameBuffer->Write(iLoopAroundIndex);
    const BSTArray<ObjectRefHandle, BSTArrayHeapAllocator>* pReferences = &References;
    const uint32_t uiCount = pReferences ? References.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        HandlePointer<TESObjectREFR> spref = LookupHandle((*pReferences)[i]);
        apSaveGameBuffer->SaveFormID(spref.m_pointer, 0);
        if (spref.m_pointer)
            spref.m_pointer->DecRefHandle();
    }
}
}   // namespace f4m_140f579c0

// @f4 0x140f57b50
namespace f4m_140f57b50 {
// Reads a 32-bit value from the stream.  src: traced callee
extern "C" void FUN_140009f10(void* reader, void* value);

// Resizes the array to the given element count.  src: traced callee
extern "C" void FUN_140029ca0(void* array, uint32_t newSize);

// Returns the element count that follows the fixed fields.  src: traced callee
extern "C" int32_t FUN_140d06dc0(void* reader);

// Reads a block of elements from the stream.  src: traced callee
extern "C" void FUN_140d06e20(void* reader, void* target, uint32_t itemSize,
                              uint32_t count);

// The loaded package data.  src: RTTI (PatrolActorPackageData)
struct PatrolActorPackageData {
    uint8_t pad00[8];      // 0x00
    uint32_t field08;      // 0x08
    int32_t field0c;       // 0x0c
    uint8_t pad10[8];      // 0x10
    void* items;           // 0x18
    uint8_t pad20[0x10];   // 0x20
    int32_t field30;       // 0x30
    uint8_t field34;       // 0x34
    uint8_t field35;       // 0x35
    uint8_t pad36[2];      // 0x36
    int32_t field38;       // 0x38
};

// Loads the fixed fields and the trailing array.  src: reasoned name
void FUN_140f57b50(PatrolActorPackageData* self, void** arg2)
{
    void* reader = *arg2;

    FUN_140d06e20(reader, &self->field08, 4, 4);
    self->field08 = (self->field08 <= 3) ? self->field08 : 0;

    FUN_140d06e20(reader, &self->field0c, 4, 4);
    FUN_140d06e20(reader, &self->field38, 4, 4);
    FUN_140d06e20(reader, &self->field35, 1, 1);
    FUN_140d06e20(reader, &self->field34, 1, 1);
    FUN_140d06e20(reader, &self->field30, 4, 4);

    uint32_t count = (uint32_t)FUN_140d06dc0(reader);
    FUN_140029ca0(&self->items, count);

    if (count != 0) {
        uint64_t offset = 0;
        uint64_t remaining = count;
        do {
            FUN_140009f10(reader, (uint8_t*)self->items + offset);
            offset += 4;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140f57b50

// @f4 0x140f57c50
namespace f4m_140f57c50 {
class Actor;
class ExtraDataList;

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3ff) == 0) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xa0];
    NiPoint3 position;
    char referenceData[0x24];
    ExtraDataList* extraList;
};
extern unsigned int DAT_1438cce04;
template<class T> class NiPointer;
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : iBits(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& rhs) throw() : m_pObject(rhs.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21,5> > CreateHandle(T* apPtr) throw();
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class Actor : public TESObjectREFR {};
class BGSLoadFormData { public: Actor* GetActor() throw(); };
class BGSLoadFormBuffer { public:
    char bufferHeader[0x28];
    BGSLoadFormData loadData;
};
struct ActorPackageLoadFormBuffer { BGSLoadFormBuffer* pBuffer; };
extern void FUN_1403f4c10(TESObjectREFR* self, bool abVal) throw();
class ExtraDataList { public: bool SetPatrolRefInUse(TESObjectREFR* apUser) throw(); };
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
static inline ActorHandle GetHandle(Actor* actor) throw() {
    if (actor && !(actor->m_uiRefCount & 0x3ff)) return ActorHandle();
    return BSPointerHandleManagerInterface<Actor,HandleManager>::CreateHandle(actor);
}
struct PatrolReferences : BSTArrayHeapAllocator, BSTArrayBase {
    RefHandle& operator[](unsigned index) throw() { return static_cast<RefHandle*>(data)[index]; }
    void RemoveAt(unsigned index) throw() {
        unsigned count = size - index - 1;
        count = count < 1 ? count : 1;
        MoveItems(data, index, size - count, count, sizeof(RefHandle));
        --size;
    }
};
class PatrolActorPackageData {
public:
    virtual void InitLoadGame(ActorPackageLoadFormBuffer* apActorPackageLoadGameBuffer);
    unsigned eState;
    float fCurrentTimeAtReference;
    ActorHandle hActor;
    PatrolReferences References;
    unsigned iLoopAroundIndex;
    bool bCircularArray, bPatrolDirection;
    unsigned iCurrentReference;
protected:
    bool SetCurrentReference(unsigned aiRefIndex, bool abWaitForOccupiedPoints) throw();
    void StartAtNearestPoint(const NiPoint3& aActorPos, bool abRepeatable, bool abWaitForOccupiedPoints) throw();
};

// src: PC_PDB_2019 0x140f57c50
void PatrolActorPackageData::InitLoadGame(ActorPackageLoadFormBuffer* apActorPackageLoadGameBuffer)
{
    for (unsigned i = 0, count = References.size; i < count; ++i) {
        NiPointer<TESObjectREFR> spref;
        RefManager::GetSmartPointer(References[i], spref);
        if (spref) {
            FUN_1403f4c10(spref, true);
        } else {
            iCurrentReference = iCurrentReference ? iCurrentReference - 1 : 0;
            References.RemoveAt(i);
            --i;
            --count;
        }
    }
    Actor* actor = apActorPackageLoadGameBuffer->pBuffer->loadData.GetActor();
    hActor = GetHandle(actor);
    RefHandle actorRef;
    actorRef.iBits = hActor.iBits;
    NiPointer<TESObjectREFR> spactor;
    RefManager::GetSmartPointer(static_cast<const RefHandle&>(actorRef), spactor);
    if (!SetCurrentReference(iCurrentReference, false))
        StartAtNearestPoint(spactor->position, false, false);
    if (References.size && bCircularArray) {
        RefHandle hpatrolRef = References[iCurrentReference];
        NiPointer<TESObjectREFR> sppatrolRef;
        RefManager::GetSmartPointer(hpatrolRef, sppatrolRef);
        if (sppatrolRef) {
            RefHandle user;
            user.iBits = hActor.iBits;
            NiPointer<TESObjectREFR> spUser;
            RefManager::GetSmartPointer(static_cast<const RefHandle&>(user), spUser);
            sppatrolRef->extraList->SetPatrolRefInUse(spUser);
        }
    }
}
}   // namespace f4m_140f57c50

// @f4 0x140f57f20
namespace f4m_140f57f20 {
class BGSKeyword;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() {}
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  RefHandle GetHandle() throw();
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword) throw();
};
extern void FUN_1403f4c10(TESObjectREFR *self, bool abVal) throw();

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
  NiPointer &operator=(T *value) throw() {
    Set(value);
    return *this;
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

extern const void *DAT_142c4a948[]; // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void *DAT_142c496c8[]; // BSTArrayBase::IAllocatorFunctor vtable
struct HeapFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *Data() const throw() { return static_cast<T *>(this->data); }
  void Clear() throw() {
    if (this->data)
      size = 0;
    size = 0;
  }
  void Push(const T &item) throw() {
    HeapFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        this->capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (&Data()[index]) T(item);
  }
  unsigned Find(const T &item) const throw() {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (Data()[i].value == item.value)
        index = i;
    return index;
  }
  unsigned Add(T &&amValue) throw();
};

class PatrolActorPackageData {
public:
  virtual ~PatrolActorPackageData();
  int eState;
  float fCurrentTimeAtReference;
  unsigned hActor;
  BSTArray<RefHandle, BSTArrayHeapAllocator> References;
  unsigned iLoopAroundIndex;
  bool bCircularArray, bPatrolDirection;
  unsigned iCurrentReference;

protected:
  bool BuildReferenceArray(RefHandle ahCurrentReference, bool abRepeatable);
};

// src: PC_PDB_2019 0x140f57f20
bool PatrolActorPackageData::BuildReferenceArray(RefHandle ahCurrentReference,
                                                 bool abRepeatable) {
  NiPointer<TESObjectREFR> spcurrentReference;
  RefManager::GetSmartPointer(ahCurrentReference, spcurrentReference);
  if (!spcurrentReference.ptr)
    return false;
  bCircularArray = false;
  References.Clear();
  for (;;) {
    FUN_1403f4c10(spcurrentReference.ptr, true);
    References.Push(spcurrentReference.ptr->GetHandle());
    spcurrentReference = spcurrentReference.ptr->GetLinkedRef(0);
    if (!spcurrentReference.ptr)
      break;
    unsigned index = References.Find(spcurrentReference.ptr->GetHandle());
    if (index != ~0u) {
      if (!abRepeatable)
        References.Add(spcurrentReference.ptr->GetHandle());
      else {
        bCircularArray = true;
        iLoopAroundIndex = index;
      }
      break;
    }
  }
  return References.size != 0;
}
}   // namespace f4m_140f57f20
