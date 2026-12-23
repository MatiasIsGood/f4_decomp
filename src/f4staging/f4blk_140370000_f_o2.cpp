// src/f4staging/f4blk_140370000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14037f080
namespace f4m_14037f080 {
// name: solver name (callers: location conditions, LocationAllowsReset)

struct LazyChildNode {
    uint64_t pad_00[10];
    LazyChildNode* child;
    uint64_t pad_58[2];
    LazyChildNode* created;

    LazyChildNode* GetChild(bool create);
};

// src: reasoned name (returns the cached child, creating it from the source node when asked)
LazyChildNode* LazyChildNode::GetChild(bool create)
{
    LazyChildNode* result = created;
    if (create && !result && child) {
        result = child->GetChild(true);
    }
    return result;
}
}   // namespace f4m_14037f080

// @f4 0x14037f0b0
namespace f4m_14037f0b0 {
struct MatchKey;

// Embedded matcher: slot 1 tests a key.
class Matcher
{
public:
    virtual ~Matcher();
    virtual bool Matches(MatchKey* key, void* context);
};

// Node of a singly linked chain of matchers.
struct MatcherNode
{
    uint8_t unk00[0x38];
    Matcher matcher;     // 0x38
    uint8_t unk40[0x10];
    MatcherNode* next;   // 0x50
};

// Returns the first node from node onwards whose matcher accepts key (the start node when there is no key).
MatcherNode* FUN_14037f0b0(MatcherNode* node, MatchKey* key)
{
    if (key)
    {
        bool found = false;
        while (node && !found)
        {
            if (!node->matcher.Matches(key, 0))
                node = node->next;
            else
                found = true;
        }
    }
    return node;
}
}   // namespace f4m_14037f0b0

// @f4 0x14037f130
namespace f4m_14037f130 {
// BGSLocation::SetLocationCleared  // src: PDB 1.10.155

struct BGSLocation {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeMask); // 0x68

    char pad08[0x12c];
    bool bCleared;     // 0x134
    bool bEverCleared; // 0x135

    void SetLocationCleared(bool val);
};

struct BGSClearLocationEvent {
    BGSLocation* pLocation;
};

extern unsigned int DAT_14374ab6c;

BGSClearLocationEvent* FUN_1407e7240(BGSClearLocationEvent* event, BGSLocation* location);
void* FUN_14038ad70();
void FUN_1407ed840(void* manager, unsigned int eventIndex, BGSClearLocationEvent* event);
void FUN_1404366b0(BGSLocation* location);

void BGSLocation::SetLocationCleared(bool val) {
    bCleared = val;
    bEverCleared = bEverCleared || val;
    if (val) {
        BGSClearLocationEvent clearLocationEvent;
        FUN_1407e7240(&clearLocationEvent, this);
        void* manager = FUN_14038ad70();
        FUN_1407ed840(manager, DAT_14374ab6c, &clearLocationEvent);
        AddChange(0x80000000);
    }
    FUN_1404366b0(this);
}
}   // namespace f4m_14037f130

// @f4 0x14037f1b0
namespace f4m_14037f1b0 {
class BGSLocation;
struct TESDataHandlerPostBuildFileListEvent;
class TESObjectList;
class TESRegionList;

template <class Event>
class BSTEventSink;

// src: reasoned names for the typed interface over the shared array bases.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(data);
        return first;
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};

// src: modding community (event source layout).
template <class Event>
class BSTEventSource
{
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

// src: modding community (NetImmerse primitive array layout).
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();

    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

// src: modding community (encounter-zone data).
class BGSEncounterZone : public TESForm
{
public:
    void SetDetachTime(unsigned int time);

