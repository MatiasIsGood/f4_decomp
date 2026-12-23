// src/f4staging/f4blk_140080000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x14008a080
namespace f4m_14008a080 {
class BSReadWriteLock {
public:
    void UnlockWrite();
};

class FUN_14008a080_Handler {
public:
    virtual void Release(uint32_t flags);
};

struct FUN_14008a080_Entry {
    char unknown0[0x12];
    uint8_t kind;
    char unknown13[5];
    uint32_t count;
};

struct FUN_14008a080_Owner {
    char unknown0[8];
    char registry[0x18];
    BSReadWriteLock lock;

    uint32_t FUN_14008a080();
};

void FUN_141b109b0(BSReadWriteLock* lock);
FUN_14008a080_Entry* FUN_1400436a0(FUN_14008a080_Owner* owner, uint8_t kind);
FUN_14008a080_Handler* FUN_140080530(void* registry, uint32_t kind);

// Drops one count from the entry registered under kind 0x7f and, when it reaches zero, releases its handler, under the write lock.
uint32_t FUN_14008a080_Owner::FUN_14008a080()
{
    BSReadWriteLock* outer = &lock;
    FUN_141b109b0(outer);
    FUN_14008a080_Entry* entry = FUN_1400436a0(this, 0x7f);
    uint32_t remaining = 0;
    if (entry) {
        uint32_t count = entry->count;
        if (count) {
            remaining = count - 1;
            entry->count = remaining;
        }
        if (!count || remaining == 0) {
            BSReadWriteLock* inner = &lock;
            FUN_141b109b0(inner);
            FUN_14008a080_Handler* handler = FUN_140080530(registry, entry->kind);
            if (handler) {
                handler->Release(1);
            }
            if (inner) {
                inner->UnlockWrite();
            }
        }
    }
    if (outer) {
        outer->UnlockWrite();
    }
    return remaining;
}
}   // namespace f4m_14008a080

// @f4 0x14008a130
namespace f4m_14008a130 {
// The object holding the lock at +0x20.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x20];
    BSSpinLock lock;   // +0x20
};

// The record returned by the lookup.  src: reasoned name
struct Record
{
    uint8_t  pad000[0x18];
    uint32_t field18;   // +0x18
};

extern "C" void FUN_141b10930(BSSpinLock* lock);
extern "C" void FUN_141b10bf0(BSSpinLock* lock);
extern "C" Record* FUN_1400436a0(Object* self, uint8_t kind);

// Holds the lock for the length of the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { FUN_141b10930(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            FUN_141b10bf0(m_lock);
    }

    BSSpinLock* m_lock;
};

// Returns the lookup record's value under the object's lock.  src: reasoned name
uint32_t FUN_14008a130(Object* self)
{
    LockGuard guard(self->lock);

    Record* record = FUN_1400436a0(self, 0x7f);
    uint32_t value = record != NULL ? record->field18 : 0;
    return value;
}
}   // namespace f4m_14008a130

// @f4 0x14008a180
namespace f4m_14008a180 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
struct MemoryScope {
    explicit MemoryScope(uint32_t value) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryScope() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
	void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Child_14008a180
{
	char pad[0x18];
	void* value;
};

struct Owner_14008a180;

Child_14008a180* FUN_1400436a0(Owner_14008a180* self, uint8_t kind) throw();
Child_14008a180* FUN_1400b85d0(void* memory, void* value) throw();
void FUN_140042fa0(Owner_14008a180* self, Child_14008a180* child) throw();
void FUN_140043ea0(Owner_14008a180* self, uint8_t kind) throw();

void FUN_14008a180(Owner_14008a180* self, void* value)
{
	MemoryScope scope(0x5e);

	if (value) {
		Child_14008a180* child = FUN_1400436a0(self, 0xa3);
		if (child) {
			child->value = value;
		} else {
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
			child = memory ? FUN_1400b85d0(memory, value) : 0;
			FUN_140042fa0(self, child);
		}
	} else {
		FUN_140043ea0(self, 0xa3);
	}

}
}   // namespace f4m_14008a180

