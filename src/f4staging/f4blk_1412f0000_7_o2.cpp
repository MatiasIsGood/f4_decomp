// src/f4staging/f4blk_1412f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"

// @f4 0x1412f7020
namespace f4m_1412f7020 {
void FUN_1412f8070(void* self, void** value);

void FUN_1412f7020(void* self, void* value)
{
    void* saved = value;
    FUN_1412f8070((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1412f7020

// @f4 0x1412f7050
namespace f4m_1412f7050 {
void FUN_1412f81f0(void* self, void** value);

void FUN_1412f7050(void* self, void* value)
{
    void* saved = value;
    FUN_1412f81f0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1412f7050

// @f4 0x1412f70e0
namespace f4m_1412f70e0 {
struct MagicEffectApplyFilter
{
    uint64_t first;
    uint64_t second;
};

bool FUN_1412ed930(const MagicEffectApplyFilter* apEntry, void* apArg1, void* apArg2);

enum ForEachResult { kStop, kContinue };

struct MatchesAllFiltersFunctor
{
    bool* allMatch;
    void* arg1;
    void* arg2;

    ForEachResult operator()(const MagicEffectApplyFilter& arEntry) const
    {
        *allMatch = FUN_1412ed930(&arEntry, arg1, arg2);
        return *allMatch ? kContinue : kStop;
    }
};

class MagicEffectApplyFilterArray
{
public:
    class iterator
    {
    public:
        iterator(MagicEffectApplyFilter* apEntry) : entry(apEntry) {}
        MagicEffectApplyFilter& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        MagicEffectApplyFilter* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult FUN_1412f70e0(const MatchesAllFiltersFunctor& functor) const;

    MagicEffectApplyFilter* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x1412f70e0 (BSTArray<GameScript::MagicEffectApplyFilter>::ForEach<lambda>; placeholder name)
ForEachResult MagicEffectApplyFilterArray::FUN_1412f70e0(const MatchesAllFiltersFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1412f70e0

// @f4 0x1412f71e0
namespace f4m_1412f71e0 {
// src: PC_PDB_2019 0x1412f71e0
// BGSListForm::ForEachIDAndItemInList<lambda>(const lambda& arFunc) const
// (Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp): hands every form of the list, then every form id
// a script added at run time, to the combat event filter until it reports a match.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, the parts used here)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) const { return ((T*)data)[auiIndex]; }
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    virtual ~TESForm();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSListForm)
class BGSListForm : public TESForm
{
public:
    template <class Func>
    void ForEachIDAndItemInList(const Func& arFunc) const;

    BSTArray<TESForm*> ArrayOfForms;                  // 20
    BSTArray<unsigned int>* pScriptAddedTempFormA;    // 38
    unsigned int iScriptAddedFormCount;               // 40
};

// GameScript::`anonymous namespace'::SimpleFormPassesFilter: does the form pass the event filter?
bool FUN_1412ec3e0(const TESForm* apFilter, TESForm* apForm);

// The filter lambda of BGSGameScriptCombatEventHandler.cpp: records whether the form passes the filter and stops at the
// first one that does.
struct FormPassesFilterLambda
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        rbPasses = FUN_1412ec3e0(rpFilter, apForm);
        return rbPasses ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbPasses;              // 00
    const TESForm* const& rpFilter;   // 08
};

template <class Func>
void BGSListForm::ForEachIDAndItemInList(const Func& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < ArrayOfForms.GetSize() && eResult == BSContainer::kContinue; ++i)
        eResult = arFunc(ArrayOfForms[i]);

    if (pScriptAddedTempFormA && eResult == BSContainer::kContinue) {
        for (unsigned int i = 0; i < pScriptAddedTempFormA->GetSize() && eResult == BSContainer::kContinue; ++i)
            eResult = arFunc(TESForm::GetFormByNumericID((*pScriptAddedTempFormA)[i]));
    }
}

template void BGSListForm::ForEachIDAndItemInList<FormPassesFilterLambda>(const FormPassesFilterLambda&) const;
}   // namespace f4m_1412f71e0

// @f4 0x1412f7290
namespace f4m_1412f7290 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
namespace BSScript { class Object; }
typedef struct {} BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};
typedef struct { long refCount; } BSIntrusiveRefCounted;
namespace GameScript { namespace {
struct MagicEffectApplyFilterSet : public BSIntrusiveRefCounted { void* filters; };
}}
typedef struct {} BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S>
struct BSTScatterTableEntry { K key; V value; BSTScatterTableEntry* next; };

extern "C" {
    extern char DAT_142d8e9c8[];
    extern void* const DAT_142d8eb78[];
    uint64_t FUN_1426ec110(void* obj);
    uint32_t FUN_141b42170(void* str);
    bool FUN_142710cc0(void* name, void* obj);
    void FUN_14270a120(void* msg);
    void FUN_14270a140(void* msg);
    void FUN_14270a8f0(void* reporter, void* msg, uint32_t severity);
    void FUN_141b41ca0(void* str);
    void FUN_141b41e60(void* str);
}

struct BSFixedStringLocal { void* data; };
struct ErrorLoggerLocal { uint8_t pad[0x190]; void* reporter; };
struct MessageLocal { void* vtable; void* captures; };
struct __declspec(align(16)) CombineLocal {
    void* strData;
    void* f00;
    void* global;
    void* f08;
    void* entry;
    void* logger;
};
typedef void* (FnGetReporter)(void*);

struct FunctorLocal {
    void* f00;
    void* f08;
    uint64_t handle;
    BSFixedStringLocal* name;
    ErrorLoggerLocal* logger;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,S> EntryType; };

typedef BSTScatterTableTraits<
    BSTSmartPointer<BSScript::Object>,
    BSTSmartPointer<GameScript::MagicEffectApplyFilterSet>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::MagicEffectApplyFilterSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> TableTraits;

// src: PC_PDB_2019 0x1412f7290
struct TableLocal {
    unsigned char _pad0[4];
    unsigned int uiSize;
    unsigned char _pad1[0x18];
    BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::MagicEffectApplyFilterSet>,
        BSTScatterTableDefaultKVStorage>* pTable;
};

void FUN_1412f7290(TableLocal const* tbl, FunctorLocal const& aFunctor)
{
        typedef BSTScatterTableEntry<
            BSTSmartPointer<BSScript::Object>,
            BSTSmartPointer<GameScript::MagicEffectApplyFilterSet>,
            BSTScatterTableDefaultKVStorage> Entry;
        Entry* p = 0;
        Entry* end1 = 0;
        if (tbl->pTable) {
            end1 = tbl->pTable + tbl->uiSize;
            p = tbl->pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = tbl->pTable ? tbl->pTable + tbl->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (p != end2) {
            do {
                if (result != BSContainer::kContinue) break;
                if (p->key.ptr != 0 && FUN_1426ec110(p->key.ptr) == aFunctor.handle) {
                    if (FUN_141b42170(aFunctor.name) == 0 || FUN_142710cc0(aFunctor.name, p->key.ptr)) {
                        CombineLocal blk;
                        blk.global = DAT_142d8e9c8;
                        blk.f00 = aFunctor.f00;
                        blk.entry = p;
                        blk.f08 = aFunctor.f08;
                        void* loggerObj = aFunctor.logger;
                        FnGetReporter** vt = *(FnGetReporter***)loggerObj;
                        void** pLogger = &blk.logger;
                        *pLogger = loggerObj;
                        void* reporter = vt[0x190 / 8](loggerObj);
                        MessageLocal msg;
                        FUN_14270a120(&msg);
                        msg.vtable = (void*)DAT_142d8eb78;
                        msg.captures = &blk.f00;
                        FUN_141b41ca0((BSFixedStringLocal*)&blk.strData);
                        FUN_14270a8f0(reporter, &msg, 0);
                        FUN_141b41e60((BSFixedStringLocal*)&blk.strData);
                        FUN_14270a140(&msg);
                    }
                }
                result = BSContainer::kContinue;
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
}
}   // namespace f4m_1412f7290

// @f4 0x1412f7410
namespace f4m_1412f7410 {
int FUN_1412f2160(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_1412f7410(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1412f2160(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1412f7410

// @f4 0x1412f74b0
namespace f4m_1412f74b0 {
extern "C" {
extern const unsigned char DAT_142c4bb83[];
}

struct AnimCallbackEntry;
struct OuterFunctor;

struct AnimationCallbacks {
    char pad[0x10];
    void* kCallbackList;
};

struct AnimCallbackEntry {
    unsigned __int64 key;
    AnimationCallbacks* value;
    AnimCallbackEntry* next;
};

struct ScatterTable {
    char pad0[4];
    unsigned int uiSize;
    char pad8[0x18];
    AnimCallbackEntry* pTable;

    void FUN_1412f74b0(const OuterFunctor& aFunctor) const;
};

struct IndentPrefix {
    char pad[0x40];
    const char* pString;
};

struct InnerFunctor {
    const char* apLinePrefix;
    unsigned __int64 uiHandle;
    void* aObject;
    void* aScriptName;
    void* arLogger;

    InnerFunctor(const char* p, unsigned __int64 h, void* o, void* s, void* l)
        : apLinePrefix(p), uiHandle(h), aObject(o), aScriptName(s), arLogger(l) {}
};

extern "C" {
void FUN_1412f7e50(void* aTable, const InnerFunctor& aFunctor);
}

__forceinline const char* DefaultPrefix() {
    return "";
}

struct OuterFunctor {
    IndentPrefix* indentedPrefix;
    void* aObject;
    void* aScriptName;
    void* arLogger;

    __forceinline void operator()(const AnimCallbackEntry& entry) const {
        AnimationCallbacks* callbacks = entry.value;
        unsigned __int64 handle = entry.key;
        if (callbacks != nullptr) {
            const char* prefix = DefaultPrefix();
            const char* customPrefix = indentedPrefix->pString;
            if (customPrefix != nullptr)
                prefix = customPrefix;

            FUN_1412f7e50(&callbacks->kCallbackList, InnerFunctor(prefix, handle, aObject, aScriptName, arLogger));
        }
    }
};

static unsigned int GetSize(const volatile ScatterTable* table) {
    return table->uiSize;
}

static AnimCallbackEntry* TableEnd(const volatile ScatterTable* table, AnimCallbackEntry* pTable) {
    return &pTable[GetSize(table)];
}

static bool IsEmpty(const AnimCallbackEntry* entry, const AnimCallbackEntry* stop) {
    return entry < stop && entry->next == nullptr;
}

// src: PC_PDB_2019 0x1412f74b0
void ScatterTable::FUN_1412f74b0(const OuterFunctor& aFunctor) const
{
    AnimCallbackEntry* pTableLocal = pTable;
    AnimCallbackEntry* end = nullptr;
    AnimCallbackEntry* entry = end;
    AnimCallbackEntry* stop = end;

    if (pTable != nullptr) {
        entry = pTableLocal;
        unsigned int count = uiSize;
        stop = &pTableLocal[count];
        while (IsEmpty(entry, stop))
            ++entry;
    }
    if (pTableLocal != nullptr) {
        unsigned int count = uiSize;
        end = &pTableLocal[count];
    }

    while (entry != end) {
        aFunctor(*entry);
        do {
            ++entry;
        } while (entry < stop && entry->next == nullptr);
    }
}
}   // namespace f4m_1412f74b0

// @f4 0x1412f7590
namespace f4m_1412f7590 {
extern "C" const char DAT_142c4bb83[];   // ""

namespace GameScript
{
	namespace Internal
	{
		class RadiationRegistrationList;
	}
}

// One slot of the radiation damage event handler's registration scatter table: the event's hash key, the list of
// registrations for that event, and the chain link that continues the slot's hash bucket.   // src: PDB 1.10.155
struct RadiationRegistrationEntry
{
	unsigned __int64 Key;                               // +0x00
	GameScript::Internal::RadiationRegistrationList* pValue;  // +0x08
	RadiationRegistrationEntry* pNext;                        // +0x10
};

// The scatter table itself; only the size and the slot array are read here.   // src: PDB 1.10.155
struct RadiationRegistrationTable
{
	char gap00[4];                 // +0x00
	unsigned int uiSize;           // +0x04
	char gap08[0x18];              // +0x08
	RadiationRegistrationEntry* pTable;  // +0x20
};

// The indentation string the radiation damage log dump passes down (BSStaticStringT<64>); only its character
// pointer is read.   // src: PDB 1.10.155
struct IndentedPrefix
{
	char acBuffer[0x40];   // +0x00
	const char* pString;   // +0x40
};

// What the log dump hands to the registration scan.   // src: PDB 1.10.155
struct RadiationRegistrationFilter
{
	const IndentedPrefix* pIndentedPrefix;  // +0x00
	void* aObject;                          // +0x08
	void* aScriptName;                      // +0x10
	void* aVM;                              // +0x18
};

// What one registration list is dumped with.   // src: PDB 1.10.155
struct RadiationRegistrationLogEntry
{
	RadiationRegistrationLogEntry(const char* p, unsigned __int64 t, void* o, void* n, void* v)
		: apLinePrefix(p), aEventTarget(t), aObjToFind(o), aScriptName(n), aVM(v) {}

	const char* apLinePrefix;       // +0x00
	unsigned __int64 aEventTarget;  // +0x08
	void* aObjToFind;               // +0x10
	void* aScriptName;              // +0x18
	void* aVM;                      // +0x20
};

namespace GameScript
{
	namespace Internal
	{
		// The registrations one radiation damage event carries; the scan hands the map inside to its own scan.
		// src: PDB 1.10.155
		class RadiationRegistrationList
		{
		public:
			char gap0000[0x10];                    // +0x00
			RadiationRegistrationTable RegistrationMap;  // +0x10
		};
	}
}

// Visits the key and value of one registration with the log entry.
struct RadiationRegistrationVisitor
{
	explicit RadiationRegistrationVisitor(const RadiationRegistrationLogEntry& arEntry) : pLogEntry(&arEntry) {}
	
	const RadiationRegistrationLogEntry* pLogEntry;  // +0x00
};

void FUN_1412f8070(const void* pRegistrationMap, const RadiationRegistrationVisitor& arVisitor);

__forceinline void ForEachRegistration(const void* pRegistrationMap, const RadiationRegistrationLogEntry& arEntry)
{
	FUN_1412f8070(pRegistrationMap, RadiationRegistrationVisitor(arEntry));
}

// A slot still holds a registration while the chain link of its hash bucket is unused.
static bool IsEmpty(const RadiationRegistrationEntry* pCur, const RadiationRegistrationEntry* pEnd)
{
	return pCur < pEnd && pCur->pNext == 0;
}

// Dumps one slot's registrations with the caller's line prefix.
__forceinline void LogRegistrations(const RadiationRegistrationFilter& aFilter, const RadiationRegistrationEntry& arEntry)
{
	GameScript::Internal::RadiationRegistrationList* pList = arEntry.pValue;
	unsigned __int64 uiTarget = arEntry.Key;
	if (pList != 0) {
		const char* pPrefix = "";
		const char* pCustom = aFilter.pIndentedPrefix->pString;
		if (pCustom != 0)
			pPrefix = pCustom;
		ForEachRegistration(&pList->RegistrationMap, RadiationRegistrationLogEntry(pPrefix, uiTarget, aFilter.aObject, aFilter.aScriptName, aFilter.aVM));
	}
}

// Walks every used slot of the table and dumps each registration list with the log line prefix and the
// objects the caller is looking for.
// src: PC_PDB_2019 0x1412f7590
void FUN_1412f7590(const RadiationRegistrationTable* pThis, const RadiationRegistrationFilter& aFilter)
{
	RadiationRegistrationEntry* pTable = pThis->pTable;
	RadiationRegistrationEntry* pEnd = 0;
	RadiationRegistrationEntry* pIt = 0;
	RadiationRegistrationEntry* pScanEnd = 0;

	if (pTable != 0) {
		pIt = pThis->pTable;
		pScanEnd = &pThis->pTable[pThis->uiSize];
		while (IsEmpty(pIt, pScanEnd))
			++pIt;
	}
	if (pThis->pTable != 0)
		pEnd = &pThis->pTable[pThis->uiSize];

	while (pIt != pEnd) {
		LogRegistrations(aFilter, *pIt);
		do {
			++pIt;
		} while (pIt < pScanEnd && pIt->pNext == 0);
	}
}
}   // namespace f4m_1412f7590

// @f4 0x1412f7680
namespace f4m_1412f7680 {
extern "C" const char DAT_142c4bb83[];   // ""

namespace GameScript
{
	namespace Internal
	{
		class HitRegistrationList;
	}
}

// One slot of the combat event handler's registration scatter table: the event's hash key, the list of
// registrations for that event, and the chain link that continues the slot's hash bucket.   // src: PDB 1.10.155
struct HitRegistrationEntry
{
	unsigned __int64 Key;                               // +0x00
	GameScript::Internal::HitRegistrationList* pValue;  // +0x08
	HitRegistrationEntry* pNext;                        // +0x10
};

// The scatter table itself; only the size and the slot array are read here.   // src: PDB 1.10.155
struct HitRegistrationTable
{
	char gap00[4];                 // +0x00
	unsigned int uiSize;           // +0x04
	char gap08[0x18];              // +0x08
	HitRegistrationEntry* pTable;  // +0x20
};

// The indentation string the combat log dump passes down (BSStaticStringT<64>); only its character
// pointer is read.   // src: PDB 1.10.155
struct IndentedPrefix
{
	char acBuffer[0x40];   // +0x00
	const char* pString;   // +0x40
};

// What the log dump hands to the registration scan.   // src: PDB 1.10.155
struct HitRegistrationFilter
{
	const IndentedPrefix* pIndentedPrefix;  // +0x00
	void* aObject;                          // +0x08
	void* aScriptName;                      // +0x10
	void* aVM;                              // +0x18
};

// What one registration list is dumped with.   // src: PDB 1.10.155
struct HitRegistrationLogEntry
{
	HitRegistrationLogEntry(const char* p, unsigned __int64 t, void* o, void* n, void* v)
		: apLinePrefix(p), aEventTarget(t), aObjToFind(o), aScriptName(n), aVM(v) {}

	const char* apLinePrefix;       // +0x00
	unsigned __int64 aEventTarget;  // +0x08
	void* aObjToFind;               // +0x10
	void* aScriptName;              // +0x18
	void* aVM;                      // +0x20
};

namespace GameScript
{
	namespace Internal
	{
		// The registrations one combat event carries; the scan hands the map inside to its own scan.
		// src: PDB 1.10.155
		class HitRegistrationList
		{
		public:
			char gap0000[0x10];                    // +0x00
			HitRegistrationTable RegistrationMap;  // +0x10
		};
	}
}

void FUN_1412f7290(const void* pRegistrationMap, const HitRegistrationLogEntry& aLogEntry);

// A slot still holds a registration while the chain link of its hash bucket is unused.
static bool IsEmpty(const HitRegistrationEntry* pCur, const HitRegistrationEntry* pEnd)
{
	return pCur < pEnd && pCur->pNext == 0;
}

// Dumps one slot's registrations with the caller's line prefix.
__forceinline void LogRegistrations(const HitRegistrationFilter& aFilter, const HitRegistrationEntry& arEntry)
{
	GameScript::Internal::HitRegistrationList* pList = arEntry.pValue;
	unsigned __int64 uiTarget = arEntry.Key;
	if (pList != 0) {
		const char* pPrefix = "";
		const char* pCustom = aFilter.pIndentedPrefix->pString;
		if (pCustom != 0)
			pPrefix = pCustom;
		FUN_1412f7290(&pList->RegistrationMap, HitRegistrationLogEntry(pPrefix, uiTarget, aFilter.aObject, aFilter.aScriptName, aFilter.aVM));
	}
}

// Walks every used slot of the table and dumps each registration list with the log line prefix and the
// objects the caller is looking for.
// src: PC_PDB_2019 0x1412f7680
void FUN_1412f7680(const HitRegistrationTable* pThis, const HitRegistrationFilter& aFilter)
{
	HitRegistrationEntry* pTable = pThis->pTable;
	HitRegistrationEntry* pEnd = 0;
	HitRegistrationEntry* pIt = 0;
	HitRegistrationEntry* pScanEnd = 0;

	if (pTable != 0) {
		pIt = pThis->pTable;
		pScanEnd = &pThis->pTable[pThis->uiSize];
		while (IsEmpty(pIt, pScanEnd))
			++pIt;
	}
	if (pThis->pTable != 0)
		pEnd = &pThis->pTable[pThis->uiSize];

	while (pIt != pEnd) {
		LogRegistrations(aFilter, *pIt);
		do {
			++pIt;
		} while (pIt < pScanEnd && pIt->pNext == 0);
	}
}
}   // namespace f4m_1412f7680

// @f4 0x1412f7760
namespace f4m_1412f7760 {
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

template <class K, class V>
struct BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage>
{
    K key;                          // 00
    V value;                        // 08
    BSTScatterTableEntry* pNext;    // 10
};

template <class E>
inline bool IsEmptySlot(E* apCur, E* apEnd)
{
    return apCur < apEnd && !apCur->pNext;
}

template <class Traits> class BSTScatterTableBase;

template <class K, class V, class H, class A, unsigned int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, H, A, N> >
{
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;

    class const_iterator
    {
    public:
        const_iterator() {}
        const_iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd)
        {
            while (pCur < pEnd && !pCur->pNext)
                ++pCur;
        }
        const_iterator& operator++()
        {
            do
                ++pCur;
            while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& aRhs) const { return pCur != aRhs.pCur; }
        Entry& operator*() const { return *pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    const_iterator begin() const
    {
        const_iterator kIt;
        kIt.pCur = 0;
        kIt.pEnd = 0;
        if (pTable)
        {
            kIt.pEnd = pTable + uiCapacity;
            kIt.pCur = pTable;
            while (IsEmptySlot(kIt.pCur, kIt.pEnd))
                ++kIt.pCur;
        }
        return kIt;
    }
    const_iterator end() const
    {
        const_iterator kEnd;
        kEnd.pCur = pTable ? pTable + uiCapacity : 0;
        kEnd.pEnd = kEnd.pCur;
        return kEnd;
    }

    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        for (; it != itEnd; ++it)
            aFunctor(*it);
    }

    unsigned int uiPad00;           // 00
    unsigned int uiCapacity;        // 04
    unsigned int uiFree;            // 08
    unsigned int uiLastFree;        // 0c
    Entry* pSentinel;               // 10
    void* pAllocatorPad;            // 18
    Entry* pTable;                  // 20
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return !size ? 0 : static_cast<T*>(data); }
    T* end() { return !size ? 0 : static_cast<T*>(data) + size; }
};

namespace GameScript
{
    namespace Internal
    {
        struct HandleRegistration
        {
            unsigned __int64 uiHandle;  // 00
            void* pObject;              // 08
        };

        class MagicEffectApplyRegistration
        {
        public:
            unsigned int uiRefCount;                    // 00
            BSTArray<HandleRegistration> kRegistrations;  // 08
        };

        class MagicEffectApplyRegistrationList
        {
        public:
            typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,
                BSTSmartPointer<MagicEffectApplyRegistration, BSTSmartPointerIntrusiveRefCount>,
                BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,
                    BSTSmartPointer<MagicEffectApplyRegistration, BSTSmartPointerIntrusiveRefCount>,
                    BSTScatterTableDefaultKVStorage> >, 8> > Table;

            unsigned int uiRefCount;    // 00
            unsigned int uiPad04;       // 04
            void* pOwner;               // 08
            Table kTable;               // 10
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,
    BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,
        BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultKVStorage> >, 8> > ListTable;

struct ReplaceInRegistrationFunctor
{
    void operator()(const GameScript::Internal::MagicEffectApplyRegistrationList::Table::Entry& arEntry) const
    {
        GameScript::Internal::MagicEffectApplyRegistration* pReg = arEntry.value.pObject;
        if (pReg)
        {
            struct { GameScript::Internal::HandleRegistration* p; } c;
            c.p = pReg->kRegistrations.begin();
            auto* pEndReg = pReg->kRegistrations.end();
            for (; c.p != pEndReg; ++c.p)
            {
                if (c.p->uiHandle == uiOldHandle)
                    c.p->uiHandle = uiNewHandle;
            }
        }
    }

    unsigned __int64 uiOldHandle;
    unsigned __int64 uiNewHandle;
};

struct ReplaceHandleFunctor
{
    __forceinline void operator()(const ListTable::Entry& arEntry) const
    {
        GameScript::Internal::MagicEffectApplyRegistrationList* pList = arEntry.value.pObject;
        if (pList)
        {
            ReplaceInRegistrationFunctor kInner = { uiOldHandle, uiNewHandle };
            pList->kTable.ForEachImpl(kInner);
        }
    }

    unsigned __int64 uiOldHandle;
    unsigned __int64 uiNewHandle;
};

// src: PC_PDB_2019 0x1412f7760
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >,8> >::ForEachImpl<<lambda_61b0de2b82dc69ace322b5b102a9a3a1> >
// void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >,8> >::ForEachImpl<<lambda_61b0de2b82dc69ace322b5b102a9a3a1> >(<lambda_61b0de2b82dc69ace322b5b102a9a3a1> const& aFunctor) const
void FUN_1412f7760(const ListTable& arTable, const ReplaceHandleFunctor& aFunctor)
{
    ListTable::const_iterator it = arTable.begin();
    ListTable::const_iterator itEnd = arTable.end();
    for (; it != itEnd; ++it)
        aFunctor(*it);
}
}   // namespace f4m_1412f7760

// @f4 0x1412f78c0
namespace f4m_1412f78c0 {
int FUN_1412f2050(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_1412f78c0(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1412f2050(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1412f78c0

// @f4 0x1412f7960
namespace f4m_1412f7960 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    class Object;
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage;

template <class TKey>
struct BSTScatterTableDefaultHashPolicy;

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry
{
    TKey first;
    TValue second;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator;

template <
    class TKey,
    class TValue,
    template <class, class> class TStorage,
    class THashPolicy,
    class TAllocator,
    unsigned int uiMinSize>
struct BSTScatterTableTraits;

template <class TTraits>
class BSTScatterTableBase;

template <
    class TKey,
    class TValue,
    template <class, class> class TStorage,
    class THashPolicy,
    class TAllocator,
    unsigned int uiMinSize>
class BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, TStorage, THashPolicy, TAllocator, uiMinSize> >
{
public:
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> Entry;

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEnd;

        ConstIterator() : pEntry(nullptr), pEnd(nullptr) {}
        ConstIterator(const Entry* apEntry, const Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        bool Done() const
        {
            return pEntry >= pEnd || pEntry->pNext != nullptr;
        }

        void Seek()
        {
            while (!Done())
                ++pEntry;
        }

        ConstIterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && pEntry->pNext == nullptr);
            return *this;
        }

        bool operator!=(const ConstIterator& arRhs) const { return pEntry != arRhs.pEntry; }
        const Entry& operator*() const { return *pEntry; }
        const Entry* operator->() const { return pEntry; }
    };

    ConstIterator begin() const
    {
        ConstIterator it;
        const Entry* pEntries = pTable;
        if (pEntries != nullptr)
        {
            it.pEnd = pEntries + uiSize;
            it.pEntry = pEntries;
            it.Seek();
        }
        return it;
    }

    ConstIterator end() const
    {
        const Entry* pEntries = pTable;
        if (pEntries != nullptr)
        {
            const Entry* pStop = pEntries + uiSize;
            return ConstIterator(pStop, pStop);
        }
        return ConstIterator();
    }

    // Q14: __forceinline ensures nested inner-table traversal inlines into the outer instantiation.
    template <class TFunctor>
    __forceinline void ForEachImpl(const TFunctor& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eRes = BSContainer::kContinue;
        for (; it != itEnd && eRes == BSContainer::kContinue; ++it)
        {
            eRes = aFunctor(it->first, it->second);
        }
    }

    unsigned int uiPad00;       // 00
    unsigned int uiSize;        // 04
    unsigned int uiFreeCount;   // 08
    unsigned int uiFreeOffset;  // 0C
    Entry* pSentinel;           // 10
    unsigned __int64 unk18;     // 18
    Entry* pTable;              // 20
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apCur) : pCur(apCur) {}
    T& operator*() const { return *pCur; }
    T* operator->() const { return pCur; }
    BSTArrayIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCur != arOther.pCur; }
    T* pCur;
};

namespace GameScript
{
    // A single hit-event filter entry whose cause handle is updated on handle remap.
    struct HitFilter
    {
        unsigned __int64 hCauseHandle;    // 00
        unsigned int uiSourceFormID;      // 08
        unsigned int uiProjectileFormID;  // 0C
        unsigned int ePowerHit;           // 10
        unsigned int eSneakHit;           // 14
        unsigned int eBashHit;            // 18
        unsigned int eBlockHit;           // 1C
        bool bMatchFilter;                // 20
    };

    template <class T>
    static BSTArrayIterator<T> ArrayBegin(BSTArray<T, BSTArrayHeapAllocator>& arArray)
    {
        return BSTArrayIterator<T>(arArray.size == 0 ? nullptr : static_cast<T*>(arArray.data));
    }

    template <class T>
    static BSTArrayIterator<T> ArrayEnd(BSTArray<T, BSTArrayHeapAllocator>& arArray)
    {
        return BSTArrayIterator<T>(arArray.size == 0 ? nullptr : static_cast<T*>(arArray.data) + arArray.size);
    }

    template <class T, class TFunc>
    static BSContainer::ForEachResult ForEachArray(BSTArray<T, BSTArrayHeapAllocator>& arArray, const TFunc& arFunc)
    {
        BSContainer::ForEachResult eRes = BSContainer::kContinue;
        BSTArrayIterator<T> it = ArrayBegin(arArray);
        BSTArrayIterator<T> itEnd = ArrayEnd(arArray);
        for (; it != itEnd && eRes == BSContainer::kContinue; ++it)
        {
            eRes = arFunc(*it);
        }
        return eRes;
    }

    // Ref-counted collection of hit filters registered for one script object.
    struct HitFilterSet : public BSIntrusiveRefCounted
    {
        unsigned int uiPad04;                                 // 04
        BSTArray<HitFilter, BSTArrayHeapAllocator> Filters;   // 08
    };

    typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
    typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr;

    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            ObjectPtr,
            HitFilterSetPtr,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<ObjectPtr>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, HitFilterSetPtr, BSTScatterTableDefaultKVStorage> >,
            8> > HitFilterTable;

    namespace Internal
    {
        // Per-target hit-event registrations mapped by script object.
        class HitRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            unsigned int uiPad04;           // 04
            unsigned __int64 unk08;         // 08
            HitFilterTable RegistrationMap; // 10
        };
    }
}

// Functor passed by GameScript::HandleChangedMap to remap cause handles in every HitRegistrationList.
struct lambda_a7731ee06a55f93feffb04055243a4af
{
    unsigned __int64 aOldHandle;
    unsigned __int64 aNewHandle;

    // Q14: __forceinline ensures the functor body inlines into the outer ForEachImpl.
    __forceinline BSContainer::ForEachResult operator()(
        const unsigned __int64&,
        const BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>& arList) const
    {
        GameScript::Internal::HitRegistrationList* pList = arList.pPtr;
        if (pList != nullptr)
        {
            unsigned __int64 oldHandle = aOldHandle;
            unsigned __int64 newHandle = aNewHandle;
            pList->RegistrationMap.ForEachImpl([oldHandle, newHandle](
                const GameScript::ObjectPtr&,
                const GameScript::HitFilterSetPtr& arSet) -> BSContainer::ForEachResult
            {
                GameScript::HitFilterSet* pSet = arSet.pPtr;
                if (pSet != nullptr)
                {
                    GameScript::ForEachArray(pSet->Filters, [oldHandle, newHandle](GameScript::HitFilter& arFilter) -> BSContainer::ForEachResult
                    {
                        if (arFilter.hCauseHandle == oldHandle)
                            arFilter.hCauseHandle = newHandle;
                        return BSContainer::kContinue;
                    });
                }
                return BSContainer::kContinue;
            });
        }
        return BSContainer::kContinue;
    }
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        unsigned __int64,
        BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned __int64>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<
                unsigned __int64,
                BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>,
                BSTScatterTableDefaultKVStorage> >,
        8> > HitRegistrationTableBase;

// src: PC_PDB_2019 0x1412f7960
template void HitRegistrationTableBase::ForEachImpl<lambda_a7731ee06a55f93feffb04055243a4af>(
    const lambda_a7731ee06a55f93feffb04055243a4af& aFunctor) const;
}   // namespace f4m_1412f7960

// @f4 0x1412f7ad0
namespace f4m_1412f7ad0 {
int FUN_1412f1f40(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_1412f7ad0(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1412f1f40(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1412f7ad0

// @f4 0x1412f7b70
namespace f4m_1412f7b70 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSScript {
class Object;
}

typedef struct {
} BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

typedef struct {
    long refCount;
} BSIntrusiveRefCounted;

typedef struct {
    void* target;
    unsigned char _pad[0x20];
} HitFilter;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T* operator->() const { return ptr; }
        T& operator*() const { return *ptr; }
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : (T*)data); }
    iterator end() { return iterator(empty() ? 0 : (T*)data + size); }
};

namespace GameScript {
namespace {
struct HitFilterSet : public BSIntrusiveRefCounted {
    BSTArray<HitFilter> filters;
};
}
}

typedef struct {
} BSTScatterTableDefaultKVStorage;

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

typedef struct {
    void* oldPtr;
    void* newPtr;

    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<BSScript::Object>&,
        const BSTSmartPointer<GameScript::HitFilterSet>& val) const
    {
        if (val.ptr) {
            void* o = oldPtr;
            void* n = newPtr;
            BSTArray<HitFilter>& arr = val.ptr->filters;
            BSTArray<HitFilter>::iterator it = arr.begin();
            BSTArray<HitFilter>::iterator itEnd = arr.end();
            for (; it != itEnd; ++it) {
                if (it->target == o) {
                    it->target = n;
                }
            }
        }
        return BSContainer::kContinue;
    }
} HitFilterReplaceFunctor;

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType Entry;
    unsigned char _pad0[4];
    unsigned int uiSize;
    unsigned char _pad1[0x18];
    Entry* pTable;

    template <class F>
    void ForEachImpl(const F& aFunctor) const {
        Entry* p = 0;
        Entry* end1 = 0;
        if (pTable) {
            end1 = pTable + uiSize;
            p = pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = pTable ? pTable + uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (p != end2) {
            do {
                if (result != BSContainer::kContinue) break;
                result = aFunctor(p->key, p->value);
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
    }
};

typedef BSTScatterTableTraits<
    BSTSmartPointer<BSScript::Object>,
    BSTSmartPointer<GameScript::HitFilterSet>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::HitFilterSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> HitFilterTableTraits;

// src: PC_PDB_2019 0x1412f7b70
template void BSTScatterTableBase<HitFilterTableTraits>::ForEachImpl<HitFilterReplaceFunctor>(
    const HitFilterReplaceFunctor& aFunctor) const;
}   // namespace f4m_1412f7b70

// @f4 0x1412f7c40
namespace f4m_1412f7c40 {
int FUN_1412f1be0(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_1412f7c40(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1412f1be0(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1412f7c40

// @f4 0x1412f7ce0
namespace f4m_1412f7ce0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

namespace GameScript
{
    // A handle swap in a filter set: the old object and its replacement.
    struct FilterEntry
    {
        void* pObject;
        void* pData;
    };

    // A shared set of filters (intrusive count first).
    struct FilterSet
    {
        uint32_t uiRefCount;
        BSTArray<FilterEntry> Filters;   // 0x08
    };

    // src: reasoned (a scatter table entry: key, value, next)
    struct FilterTableEntry
    {
        void* pKey;                 // 0x00
        FilterSet* pValue;          // 0x08
        FilterTableEntry* pNext;    // 0x10
    };

    // Replaces an object in every filter of a set.
    struct FilterReplaceFunctor
    {
        void operator()(FilterTableEntry& arEntry) const
        {
            if (FilterSet* pSet = arEntry.pValue)
            {
                void* const pOld = pOldObject;
                void* const pNew = pNewObject;
                for (BSTArray<FilterEntry>::iterator it = pSet->Filters.begin(), itEnd = pSet->Filters.end(); it != itEnd; ++it)
                {
                    if ((*it).pObject == pOld)
                        (*it).pObject = pNew;
                }
            }
        }

        void* pOldObject;
        void* pNewObject;
    };

    // src: reasoned (a scatter table: capacity at 0x04, entries at 0x20)
    class FilterTable
    {
    public:
        class iterator
        {
        public:
            iterator() : pEntry(0), pEnd(0) {}
            void SkipEmpty()
            {
                while (!IsValid())
                    ++pEntry;
            }
            bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
            bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
            iterator& operator++()
            {
                ++pEntry;
                while (!IsValid())
                    ++pEntry;
                return *this;
            }
            FilterTableEntry& operator*() const { return *pEntry; }

            FilterTableEntry* pEntry;
            FilterTableEntry* pEnd;
        };

        iterator begin() const
        {
            iterator it;
            if (pEntries)
            {
                it.pEnd = pEntries + uiCapacity;
                it.pEntry = pEntries;
                it.SkipEmpty();
            }
            return it;
        }
        iterator end() const
        {
            iterator it;
            it.pEntry = pEntries ? pEntries + uiCapacity : 0;
            return it;
        }

        void FUN_1412f7ce0(const FilterReplaceFunctor& arFunctor) const;

        uint32_t uiPad00;
        uint32_t uiCapacity;               // 0x04
        char cTableData[0x18];
        FilterTableEntry* pEntries;        // 0x20
    };

    // src: reasoned
    void FilterTable::FUN_1412f7ce0(const FilterReplaceFunctor& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arFunctor(*it);
    }
}
}   // namespace f4m_1412f7ce0

// @f4 0x1412f7db0
namespace f4m_1412f7db0 {
int FUN_1412f1d90(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_1412f7db0(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1412f1d90(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1412f7db0

// @f4 0x1412f7e50
namespace f4m_1412f7e50 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
namespace BSScript { class Object; }
typedef struct {} BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};
typedef struct { long refCount; } BSIntrusiveRefCounted;
namespace GameScript { namespace {
struct HitFilterSet : public BSIntrusiveRefCounted { void* filters; };
}}
typedef struct {} BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S>
struct BSTScatterTableEntry { K key; V value; BSTScatterTableEntry* next; };

extern "C" {
    extern char DAT_142d8e968[];
    extern void* const DAT_142d8eb78[];
    uint64_t FUN_1426ec110(void* obj);
    uint32_t FUN_141b42170(void* str);
    bool FUN_142710cc0(void* name, void* obj);
    void FUN_14270a120(void* msg);
    void FUN_14270a140(void* msg);
    void FUN_14270a8f0(void* reporter, void* msg, uint32_t severity);
    void FUN_141b41ca0(void* str);
    void FUN_141b41e60(void* str);
}

struct BSFixedStringLocal { void* data; };
struct ErrorLoggerLocal { uint8_t pad[0x190]; void* reporter; };
struct MessageLocal { void* vtable; void* captures; };
struct __declspec(align(16)) CombineLocal {
    void* strData;
    void* f00;
    void* global;
    void* f08;
    void* entry;
    void* logger;
};
typedef void* (FnGetReporter)(void*);

struct FunctorLocal {
    void* f00;
    void* f08;
    uint64_t handle;
    BSFixedStringLocal* name;
    ErrorLoggerLocal* logger;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,S> EntryType; };

typedef BSTScatterTableTraits<
    BSTSmartPointer<BSScript::Object>,
    BSTSmartPointer<GameScript::HitFilterSet>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::HitFilterSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> TableTraits;

// src: PC_PDB_2019 0x1412f7e50
struct TableLocal {
    unsigned char _pad0[4];
    unsigned int uiSize;
    unsigned char _pad1[0x18];
    BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::HitFilterSet>,
        BSTScatterTableDefaultKVStorage>* pTable;
};

void FUN_1412f7e50(TableLocal const* tbl, FunctorLocal const& aFunctor)
{
        typedef BSTScatterTableEntry<
            BSTSmartPointer<BSScript::Object>,
            BSTSmartPointer<GameScript::HitFilterSet>,
            BSTScatterTableDefaultKVStorage> Entry;
        Entry* p = 0;
        Entry* end1 = 0;
        if (tbl->pTable) {
            end1 = tbl->pTable + tbl->uiSize;
            p = tbl->pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = tbl->pTable ? tbl->pTable + tbl->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (p != end2) {
            do {
                if (result != BSContainer::kContinue) break;
                if (p->key.ptr != 0 && FUN_1426ec110(p->key.ptr) == aFunctor.handle) {
                    if (FUN_141b42170(aFunctor.name) == 0 || FUN_142710cc0(aFunctor.name, p->key.ptr)) {
                        CombineLocal blk;
                        blk.global = DAT_142d8e968;
                        blk.f00 = aFunctor.f00;
                        blk.entry = p;
                        blk.f08 = aFunctor.f08;
                        void* loggerObj = aFunctor.logger;
                        FnGetReporter** vt = *(FnGetReporter***)loggerObj;
                        void** pLogger = &blk.logger;
                        *pLogger = loggerObj;
                        void* reporter = vt[0x190 / 8](loggerObj);
                        MessageLocal msg;
                        FUN_14270a120(&msg);
                        msg.vtable = (void*)DAT_142d8eb78;
                        msg.captures = &blk.f00;
                        FUN_141b41ca0((BSFixedStringLocal*)&blk.strData);
                        FUN_14270a8f0(reporter, &msg, 0);
                        FUN_141b41e60((BSFixedStringLocal*)&blk.strData);
                        FUN_14270a140(&msg);
                    }
                }
                result = BSContainer::kContinue;
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
}
}   // namespace f4m_1412f7e50

// @f4 0x1412f7fd0
namespace f4m_1412f7fd0 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int FUN_1412f0080(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void FUN_1412f7fd0(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = FUN_1412f0080(*context, iterator.current);
    }
}
}   // namespace f4m_1412f7fd0