    TESForm* zoneOwner;
    BGSLocation* location;
};

// src: PC_PDB_2019 (callee names).
class TESObjectCELL : public TESForm
{
public:
    BGSLocation* GetLocation();
    void SetDetachTime(unsigned int time, bool resetAll);
};

// src: modding community (form arrays and interior cell array).
class TESDataHandler
{
public:
    bool singletonInitialized;
    BSTEventSource<TESDataHandlerPostBuildFileListEvent> postBuildFileListEventSource;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[159];
    TESRegionList* regionList;
    NiTPrimitiveArray<TESObjectCELL*> interiorCells;
};

// src: PC_PDB_2019 (singleton pointer).
extern TESDataHandler* DAT_1458cf080;

// src: PC_PDB_2019 (class name and primary base).
class BGSLocation : public TESForm
{
public:
    void Reset();
};

// src: PC_PDB_2019 0x14037f1b0
void BGSLocation::Reset()
{
    // src: modding community (ECZN form type).
    const unsigned int encounterZoneFormType = 0x6a;
    const unsigned int resetDetachTime = UINT32_MAX;

    for (TESForm* form : DAT_1458cf080->formArrays[encounterZoneFormType]) {
        BGSEncounterZone* zone = static_cast<BGSEncounterZone*>(form);
        if (zone && zone->location == this)
            zone->SetDetachTime(resetDetachTime);
    }

    TESDataHandler* handler = DAT_1458cf080;
    const unsigned int cellCount = handler->interiorCells.size;
    for (unsigned int cellIndex = 0; cellIndex < cellCount; ++cellIndex) {
        TESObjectCELL* cell = handler->interiorCells.data[cellIndex];
        if (cell && cell->GetLocation() == this)
            cell->SetDetachTime(resetDetachTime, false);
    }
}
}   // namespace f4m_14037f1b0

// @f4 0x14037f2a0
namespace f4m_14037f2a0 {
// addr: 0x14037f2a0
// src: public symbol name, PC_PDB_2019 0x14037f2a0
// BGSLocation::IsBoss: true when the reference carries any boss location ref type

class BGSLocationRefType_14037f2a0;

class TESObjectREFR_14037f2a0
{
public:
    // HasLocationRefType
    bool FUN_140480d10(BGSLocationRefType_14037f2a0* apRefType) const;
};

class TESForm_14037f2a0
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;                                   // 0x1a
};

enum ForEachResult_14037f2a0
{
    kContinue_14037f2a0 = 0,
    kStop_14037f2a0 = 1
};

struct BossRefTypeChecker_14037f2a0
{
    const TESObjectREFR_14037f2a0* pRef;
    bool& bFound;

    ForEachResult_14037f2a0 operator()(TESForm_14037f2a0* apForm)
    {
        bFound = apForm && apForm->ucFormType == 5 && pRef->FUN_140480d10((BGSLocationRefType_14037f2a0*)apForm);
        return bFound ? kStop_14037f2a0 : kContinue_14037f2a0;
    }
};

struct FormArray_14037f2a0
{
    TESForm_14037f2a0** data;                                             // 0x00
    uint32_t capacity;                                          // 0x08
    uint32_t pad0c;
    uint32_t size;                                              // 0x10

    struct iterator_14037f2a0
    {
        TESForm_14037f2a0** p;
        TESForm_14037f2a0*& operator*() const { return *p; }
        iterator_14037f2a0& operator++() { ++p; return *this; }
        bool operator!=(TESForm_14037f2a0** o) const { return p != o; }
    };
    iterator_14037f2a0 begin() { iterator_14037f2a0 r; r.p = size == 0 ? 0 : data; return r; }
    TESForm_14037f2a0** end() { return size == 0 ? 0 : data + size; }

    __forceinline ForEachResult_14037f2a0 ForEach(BossRefTypeChecker_14037f2a0& arFunctor)
    {
        iterator_14037f2a0 it = begin();
        TESForm_14037f2a0** itEnd = end();
        for (; it != itEnd; ++it)
        {
            if (arFunctor(*it) == kStop_14037f2a0)
                return kStop_14037f2a0;
        }
        return kContinue_14037f2a0;
    }
};

class BGSListForm_14037f2a0
{
public:
    char pad00[0x20];
    FormArray_14037f2a0 forms;                                            // 0x20
};

extern BGSListForm_14037f2a0* DAT_1459d6520;

class BGSLocation_14037f2a0
{
public:
    // IsBoss
    static bool FUN_14037f2a0(const TESObjectREFR_14037f2a0& arRef);
};