// @f4 0x14008a430
namespace f4m_14008a430 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* pLock) : pLock(pLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

class TBO_InstanceData;

class ExtraInstanceData : public BSExtraData
{
public:
    void* pad18;
    TBO_InstanceData* pData;
};

class BaseExtraList
{
public:
    struct PresenceBitfield
    {
        bool HasType(unsigned char ucType) const
        {
            unsigned int uiIndex = ucType >> 3;
            if (uiIndex < 0x1b)
                return (ucBits[uiIndex] & (1 << (ucType & 7))) != 0;
            return false;
        }

        unsigned char ucBits[0x1b];
    };

    BSExtraData* GetExtraData(unsigned char ucType) const
    {
        BSExtraData* pFound = 0;
        if (pPresence && pPresence->HasType(ucType))
        {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
            {
                if (pExtra->ucType == ucType)
                    pFound = pExtra;
            }
        }
        return pFound;
    }

    BSExtraData* pHead;
    BSExtraData** ppTail;
    PresenceBitfield* pPresence;
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    void* vtbl;
    BaseExtraList kExtraData;
    mutable BSReadWriteLock kExtraRWLock;
};

// src: PC_PDB_2019 0x14008a430
TBO_InstanceData* ExtraDataList::GetInstanceData() const
{
    BSAutoReadLock kLock(&kExtraRWLock);
    TBO_InstanceData* pData = 0;
    ExtraInstanceData* pExtra = static_cast<ExtraInstanceData*>(kExtraData.GetExtraData(0xba));
    if (pExtra)
        pData = pExtra->pData;
    return pData;
}
}   // namespace f4m_14008a430

// @f4 0x14008a5e0
namespace f4m_14008a5e0 {
struct MemoryManager;

struct BSExtraData
{
    const void* vtable;
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
    uint8_t pad13;
    uint32_t pad14;
    char quickkeyIndex;
    uint8_t pad19[7];
};

class ExtraDataList
{
public:
    void SetFavorite(char acQuickkeyIndex);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142c52288;

BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);
bool FUN_140043ea0(ExtraDataList* list, uint8_t type);
BSExtraData* FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline BSExtraData* InitExtraFavorite(BSExtraData* extra, char quickkeyIndex)
{
    extra->next = 0;
    extra->flags = 0;
    extra->vtable = &DAT_142c52288;
    extra->type = 0x49;
    extra->quickkeyIndex = quickkeyIndex;
    return extra;
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

// src: PC_PDB_2019 0x14008a5e0
void ExtraDataList::SetFavorite(char acQuickkeyIndex)
{
    AllocationContextScope scope;
    scope.Enter(0x5e);

    BSExtraData* extra = FUN_1400436a0(this, 0x49);
    if (acQuickkeyIndex == -2)
    {
        FUN_140043ea0(this, 0x49);
    }
    else if (!extra)
    {
        BSExtraData* memory = static_cast<BSExtraData*>(AllocateExtra(sizeof(BSExtraData)));
        FUN_140042fa0(this, memory ? InitExtraFavorite(memory, acQuickkeyIndex) : 0);
    }
    else
    {
        extra->quickkeyIndex = acQuickkeyIndex;
    }

    scope.Leave();
}
}   // namespace f4m_14008a5e0

// @f4 0x14008a6d0
namespace f4m_14008a6d0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
bool FUN_14008a6d0(void* a)
{
    uint8_t v = 0xfe;
    void* r = FUN_1400436a0(a, 0x49);
    if (r) v = *(uint8_t*)((char*)r + 0x18);
    return v != 0xfe;
}
}   // namespace f4m_14008a6d0

// @f4 0x14008a700
namespace f4m_14008a700 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
uint8_t FUN_14008a700(void* a)
{
    void* r = FUN_1400436a0(a, 0x49);
    if (r) return *(uint8_t*)((char*)r + 0x18);
    return 0xfe;
}
}   // namespace f4m_14008a700

// @f4 0x14008a730
namespace f4m_14008a730 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFavorite type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveFavoriteExtraData(ExtraDataList* list)
{
    const unsigned char favoriteType = 0x49;
    return FUN_140043ea0(list, favoriteType);
}
}   // namespace f4m_14008a730

// @f4 0x14008a740
namespace f4m_14008a740 {
class ExtraDataList;

bool FUN_140023f30(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFromAlias type and the extra-data presence test.
bool ContainsFromAliasExtraData(const ExtraDataList* list)
{
    const unsigned char fromAliasType = 0x95;
    return FUN_140023f30(list, fromAliasType);
}
}   // namespace f4m_14008a740

// @f4 0x14008a750
namespace f4m_14008a750 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

class MemoryManager  // src: RTTI
{
public:
	void FUN_141b0f450(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct BSExtraData  // src: RTTI
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}

