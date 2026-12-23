// src/f4staging/f4blk_141bb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141bbf050
namespace f4m_141bbf050 {
// NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::SetAt
// src: PC_PDB_2019 0x141bbf050
// src: New Vegas twin NiTLargeArray::SetAt (fnv_decomp gamebryo2.2/corelibs/nimain/nistream.cpp), CC0

class NiObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); if (!uiCount) DeleteThis(); }
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& arPtr)
	{
		T* pNew = arPtr.m_pObject;
		T* pOld = m_pObject;
		if (pOld != pNew)
		{
			if (pNew)
				pNew->IncRefCount();
			m_pObject = pNew;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
	bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }
	T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
	virtual ~NiTLargeArray();
	void SetAt(unsigned int uiIndex, const T& element);

	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;
};

template <class T, class TAlloc>
void NiTLargeArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
	if (uiIndex >= m_uiSize)
	{
		m_uiSize = uiIndex + 1;
		if (element != T(0))
			m_uiESize++;
	}
	else
	{
		if (element != T(0))
		{
			if (m_pBase[uiIndex] == T(0))
				m_uiESize++;
		}
		else
		{
			if (m_pBase[uiIndex] != T(0))
				m_uiESize--;
		}
	}
	m_pBase[uiIndex] = element;
}

template void NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >::SetAt(unsigned int, const NiPointer<NiObject>&);
}   // namespace f4m_141bbf050

// @f4 0x141bbf0e0
namespace f4m_141bbf0e0 {
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    bool operator!=(const BSFixedString& other) const { return data != other.data; }

    const char* data;
};

void FUN_141b41ed0(BSFixedString* target, const BSFixedString& value);

struct StringArray
{
    void* unk00;
    BSFixedString* data;
    uint32_t capacity;
    uint32_t size;
    uint32_t nonEmptyCount;

    void FUN_141bbf0e0(uint32_t index, const BSFixedString& value);
};

void StringArray::FUN_141bbf0e0(uint32_t index, const BSFixedString& value)
{
    if (index >= size)
    {
        size = index + 1;
        if (value != BSFixedString(0))
            ++nonEmptyCount;
    }
    else
    {
        bool nonEmpty = value != BSFixedString(0);
        if (nonEmpty)
        {
            if (data[index] == BSFixedString(0))
                ++nonEmptyCount;
        }
        else
        {
            if (data[index] != BSFixedString(0))
                --nonEmptyCount;
        }
    }
    FUN_141b41ed0(&data[index], value);
}
}   // namespace f4m_141bbf0e0

// @f4 0x141bbf1c0
namespace f4m_141bbf1c0 {
struct Node_141bbf1c0 {
    Node_141bbf1c0* next;
    void* key;
    int value;
};

class Table_141bbf1c0 {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(Node_141bbf1c0* node, void* key, int value);
    virtual void Unk_04();
    virtual Node_141bbf1c0* AllocateNode();

    uint64_t unk08;
    Node_141bbf1c0** buckets;
    uint32_t count;
};

void FUN_141bbf1c0(Table_141bbf1c0* table, void* key, int value)
{
    uint32_t index = table->Hash(key);
    for (Node_141bbf1c0* node = table->buckets[index]; node; node = node->next) {
        if (table->Equals(key, node->key)) {
            node->value = value;
            return;
        }
    }
    Node_141bbf1c0* created = table->AllocateNode();
    table->Initialize(created, key, value);
    created->next = table->buckets[index];
    table->buckets[index] = created;
    table->count++;
}
}   // namespace f4m_141bbf1c0

// @f4 0x141bbf290
namespace f4m_141bbf290 {
struct Node_141bbf290 {
    Node_141bbf290* next;
    void* key;
    uint16_t value;
};

struct Pool_141bbf290 {
    uint32_t count;
    uint32_t unk04;
};

class Table_141bbf290 {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(Node_141bbf290* node, void* key, uint16_t value);
    virtual void Unk_04();
    virtual void Unk_05();

