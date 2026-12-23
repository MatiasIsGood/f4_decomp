// src/f4staging/f4blk_1409d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409dd040
namespace f4m_1409dd040 {
void* FUN_1409d7fd0(void* part, void** object);

// src: reasoned; FUN_1409d7fd0 on the +0x10 part with the address of a copy of the object pointer. Name unknown.
void* FUN_1409dd040(char* object)
{
    void* self = object;
    return FUN_1409d7fd0(object + 0x10, &self);
}
}   // namespace f4m_1409dd040

// @f4 0x1409dd060
namespace f4m_1409dd060 {
// FUN_1409dd060: 9 bytes, `anonymous namespace'::RemoveLeveledExtraFunctor, virtual function slot 0.
// Tails the extra-data removal over the ExtraDataList held at offset 0x18 of the third argument.
class ExtraDataList;

// The argument block that carries an ExtraDataList pointer at offset 0x18.
struct Unk18 {
    void* unk00;
    void* unk08;
    void* unk10;
    ExtraDataList* unk18;
};

// The extra-data removal this functor tails into.
bool FUN_140094c30(ExtraDataList*);

bool FUN_1409dd060(void* a, void* b, Unk18* c) {
    return FUN_140094c30(c->unk18);
}
}   // namespace f4m_1409dd060

// @f4 0x1409dd070
namespace f4m_1409dd070 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_1409dd070(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_1409dd070

// @f4 0x1409dd090
namespace f4m_1409dd090 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_1409dd090(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_1409dd090

// @f4 0x1409dd0b0
namespace f4m_1409dd0b0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1409dd0b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1409dd0b0(Owner_1409dd0b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1409dd0b0

// @f4 0x1409dd0d0
namespace f4m_1409dd0d0 {
// Private stand-in type for FUN_1409dd0d0 (Q5 debt until shared headers land).
struct Container {
    char pad0000[8];
    void** items;              // 0x08
    char pad0010[8];
    unsigned int count;        // 0x18
};

// Copies a pointer to the selected element slot (or null when the container
// is empty) into the caller's slot, and returns that slot.
void** FUN_1409dd0d0(Container* self, void** out)
{
    if (self->count == 0) {
        *out = NULL;
        return out;
    }

    *out = self->items + self->count;
    return out;
}
}   // namespace f4m_1409dd0d0

// @f4 0x1409dd100
namespace f4m_1409dd100 {
// 16-byte array element.
struct PairEntry
{
    uint64_t first;
    uint64_t second;
};

// Iterator over the entries.
struct PairIterator
{
    PairIterator(PairEntry* entry) : entry(entry) {}

    PairEntry* entry;
};

// Array of entries held after a header.
struct PairArray
{
    uint64_t header;
    PairEntry* data;  // 0x08
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;    // 0x18

    PairIterator FUN_1409dd100() const;
};

// Returns the end iterator; an empty array yields a null one.
PairIterator PairArray::FUN_1409dd100() const
{
    return PairIterator(size == 0 ? 0 : data + size);
}
}   // namespace f4m_1409dd100

// @f4 0x1409dd130
namespace f4m_1409dd130 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1409dd130(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = (uint64_t)count * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset * 8);
    }

    return dest;
}
}   // namespace f4m_1409dd130

// @f4 0x1409dd160
namespace f4m_1409dd160 {
char FUN_1409dd160()
{
    return -1;
}
}   // namespace f4m_1409dd160

// @f4 0x1409dd170
namespace f4m_1409dd170 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1409dd170(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1409dd170

// @f4 0x1409dd190
namespace f4m_1409dd190 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1409dd190(void **item);
};