	virtual void Unk00();

	static void* operator new(size_t a_size)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		return DAT_1438cc980.Allocate(a_size, 0, false);
	}
	static void operator delete(void* a_memory);

	BSExtraData* next;   // 08
	uint16_t     flags;  // 10
	uint8_t      type;   // 12
};

class ExtraFromAlias : public BSExtraData  // src: RTTI
{
public:
	ExtraFromAlias() : BSExtraData(0x95), alias(0), aliasID(static_cast<uint32_t>(-1)) {}

	virtual void Unk00();

	void*    alias;    // 18
	uint32_t aliasID;  // 20
};

class ExtraDataList  // src: RTTI
{
public:
	BSExtraData* GetByType(uint8_t a_type);
	void FUN_140042fa0(BSExtraData* a_extra);  // add
	void FUN_140043ea0(uint8_t a_type);  // remove by type
	void FUN_14008a750(void* a_alias, uint32_t a_aliasID);
};

void ExtraDataList::FUN_14008a750(void* a_alias, uint32_t a_aliasID)
{
	AllocContext context(0x5E);
	if (a_alias) {
		ExtraFromAlias* extra = static_cast<ExtraFromAlias*>(GetByType(0x95));
		if (!extra) {
			extra = new ExtraFromAlias();
			FUN_140042fa0(extra);
		}
		extra->alias = a_alias;
		extra->aliasID = a_aliasID;
	} else {
		FUN_140043ea0(0x95);
	}
	context.Restore();
}
}   // namespace f4m_14008a750

// @f4 0x14008a850
namespace f4m_14008a850 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14008a850
{
    explicit ScopedMemoryContext_14008a850(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14008a850() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraFriendHits : public BSExtraData
{
public:
    ExtraFriendHits() throw();
};

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();
void FUN_1400bcd00(BSExtraData* extra) throw();
void FUN_1400bcde0(BSExtraData* extra) throw();

void FUN_14008a850(ExtraDataList* list)
{
    ScopedMemoryContext_14008a850 scope(0x5e);
    BSExtraData* extra = list->GetByType(0x44);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
        extra = memory ? new (memory) ExtraFriendHits() : 0;
        FUN_140042fa0(list, extra);
    }
    FUN_1400bcd00(extra);
    FUN_1400bcde0(extra);
}
}   // namespace f4m_14008a850

// @f4 0x14008a920
namespace f4m_14008a920 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);
unsigned int FUN_1400bcde0(BSExtraData* hits);

// src: CommonLibF4 kFriendHits and the count after expired hit times are removed.
unsigned int CountRecentFriendHits(const ExtraDataList* list)
{
    const unsigned char friendHitsType = 0x44;
    BSExtraData* hits = FUN_1400436a0(list, friendHitsType);
    return hits ? FUN_1400bcde0(hits) : 0;
}
}   // namespace f4m_14008a920

// @f4 0x14008a950
namespace f4m_14008a950 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kFriendHits type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveFriendHitsExtraData(ExtraDataList* list)
{
    const unsigned char friendHitsType = 0x44;
    return FUN_140043ea0(list, friendHitsType);
}
}   // namespace f4m_14008a950

// @f4 0x14008aa90
namespace f4m_14008aa90 {
// src: RTTI (class key)
class TESObjectREFR;

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// One entry of an object's extra data.  src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint8_t pad010[0x8];
};

// An extra-data entry that holds the head-tracking target handle (type 0x45).  src: reasoned (class name unknown)
class ExtraReferenceHandleEntry : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> handle;  // src: reasoned (read at +0x18)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* FUN_1400436a0(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetHeadTrackTargetExtra() const;
};

// The head-tracking target, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetHeadTrackTargetExtra() const
{
    ExtraReferenceHandleEntry* extra = static_cast<ExtraReferenceHandleEntry*>(FUN_1400436a0(0x45));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->handle) : DAT_1438cce04;
}
}   // namespace f4m_14008aa90

// @f4 0x14008aad0
namespace f4m_14008aad0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned DAT_1467347b4;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int DAT_146a8c9c0;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* FUN_1400436a0(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void FUN_140042fa0(void* aList, void* aExtra);
// ExtraDataList::RemoveExtra  // src: PDB 1.10.155
extern void FUN_140043ea0(void* aList, unsigned char aType);
// ExtraRefractionProperty::ExtraRefractionProperty  // src: PDB 1.10.155
extern void* FUN_1400bcf20(void* aMemory, float aRefractionPower);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* aBuffer, void* aFence);

