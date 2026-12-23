// src/f4staging/f4blk_1401e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>

// @f4 0x1401e6170
namespace f4m_1401e6170 {
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator constructor
void FUN_141b10d00(BSTArrayBase* a_base);  // BSTArrayBase constructor
bool FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_capacity, uint32_t a_itemSize);  // initial reserve

struct ShortArray
{
	ShortArray* FUN_1401e6170(uint32_t a_capacity, uint32_t a_size);

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase          base;       // 10
};

ShortArray* ShortArray::FUN_1401e6170(uint32_t a_capacity, uint32_t a_size)
{
	FUN_141b10fd0(&allocator);
	FUN_141b10d00(&base);
	base.size = 0;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	if (FUN_141b10d50(&base, functor, a_capacity > a_size ? a_capacity : a_size, sizeof(uint16_t)) && a_size)
		base.size = a_size;
	return this;
}
}   // namespace f4m_1401e6170

// @f4 0x1401e6250
namespace f4m_1401e6250 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

extern char DAT_1458def68[];
extern void* DAT_142c60da8[];
void FUN_141b96610(Object*, void*);

Object* FUN_1401e6250(Object* apThis, Arg1* apArg1)
{
	FUN_141b96610(apThis, DAT_1458def68);
	apThis->pVtable = DAT_142c60da8;
	apThis->u18 = apArg1->u0;
	apThis->u1c = apArg1->u4;
	apThis->u20 = apArg1->u8;
	apThis->u24 = apArg1->uc;
	return apThis;
}
}   // namespace f4m_1401e6250

// @f4 0x1401e62a0
namespace f4m_1401e62a0 {
namespace BSResource
{
struct EntryBase;

// src: PC_PDB_2019 0x141b6e100
struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* entry);
};
}

// src: reasoned name for a deferred release queue with three machine words of state.
struct TextureReleaseQueue
{
    std::aligned_storage<24, 8>::type queueState;
};

extern "C" void FUN_1400f06c0(TextureReleaseQueue* queue, BSResource::EntryBase* entry);

// src: reasoned names for the texture database state and its deferred release ring.
struct TextureEntryDB
{
    std::aligned_storage<0x22700, 8>::type cacheAndLoadState;
    TextureReleaseQueue releaseQueues[64];
    volatile unsigned int releaseQueueIndex;

    void Release(BSResource::EntryBase* entry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
        {
            const unsigned int previousIndex = releaseQueueIndex + 63u;
            FUN_1400f06c0(&releaseQueues[static_cast<size_t>(previousIndex) & 63u], entry);
        }
    }
};

extern "C" TextureEntryDB* DAT_1458d0800;

// src: the resource handle type recorded for Handles in the constructor's class layout.
class TextureHandle
{
public:
    TextureHandle() : entry(nullptr) {}

    TextureHandle& operator=(BSResource::EntryBase* replacement)
    {
        if (entry != replacement)
        {
            BSResource::EntryBase* previous = entry;
            entry = replacement;
            if (previous)
                DAT_1458d0800->Release(previous);
        }
        return *this;
    }

private:
    BSResource::EntryBase* entry;
};

template <class T>
class BSTSingletonImplicit
{};

// src: PC_PDB_2019 0x1401e62a0
class ScreenSplatterTextureManager : public BSTSingletonImplicit<ScreenSplatterTextureManager>
{
public:
    ScreenSplatterTextureManager();

private:
    TextureHandle Handles[3];
    bool bComplete[3];
};

// src: PC_PDB_2019 0x1401e62a0
ScreenSplatterTextureManager::ScreenSplatterTextureManager()
{
    for (unsigned int index = 0; index < 3; ++index)
    {
        Handles[index] = nullptr;
        bComplete[index] = false;
    }
}
}   // namespace f4m_1401e62a0

// @f4 0x1401e6360
namespace f4m_1401e6360 {
struct Ushort;  // ushort
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401e6360();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UshortArray::FUN_1401e6360()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401e6360

// @f4 0x1401e6490
namespace f4m_1401e6490 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401e6490 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1401e6490(Owner_1401e6490* p) { return p->value; }
}   // namespace f4m_1401e6490