bool HolderStub::FUN_1409dd190(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1409dd190

// @f4 0x1409dd1d0
namespace f4m_1409dd1d0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_1409dd1d0(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_1409dd1d0(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1409dd1d0

// @f4 0x1409dd1e0
namespace f4m_1409dd1e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409dd1e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409dd1e0

// @f4 0x1409dd230
namespace f4m_1409dd230 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409dd230(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409dd230

// @f4 0x1409dd290
namespace f4m_1409dd290 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409dd290(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_1409dd290

// @f4 0x1409dd2c0
namespace f4m_1409dd2c0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409dd2c0(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_1409dd2c0

// @f4 0x1409dd2e0
namespace f4m_1409dd2e0 {
void FUN_140fe7160(void* object);
void FUN_140fe70a0(void (*callback)());
void DAT_143758c28();
extern uint64_t DAT_143758c30;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1409dd2e0() {
    FUN_140fe7160(&DAT_143758c30);
    FUN_140fe70a0(DAT_143758c28);
}
}   // namespace f4m_1409dd2e0

// @f4 0x1409dd310
namespace f4m_1409dd310 {
struct RegistryEntry;
extern RegistryEntry DAT_143758c30;
extern RegistryEntry DAT_143758c28;

void FUN_140fe71c0(RegistryEntry* entry);
void FUN_140fe7100(RegistryEntry* entry);

void FUN_1409dd310()
{
    FUN_140fe71c0(&DAT_143758c30);
    return FUN_140fe7100(&DAT_143758c28);
}
}   // namespace f4m_1409dd310

// @f4 0x1409dd350
namespace f4m_1409dd350 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409dd350(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409dd350

// @f4 0x1409dd3d0
namespace f4m_1409dd3d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409dd3d0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409dd3d0

// @f4 0x1409dd460
namespace f4m_1409dd460 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409dd460(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409dd460

// @f4 0x1409dd480
namespace f4m_1409dd480 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409dd480(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409dd480

// @f4 0x1409dd4d0
namespace f4m_1409dd4d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409dd4d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409dd4d0

// @f4 0x1409dd520
namespace f4m_1409dd520 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409dd520(ManagedObject* const& object)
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
}   // namespace f4m_1409dd520

// @f4 0x1409dd5c0
namespace f4m_1409dd5c0 {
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
int FUN_1409dd5c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409dd5c0

// @f4 0x1409dd600
namespace f4m_1409dd600 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_1409dd600(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_1409dd600

// @f4 0x1409dd640
namespace f4m_1409dd640 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1409dd640(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409dd640

// @f4 0x1409dd700
namespace f4m_1409dd700 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d11408[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1409dd700(void** self, uint32_t flags) {
    *self = DAT_142d11408;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409dd700

// @f4 0x1409dd750
namespace f4m_1409dd750 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class VATSCommand;

// src: RTTI (BSTEventSink<VATSCommand>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_1409dd750(unsigned int flags);
};

template <>
void* BSTEventSink<VATSCommand>::FUN_1409dd750(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409dd750

// @f4 0x1409dd7a0
namespace f4m_1409dd7a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d11408[];
extern uint8_t DAT_142d11420[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1409dd7a0(void** self, uint32_t flags) {
    self[1] = DAT_142d11420;
    self[0] = DAT_142d11408;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409dd7a0

// @f4 0x1409dd800
namespace f4m_1409dd800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    uint8_t pad0[0x98];
    Object3* m98; // +0x98
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object2* DAT_1458e2a30;
extern void* DAT_145aa4388;
void* FUN_140db94f0(void*);

int FUN_1409dd800(void* apArg1, Object* apArg2)
{
    if (apArg2->m4 == 0)
    {
        Object3* value3 = DAT_1458e2a30->m98;
        if (DAT_1458e2a30->m98 != 0)
        {
            void* value = DAT_1458e2a30->m98;
            _InterlockedIncrement((long*)&DAT_1458e2a30->m98->m28);
            FUN_140db94f0(value);
            value3 = (Object3*)value;
        }
        if ((void*)value3 != (void*)DAT_145aa4388)
        {
            FUN_140db94f0(DAT_145aa4388);
        }
        if (value3 != 0)
        {
            Object4* sub = (Object4*)&value3->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
    return 0;
}
}   // namespace f4m_1409dd800

// @f4 0x1409ddae0
namespace f4m_1409ddae0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409ddae0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409ddae0

// @f4 0x1409ddb30
namespace f4m_1409ddb30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409ddb30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409ddb30

// @f4 0x1409ddc10
namespace f4m_1409ddc10 {
class NiAVObject;
class HandleManager;

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0
};

class Actor
{
public:
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>((uiFlags >> 17) & 0xF); }

    uint8_t unk000[0x130];
    uint32_t uiFlags;
};

class PlayerCharacter
{
public:
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iHandle(arRhs.iHandle) {}

    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue)
            Value = arValue;
        else
        {
            Value = arValue;
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct ViewCasterData
{
    BSPointerHandle<TESObjectREFR> hActivatePickRef;
    BSPointerHandle<TESObjectREFR> hMagnetismRef;
    BSPointerHandle<TESObjectREFR> hTelekinesisPickRef;
    BSPointerHandle<TESObjectREFR> hDialoguePickRef;
    NiAVObject* pAVObject;
    NiAVObject* pShapeCastAVObject;
    uint32_t uiCollisionGroup;
};

struct ViewCasterUpdateData
{
    ViewCasterUpdateData(const ViewCasterData& arVCData);

    ViewCasterData CurrentVCData;
    bool PlayerShouldActivate;
    BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
};

extern PlayerCharacter* DAT_145aa4388;
Actor* FUN_140154ea0(TESObjectREFR* apRef);

// src: PC_PDB_2019 0x1409ddc10
ViewCasterUpdateData::ViewCasterUpdateData(const ViewCasterData& arVCData)
    : CurrentVCData(arVCData), PlayerShouldActivate(false)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CurrentVCData.hActivatePickRef, spRef);
    NiPointer<TESObjectREFR> spHeld = spRef;
    if (spHeld.m_pObject)
    {
        PlayerShouldActivate = DAT_145aa4388->CloseEnoughForPlayerToActivate(spHeld.m_pObject);
        Actor* pActor = FUN_140154ea0(spHeld.m_pObject);
        if (pActor)
            eActorLifeState = pActor->GetLifeState();
        spHeld.m_pObject->DecRefCount();
    }
}
}   // namespace f4m_1409ddc10

// @f4 0x1409ddd50
namespace f4m_1409ddd50 {
// The event source being constructed.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x5c];
    uint8_t    field5c;   // +0x5c
    uint8_t    pad05d[3];
    BSSpinLock field60;   // +0x60
};

// Initialises the event-source base.  src: reasoned name
extern "C" void FUN_1409e32a0(Object* self);
// Initialises the spin lock and returns it.  src: reasoned name
extern "C" volatile BSSpinLock* FUN_141b10910(BSSpinLock* lock);

// Constructs the event source and its lock.  src: reasoned name
Object* FUN_1409ddd50(Object* self)
{
    FUN_1409e32a0(self);
    self->field5c = 0;
    *FUN_141b10910(&self->field60);
    return self;
}
}   // namespace f4m_1409ddd50

// @f4 0x1409ddd80
namespace f4m_1409ddd80 {
extern const unsigned char DAT_142d115a8[];
extern const unsigned char DAT_142d115c0[];
extern unsigned __int64 DAT_145a5f750;

extern void FUN_1409e4060(void* a1);
extern void FUN_1409e4f40(void* a1, void* a2);

// ViewCasterBase // src: PDB 1.10.155
struct ViewCasterBase
{
  const void* vftable;                 // +0x00  ViewCasterEvent.__vftable
  char gap0[0x30];                     // +0x08
  unsigned char optionalData;          // +0x38  OptionalValue.AlignedBuffer byte
  char gap1[0x07];                     // +0x39
  bool optionalHasValue;               // +0x40  OptionalValue.hasValue
  char gap2[0x1b];                     // +0x41
  bool pickContactPointHasValue;       // +0x5c  PickContactPoint.hasValue
  char gap3[0x20];                     // +0x5d
};

// ViewCasterBase::~ViewCasterBase // src: PDB 1.10.155
void FUN_1409ddd80(ViewCasterBase* this_ptr)
{
  if (this_ptr->pickContactPointHasValue)
    this_ptr->pickContactPointHasValue = false;

  this_ptr->vftable = DAT_142d115c0;

  if (DAT_145a5f750 != 0)
    FUN_1409e4f40((void*)(DAT_145a5f750 + 0x10), this_ptr);

  FUN_1409e4060(this_ptr);

  if (this_ptr->optionalHasValue)
  {
    if (this_ptr->optionalData != 0)
      this_ptr->optionalData = 0;
    this_ptr->optionalHasValue = false;
  }

  this_ptr->vftable = DAT_142d115a8;
}
}   // namespace f4m_1409ddd80

// @f4 0x1409dddf0
namespace f4m_1409dddf0 {
extern "C" void FUN_141b10930(void* lock);
extern "C" void FUN_141b10bf0(void* lock);
extern "C" uint32_t* FUN_1409de140(void* self);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x60];
    uint8_t m_kLock[8];  // 0x60
};

// src: reasoned name — a scoped lock.
struct Guard
{
    void* m_pLock;

    Guard(void* lock) : m_pLock(lock)
    {
        FUN_141b10930(lock);
    }

    ~Guard()
    {
        if (m_pLock)
            FUN_141b10bf0(m_pLock);
    }
};

// src: reasoned name — reads the current value under the lock.
uint32_t* FUN_1409dddf0(Self* self, uint32_t* out)
{
    Guard guard(self->m_kLock);

    uint32_t* value = FUN_1409de140(self);
    *out = *value;

    return out;
}
}   // namespace f4m_1409dddf0

// @f4 0x1409dde50
namespace f4m_1409dde50 {
// The value the inner lookup returns; the dword of interest is at +0x04.
// src: reasoned name
struct Result {
    uint32_t pad00;
    uint32_t field04;   // +0x04
};

// The object owning the spin lock at +0x60.  src: reasoned name
struct Object {
    uint8_t    pad000[0x60];
    BSSpinLock lock;    // +0x60
};

extern "C" void FUN_141b10930(BSSpinLock* lock);
extern "C" void FUN_141b10bf0(BSSpinLock* lock);
extern "C" Result* FUN_1409de140(Object* self);

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { FUN_141b10930(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            FUN_141b10bf0(m_lock);
    }

    BSSpinLock* m_lock;
};

// Reads the inner value under the object's lock.  src: reasoned name
uint32_t* FUN_1409dde50(Object* self, uint32_t* out)
{
    LockGuard guard(self->lock);

    Result* result = FUN_1409de140(self);
    uint32_t& value = result->field04;
    *out = value;

    return out;
}
}   // namespace f4m_1409dde50

// @f4 0x1409ddeb0
namespace f4m_1409ddeb0 {
struct BSReadWriteLock_1409ddeb0
{
    void FUN_141b10930() throw();
    void FUN_141b10bf0() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1409ddeb0
{
    explicit BSAutoWriteLock_1409ddeb0(BSReadWriteLock_1409ddeb0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1409ddeb0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1409ddeb0* lock;
};

struct Entry_1409ddeb0
{
    char pad00[8];
    uint32_t value;
};

struct Owner_1409ddeb0
{
    char pad00[0x60];
    BSReadWriteLock_1409ddeb0 lock;

    Entry_1409ddeb0* FUN_1409de140() throw();
    uint32_t* FUN_1409ddeb0(uint32_t* out);
};

uint32_t* Owner_1409ddeb0::FUN_1409ddeb0(uint32_t* out)
{
    BSAutoWriteLock_1409ddeb0 guard(&lock);
    uint32_t* value = &FUN_1409de140()->value;
    *out = *value;
    return out;
}
}   // namespace f4m_1409ddeb0

// @f4 0x1409ddf10
namespace f4m_1409ddf10 {
void FUN_1400244d0(BSSpinLock*, unsigned int) throw();
struct ScopedSpinLock
{
    explicit ScopedSpinLock(BSSpinLock* a_lock) throw() : lock(a_lock)
    {
        FUN_1400244d0(lock, 0);
    }

    ~ScopedSpinLock() throw()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSReadWriteLock {
    unsigned int owner; unsigned int count;
    void FUN_141b109b0() throw();
    void UnlockWrite() throw();
};
struct WriteGuard {
    explicit WriteGuard(BSReadWriteLock* l) throw() : lock(l) { lock->FUN_141b109b0(); }
    ~WriteGuard() throw() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};
struct Mgr {
    char pad[0x40]; bool pending; char pad2[7]; BSSpinLock spin; char pad3[0xc]; bool active; char pad4[3]; BSReadWriteLock rw;
    void FUN_1409e4060() throw();
    void FUN_1409ddf10();
};
void Mgr::FUN_1409ddf10() {
    WriteGuard w(&rw);
    bool p;
    {
        ScopedSpinLock s(&spin);
        p = pending;
    }
    if (p) FUN_1409e4060();
    if (active) active = false;
}
}   // namespace f4m_1409ddf10