    uint64_t unk08;
    Node_141bbf290** buckets;
    Pool_141bbf290 pool;
    uint8_t keepKey;
};

Node_141bbf290* FUN_141bb7450(Pool_141bbf290* pool);

void FUN_141bbf290(Table_141bbf290* table, void* key, uint16_t value)
{
    uint32_t index = table->Hash(key);
    for (Node_141bbf290* node = table->buckets[index]; node; node = node->next) {
        if (table->Equals(key, node->key)) {
            if (!table->keepKey)
                node->key = key;
            node->value = value;
            return;
        }
    }
    Node_141bbf290* created = FUN_141bb7450(&table->pool);
    table->Initialize(created, key, value);
    created->next = table->buckets[index];
    table->buckets[index] = created;
    table->pool.count++;
}
}   // namespace f4m_141bbf290

// @f4 0x141bbf360
namespace f4m_141bbf360 {
struct Node_141bbf360 {
    Node_141bbf360* next;
    void* key;
    void* value;
};

struct Pool_141bbf360 {
    uint32_t count;
    uint32_t unk04;
};

class Table_141bbf360 {
public:
    virtual void Unk_00();
    virtual uint32_t Hash(void* key);
    virtual bool Equals(void* key, void* other);
    virtual void Initialize(Node_141bbf360* node, void* key, void* value);
    virtual void Unk_04();
    virtual void Unk_05();

    uint64_t unk08;
    Node_141bbf360** buckets;
    Pool_141bbf360 pool;
    uint8_t keepKey;
};

struct Node_141bbf290;
struct Pool_141bbf290;
Node_141bbf290* FUN_141bb7450(Pool_141bbf290* pool);

void FUN_141bbf360(Table_141bbf360* table, void* key, void* value)
{
    uint32_t index = table->Hash(key);
    for (Node_141bbf360* node = table->buckets[index]; node; node = node->next) {
        if (table->Equals(key, node->key)) {
            if (!table->keepKey)
                node->key = key;
            node->value = value;
            return;
        }
    }
    Node_141bbf360* created = reinterpret_cast<Node_141bbf360*>(FUN_141bb7450(reinterpret_cast<Pool_141bbf290*>(&table->pool)));
    table->Initialize(created, key, value);
    created->next = table->buckets[index];
    table->buckets[index] = created;
    table->pool.count++;
}
}   // namespace f4m_141bbf360

// @f4 0x141bbf420
namespace f4m_141bbf420 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_141bbf510(Object* object, uint32_t index);
void FUN_141bbef80(Object* object, uint32_t index, void* context);

uint32_t FUN_141bbf420(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_141bbf510(object, object->offset + index);
    }
    FUN_141bbef80(object, index, context);
    return index;
}
}   // namespace f4m_141bbf420

// @f4 0x141bbf470
namespace f4m_141bbf470 {
// A slot of the sparse array: one reference-counted pointer.
struct Slot
{
    void* m_pObject;  // 0x00
};

// The sparse slot array; only the fields this wrapper touches are modelled.
struct SlotArray
{
    unsigned char m_pad000[0x08];  // 0x00
    Slot* m_data;                  // 0x08
    unsigned int m_size;           // 0x10
    unsigned int m_field14;        // 0x14
    unsigned int m_field18;        // 0x18
    unsigned int m_growBy;         // 0x1c
};

extern "C" void FUN_141b96230(SlotArray* self, unsigned int count);
extern "C" void FUN_141bbf050(SlotArray* self, unsigned int index, const Slot* value);

// Stores the pointer at the index, growing the array far enough to hold it.
unsigned int FUN_141bbf470(SlotArray* self, unsigned int index, const Slot* value)
{
    if (index >= self->m_size)
        FUN_141b96230(self, self->m_growBy + index);
    FUN_141bbf050(self, index, value);
    return index;
}
}   // namespace f4m_141bbf470

// @f4 0x141bbf4c0
namespace f4m_141bbf4c0 {
struct ArrayElement;

struct GrowableArray
{
    const void* dispatch;
    ArrayElement* entries;
    uint32_t capacity;
    uint32_t size;
    uint32_t occupiedCount;
    uint32_t growthStep;
};

void FUN_141bbf6d0(GrowableArray* array, uint32_t capacity);
void FUN_141bbf0e0(GrowableArray* array, uint32_t index, const ArrayElement& value);

uint32_t FUN_141bbf4c0(GrowableArray* array, uint32_t index, const ArrayElement& value)
{
    if (index >= array->capacity)
        FUN_141bbf6d0(array, index + array->growthStep);
    FUN_141bbf0e0(array, index, value);
    return index;
}
}   // namespace f4m_141bbf4c0

