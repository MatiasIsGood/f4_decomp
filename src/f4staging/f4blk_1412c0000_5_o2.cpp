// src/f4staging/f4blk_1412c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <intrin.h>

// @f4 0x1412c5020
namespace f4m_1412c5020 {
// BSTScatterTableEntry<BSFixedStringCS, char>: one slot of the hash table.
struct BSFixedStringCSCharEntry {
    void* key;
    uint8_t value;
    BSFixedStringCSCharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values char: the counts of a hash table.
struct BSFixedStringCSCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSCharEntry* GetNewEntry(BSFixedStringCSCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSCharEntry* BSFixedStringCSCharEntryKernel::GetNewEntry(BSFixedStringCSCharEntry* entries)
{
    BSFixedStringCSCharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412c5020

// @f4 0x1412c5100
namespace f4m_1412c5100 {
// Does nothing (an empty override or callback).
void FUN_1412c5100()
{
}
}   // namespace f4m_1412c5100

// @f4 0x1412c5110
namespace f4m_1412c5110 {
void FUN_1412c2a80(void* a1);

int FUN_1412c5110(void* self, const int* status)
{
    if (*status == 2)
        FUN_1412c2a80(self);
    return 0;
}
}   // namespace f4m_1412c5110

// @f4 0x1412c51b0
namespace f4m_1412c51b0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1412c52d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1412c51b0(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1412c52d0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412c51b0

// @f4 0x1412c52d0
namespace f4m_1412c52d0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1412c5020(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1412c52d0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1412c5020(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1412c52d0

// @f4 0x1412c5420
namespace f4m_1412c5420 {
struct HashMap_1412c5420
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1412c3d20(HashMap_1412c5420* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1412c51b0(HashMap_1412c5420* map);

void FUN_1412c5420(HashMap_1412c5420* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412c3d20(map, map->entries, keyHash, key, value, &result))
        FUN_1412c51b0(map);
}
}   // namespace f4m_1412c5420

// @f4 0x1412c5650
namespace f4m_1412c5650 {
struct StringSearchView
{
    union {
        char inlineText[16];
        const char* heapText;
    };
    size_t length;
    size_t capacity;

    const char* Data() const
    {
        return sizeof(inlineText) <= capacity ? std::addressof(*heapText) : inlineText;
    }
};

size_t FUN_1412c5650(const StringSearchView* text, char character, size_t offset)
{
    size_t remaining;
    if (offset < text->length && 1 <= (remaining = text->length - offset)) {
        const char* match;
        for (const char* cursor = text->Data() + offset;
             (match = std::char_traits<char>::find(cursor, remaining, character)) != 0;
             remaining -= match - cursor + 1, cursor = match + 1) {
            if (*match == character)
                return match - text->Data();
        }
    }
    return std::string::npos;
}
}   // namespace f4m_1412c5650

// @f4 0x1412c5700
namespace f4m_1412c5700 {
void FUN_140262680(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412c5700(void* p0, char* p1)
{
    *reinterpret_cast<char**>((p1 + 0x18)) = reinterpret_cast<char*>(0xF);
    *reinterpret_cast<char**>((p1 + 0x10)) = 0;
    *reinterpret_cast<uint8_t*>(p1) = 0x0;
    FUN_140262680(p1, p0);
    return p1;
}
}   // namespace f4m_1412c5700

// @f4 0x1412c57a0
namespace f4m_1412c57a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412c57a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c57a0

// @f4 0x1412c57f0
namespace f4m_1412c57f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412c57f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412c57f0

// @f4 0x1412c5840
namespace f4m_1412c5840 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412c5840(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(arg0) = value2;
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg2;
    return arg0;
}
}   // namespace f4m_1412c5840

// @f4 0x1412c5870
namespace f4m_1412c5870 {
struct RefObj_1412c5870 {
    char pad[0x28];
    volatile long ref;
};

struct Handle_1412c5870 {
    RefObj_1412c5870* object;
    uint64_t extra;
    Handle_1412c5870* FUN_1412c5870(const Handle_1412c5870* src);
};

Handle_1412c5870* Handle_1412c5870::FUN_1412c5870(const Handle_1412c5870* src)
{
    object = src->object;
    RefObj_1412c5870* o = src->object;
    if (o)
        _InterlockedIncrement(&o->ref);
    object = o;
    extra = src->extra;
    return this;
}
}   // namespace f4m_1412c5870

// @f4 0x1412c58a0
namespace f4m_1412c58a0 {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned DAT_1467347b4;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

class TESObjectREFR;
class ScrapHeap;

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
	int saved;
	AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08

		// Exchanges the type tag and payload with another variable.  // src: PDB 1.10.155
		void Swap(Variable& a_other)
		{
			TypeInfo savedType = VarType;
			VarType = a_other.VarType;
			a_other.VarType = savedType;
			unsigned __int64 savedValue = uiValue;
			uiValue = a_other.uiValue;
			a_other.uiValue = savedValue;
		}
	};
}

// BSScrapArray<BSScript::Variable>: the array of script call arguments.  // src: PDB 1.10.155
struct BSScrapArray
{
	ScrapHeap* pScrapHeap;            // 00  BSScrapArrayAllocator::pScrapHeap
	BSScript::Variable* pBuffer;      // 08  BSScrapArrayAllocator::pBuffer
	unsigned int uiAllocSize;         // 10  BSScrapArrayAllocator::uiAllocSize
	unsigned int pad_14;
	unsigned int iSize;               // 18  BSTArrayBase::iSize
};

// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
bool FUN_140551440(BSScrapArray* apArgs, unsigned int auiSize);

// BSScript::Internal::CreateVarFromValue<TESObjectREFR>  // src: PDB 1.10.155
void FUN_1412c5bc0(BSScript::Variable* apVar, TESObjectREFR* apObject, BSScript::IVirtualMachine* apVM);

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void FUN_1426f0960(BSScript::Variable* a_var);

namespace GameScript
{
	// The callable that turns the held object reference into one script argument.  // src: PDB 1.10.155
	struct SingleObjectRefrHandleArgument
	{
		NiPointer<TESObjectREFR> pArg;   // 00
		BSScript::IVirtualMachine* rVM;  // 08
	};
}

// GameScript::SingleObjectRefrHandleArgument::operator()  // src: PDB 1.10.155
bool FUN_1412c58a0(GameScript::SingleObjectRefrHandleArgument* pThis, BSScrapArray* arArgs)
{
	BSScript::Variable varValue;
	AllocationTagScope scope(18);

	FUN_140551440(arArgs, 1);

	FUN_1412c5bc0(&varValue, pThis->pArg.m_pObject, pThis->rVM);
	BSScript::Variable& dest = arArgs->pBuffer[0];
	varValue.Swap(dest);
	FUN_1426f0960(&varValue);

	DAT_146a8c9c0 = scope.saved;
	return true;
}
}   // namespace f4m_1412c58a0

// @f4 0x1412c5950
namespace f4m_1412c5950 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412c5950(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(arg0) = value2;
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg2;
    return arg0;
}
}   // namespace f4m_1412c5950

// @f4 0x1412c5980
namespace f4m_1412c5980 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412c5980(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long value3 = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(arg0) = value2;
    char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x8)) = value4;
    return arg0;
}
}   // namespace f4m_1412c5980

// @f4 0x1412c59b0
namespace f4m_1412c59b0 {
// src: PC_PDB_2019 0x1412c59b0

extern "C" uint32_t _tls_index;
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
}

struct RefObject_1412c59b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Variable_1412c59b0
{
    uint64_t first;
    uint64_t second;
};

struct U64W_1412c59b0 { uint64_t v; };

struct GlobalVar_1412c59b0
{
    union
    {
        uint64_t all;
        uint32_t low;
    };
    uint64_t second;
};

struct Source_1412c59b0
{
    RefObject_1412c59b0* pArg;
    void* pVM;
};

struct Target_1412c59b0
{
    void* unk00;
    Variable_1412c59b0* pVar;
};

extern "C" {
    extern uint32_t DAT_145a69260;
    extern GlobalVar_1412c59b0 DAT_145a69250;
    extern char DAT_142bd23c0[];
    bool FUN_140551440(Target_1412c59b0* target, uint32_t count);
    void FUN_1412c5df0(Variable_1412c59b0* result, RefObject_1412c59b0* object, void* vm);
    void FUN_1426f0960(Variable_1412c59b0* var);
    void FUN_1426f0fb0(Variable_1412c59b0* var, GlobalVar_1412c59b0* global);
    int FUN_142936bcc(void* fn);
}

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = DAT_146a8c9c0; DAT_146a8c9c0 = 0x12; }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

