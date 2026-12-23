// src/f4staging/f4blk_140680000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140686020
namespace f4m_140686020 {
// Reasoned: calls FUN_1406869b0 with a scratch output it does not use.
struct FUN_140686020_Object
{
    uint32_t FUN_1406869b0(uint32_t* out);
    uint32_t FUN_140686020();
};

uint32_t FUN_140686020_Object::FUN_140686020()
{
    uint32_t scratch;
    return FUN_1406869b0(&scratch);
}
}   // namespace f4m_140686020

// @f4 0x140686270
namespace f4m_140686270 {
extern "C" int __cdecl atexit(void(__cdecl*)(void)) throw();

void FUN_141b41d40(BSFixedString* apThis, const char* apString) throw();
unsigned int FUN_141b42170(const BSFixedString* apThis) throw();
void FUN_141b10830(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
void __cdecl FUN_142b57d10();

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];

class NiAVObject {
public:
	virtual void Unk00();
	char unk08[0x8];
	BSFixedString m_name;
};

class NiNode {
public:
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
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

class BSFaceGenModelExtraData {
public:
	char unk00[0x20];
	BSFixedString BoneNames[0x80];

	const BSFixedString& GetBoneNameInline(unsigned int auiIndex) const
	{
		if (auiIndex < 0x80)
			return BoneNames[auiIndex];
		if (!(DAT_1458d4178 & 1)) {
			DAT_1458d4178 |= 1;
			FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
			atexit(FUN_142b57d10);
		}
		return DAT_1458d4170;
	}
};

const BSFixedString& FUN_1406871d0(BSFaceGenModelExtraData* apThis, unsigned int auiIndex) throw();

struct ScatterEntry {
	BSFixedString key;
	NiAVObject* value;
	ScatterEntry* pNext;
};

struct NoOpPreviousValueFunctor {
};

struct ScatterKernel {
	unsigned int unk00;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiLastFree;
	ScatterEntry* pSentinel;
	void* pAllocator;
	ScatterEntry* pEntries;

	void SetAt(const BSFixedString& arKey, NiAVObject* aValue);
};

bool FUN_1406867b0(ScatterKernel* apThis, ScatterEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, NiAVObject* const& arValue, NoOpPreviousValueFunctor& arFunctor) throw();
void FUN_1406873e0(ScatterKernel* apThis) throw();

__forceinline unsigned int HashName(const BSFixedString& arKey)
{
	unsigned int uiHash;
	FUN_141b10830(uiHash, (unsigned __int64)arKey.pData, 0);
	return uiHash;
}

__forceinline void ScatterKernel::SetAt(const BSFixedString& arKey, NiAVObject* aValue)
{
	NoOpPreviousValueFunctor kFunctor;
	unsigned int uiHash = HashName(arKey);
	while (!FUN_1406867b0(this, pEntries, uiHash, arKey, aValue, kFunctor))
		FUN_1406873e0(this);
}

struct ScatterTable {
	void* unk00;
	ScatterKernel kKernel;

	__forceinline ScatterEntry* FindEntry(const BSFixedString& arKey) const
	{
		unsigned int uiHash = HashName(arKey);
		ScatterEntry* pResult = 0;
		if (kKernel.pEntries) {
			ScatterEntry* pEntry = &kKernel.pEntries[(kKernel.uiCapacity - 1) & uiHash];
			if (pEntry && pEntry->pNext) {
				do {
					if (pEntry->key.pData == arKey.pData) {
						pResult = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
					if (!pEntry)
						break;
				} while (pEntry != kKernel.pSentinel);
			}
		}
		return pResult;
	}

	__forceinline bool GetAt(const BSFixedString& arKey, NiAVObject*& arValue) const
	{
		ScatterEntry* pEntry = FindEntry(arKey);
		bool bFound = pEntry != 0;
		if (bFound)
			arValue = pEntry->value;
		return bFound;
	}

};

struct BoneOutput {
	char unk00[0x10];
	NiAVObject** ppBones;
	char unk18[0x10];
	void** ppTransforms;
};

namespace BSContainer {
enum ForEachResult {
	FER_STOP = 0,
	FER_CONTINUE = 1
};
}

struct BoneLambda {
	BSFaceGenModelExtraData*& pExtraData;
	unsigned int& uiIndex;
	ScatterTable& kTable;
	NiNode*& pRoot;
	BoneOutput*& pOutput;