// @f4 0x141bbf510
namespace f4m_141bbf510 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_141bbf510(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_141bbf510

// @f4 0x141bbf600
namespace f4m_141bbf600 {
void* FUN_141b3d6c0(size_t bytes);      // NiAlloc
void NiFree(void* p);

// Gamebryo NiTPrimitiveArray<uint32_t> (src: Gamebryo SDK layout) with 32-bit sizes.
class IntArray_141bbf600
{
public:
    virtual ~IntArray_141bbf600();
    void FUN_141bbf600(uint32_t newMaxSize);

    uint32_t* base;         // 0x08
    uint32_t maxSize;       // 0x10
    uint32_t size;          // 0x14
    uint32_t usedSize;      // 0x18
};

void IntArray_141bbf600::FUN_141bbf600(uint32_t newMaxSize)
{
    if (newMaxSize == maxSize)
        return;

    if (newMaxSize < size)
    {
        for (uint32_t i = newMaxSize; i < size; ++i)
        {
            if (base[i] != 0)
            {
                base[i] = 0;
                --usedSize;
            }
        }
        size = newMaxSize;
    }

    uint32_t* saved = base;
    maxSize = newMaxSize;
    if (newMaxSize > 0)
    {
        base = (uint32_t*)FUN_141b3d6c0(newMaxSize * sizeof(uint32_t));
        for (uint32_t i = 0; i < size; ++i)
            base[i] = saved[i];
        for (uint32_t i = size; i < maxSize; ++i)
            base[i] = 0;
    }
    else
    {
        base = 0;
    }
    NiFree(saved);
}
}   // namespace f4m_141bbf600

// @f4 0x141bbf880
namespace f4m_141bbf880 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned short u10;
};



void FUN_141bbf880(void*, Arg1* apArg1, unsigned __int64 auiArg2, unsigned short auiArg3)
{
	apArg1->u8 = auiArg2;
	apArg1->u10 = (unsigned short)auiArg3;
}
}   // namespace f4m_141bbf880

// @f4 0x141bbf890
namespace f4m_141bbf890 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void FUN_141bbf890(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::FUN_141bbf890(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets)
{
    item->key = file;
    item->value = offsets;
}
}   // namespace f4m_141bbf890

// @f4 0x141bbf8a0
namespace f4m_141bbf8a0 {
struct Record_141bbf8a0
{
    unsigned __int64 field00;
    void* object;
    unsigned int value;
};

// src: reasoned - assigns the record's pointer and 32-bit value.
void SetRecordPointerAndValue(const void*, Record_141bbf8a0* record, void* object, unsigned int value)
{
    record->object = object;
    record->value = value;
}
}   // namespace f4m_141bbf8a0

// @f4 0x141bbf8b0
namespace f4m_141bbf8b0 {
void* FUN_141b3d6c0(size_t bytes);      // NiAlloc

struct Node_141bbf8b0 {
    void* next;                 // 0x00
    const char* key;            // 0x08
    uint16_t value;             // 0x10
};

class StringMap_141bbf8b0 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void FUN_141bbf8b0(Node_141bbf8b0* node, const char* key, uint16_t value);

    uint8_t pad08[0x18];
    bool copyKeys;              // 0x20
};

void StringMap_141bbf8b0::FUN_141bbf8b0(Node_141bbf8b0* node, const char* key, uint16_t value)
{
    if (copyKeys) {
        size_t size = strlen(key) + 1;
        char* copy = (char*)FUN_141b3d6c0(size);
        node->key = copy;
        strcpy_s(copy, size, key);
    } else {
        node->key = key;
    }
    node->value = value;
}
}   // namespace f4m_141bbf8b0

// @f4 0x141bbf940
namespace f4m_141bbf940 {
// src: RTTI (NiTStringTemplateMap<NiTPointerMap<const char*, NiObject*(*)()>, NiObject*(*)()>, slot 3);
// Gamebryo NiTStringTemplateMap::SetValue: copy the key when the map owns its strings.

void* FUN_141b3d6c0(size_t size);  // NiAlloc-style allocator

typedef void* (*CreateFunction)();

struct NiTMapItem
{
    NiTMapItem* m_pkNext;      // 00
    const char* m_key;         // 08
    CreateFunction m_val;      // 10
};

class NiTStringTemplateMap
{
public:
    virtual ~NiTStringTemplateMap();
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;
    virtual void SetValue(NiTMapItem* pkItem, const char* pcKey, CreateFunction val);