struct ExtraRefractionProperty
{
    char pad[0x18];
    float fRefractionPower; // src: PDB 1.10.155
};

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5e; }
};

// FUN_14008aad0 - ExtraDataList::SetRefractionPropertyExtra  // src: PDB 1.10.155
void FUN_14008aad0(void* aList, bool abFlag, float afRefractionPower)
{
    Marker marker;

    if (abFlag)
    {
        void* extra = FUN_1400436a0(aList, 0x47);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
            if (memory)
                extra = FUN_1400bcf20(memory, afRefractionPower);
            else
                extra = nullptr;
            FUN_140042fa0(aList, extra);
        }
        ((ExtraRefractionProperty*)extra)->fRefractionPower = afRefractionPower;
    }
    else
    {
        FUN_140043ea0(aList, 0x47);
    }

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_14008aad0

// @f4 0x14008abc0
namespace f4m_14008abc0 {
class ExtraDataList;
class BSExtraData;

BSExtraData* FUN_1400436a0(const ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kRefractionProperty and the locked ExtraDataList lookup.
BSExtraData* GetRefractionPropertyExtraData(const ExtraDataList* list)
{
    const unsigned char refractionPropertyType = 0x47;
    return FUN_1400436a0(list, refractionPropertyType);
}
}   // namespace f4m_14008abc0

// @f4 0x14008acc0
namespace f4m_14008acc0 {
// src: RTTI (class key)
class TESObjectREFR;

// src: modding community (Buffout 4 PDB)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of type T.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    Handle untyped;
};

// The handle that points at nothing.  src: reasoned (returned when the entry is missing)
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// One entry of an object's extra data.  src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint8_t pad010[0x8];
};

// The extra data that records the reference an object was made from.  src: RTTI
class ExtraOriginalReference : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> originalRef;  // src: reasoned (read at +0x18)
};

// The extra data of a form or reference.  src: modding community (Buffout 4 PDB)
class ExtraDataList {
public:
    // ExtraDataList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* FUN_1400436a0(uint8_t type) const;

    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

// The reference this object was made from, or the null handle.  src: modding community (Buffout 4 PDB)
BSPointerHandle<TESObjectREFR> ExtraDataList::GetOriginalReference() const
{
    ExtraOriginalReference* extra = static_cast<ExtraOriginalReference*>(FUN_1400436a0(0x20));
    return extra ? BSPointerHandle<TESObjectREFR>(extra->originalRef) : DAT_1438cce04;
}
}   // namespace f4m_14008acc0

// @f4 0x14008ad00
namespace f4m_14008ad00 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" RefCounted* FUN_1400436a0(void* owner, unsigned char size);
extern "C" bool FUN_1400b7250(RefCounted* obj, RefCounted** result);

static RefCounted* AddRef(RefCounted* p)
{
    if (p)
        _InterlockedIncrement(&p->refCount);
    return p;
}

bool FUN_14008ad00(void* owner, RefCounted** out)
{
    RefCounted* obj = FUN_1400436a0(owner, 0x10);
    RefCounted* local = nullptr;
    if (obj)
        FUN_1400b7250(obj, &local);

    RefCounted* old = *out;
    if (local != old)
    {
        *out = AddRef(local);
        if (old)
        {
            if (_InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
                ((void (*)(RefCounted*, int))old->vtable[0])(old, 1);
        }
    }

    bool result = (*out != nullptr);
    RefCounted* dying = local;
    if (dying)
    {
        if (_InterlockedDecrement(&dying->refCount) == 0)
            ((void (*)(RefCounted*, int))dying->vtable[0])(dying, 1);
    }
    return result;
}
}   // namespace f4m_14008ad00

// @f4 0x14008adb0
namespace f4m_14008adb0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_14008adb0(void* a)
{
    void* r = FUN_1400436a0(a, 0xe);
    if (r) return (char*)r + 0x18;
    return nullptr;
}
}   // namespace f4m_14008adb0