// @f4 0x1401e64a0
namespace f4m_1401e64a0 {
struct Vector2
{
    float x;
    float y;
};

Vector2* FUN_1401e64a0(const Vector2* object, Vector2* output, const Vector2* source)
{
    float sourceY = source->y;
    *output = *object;
    output->x += source->x;
    output->y = sourceY + output->y;
    return output;
}
}   // namespace f4m_1401e64a0

// @f4 0x1401e64d0
namespace f4m_1401e64d0 {
struct NiExtraData;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b96670(NiExtraData* data);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

NiExtraData* FUN_1401e64d0(NiExtraData* data, uint32_t flags)
{
    FUN_141b96670(data);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, data, false);
    }
    return data;
}
}   // namespace f4m_1401e64d0

// @f4 0x1401e6540
namespace f4m_1401e6540 {
uint64_t FUN_141c96040(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint8_t, uint8_t, uint8_t);

extern uint64_t DAT_143728208;
extern uint64_t DAT_143728220;
extern uint64_t DAT_143728238;

uint64_t FUN_1401e6540(uint64_t arg1)
{
    const uint64_t value1 = DAT_143728208;
    FUN_141c96040(value1, arg1 + 0x8, 1, 0, 0, 0, 0, 0, 1);
    const uint64_t value3 = DAT_143728220;
    FUN_141c96040(value3, arg1, 1, 0, 0, 0, static_cast<uint8_t>(0), static_cast<uint8_t>(0), 1);
    const uint64_t value5 = DAT_143728238;
    const uint64_t callResult3 = FUN_141c96040(value5, arg1 + 0x10, 1, 0, 0, 0, static_cast<uint8_t>(0), static_cast<uint8_t>(0), 1);
    return callResult3;
}
}   // namespace f4m_1401e6540

// @f4 0x1401e65e0
namespace f4m_1401e65e0 {
float FUN_141b12ec0();

bool FUN_1401e65e0(float value)
{
    float result = FUN_141b12ec0();
    return value >= result;
}
}   // namespace f4m_1401e65e0

// @f4 0x1401e6610
namespace f4m_1401e6610 {
struct Ushort;  // ushort

// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UshortArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401e6610

// @f4 0x1401e66a0
namespace f4m_1401e66a0 {
struct NiRTTI;
extern const NiRTTI DAT_1458def58;

class BSSplatterExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSplatterExtraData::GetRTTI() const
{
    return &DAT_1458def58;
}
}   // namespace f4m_1401e66a0

// @f4 0x1401e66b0
namespace f4m_1401e66b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1401e66b0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1401e66b0

// @f4 0x1401e66c0
namespace f4m_1401e66c0 {
// FUN_1401e66c0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 2-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1401e66c0 {
    void FUN_1401e66c0(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1401e66c0::FUN_1401e66c0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 2);
}
}   // namespace f4m_1401e66c0

// @f4 0x1401e6700
namespace f4m_1401e6700 {
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

void FUN_1401e6700(uint64_t arg1, uint32_t arg2, uint32_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    const uint64_t callResult1 = FUN_141b10d50(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localState1), (arg2 > arg3) ? arg2 : arg3, 2);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(arg3 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x10) = arg3;
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_1401e6700

// @f4 0x1401e6770
namespace f4m_1401e6770 {
// The managed texture instance; only its address and constructor matter here.
// src: PDB 1.10.155 ScreenSplatterTextureManager
struct ScreenSplatterTextureManager {
    unsigned char storage[0x10];
};

extern "C" {
    // src: PDB 1.10.155 ScreenSplatterTextureManager::ScreenSplatterTextureManager
    void __fastcall FUN_1401e62a0(ScreenSplatterTextureManager* instance);
    // Register a cleanup callback to run at process exit.
    int __cdecl FUN_142936bcc(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl FUN_142b5b380();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long DAT_1458def98;                  // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int DAT_1458defc0;                            // local static guard
extern "C" ScreenSplatterTextureManager DAT_1458defa0;   // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance
extern "C" ScreenSplatterTextureManager* FUN_1401e6770()
{
    long state = DAT_1458def98;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_1458def98, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = DAT_1458def98;
            } while (state == 1);
        }
    }

    int guard = DAT_1458defc0;
    if ((guard & 1) == 0)
    {
        DAT_1458defc0 = guard | 1;
        FUN_1401e62a0(&DAT_1458defa0);
        FUN_142936bcc(FUN_142b5b380);
    }