    unsigned int m_uiHashSize;         // 08
    NiTMapItem** m_ppkHashTable;       // 10
    struct AntiBloatAllocator
    {
        unsigned int m_uiCount;
        unsigned int m_uiReserved;     // layout only: the allocator spans 8 bytes in this build
    } m_kAllocator;                    // 18
    bool m_bCopy;                      // 20
};

// src: reasoned name (Gamebryo NiTStringTemplateMap::SetValue)
void NiTStringTemplateMap::SetValue(NiTMapItem* pkItem, const char* pcKey, CreateFunction val)
{
    if (m_bCopy)
    {
        size_t stLen = strlen(pcKey) + 1;
        pkItem->m_key = (const char*)FUN_141b3d6c0(stLen);
        strcpy_s((char*)pkItem->m_key, stLen, pcKey);
    }
    else
    {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = val;
}
}   // namespace f4m_141bbf940

// @f4 0x141bbf9d0
namespace f4m_141bbf9d0 {
class NiAVObject;
class NiDefaultAVObjectPalette;

class NiObjectNET
{
public:
    uint8_t pad00[0x10];
    uint8_t m_kName[0x10];
};

class NiAVObject : public NiObjectNET
{
public:
    uint8_t pad20[0x108];
    NiAVObject** m_ppkChildren;
    uint16_t pad130;
    uint16_t m_usNumChildren;
    uint8_t pad134[0x154];
};

class NiAVObjectPalette
{
public:
    virtual ~NiAVObjectPalette();
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    uint8_t pad08[8];
    uint8_t m_kHash[0x30];
    NiAVObject* m_pkScene;
};

extern "C" const char* FUN_141b41fe0(void* name);
void FUN_141bbf9d0(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette);

// src: PC_PDB_2019 0x141bbf9d0
void RecurseAndAddObjectsToPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette)
{
    if (!apObj3D)
        return;
    if (!apPalette)
        return;

    if (FUN_141b41fe0((uint8_t*)apObj3D + 0x10))
    {
        void** vtable = *(void***)apPalette;
        ((void (__fastcall *)(NiDefaultAVObjectPalette*, const char*, NiAVObject*))vtable[0x148 / 8])(
            apPalette, (const char*)((uint8_t*)apObj3D + 0x10), apObj3D);
    }

    void** objVtable = *(void***)apObj3D;
    NiAVObject* parent = ((NiAVObject* (__fastcall *)(NiAVObject*))objVtable[0x20 / 8])(apObj3D);
    if (parent)
    {
        uint32_t index = 0;
        uint32_t count = parent->m_usNumChildren;
        if (index < count)
        {
            do
            {
                FUN_141bbf9d0(parent->m_ppkChildren[index], apPalette);
                ++index;
                count = parent->m_usNumChildren;
            } while (index < count);
        }
    }
}
}   // namespace f4m_141bbf9d0

// @f4 0x141bbfa70
namespace f4m_141bbfa70 {
struct NameString;
const char* FUN_141b41fe0(NameString* name);

class NiNode;

class NameVisitor {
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void VisitName(NameString* name, uint32_t flags);
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();

    uint64_t unk08;
    NameString* name;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return data[index]; }
        uint16_t GetSize() const { return size; }

        void* vtable;
        NiAVObject** data;
        uint16_t capacity;
        uint16_t size;
    };

    uint8_t unk018[0x108];
    ChildArray children;
};

// Visits the names of the object and its whole subtree.
void FUN_141bbfa70(NiAVObject* object, NameVisitor* visitor) {
    if (object && visitor) {
        if (FUN_141b41fe0(reinterpret_cast<NameString*>(&object->name))) {
            visitor->VisitName(reinterpret_cast<NameString*>(&object->name), 0);
        }
        NiNode* node = object->GetAsNiNode();
        if (node) {
            for (uint32_t i = 0; i < node->children.GetSize(); ++i) {
                FUN_141bbfa70(node->children.GetAt(i), visitor);
            }
        }
    }
}
}   // namespace f4m_141bbfa70
