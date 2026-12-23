// src/f4staging/f4blk_140cb0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x140cb2280
namespace f4m_140cb2280 {
// src: reasoned name (ChargenUtils.cpp lambda operator() from the PC PDB; the lambda type cannot be spelled, so the placeholder is kept)

extern "C" void FUN_141b10830(unsigned int& crc, unsigned __int64 key, unsigned int seed);
struct ChargenArray { char pad00[0x0c]; unsigned int value; };
struct ChargenEntry { void* key; ChargenArray* value; ChargenEntry* next; };
struct ChargenMap {
    char pad00[0x0c]; unsigned int count; char pad10[8];
    ChargenEntry* end; char pad20[8]; ChargenEntry* table;
};
struct ChargenLambda { ChargenMap* owner; };
static inline ChargenEntry* Find_140cb2280(ChargenMap* owner, void* key, unsigned int& crc)
{
    FUN_141b10830(crc, (unsigned __int64)key, 0);
    ChargenEntry* found = 0;
    ChargenEntry* e = owner->table;
    if (e) {
        e += (crc & (owner->count - 1));
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
                if (!e) break;
                if (e == owner->end) break;
            } while (e);
        }
    }
    return found;
}

int FUN_140cb2280(ChargenLambda const* self, ChargenArray* apArray1A, ChargenArray* apArray2A)
{
    int result = 0;
    ChargenArray* value1 = 0;
    ChargenArray* value2 = 0;
    unsigned int crc1;
    unsigned int crc2;
    ChargenEntry* f = Find_140cb2280(self->owner, apArray1A, crc1);
    if (f) value1 = f->value;
    f = Find_140cb2280(self->owner, apArray2A, crc2);
    if (f) value2 = f->value;

    if (value1 && value2) {
        unsigned int a = value1->value;
        unsigned int b = value2->value;
        if (a < b) result = -1;
        else if (a > b) result = 1;
    }
    return result;
}
}   // namespace f4m_140cb2280

// @f4 0x140cb23d0
namespace f4m_140cb23d0 {
// The record that provides the key and the value's identifier.  src: reasoned name
struct Inner {
    char pad00[0x38];
    int32_t key;            // +0x38
    char pad3c[0x4c];
    int32_t value;          // +0x88
};

// The record that provides the compared key.  src: reasoned name
struct Other {
    char pad00[0x18];
    int32_t key;            // +0x18
};

// The request parameters.  src: reasoned name
struct Params {
    Inner** inner;          // +0x00
    void**  owner;          // +0x08
};

// The context the request is stored into.  src: reasoned name
struct Ctx {
    char pad00[0x10];
    Other** other;          // +0x10
    char pad18[0x08];
    uint32_t count;         // +0x20
};

// The hash set the request is inserted into.  src: reasoned name
struct Container {
    char pad00[0x20];
    void* table;            // +0x20
};

extern "C" void FUN_141b107a0(uint32_t* hash, int32_t value, int32_t seed);
extern "C" bool FUN_140cb54b0(void* self, void* table, uint32_t hash, int32_t* value,
                              void* keyOwner, void* inserted);
extern "C" void FUN_140cba400(void* self);

// Hashes one 32-bit value with the shared hash routine.  src: reasoned name
static inline uint32_t Hash(int32_t value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, value, 0);
    return hash;
}

// Inserts the request's value into the context's hash set.  src: reasoned name
int FUN_140cb23d0(Params* params, Ctx* ctx)
{
    if (ctx->count <= 0u)
        goto fail;

    Inner* inner = *params->inner;
    Other* other = *ctx->other;
    if (other->key != inner->key)
        goto fail;

    Container* set = (Container*)((char*)*params->owner + 0x250);
    int32_t value = inner->value;
    uint32_t hash = Hash(value);

    uint8_t inserted;
    while (!FUN_140cb54b0(set, set->table, hash, &value, &ctx, &inserted))
        FUN_140cba400(set);

    return 0;
fail:
    return 1;
}
}   // namespace f4m_140cb23d0

// @f4 0x140cb24e0
namespace f4m_140cb24e0 {
extern "C" void* DAT_1458d0880;
extern "C" void FUN_140679010(void* a, void* b, void* c, void* d, float e);

extern "C" int FUN_140cb24e0(void* self, void* arg2, float arg3)
{
    void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    void* rdx = *reinterpret_cast<void**>(self);
    rdx = *reinterpret_cast<void**>(rdx);
    r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x60);
    FUN_140679010(DAT_1458d0880, rdx, r8, arg2, arg3);
    return 1;
}
}   // namespace f4m_140cb24e0