bool BGSLocation_14037f2a0::FUN_14037f2a0(const TESObjectREFR_14037f2a0& arRef)
{
    bool bFound = false;
    if (DAT_1459d6520 && arRef.FUN_140480d10(0))
    {
        BossRefTypeChecker_14037f2a0 checker = { &arRef, bFound };
        DAT_1459d6520->forms.ForEach(checker);
    }
    return bFound;
}
}   // namespace f4m_14037f2a0

// @f4 0x14037f360
namespace f4m_14037f360 {
// Asks the manager in DAT_1459d6520, when there is one, to fill in a 32-bit result for the given key through a visitor
// (FUN_1403852c0 walks the manager with a two-word context: the key and where to write the result).
struct ResultRequest
{
	void* m_key;
	unsigned int* m_result;
};

void FUN_1403852c0(void* a_manager, ResultRequest* a_request);

extern void* DAT_1459d6520;

unsigned int FUN_14037f360(void* a_key)
{
	unsigned int result = 0;
	if (DAT_1459d6520)
	{
		ResultRequest request;
		request.m_key = a_key;
		request.m_result = &result;
		FUN_1403852c0(DAT_1459d6520, &request);
		return result;
	}
	return 0;
}
}   // namespace f4m_14037f360

// @f4 0x14037f3b0
namespace f4m_14037f3b0 {
// src: reasoned — resolves the first available data pointer in an object's
// parent chain.
void *FindInheritedObjectData(const void *object) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  void *value = *reinterpret_cast<void *const *>(data + 0x60);
  if (value)
    return value;
  const void *parent = *reinterpret_cast<void *const *>(data + 0x50);
  return parent ? FindInheritedObjectData(parent) : 0;
}
}   // namespace f4m_14037f3b0

// @f4 0x14037f750
namespace f4m_14037f750 {
extern unsigned DAT_1467347b4;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;  // thread-local load marker

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

// BGSLocation::HandleLocationLoad  // src: PDB 1.10.155
extern void FUN_14037f800(void* apLocation);

// src: PDB 1.10.155
struct BGSLocation
{
    char pad0[0x50];
    BGSLocation* pParentLoc;   // 0x50
    char pad58[0xB0];
    volatile int iLoadedCount; // 0x108
    char pad10C[0x1C];
    BSSpinLock LocLoadedLock;  // 0x128
};

// Holds the location's spin lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(BGSLocation* apLocation) : lock(&apLocation->LocLoadedLock) {}
};

// Saves the thread-local load marker on entry; the caller restores it when done.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 104; }
};

// BGSLocation::LoadLocation  // src: PDB 1.10.155
void FUN_14037f750(BGSLocation* apLocation)
{
    GuardHolder guard;
    LockHolder holder(apLocation);

    FUN_1400244d0(holder.lock, nullptr);

    if (++apLocation->iLoadedCount == 1)
        FUN_14037f800(apLocation);

    BGSLocation* pParentLoc = apLocation->pParentLoc;
    if (pParentLoc != nullptr)
        FUN_14037f750(pParentLoc);

    if (holder.lock != nullptr)
    {
        holder.lock->Unlock();
    }

    DAT_146a8c9c0 = guard.saved;
}
}   // namespace f4m_14037f750

// @f4 0x14037fc00
namespace f4m_14037fc00 {
// FUN_14037fc00: fills a location record for a reference: its form ID, its worldspace (or its
// interior cell) and the packed coordinates of its exterior cell, 0x7fff7fff when there are none.

class TESObjectCELL;

class TESWorldSpace
{
public:
    unsigned char pad00[0x14];
    unsigned int formID;
};

class TESObjectCELL
{
public:
    void FUN_1403b1080(short* a_x, short* a_y);

    bool IsInterior() const { return (cellFlags & 1) != 0; }