// @f4 0x14008ade0
namespace f4m_14008ade0 {
extern "C" {
uint8_t* FUN_1400436a0(void* owner, uint8_t type);
void FUN_142b54440();
int FUN_142936bcc(void (*callback)());
extern uint64_t DAT_1458d06a0;
extern uint32_t DAT_1458d06a8;
}

// src: reasoned name from the type ID and shared fallback slot.
uint64_t* GetType17ExtraDataSlot(void* owner)
{
    uint8_t* extra = FUN_1400436a0(owner, 0x11);
    uint32_t flags = DAT_1458d06a8;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_1458d06a0 = 0;
        DAT_1458d06a8 = flags;
        FUN_142936bcc(FUN_142b54440);
    }

    return extra ? reinterpret_cast<uint64_t*>(extra + 0x18) : &DAT_1458d06a0;
}
}   // namespace f4m_14008ade0

// @f4 0x14008ae40
namespace f4m_14008ae40 {
extern "C" {
const uint8_t* FUN_1400436a0(void* owner, uint8_t type);
void FUN_1400acfa0(void* output, const void* value);
}

// src: reasoned name
bool TryCopyExtraDataValue(void* owner, void* output)
{
    const uint8_t* extraData = FUN_1400436a0(owner, 0x29);
    if (extraData)
        FUN_1400acfa0(output, extraData + 0x18);

    return extraData != nullptr;
}
}   // namespace f4m_14008ae40

// @f4 0x14008ae80
namespace f4m_14008ae80 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* FUN_14008ae80(void* a) { R* r = (R*)FUN_1400436a0(a, 0x2a); return r ? r->v : nullptr; }
}   // namespace f4m_14008ae80

// @f4 0x14008aeb0
namespace f4m_14008aeb0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void* FUN_14008aeb0(void* a) { void* r = FUN_1400436a0(a, 0x64); return r ? (char*)r + 0x18 : nullptr; }
}   // namespace f4m_14008aeb0

// @f4 0x14008aee0
namespace f4m_14008aee0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* FUN_14008aee0(void* a) { R* r = (R*)FUN_1400436a0(a, 0x2b); return r ? r->v : nullptr; }
}   // namespace f4m_14008aee0

// @f4 0x14008af10
namespace f4m_14008af10 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
struct R { char pad[0x18]; void* v; };
void* FUN_14008af10(void* a) { R* r = (R*)FUN_1400436a0(a, 0x2c); return r ? r->v : nullptr; }
}   // namespace f4m_14008af10

// @f4 0x14008af40
namespace f4m_14008af40 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void* FUN_14008af40(void* a) { void* r = FUN_1400436a0(a, 0x21); if (r) { void* p = *(void**)((char*)r + 0x18); if (p) { if (*(uint8_t*)((char*)p + 0x1a) == 0x2d) return p; } } return nullptr; }
}   // namespace f4m_14008af40

// @f4 0x14008af70
namespace f4m_14008af70 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void* FUN_14008af70(void* a) { void* r = FUN_1400436a0(a, 0x21); if (r) { void* p = *(void**)((char*)r + 0x18); if (p) { if (*(uint8_t*)((char*)p + 0x1a) == 0xe) return p; } } return nullptr; }
}   // namespace f4m_14008af70

// @f4 0x14008afa0
namespace f4m_14008afa0 {
class BSExtraData;
class TESNPC;

// Partial form layout. src: PC_PDB_2019 0x14008afa0
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t aiSearchID);
    unsigned char baseAndSourceFiles[16];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESNPC : public TESForm {};
class Actor : public TESForm {
public:
    TESNPC* GetNPC() const;
};

// Only ownership fields are accessed here; the extra-data base is opaque.
class ExtraOwnership {
public:
    unsigned char extraDataBase[24];
    TESForm* owner;
    uint32_t ownerReferenceID;

    TESForm* ResolveOwner() const
    {
        Actor* actor = 0;
        TESForm* reference = TESForm::GetFormByNumericID(ownerReferenceID);
        if (reference)
            actor = reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor)
            return actor->GetNPC();
        return owner;
    }
};

class ExtraDataList {
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    TESForm* GetOwner() const;
};

// src: PC_PDB_2019 0x14008afa0
TESForm* ExtraDataList::GetOwner() const
{
    TESForm* owner = 0;
    ExtraOwnership* ownership = reinterpret_cast<ExtraOwnership*>(GetExtraData(0x21));
    if (ownership)
        owner = ownership->ResolveOwner();
    return owner;
}
}   // namespace f4m_14008afa0