static inline void swap64_1412c59b0(uint64_t& a, uint64_t& b)
{
    uint64_t tmp = a;
    a = b;
    b = tmp;
}

bool FUN_1412c59b0(Source_1412c59b0* source, Target_1412c59b0* target)
{
    AutoAllocContext ctx;

    FUN_140551440(target, 1);

    RefObject_1412c59b0* object = source->pArg;
    RefObject_1412c59b0* form = 0;
    if (object)
        form = (object->formType == 0x41) ? object : 0;

    if (form != 0)
    {
        Variable_1412c59b0 local;
        FUN_1412c5df0(&local, object, source->pVM);

        Variable_1412c59b0* pair = target->pVar;
        U64W_1412c59b0 keep = { local.first };
        local.first = pair->first;
        pair->first = keep.v;
        swap64_1412c59b0(local.second, pair->second);
        FUN_1426f0960(&local);
    }
    else
    {
        uint32_t flags = DAT_145a69260;
        if ((flags & 1) == 0)
        {
            DAT_145a69250.all = 0;
            DAT_145a69250.second = 0;
            DAT_145a69250.low = 0;
            flags |= 1;
            DAT_145a69260 = flags;
            FUN_142936bcc(DAT_142bd23c0);
        }
        FUN_1426f0fb0(target->pVar, &DAT_145a69250);
    }

    return true;
}
}   // namespace f4m_1412c59b0

// @f4 0x1412c5ad0
namespace f4m_1412c5ad0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412c5ad0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c5ad0

// @f4 0x1412c5b50
namespace f4m_1412c5b50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412c5b50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c5b50

// @f4 0x1412c5bc0
namespace f4m_1412c5bc0 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_1412c6160(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_1412c5bc0(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_1412c6160(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_1412c5bc0