// @f4 0x140cb2540
namespace f4m_140cb2540 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern uint32_t DAT_143788d50;

void FUN_141b0f450(void* manager, int* state) throw();

class Object_FUN_141ce68c0 {
public:
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(size, 0, false);
    }

    Object_FUN_141ce68c0(uint32_t id, uint32_t a, bool b) throw();

    virtual void Slot0() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;         // 0x08
    char pad0c[0x78 - 0xc];
};

struct Request_140cb2540 {
    int mode;
};

void FUN_140cb2540(Request_140cb2540* request, Object_FUN_141ce68c0** out)
{
    Object_FUN_141ce68c0* object = new Object_FUN_141ce68c0(DAT_143788d50, 1, request->mode == 1);
    Object_FUN_141ce68c0* old = *out;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        *out = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_140cb2540

// @f4 0x140cb25f0
namespace f4m_140cb25f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140cb25f0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140cb25f0

// @f4 0x140cb2670
namespace f4m_140cb2670 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cb2670(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cb2670

// @f4 0x140cb2730
namespace f4m_140cb2730 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cb2730(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cb2730

// @f4 0x140cb2750
namespace f4m_140cb2750 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cb2750(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cb2750

// @f4 0x140cb27a0
namespace f4m_140cb27a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cb27a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140cb27a0

// @f4 0x140cb27f0
namespace f4m_140cb27f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cb27f0(ManagedObject* const& object)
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
}   // namespace f4m_140cb27f0

// @f4 0x140cb2890
namespace f4m_140cb2890 {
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
int FUN_140cb2890(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140cb2890

// @f4 0x140cb28d0
namespace f4m_140cb28d0 {
void FUN_1400115b0(void* apArg1);

int FUN_140cb28d0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140cb28d0

// @f4 0x140cb29f0
namespace f4m_140cb29f0 {
struct Form_140cb29f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140cb29f0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140cb29f0** form);

struct Functor_140cb29f0
{
    const uint8_t* formType;
    Collector_140cb29f0** collector;

    uint32_t operator()(Form_140cb29f0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140cb29f0(Functor_140cb29f0* self, Form_140cb29f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140cb29f0

// @f4 0x140cb2a20
namespace f4m_140cb2a20 {
// Texture entry cache: a lock-free-read, open-addressed table of resource entries keyed by ID.
// src: PC_PDB_2019 0x140cb2a20

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ResourceID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct TextureEntry;
struct TextureEntryCache;

extern TextureEntry DAT_1436f10c8;
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(void* manager, uint32_t* initFence);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void* FUN_141b7db90(uint32_t size);
void FUN_141b7dbe0(void* memory);
void FUN_141b6cfb0(TextureEntry* entry, const ResourceID& id);
TextureEntry** FUN_140cbad60(const TextureEntryCache* cache, const ResourceID& id, const TextureEntry* tombstone);
TextureEntry* FUN_140cb8a50(TextureEntryCache* cache, const ResourceID& id);
void FUN_140cba9e0(TextureEntryCache* cache);

struct TextureEntry {
    ResourceID id;
    volatile long refCount;
    uint64_t cacheLink;
    uint64_t texture;
    uint64_t loadState;
    uint32_t flags;

    TextureEntry* Construct(const ResourceID& arID)
    {
        FUN_141b6cfb0(this, arID);
        texture = 0;
        loadState = 0;
        flags = 0;
        return this;
    }
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
struct BSTAtomicValue {
    T value;

    T CompareExchange(T aNewValue, T aComparand)
    {
        return _InterlockedCompareExchange(&value, aNewValue, aComparand);
    }
    void Exchange(T aNewValue)
    {
        _mm_mfence();
        _InterlockedExchange(&value, aNewValue);
    }
    void Decrement() { _InterlockedDecrement(&value); }
};

inline void* MemoryAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

struct SpinWait {
    uint32_t uiCount;

    void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void InsertEntry(TextureEntry** appTable, uint32_t auiSize, TextureEntry* apEntry)
{
    const uint32_t uiMask = auiSize - 1;
    uint32_t uiIndex = apEntry->id.uiFile & uiMask;
    uint32_t uiProbes = uiMask;
    do {
        if (!appTable[uiIndex]) {
            appTable[uiIndex] = apEntry;
            uiProbes = 1;
        } else {
            uiIndex = (uiIndex * 5 + 1) & uiMask;
        }
    } while (--uiProbes);
}

struct TextureEntryCache {
    BSTAtomicValue<volatile long> Ctrl;
    TextureEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    void LockRead(SpinWait& arWait)
    {
        long iCurrent = Ctrl.value & 0x7fffffff;
        for (;;) {
            const long iPrevious = Ctrl.CompareExchange(iCurrent + 1, iCurrent);
            if (iPrevious == iCurrent)
                break;
            if (iPrevious < 0) {
                arWait.Wait();
                iCurrent = Ctrl.value;
            } else {
                iCurrent = iPrevious;
            }
            iCurrent &= 0x7fffffff;
        }
    }
    void UnlockRead()
    {
        _mm_mfence();
        Ctrl.Decrement();
    }
    bool TryUpgrade(SpinWait& arWait)
    {
        const bool bUpgraded = Ctrl.CompareExchange(static_cast<long>(0x80000000), 1) == 1;
        if (!bUpgraded) {
            Ctrl.Decrement();
            arWait.Wait();
            return false;
        }
        _mm_mfence();
        return true;
    }
    void UnlockWrite() { Ctrl.Exchange(0); }

    TextureEntry* FUN_140cb2a20(const ResourceID& arID, void (&arFunctor)(const TextureEntry&));
};

TextureEntry* TextureEntryCache::FUN_140cb2a20(const ResourceID& arID, void (&arFunctor)(const TextureEntry&))
{
    TextureEntry* pEntry = 0;
    SpinWait kWait = { 0 };
    do {
        LockRead(kWait);
        TextureEntry** ppEntry = FUN_140cbad60(this, arID, &DAT_1436f10c8);
        uint32_t uiTombstone = 0;
        if (ppEntry) {
            TextureEntry* pExisting = *ppEntry;
            uiTombstone = pExisting == &DAT_1436f10c8;
            if (!uiTombstone && pExisting) {
                pExisting->IncRef();
                pEntry = pExisting;
                UnlockRead();
                continue;
            }
            if (Active + 1 < MaxActive) {
                if (TryUpgrade(kWait)) {
                    pEntry = FUN_140cb8a50(this, arID);
                    arFunctor(*pEntry);
                    if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                        FUN_140cba9e0(this);
                        InsertEntry(ppTable, TableSize, pEntry);
                    } else {
                        *ppEntry = pEntry;
                        TombstoneCount -= uiTombstone;
                    }
                    ++Active;
                    ++Misses;
                    UnlockWrite();
                }
                continue;
            }
        }
        if (TryUpgrade(kWait)) {
            const uint32_t uiNewSize = TableSize << 1;
            TextureEntry** ppNewTable = static_cast<TextureEntry**>(FUN_141b7db90(uiNewSize * sizeof(TextureEntry*)));
            memset(ppNewTable, 0, uiNewSize * sizeof(TextureEntry*));
            for (uint32_t i = 0; i < TableSize; ++i) {
                TextureEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1436f10c8)
                    InsertEntry(ppNewTable, uiNewSize, pOld);
            }
            void* pMemory = MemoryAllocate(sizeof(TextureEntry));
            pEntry = pMemory ? static_cast<TextureEntry*>(pMemory)->Construct(arID) : 0;
            arFunctor(*pEntry);
            InsertEntry(ppNewTable, uiNewSize, pEntry);
            FUN_141b7dbe0(ppTable);
            TableSize = uiNewSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            const uint32_t uiMax = uiNewSize * 2 / 3;
            MaxActive = uiMax < 16 ? 16 : uiMax;
            ++Active;
            ++Misses;
            UnlockWrite();
        }
    } while (!pEntry);
    return pEntry;
}
}   // namespace f4m_140cb2a20

// @f4 0x140cb2db0
namespace f4m_140cb2db0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }

namespace anon_140cb2db0 {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* FUN_141b6cfb0(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void FUN_140cba9e0(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            FUN_141b6cfb0(p, arID);
            p->pNext = 0;
            p->Data.m_pObject = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon_140cb2db0::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_140cb2db0;

extern "C" CacheTraits_140cb2db0::TEntry DAT_1436f10c8;

namespace anon_140cb2db0 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_140cb2db0::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits_140cb2db0::TEntry** appTable, uint32_t auiTableSize, CacheTraits_140cb2db0::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits_140cb2db0> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x140cb2db0
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &DAT_1436f10c8);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436f10c8);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        FUN_140cba9e0(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1436f10c8) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon_140cb2db0
}   // namespace f4m_140cb2db0