	BSContainer::ForEachResult FUN_140686270(NiAVObject*& arBone) const;
};

// src: PC_PDB_2019 0x140686270
BSContainer::ForEachResult BoneLambda::FUN_140686270(NiAVObject*& arBone) const
{
	const BSFixedString* pbone;
	if (pExtraData && FUN_141b42170(&pExtraData->GetBoneNameInline(uiIndex)) != 0)
		pbone = &FUN_1406871d0(pExtraData, uiIndex);
	else
		pbone = &arBone->m_name;
	NiAVObject* pObject;
	if (!kTable.GetAt(*pbone, pObject)) {
		pObject = pRoot->GetObjectByName(*pbone);
		kTable.kKernel.SetAt(*pbone, pObject);
	}
	if (pObject) {
		unsigned int uiBone = uiIndex;
		BoneOutput* pOut = pOutput;
		pOut->ppBones[uiBone] = pObject;
		pOut->ppTransforms[uiBone] = (char*)pObject + 0x70;
	}
	++uiIndex;
	return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140686270

// @f4 0x140686480
namespace f4m_140686480 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140686480(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140686480

// @f4 0x140686510
namespace f4m_140686510 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_140686510(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140686510

// @f4 0x140686560
namespace f4m_140686560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140686560(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140686560

// @f4 0x140686600
namespace f4m_140686600 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140686270(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140686600(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140686270(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140686600

// @f4 0x140686680
namespace f4m_140686680 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140686680(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140686680(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140686680

// @f4 0x140686710
namespace f4m_140686710 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_140686710(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140686710

// @f4 0x1406867b0
namespace f4m_1406867b0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406867b0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406867b0* m_next;     // 10

	ScatterEntry_1406867b0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406867b0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_140687040(ScatterEntry_1406867b0* a_entry, ScatterEntry_1406867b0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406867b0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406867b0* m_eolPtr;   // 10

	ScatterEntry_1406867b0* FUN_140687270(ScatterEntry_1406867b0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406867b0* Find(ScatterEntry_1406867b0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406867b0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1406867b0(ScatterEntry_1406867b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406867b0::FUN_1406867b0(ScatterEntry_1406867b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406867b0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406867b0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406867b0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406867b0* freeEntry = FUN_140687270(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406867b0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_140687040(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406867b0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406867b0), entry, sizeof(ScatterEntry_1406867b0));
						prev->m_next = freeEntry;
						FUN_140687040(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406867b0

// @f4 0x140686920
namespace f4m_140686920 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_1406867b0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_1406873e0(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140686920(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_1406867b0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_1406873e0(table);
    }
}
}   // namespace f4m_140686920

// @f4 0x1406869b0
namespace f4m_1406869b0 {
// Walks a scene graph depth first and hands every geometry to the visitor until the visitor asks to stop.
// This instance removes the morphing extra data from every geometry.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSFixedString;
class NiAlphaProperty;

// src: PC_PDB_2019 (BSVisit::BSVisitControl)
namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
}

// The root of the scene-graph classes.  src: RTTI (NiObject); virtual function names: modding community
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject {
public:
    // src: PC_PDB_2019 0x141b97a60
    bool RemoveExtraData(const BSFixedString& kKey);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
};

// src: RTTI (NiAVObject)
class NiAVObject : public NiObjectNET {
public:
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
};

// src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

// src: RTTI (BSGeometry)
class BSGeometry : public NiAVObject {
public:
    uint64_t unk120;
    uint64_t unk128;
    NiPointer<NiAlphaProperty> alphaProperty;  // 130
};

// Extra data names of the face morphing data.
extern BSFixedString DAT_145a00ef0;
extern BSFixedString DAT_145a00ea0;

// src: PC_PDB_2019 (DoClearMorphingData)
class DoClearMorphingData {
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        apGeometry->RemoveExtraData(DAT_145a00ef0);
        apGeometry->RemoveExtraData(DAT_145a00ea0);
        return BSVisit::kContinue;
    }
};

namespace BSVisit {
// src: PC_PDB_2019 0x1406869b0
template <class T>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, T& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        BSGeometry* geometry = apAVObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                unsigned int count = node->GetArrayCount();
                for (unsigned int i = 0; i < count && result != kStop; ++i) {
                    result = TraverseScenegraphGeometries(node->GetAt(i), visitor);
                }
            }
        }
    }
    return result;
}

template BSVisitControl TraverseScenegraphGeometries<DoClearMorphingData>(NiAVObject* apAVObject,
                                                                          DoClearMorphingData& visitor);
}
}   // namespace f4m_1406869b0

// @f4 0x140686a90
namespace f4m_140686a90 {
void FUN_140686ad0(void* apThis);

void* FUN_140686a90(void* apThis)
{
	FUN_140686ad0(apThis);
	return apThis;
}
}   // namespace f4m_140686a90

// @f4 0x140686ab0
namespace f4m_140686ab0 {
void FUN_140686ad0(void*);

void* FUN_140686ab0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140686ad0(ptr);
    return apArg1;
}
}   // namespace f4m_140686ab0

// @f4 0x140686ad0
namespace f4m_140686ad0 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1437341e0;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_140686ad0 {
    uint64_t payload[2];
    ScrapEntry_140686ad0* next;
};

struct ScrapStorage_140686ad0 {
    ScrapHeap* heap;
    ScrapEntry_140686ad0* entries;

    ScrapStorage_140686ad0() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_140686ad0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_140686ad0 storage;

    void ClearEntries() {
        ScrapEntry_140686ad0* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_140686ad0(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_140686ad0(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_140686ad0::ScrapTable_140686ad0(uint32_t initialSize)
    : capacity(CalcPow2Cap_140686ad0(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1437341e0),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_140686ad0*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_140686ad0), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_140686ad0

// @f4 0x140686bc0
namespace f4m_140686bc0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_140686bc0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140686bc0

// @f4 0x140686bf0
namespace f4m_140686bf0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_140686bf0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_140686bf0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_140686bf0

// @f4 0x140686c80
namespace f4m_140686c80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140686c80(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140686c80

// @f4 0x140686cc0
namespace f4m_140686cc0 {
void FUN_140686ad0(void*);

void* FUN_140686cc0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140686ad0(ptr);
    return apArg1;
}
}   // namespace f4m_140686cc0

// @f4 0x140686d70
namespace f4m_140686d70 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct EntryPool;
void FUN_140687360(Entry* entry, void** value);
void FUN_141b41e60(Entry* entry);
void FUN_141b14580(EntryPool* pool, Entry* entries);

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;
    EntryPool* pool;
    Entry* entries;
};

void FUN_140686d70(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                FUN_140687360(entry, &entry->value);
                entry->next = 0;
                FUN_141b41e60(entry);
            }
            ++entry;
        }
        FUN_141b14580(table->pool, table->entries);
        table->capacity = table->freeCount = 0;
        table->entries = 0;
        table->nextProbe = 0;
    }
    else
    {
        table->capacity = table->freeCount = 0;
        table->nextProbe = 0;
    }
}
}   // namespace f4m_140686d70

// @f4 0x140686e80
namespace f4m_140686e80 {
// Private stand-in for FUN_140686e80 (Q5 debt until a shared header lands):
// a reference-counted object; the count lives at +0x8.
class Counted {
public:
    virtual void acquire();              // vft[0]
    virtual void release();              // vft[1] — called when the count drops
    long refCount;                 // 0x08
};

class Handle {
public:
    Counted* target;               // 0x00
};

// Shared-reference assignment: retain the new object, reseat, then release
// the previous one, destroying it when the last reference drops.
Handle* FUN_140686e80(Handle* self, Handle* other)
{
    Counted* next = other->target;
    Counted* previous = self->target;

    if (previous != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->refCount);
        }
        self->target = next;
        if (previous != NULL) {
            if (_InterlockedDecrement(&previous->refCount) == 0) {
                previous->release();
            }
        }
    }

    return self;
}
}   // namespace f4m_140686e80

// @f4 0x140686ec0
namespace f4m_140686ec0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140686ec0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140686ec0

// @f4 0x140686f20
namespace f4m_140686f20 {
extern unsigned char DAT_145a00ea0[];
extern unsigned char DAT_145a00ef0[];
void FUN_141b97a60(void*, void*);

int FUN_140686f20(void* apArg1, void* apArg2)
{
    FUN_141b97a60(apArg2, DAT_145a00ef0);
    FUN_141b97a60(apArg2, DAT_145a00ea0);
    return 0;
}
}   // namespace f4m_140686f20

// @f4 0x140686f50
namespace f4m_140686f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140686f50(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140686f50

// @f4 0x140686fb0
namespace f4m_140686fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406854b0(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_140686fb0(void* apArg1, int apArg2)
{
    FUN_1406854b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140686fb0