    unsigned char pad00[0x14];
    unsigned int formID;
    unsigned char pad18[0x28];
    unsigned char cellFlags;
};

class TESObjectREFR
{
public:
    unsigned char pad00[0x14];
    unsigned int formID;
    unsigned char pad18[0xa0];
    TESObjectCELL* parentCell;
};

TESWorldSpace* FUN_14040f290(TESObjectREFR* a_ref);

struct RefLocation
{
    unsigned int refID;
    unsigned int spaceID;
    unsigned int cellCoords;
};

void FUN_14037fc00(TESObjectREFR* a_ref, RefLocation* a_location)
{
    if (!a_ref) {
        return;
    }
    a_location->refID = a_ref->formID;
    TESWorldSpace* worldSpace = FUN_14040f290(a_ref);
    TESObjectCELL* cell = a_ref->parentCell;
    if (worldSpace) {
        a_location->spaceID = worldSpace->formID;
        if (cell && !cell->IsInterior()) {
            short x;
            short y;
            cell->FUN_1403b1080(&x, &y);
            a_location->cellCoords = (x << 16) | static_cast<unsigned short>(y);
            return;
        }
    } else if (cell && cell->IsInterior()) {
        a_location->spaceID = cell->formID;
        a_location->cellCoords = 0x7fff7fff;
        return;
    } else {
        a_location->spaceID = 0;
    }
    a_location->cellCoords = 0x7fff7fff;
}
}   // namespace f4m_14037fc00

// @f4 0x14037fcb0
namespace f4m_14037fcb0 {
struct Local20;
struct Arg2;
struct Localm28;

struct Local20
{
	unsigned char u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Localm28
{
	void* p0;
	void* p8;
	void* p10;
};

void FUN_140385660(unsigned __int64, void*);

unsigned int FUN_14037fcb0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	Localm28 kLocalm28;
	Local20 kLocal20;
	kLocal20.u0 = 0;
	if (apArg2)
	{
	apArg2->u0 = 0;
	}
	kLocalm28.p0 = &auiArg1;
	kLocalm28.p8 = &kLocal20;
	kLocalm28.p10 = &apArg2;
	FUN_140385660(auiArg0, &kLocalm28);
	return kLocal20.u0;
}
}   // namespace f4m_14037fcb0

// @f4 0x14037fd10
namespace f4m_14037fd10 {
extern "C" void* FUN_14040eff0(void* self);

struct Cls_14037fd10 {
    uint8_t unk00[0x50];
    Cls_14037fd10* next;
};

extern "C" bool FUN_14037fd10(Cls_14037fd10* self, Cls_14037fd10* obj, bool flag)
{
    bool found = false;
    if (obj != nullptr) {
        Cls_14037fd10* node;
        if (flag) {
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void* (__fastcall *Fn)(Cls_14037fd10*);
            node = static_cast<Cls_14037fd10*>(reinterpret_cast<Fn>(vtable[0x260 / 8])(obj));
        } else {
            node = static_cast<Cls_14037fd10*>(FUN_14040eff0(obj));
        }
        while (node != nullptr && !found) {
            if (node == self) {
                found = true;
            } else {
                node = node->next;
            }
        }
    }
    return found;
}
}   // namespace f4m_14037fd10

// @f4 0x14037fd70
namespace f4m_14037fd70 {
void FUN_141b10930( void* lock ) throw();
void FUN_141b10bf0( void* lock ) throw();

struct LookupEntry  // src: reasoned
{
	void* key;
	float value;
};

struct LookupArray  // src: reasoned
{
	LookupEntry* data;
	uint64_t capacity;
	uint32_t count;

	LookupEntry* find( void* key )
	{
		LookupEntry* stop = nullptr;
		LookupEntry* it = nullptr;
		if ( count != 0 )
		{
			it = data;
			stop = it + count;
		}
		LookupEntry* found = nullptr;
		for ( ; it != stop; ++it )
		{
			if ( it->key == key )
			{
				found = it;
				break;
			}
		}
		return found;
	}
};

struct ScopedLock  // src: reasoned
{
	void* lock;
	ScopedLock( void* l ) : lock( l ) { FUN_141b10930( lock ); }
	~ScopedLock()
	{
		if ( lock )
		{
			FUN_141b10bf0( lock );
		}
	}
};

struct LookupTableOwner  // src: reasoned
{
	uint64_t header[0x22];
	LookupArray entries;
	uint64_t extra[2];
	uint64_t lockStorage;

	float FUN_14037fd70( void* key );  // src: reasoned
};

float LookupTableOwner::FUN_14037fd70( void* key )
{
	ScopedLock guard( &lockStorage );
	float result = 0.0f;
	if ( key )
	{
		LookupEntry* found = entries.find( key );
		if ( found )
		{
			result = found->value;
		}
	}
	return result;
}
}   // namespace f4m_14037fd70