    ScreenSplatterTextureManager* instance = &DAT_1458defa0;
    if (state == 0)
    {
        _mm_mfence();
        DAT_1458def98 = 2;
    }
    return instance;
}
}   // namespace f4m_1401e6770

// @f4 0x1401e6820
namespace f4m_1401e6820 {
float FUN_141b12ec0();

bool RandomBool(float value)
{
    float result = FUN_141b12ec0();
    return value >= result;
}
}   // namespace f4m_1401e6820

// @f4 0x1401e6880
namespace f4m_1401e6880 {
// src: PC_PDB_2019 0x1401e6880

struct TextureEntry;
struct ReleaseBucket { void* Lock; TextureEntry* pHead; TextureEntry** ppTail; };
struct TextureReleaseQueue {
    ReleaseBucket Buckets[64];
    volatile unsigned int uiStep;
};
struct TextureEntryDB { unsigned char pad[0x22700]; TextureReleaseQueue ReleaseQueue; };
struct TextureHandle { TextureEntry* pEntry; };

class ScreenSplatterTextureManager {
public:
    TextureHandle Handles[3];
    bool bComplete[3];
    void FUN_1401e6880();
};

extern "C" {
    bool __fastcall FUN_141b6e100(TextureEntry* pEntry);
    void __fastcall FUN_1400f06c0(ReleaseBucket* pBucket, TextureEntry* pEntry);
}
extern "C" TextureEntryDB* DAT_1458d0800;

void ScreenSplatterTextureManager::FUN_1401e6880() {
    TextureHandle* pHandle = Handles;
    for (__int64 i = 3; i != 0; --i) {
        TextureEntry* pEntry = pHandle->pEntry;
        if (pEntry != nullptr) {
            pHandle->pEntry = nullptr;
            TextureEntryDB* pDB = DAT_1458d0800;
            if (FUN_141b6e100(pEntry)) {
                uint32_t idx = pDB->ReleaseQueue.uiStep + 0x3f;
                idx &= 0x3f;
                FUN_1400f06c0(&pDB->ReleaseQueue.Buckets[idx], pEntry);
            }
        }
        ++pHandle;
    }
}
}   // namespace f4m_1401e6880

// @f4 0x1401e6990
namespace f4m_1401e6990 {
extern void* DAT_1458def70[3]; // the loaded resources

void FUN_141c979c0(void** resource, void* const* name); // loads a resource by name

// src: reasoned
struct Loader_1401e6990
{
    void FUN_1401e6990();

    void* names[3];  // 0x00
    bool  loaded[3]; // 0x18
};

// Loads each of the three resources not loaded yet, noting which succeeded.
void Loader_1401e6990::FUN_1401e6990()
{
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (!loaded[i])
        {
            FUN_141c979c0(&DAT_1458def70[i], &names[i]);
            loaded[i] = DAT_1458def70[i] != NULL;
        }
    }
}
}   // namespace f4m_1401e6990

// @f4 0x1401e6a80
namespace f4m_1401e6a80 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e6a80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e6a80

// @f4 0x1401e6ad0
namespace f4m_1401e6ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e6ad0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401e6ad0

// @f4 0x1401e6bd0
namespace f4m_1401e6bd0 {
struct Object;

struct Object
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x19d];
	unsigned __int64 u1b8;
};

unsigned __int64 FUN_140602970(unsigned __int64);
unsigned __int64 FUN_1401e6b20(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1401e6bd0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	unsigned __int64 v2;
	v2 = 0;
	if (apThis->u1a == 0x2d)
	{
	unsigned __int64 v0 = apThis->u1b8;
	unsigned __int64 v1;
	v1 = 0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140602970(v0);
	v1 = r0;
	}
	unsigned __int64 r1 = FUN_1401e6b20(v1, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3));
	v2 = r1;
	}
	return v2;
}
}   // namespace f4m_1401e6bd0

