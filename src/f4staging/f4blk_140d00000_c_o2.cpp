// src/f4staging/f4blk_140d00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140d0c060
namespace f4m_140d0c060 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_14010c510(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_140d0c060(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_14010c510(owner->context, node, index);
    }
}
}   // namespace f4m_140d0c060

// @f4 0x140d0c4f0
namespace f4m_140d0c4f0 {
// Returns the fixed value 0x4000000; what the value means is not known yet.
int FUN_140d0c4f0()
{
    return 0x4000000;
}
}   // namespace f4m_140d0c4f0

// @f4 0x140d0c500
namespace f4m_140d0c500 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140d0c500(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140d0c500

// @f4 0x140d0c520
namespace f4m_140d0c520 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140d0c520(void **item);
};

bool HolderStub::FUN_140d0c520(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140d0c520

// @f4 0x140d0c560
namespace f4m_140d0c560 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140d0c560(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140d0c560

// @f4 0x140d0c570
namespace f4m_140d0c570 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d0c570(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0c570

// @f4 0x140d0c5f0
namespace f4m_140d0c5f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d0c5f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0c5f0

// @f4 0x140d0c670
namespace f4m_140d0c670 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d0c670(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0c670

// @f4 0x140d0c700
namespace f4m_140d0c700 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140d0c700(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140d0c700

// @f4 0x140d0c720
namespace f4m_140d0c720 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140d0c720(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140d0c720

// @f4 0x140d0c770
namespace f4m_140d0c770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d0c770(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d0c770

// @f4 0x140d0c7c0
namespace f4m_140d0c7c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d0c7c0(ManagedObject* const& object)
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
}   // namespace f4m_140d0c7c0

// @f4 0x140d0c840
namespace f4m_140d0c840 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140d0c840(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140d0c840

// @f4 0x140d0c860
namespace f4m_140d0c860 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140d0c860(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140d0c860

// @f4 0x140d0c8b0
namespace f4m_140d0c8b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140d0c8b0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140d0c8b0

// @f4 0x140d0c910
namespace f4m_140d0c910 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140d0c910(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140d0c910

// @f4 0x140d0c9a0
namespace f4m_140d0c9a0 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* FUN_140d0c9a0(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_140d0c9a0

// @f4 0x140d0ca90
namespace f4m_140d0ca90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVerror_category@std@@)
namespace std {
    class error_category {
    public:
        virtual ~error_category() {}
    };
}

// src: RTTI (.?AV_Generic_error_category@std@@)
namespace std {
    class _Generic_error_category : public std::error_category {
    public:
        virtual ~_Generic_error_category() {}
    };
}

// src: RTTI (.?AV_System_error_category@std@@)
namespace std {
    class _System_error_category : public std::_Generic_error_category {
    public:
        virtual ~_System_error_category() {}
    };
}

// src: RTTI (slot 0 of std::_System_error_category's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(std::_System_error_category* object, unsigned int flags)
{
    object->std::_System_error_category::~_System_error_category();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d0ca90

// @f4 0x140d0cae0
namespace f4m_140d0cae0 {
extern const char* (__cdecl *DAT_142c178b0)(int);
extern "C" const char DAT_14378a2c8[];
extern "C" const char DAT_14378a2d0[];

void* FUN_140d0cae0(void* apArg1, void* apArg2, int apArg3)
{
    if (DAT_142c178b0(apArg3) != 0)
    {
        *(int*)apArg2 = apArg3;
        *(const char**)((char*)apArg2 + 8) = DAT_14378a2c8;
    }
    else
    {
        *(int*)apArg2 = apArg3;
        *(const char**)((char*)apArg2 + 8) = DAT_14378a2d0;
    }
    return apArg2;
}
}   // namespace f4m_140d0cae0

// @f4 0x140d0cb90
namespace f4m_140d0cb90 {
// src: reasoned name

extern unsigned char DAT_142d39f78[];

void* FUN_140d0cb90()
{
    return DAT_142d39f78;
}
}   // namespace f4m_140d0cb90

// @f4 0x140d0cba0
namespace f4m_140d0cba0 {
extern char DAT_14378a2d0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d0cba0() const;
};

const void* BGSProcedureRangeExecState::FUN_140d0cba0() const
{
    return &DAT_14378a2d0;
}
}   // namespace f4m_140d0cba0

// @f4 0x140d0cbb0
namespace f4m_140d0cbb0 {
// Does nothing (an empty override or callback).
void FUN_140d0cbb0()
{
}
}   // namespace f4m_140d0cbb0

// @f4 0x140d0cbc0
namespace f4m_140d0cbc0 {
extern unsigned char DAT_145a738e0[];
extern void* DAT_145a738d0;
void* FUN_140d0de70(void*);
void FUN_141b7db60();

void FUN_140d0cbc0()
{
    FUN_141b7db60();
    if (DAT_145a738d0 == 0)
    {
        DAT_145a738d0 = FUN_140d0de70(DAT_145a738e0);
    }
}
}   // namespace f4m_140d0cbc0

// @f4 0x140d0cc00
namespace f4m_140d0cc00 {
struct Type_145a738d0;

struct Member8_Type_145a738d0
{
	char data[0x8];
};

struct Member10_Type_145a738d0
{
	char data[0x11d];
};

struct Type_145a738d0
{
	char pad00[0x8];
	Member8_Type_145a738d0 k8;
	Member10_Type_145a738d0 k10;
	unsigned char u12d;
};

extern Type_145a738d0* DAT_145a738d0;
extern unsigned __int64 DAT_1458d32e8;
void FUN_141b7da30(Type_145a738d0*);
void FUN_141b6f390(void*);
void FUN_140d10390(unsigned __int64, void*);
void FUN_141b7da50(Type_145a738d0*);
void FUN_141b6f3f0(void*);
void FUN_140d10fc0(unsigned __int64, void*);

void FUN_140d0cc00(unsigned char auiArg0)
{
	Type_145a738d0* v0 = DAT_145a738d0;
	if ((unsigned char)auiArg0 != v0->u12d)
	{
	v0->u12d = (unsigned char)auiArg0;
	if ((unsigned char)auiArg0)
	{
	FUN_141b7da30(v0);
	FUN_141b6f390(&v0->k8);
	FUN_140d10390(DAT_1458d32e8, &v0->k10);
	return;
	}
	FUN_141b7da50(v0);
	FUN_141b6f3f0(&v0->k8);
	FUN_140d10fc0(DAT_1458d32e8, &v0->k10);
	return;
	}
}
}   // namespace f4m_140d0cc00

// @f4 0x140d0cc80
namespace f4m_140d0cc80 {
// src: reasoned name - comma-separated token splitter feeding a registry callback
extern void* DAT_145a738d0;
extern "C" void FUN_140d10100(void* registry, const char* token);

void FUN_140d0cc80(const char* input)
{
    char token[272];
    char* out = nullptr;
    int c = 0;
    const char* p = input;
    int state = 0;

    for (;;)
    {
        switch (state)
        {
        case 0:
            c = *p++;
            if (c == 0) return;
            if (c == '\t' || c == ' ') break;
            state = 1;
            out = token;
            break;
        case 1:
            if (c == 0) { *out = 0; FUN_140d10100(DAT_145a738d0, token); return; }
            if (c != ',')
            {
                *out++ = c;
                c = *p++;
                break;
            }
            *out = 0;
            FUN_140d10100(DAT_145a738d0, token);
            state = 0;
            break;
        }
        if (state == 2) return;
    }
}
}   // namespace f4m_140d0cc80

// @f4 0x140d0cdc0
namespace f4m_140d0cdc0 {
struct Handle;
void FUN_141b880a0(Handle** out);
void FUN_141b888e0(Handle* handle, uint32_t value);

// Fetches the current handle and resets it.
void FUN_140d0cdc0()
{
    Handle* handle;
    FUN_141b880a0(&handle);
    FUN_141b888e0(handle, 0);
}
}   // namespace f4m_140d0cdc0

// @f4 0x140d0cdf0
namespace f4m_140d0cdf0 {
void FUN_141b880a0(uint64_t*);
void FUN_141b88930(uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d0cdf0()
{
    uint64_t out1;
    FUN_141b880a0(&out1);
    uint64_t value2 = out1;
    FUN_141b88930(value2);
}
}   // namespace f4m_140d0cdf0

// @f4 0x140d0ce20
namespace f4m_140d0ce20 {
void FUN_141b880a0(uint64_t*);
void FUN_141b88980(uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d0ce20()
{
    uint64_t out1;
    FUN_141b880a0(&out1);
    uint64_t value2 = out1;
    FUN_141b88980(value2);
}
}   // namespace f4m_140d0ce20

// @f4 0x140d0ce50
namespace f4m_140d0ce50 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a738d0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_140d0ce50() {
    if (DAT_145a738d0) {
        DAT_145a738d0->Destroy(false);
        DAT_145a738d0 = nullptr;
    }
}
}   // namespace f4m_140d0ce50

// @f4 0x140d0ce90
namespace f4m_140d0ce90 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d0ce90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d0ce90

// @f4 0x140d0cf20
namespace f4m_140d0cf20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d0cf20(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d0cf20

// @f4 0x140d0cf40
namespace f4m_140d0cf40 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d0cf40(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d0cf40

// @f4 0x140d0cf90
namespace f4m_140d0cf90 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void FUN_141b10740(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-12 handle for the object and value.
uint32_t FUN_140d0cf90(Object* object, uint32_t value)
{
    Handle handle;
    FUN_141b10740(&handle, object, 12, value);
    return handle.value;
}
}   // namespace f4m_140d0cf90

// @f4 0x140d0cfc0
namespace f4m_140d0cfc0 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

namespace BSResource {
// class key unknown (no RTTI)
class ID;
}

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10740(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 12 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BSResource::ID, 12>(BSResource::ID& data, uint32_t seed, BSIntToType<12>)
{
    uint32_t result;
    FUN_141b10740(result, &data, 12, seed);
    return result;
}
}   // namespace f4m_140d0cfc0
