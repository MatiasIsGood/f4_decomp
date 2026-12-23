// src/f4staging/f4blk_141330000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14133a1b0
namespace f4m_14133a1b0 {
void FUN_1426ed160(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* FUN_14133a1b0(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        FUN_1426ed160(rhs->pointee);
    return self;
}
}   // namespace f4m_14133a1b0

// @f4 0x14133a600
namespace f4m_14133a600 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey14133a600 {
    bool operator==(const ScatterTableKey14133a600& other) const { return data == other.data; }
    const void* data;
};
extern void FUN_14133d3b0(ScatterTableKey14133a600* key);

struct ScatterTableEntry14133a600
{
    ScatterTableKey14133a600 key;
    uint64_t value;
    ScatterTableEntry14133a600* next;
};

struct ScatterTable14133a600
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14133a600* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14133a600(ScatterTable14133a600* table, ScatterTableEntry14133a600* entries, uint32_t hash, const ScatterTableKey14133a600* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14133a600* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14133a600* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14133a600* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_14133d3b0(&entry->key);
                    } else {
                        entry->next = 0;
                        FUN_14133d3b0(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14133a600

// @f4 0x14133aab0
namespace f4m_14133aab0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_141337fb0(void* context, Slot* slot);
int FUN_14133aab0(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_141337fb0(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_14133aab0

// @f4 0x14133ab50
namespace f4m_14133ab50 {
void FUN_14133b160(void* self, void** value);

void FUN_14133ab50(void* self, void* value)
{
    void* saved = value;
    FUN_14133b160((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_14133ab50

// @f4 0x14133ab70
namespace f4m_14133ab70 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_141338250(void* context, Slot* slot);
int FUN_14133ab70(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_141338250(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_14133ab70

// @f4 0x14133ac10
namespace f4m_14133ac10 {
struct Object;
void FUN_1426ed160(Object* object);

struct ObjectPointer {
    __forceinline ObjectPointer(Object* object) : object(object) {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ObjectPointer(const ObjectPointer& other);
    Object* object;
};

struct Visitor;
uint32_t FUN_1413389f0(Visitor* visitor, ObjectPointer object);

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    uint32_t FUN_14133ac10(Visitor* visitor) const;

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

// Visits every object until the visitor stops.
template <>
uint32_t Array<Object*>::FUN_14133ac10(Visitor* visitor) const {
    uint32_t result = 1;
    for (It it = begin(), last = end(); it != last; ++it) {
        result = FUN_1413389f0(visitor, ObjectPointer(*it));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14133ac10

// @f4 0x14133acb0
namespace f4m_14133acb0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_141338750(void* context, Slot* slot);
int FUN_14133acb0(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_141338750(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_14133acb0

// @f4 0x14133ad50
namespace f4m_14133ad50 {
struct ScriptObject;

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ObjectArray
{
    void* pBuffer;          // +0x00
    unsigned __int64 cap;   // +0x08
    unsigned int iSize;     // +0x10
};

extern "C" void FUN_1426ed160(ScriptObject* object);
extern "C" int FUN_141338dd0(void* functor, ScriptObject** item);

extern "C" int FUN_14133ad50(ObjectArray* array, void* functor)
{
    ScriptObject** pBuffer;
    if (array->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = (ScriptObject**)array->pBuffer;

    ScriptObject** end;
    if (array->iSize == 0)
        end = nullptr;
    else
        end = (ScriptObject**)array->pBuffer + array->iSize;

    if (pBuffer != end)
    {
        int result;
        do
        {
            ScriptObject* object = *pBuffer;
            ScriptObject** item = &object;
            if (object != nullptr)
                FUN_1426ed160(object);
            result = FUN_141338dd0(functor, item);
            if (result != 1)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return 1;
}
}   // namespace f4m_14133ad50

// @f4 0x14133adf0
namespace f4m_14133adf0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_141339250(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14133adf0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_141339250(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14133adf0

// @f4 0x14133ae60
namespace f4m_14133ae60 {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char DAT_142d90af8[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}

// src: PDB 1.10.155 - the interned string handle held in every scatter-table slot.
class BSFixedString
{
public:
	const char* pString;   // 00
};

// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	unsigned char gap00[0x40];   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	BSScript::Object* aObject;                       // 00
	BSFixedString aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned char gap00[4];            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	unsigned char gap08[0x18];         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void FUN_14133ae60(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* FUN_141b41fe0(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void FUN_141337ec0(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	BSScript::Object* aObject,
	BSFixedString aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133ae60 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::FUN_14133ae60(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = FUN_141b41fe0(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			FUN_141337ec0(current.entry->Value.pPtr, pString, DAT_142d90af8, pEventName,
				aFunctor.aObject, aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_14133ae60

// @f4 0x14133af40
namespace f4m_14133af40 {
// Source unit: Game/Script/EventHandlers/BGSGameScriptMenuEventHandler.cpp

extern const char DAT_142d90af8[];   // "tutorial event"

namespace BSScript
{
	class Object;
	class ErrorLogger;
}

namespace GameScript
{
	namespace Internal
	{
		class EventRegistrationObjectList;
	}
}

// src: PDB 1.10.155 - the interned string handle held in every scatter-table slot.
class BSFixedString
{
public:
	const char* pString;   // 00
};

// src: PDB 1.10.155 - the handler the recorded events belong to.
class EventHandlerPrefixSource
{
public:
	uint64_t field00,field08,field10,field18,field20,field28,field30,field38;   // 00
	const char* pString;         // 40
};

// src: PDB 1.10.155 - the functor MenuEventHandler::DumpEventInformationToLog passes in.
class DumpEventFunctor
{
public:
	uint64_t aObject;                       // 00
	const BSFixedString* aScriptName;                       // 08
	BSScript::ErrorLogger* arLogger;                 // 10
	const EventHandlerPrefixSource* indentedPrefix;  // 18
};

// src: PDB 1.10.155 - BSTSmartPointer<EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>.
class EventRegistrationListPointer
{
public:
	GameScript::Internal::EventRegistrationObjectList* pPtr;   // 00
};

// src: PDB 1.10.155 - one scatter-table slot: the key, the value and the chain link.
class BSTScatterTableEntry
{
public:
	BSFixedString Key;                    // 00
	EventRegistrationListPointer Value;   // 08
	BSTScatterTableEntry* pNext;          // 10
};

class BSTScatterTable
{
public:
	unsigned int field00;            // 00
	unsigned int uiSize;               // 04  // src: PDB 1.10.155
	uint64_t field08,field10,field18;         // 08
	BSTScatterTableEntry* pTable;      // 20  // src: PDB 1.10.155

	void FUN_14133af40(const DumpEventFunctor& aFunctor) const;
};

struct ScatterIterator
{
	BSTScatterTableEntry* entry;   // 00
	BSTScatterTableEntry* stop;    // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(const BSTScatterTable* table)
{
	BSTScatterTableEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

extern "C" const char* FUN_141b41fe0(const BSFixedString* aString);   // BSFixedString::QString

// src: PDB 1.10.155 - GameScript::Internal::EventRegistrationObjectList::DumpEventInformationToLog
extern "C" void FUN_141337ec0(const GameScript::Internal::EventRegistrationObjectList* aList,
	const char* aPrefix,
	const char* aEventType,
	const char* aEventName,
	uint64_t aObject,
	const BSFixedString& aScriptName,
	BSScript::ErrorLogger* aLogger);

// src: PC_PDB_2019 0x14133af40 - BSTScatterTableBase::ForEachImpl<lambda_3a36554d>
void BSTScatterTable::FUN_14133af40(const DumpEventFunctor& aFunctor) const
{
	ScatterIterator current = tableBegin(this);
	ScatterIterator last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		if (current.entry->Value.pPtr != nullptr)
		{
			const char* pEventName = FUN_141b41fe0(&current.entry->Key);
			const char* pString = "";
			if (aFunctor.indentedPrefix->pString != nullptr)
				pString = aFunctor.indentedPrefix->pString;
			FUN_141337ec0(current.entry->Value.pPtr, pString, "menu open/close events for", pEventName,
				aFunctor.aObject, *aFunctor.aScriptName, aFunctor.arLogger);
		}
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_14133af40