// @f4 0x14037ff60
namespace f4m_14037ff60 {
struct Query {
    __forceinline Query(void* owner, void* target, uint32_t flags, bool first, bool second) : owner(owner), result(0), target(target), flags(flags), first(first), second(second), results(0) {}

    void* owner;
    void* result;
    void* target;
    uint32_t flags;
    bool first;
    bool second;
    uint8_t pad1e[2];
    union {
        uint64_t results;
        struct {
            uint32_t value;
            uint32_t extra;
        };
    };
};

void FUN_140385880(void* owner, Query* query);

// Runs a query and returns its value.
uint32_t FUN_14037ff60(void* owner, void* target, uint32_t flags, bool first, uint32_t* extra, bool second) {
    Query query(owner, target, flags, first, second);
    FUN_140385880(owner, &query);
    if (extra) {
        *extra = query.extra;
    }
    return query.value;
}
}   // namespace f4m_14037ff60

// @f4 0x14037ffc0
namespace f4m_14037ffc0 {
// src: PC_PDB_2019 0x14037ffc0 — BGSLocation::CheckLocationCleared

extern "C" void* DAT_1459d6520;
extern "C" char DAT_142c4bb83[];

extern "C" void FUN_140385880(void* location, void* counter);
extern "C" void FUN_14037f130(void* location, bool cleared);
extern "C" void* FUN_14006b2a0();
extern "C" void* FUN_14082fd30();
extern "C" void FUN_142486d40(const void* event);
extern "C" void* FUN_140382620();
extern "C" void FUN_14038a6f0(void* source, const void* event);

// The keyword-form subobject at offset 0x38: virtual slot 1 tests a keyword.
class KeywordChecker {
public:
    virtual bool FirstSlot(void* keyword, unsigned int flags);
    virtual bool HasKeyword(void* keyword, unsigned int flags);
};

struct DefaultObjectManager {
    char pad[0x818];
    void* clearedKeyword;
};

struct RefTypeFlagCheckCounter {
    void* location;
    void* flagTable;
    uint64_t reserved10;
    uint32_t reserved18;
    uint8_t flag1c;
    uint8_t flag1d;
    uint32_t matched20;
    uint32_t count;
};

struct BSMusicEvent {
    void* source;
    uint32_t type;
    const char* name;
};

struct LocationClearedEvent {
    uint32_t cleared;
};

class BGSLocation {
public:
    char pad00[0x38];
    KeywordChecker keywordChecker;
    char pad40[0xF0];
    uint32_t uiLastChecked;
    bool bCleared;
    char pad138[0x8];

    bool CheckLocationCleared(unsigned int auiCurrentTime, bool abForceCheck);
};

bool BGSLocation::CheckLocationCleared(unsigned int auiCurrentTime, bool abForceCheck)
{
    if (!abForceCheck && auiCurrentTime - uiLastChecked == 0)
        return bCleared;

    uiLastChecked = auiCurrentTime;
    const bool wasCleared = bCleared;

    {
        RefTypeFlagCheckCounter counter;
        counter.flagTable = DAT_1459d6520;
        counter.location = this;
        counter.reserved10 = 0;
        counter.reserved18 = 0;
        counter.flag1c = 1;
        counter.flag1d = 1;
        counter.matched20 = 0;
        counter.count = 0;

        FUN_140385880(this, &counter);

        if (counter.count != 0)
            FUN_14037f130(this, counter.matched20 >= counter.count);
    }

    LocationClearedEvent clearedEvent;
    if (wasCleared != bCleared && bCleared) {
        DefaultObjectManager* manager = static_cast<DefaultObjectManager*>(FUN_14006b2a0());
        if (keywordChecker.HasKeyword(manager->clearedKeyword, 0)) {
            void* music = FUN_14082fd30();
            if (music) {
                BSMusicEvent event = { static_cast<char*>(music) + 0x20, 0, DAT_142c4bb83 };
                FUN_142486d40(&event);
            }
            FUN_14038a6f0(FUN_140382620(), &clearedEvent);
        }
    }

    return bCleared;
}
}   // namespace f4m_14037ffc0