// @f4 0x1401e6c30
namespace f4m_1401e6c30 {
extern uint32_t DAT_1458d4178;
extern uint8_t DAT_1458d4170[];
extern const char DAT_142c4bb83;
extern void FUN_141b41d40(void* str, const char* text);
extern void __cdecl DAT_142b57d10();
extern int __cdecl atexit(void (*func)());
extern uint32_t FUN_141b42170(const void* str);
extern uint32_t DAT_1458e2998;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESRace
{
public:
    char pad000[0x5d8];
    uint8_t* EquipSlotArray;
    char pad5e0[8];
    uint32_t EquipSlotArraySize;
};

class BSFixedString;

namespace ActorUtils
{
    const BSFixedString& GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex);
}

extern const BSFixedString DAT_1458d4eb8;
extern const BSFixedString DAT_1458d4ec0;

// src: PC_PDB_2019 0x1401e6c30
const BSFixedString& ActorUtils::GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex)
{
    uint8_t* name;
    if (aEquipIndex.uiIndex < arRace.EquipSlotArraySize)
    {
        name = arRace.EquipSlotArray;
        uint64_t offset = aEquipIndex.uiIndex;
        name += 8;
        offset <<= 4;
        name += offset;
    }
    else
    {
        uint32_t guard = DAT_1458d4178;
        name = DAT_1458d4170;
        if (!(guard & 1))
        {
            DAT_1458d4178 = guard | 1;
            FUN_141b41d40(name, &DAT_142c4bb83);
            atexit(DAT_142b57d10);
        }
    }
    if (FUN_141b42170(name))
        return *(const BSFixedString*)name;
    const BSFixedString* result;
    if (aEquipIndex.uiIndex == DAT_1458e2998)
        result = &DAT_1458d4eb8;
    else
        result = &DAT_1458d4ec0;
    return *result;
}
}   // namespace f4m_1401e6c30

// @f4 0x1401e6cd0
namespace f4m_1401e6cd0 {
// src: PC_PDB_2019 0x1401e6cd0 (declaration types; members are read and written at byte offsets)

class TESRace1401e6cd0 {
public:
    enum { kImmobile = 9 };

    uint8_t unk000[0x1a0];
    uint32_t flags;  // 1A0: DATA flags

    bool IsImmobile() const { return ((flags >> kImmobile) & 1) != 0; }
};

class TESBoundObject1401e6cd0 {
public:
    uint8_t unk000[0x1b8];
};

class TESNPC1401e6cd0 : public TESBoundObject1401e6cd0 {
public:
    TESRace1401e6cd0* race;  // 1B8
};

class TESObjectREFR {
public:
    uint8_t unk000[0x1a];
    uint8_t formType;  // 1A
    uint8_t unk01b[0xe0 - 0x1b];
    TESBoundObject1401e6cd0* objectReference;  // E0

    TESBoundObject1401e6cd0* GetObjectReference() const { return objectReference; }

    // Checked downcast: the reference itself when its form type is T's, otherwise null.
    template <class T>
    const T* As() const
    {
        return formType == T::kFormType ? static_cast<const T*>(this) : 0;
    }
};

class Actor1401e6cd0 : public TESObjectREFR {
public:
    enum { kFormType = 0x41 };
};

namespace ActorUtils {
    bool IsImmobile(const TESObjectREFR& ref);
}

bool ActorUtils::IsImmobile(const TESObjectREFR& ref)
{
    TESNPC1401e6cd0* npc = ref.As<Actor1401e6cd0>() ? static_cast<TESNPC1401e6cd0*>(ref.GetObjectReference()) : 0;
    return npc && npc->race && npc->race->IsImmobile();
}
}   // namespace f4m_1401e6cd0

// @f4 0x1401e6d10
namespace f4m_1401e6d10 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1401e6d10(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401e6d10

// @f4 0x1401e6d20
namespace f4m_1401e6d20 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e6d20(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e6d20

// @f4 0x1401e6da0
namespace f4m_1401e6da0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e6da0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e6da0

// @f4 0x1401e6e30
namespace f4m_1401e6e30 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401e6e30(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401e6e30

// @f4 0x1401e6e50
namespace f4m_1401e6e50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401e6e50(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401e6e50

// @f4 0x1401e6ea0
namespace f4m_1401e6ea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e6ea0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401e6ea0

// @f4 0x1401e6ef0
namespace f4m_1401e6ef0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e6ef0(ManagedObject* const& object)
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
}   // namespace f4m_1401e6ef0
