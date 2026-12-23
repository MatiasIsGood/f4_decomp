// src/f4staging/f4blk_142320000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x142329250
namespace f4m_142329250 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { class Filter; }
	template <class C>
	class Ptr {
	public:
		C* pObject;
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x142329250
	template <>
	void ArrayDataBase<Ptr<Render::Filter>, AllocatorGH<Ptr<Render::Filter>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Ptr<Render::Filter>, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Ptr<Render::Filter>*)AllocatorGH<Ptr<Render::Filter>, 2>::Realloc(Data, sizeof(Ptr<Render::Filter>) * newCapacity);
			else
				Data = (Ptr<Render::Filter>*)AllocatorGH<Ptr<Render::Filter>, 2>::Alloc(pheapAddr, sizeof(Ptr<Render::Filter>) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_142329250

// @f4 0x1423292f0
namespace f4m_1423292f0 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_142329350(Object* object, Object* other, uint64_t count);

void FUN_1423292f0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_142329350(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1423292f0

// @f4 0x142329350
namespace f4m_142329350 {
extern void FUN_14210ec90(void* ptr);

struct PointerArray;
extern void FUN_142329250(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            FUN_14210ec90(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void FUN_142329350(PointerArray* arr, void* allocator, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            FUN_142329250(arr, allocator, newSize);
        }
    } else if (newSize > arr->capacity) {
        FUN_142329250(arr, allocator, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace f4m_142329350

// @f4 0x142329400
namespace f4m_142329400 {
extern "C" {
void FUN_14210ec90(void* oldObject);
void FUN_142328280(void* self, void* object);
void FUN_142328f30(void* self, void* arg);
}

extern char DAT_142d274a0;
extern char DAT_142eeafd8;
extern void* DAT_146577eb0;

struct AllocatorBase {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual void* Allocate(unsigned int size, unsigned int flags) { return 0; }
};

struct BaseVptr {
    void* volatile ptr;
};

union ObjectVptr {
    void* vptr;
    BaseVptr base;
};

struct RefCountedObject {
    ObjectVptr header;
    int refCount;
    int unused0C;
    int typeId;
    char flag;
};

struct Wrapper {
    RefCountedObject* obj;
};

struct Holder {
    Wrapper* wrapper;
};

struct Handler {
    void* unused00;
    void* unused08;
    Holder holder;
    int state;
    int unused1C;
    int unused20;
    int unused24;
    char unused28;
    bool enabled;
    char unused2A, unused2B, unused2C, unused2D, unused2E, unused2F;
    RefCountedObject* object;
};

void FUN_142329400(Handler* self, bool enable) {
    self->enabled = enable;
    if (enable) {
        if (self->state != 0)
            return;
        if (!self->object) {
            AllocatorBase* allocator = (AllocatorBase*)DAT_146577eb0;
            void* memory = allocator->Allocate(0x18, 0);
            RefCountedObject* object;
            if (memory) {
                object = (RefCountedObject*)memory;
                object->header.base.ptr = &DAT_142d274a0;
                object->typeId = 11;
                object->flag = 0;
                object->refCount = 1;
                object->header.vptr = &DAT_142eeafd8;
            } else {
                object = 0;
            }
            if (self->object)
                FUN_14210ec90(self->object);
            self->object = object;
        }
        return FUN_142328280(self, self->object);
    }
    if (self->state != 1)
        return;
    Wrapper* wrapper = self->holder.wrapper;
    if (wrapper->obj->typeId != 11)
        return;
    return FUN_142328f30(&self->holder, 0);
}
}   // namespace f4m_142329400

// @f4 0x1423294d0
namespace f4m_1423294d0 {
extern "C" void FUN_14210ebf0(void* self);
extern "C" void FUN_14210ec90(void* self);

extern "C" void FUN_1423294d0(void* self, uint64_t index, void* value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** table = *reinterpret_cast<void***>(p + 0x10);
    void** slot = &table[index];
    if (value != nullptr) {
        FUN_14210ebf0(value);
    }
    void* old = *slot;
    if (old != nullptr) {
        FUN_14210ec90(old);
    }
    *slot = value;
}
}   // namespace f4m_1423294d0

// @f4 0x142329510
namespace f4m_142329510 {
uint64_t FUN_142367d30(uint64_t, float);
uint64_t FUN_142329980(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_142329510(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x40);
    const uint64_t callResult1 = FUN_142367d30(value2, value3);
    return FUN_142329980(arg1, arg1, arg2, callResult1);
}
}   // namespace f4m_142329510

// @f4 0x142329550
namespace f4m_142329550 {
uint64_t FUN_142367d30(uint64_t, float);
uint64_t FUN_142329980(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_142329550(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x40);
    const uint64_t callResult1 = FUN_142367d30(value2, value3);
    return FUN_142329980(arg1, arg2, arg3, callResult1);
}
}   // namespace f4m_142329550

// @f4 0x142329650
namespace f4m_142329650 {
struct Key { void* value; float weight; };
struct Entry { void* value; void* field08; void* field10; };
struct Storage { void* field00; uint64_t mask; void* field10; void* field18; Entry entries[1]; };
struct Table { Storage* storage; };
uint64_t FUN_142367d30(void*, float);
int64_t FUN_142329ce0(Table*, Key*, uint64_t);
bool FUN_142329650(Table* table, Key* key, void** value)
{
    if (table->storage) {
        uint64_t hash = FUN_142367d30(key->value, key->weight);
        int64_t index = FUN_142329ce0(table, key, table->storage->mask & hash);
        if (index >= 0) {
            if (value)
                *value = table->storage->entries[index].value;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142329650

// @f4 0x1423296d0
namespace f4m_1423296d0 {
struct FUN_1423296d0_Key {
    uint32_t first;
    uint32_t second;
    uint8_t lowByte;
    uint8_t highByte;
    char unknown0A[6];
    uint64_t third;
    uint64_t fourth;
    uint32_t* fifth;

    uint64_t Hash() const
    {
        uint32_t bytes = (uint32_t)((highByte << 2) ^ lowByte) << 2;
        return (uint64_t)bytes ^ *fifth ^ (third >> 2) ^ second ^ fourth ^ first;
    }
};

struct FUN_1423296d0_Entry {
    char unknown0[0x10];
    void* value;
};

struct FUN_1423296d0_TableData {
    char unknown0[8];
    uint64_t sizeMask;
    FUN_1423296d0_Entry entries[1];
};

struct FUN_1423296d0_Set {
    FUN_1423296d0_TableData* table;

    int64_t FUN_142329da0(const FUN_1423296d0_Key& key, uint64_t hash);
    bool FUN_1423296d0(const FUN_1423296d0_Key& key, void** out);
};

// Looks the key up in the hash table and stores the entry's value in the output when it is present.
bool FUN_1423296d0_Set::FUN_1423296d0(const FUN_1423296d0_Key& key, void** out)
{
    if (table) {
        uint64_t hash = key.Hash();
        hash &= table->sizeMask;
        int64_t index = FUN_142329da0(key, hash);
        if (index >= 0) {
            if (out) {
                *out = table->entries[index].value;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1423296d0

// @f4 0x142329780
namespace f4m_142329780 {
struct Key_142329780
{
	char pad00[0x30];
	void* source;               // 0x30
	char pad38[0x40 - 0x38];
	float scale;                // 0x40
};

struct Entry_142329780
{
	int64_t next;               // 0x00: -2 = free slot, -1 = end of chain
	uint64_t bucket;            // 0x08
	void* key;                  // 0x10
};

struct Table_142329780
{
	int64_t count;              // 0x00
	uint64_t mask;              // 0x08
	Entry_142329780 entries[1]; // 0x10
};

struct Map_142329780
{
	void FUN_142329780(Key_142329780** key);

	Table_142329780* table;
};

uint64_t FUN_142367d30(void* source, float scale) throw();

void Map_142329780::FUN_142329780(Key_142329780** key)
{
	if (table)
	{
		Key_142329780* object = *key;
		void* source0 = object->source;
		float scale = object->scale;
		uint64_t hash = FUN_142367d30(source0, scale);
		Table_142329780* t = table;
		int64_t current = t->mask & hash;
		Entry_142329780* entry = &t->entries[current];
		if (entry->next != -2 && entry->bucket == current)
		{
			uint64_t bucket = current;
			int64_t previous = -1;
			for (;;)
			{
				if (entry->bucket == bucket && entry->key == *key)
				{
					if (bucket == current)
					{
						int64_t next = entry->next;
						if (next != -1)
						{
							entry->next = -2;
							Entry_142329780* source = &t->entries[next];
							entry->next = source->next;
							entry->bucket = source->bucket;
							entry->key = source->key;
							entry = source;
						}
					}
					else
					{
						t->entries[previous].next = entry->next;
					}
					entry->next = -2;
					--table->count;
					return;
				}
				previous = current;
				current = entry->next;
				if (current == -1)
					return;
				entry = &t->entries[current];
			}
		}
	}
}
}   // namespace f4m_142329780

// @f4 0x142329870
namespace f4m_142329870 {
// src: PC_PDB_2019 0x142329870 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class template, members NextInChain, HashValue, Value)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const HashsetCachedEntry& src) : NextInChain(src.NextInChain), HashValue(src.HashValue), Value(src.Value) {}

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        size_t GetCachedHash(size_t) const { return HashValue; }
        void Clear() { NextInChain = -2; }

        ptrdiff_t NextInChain;
        size_t HashValue;
        ValT Value;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (struct, the fill kind and the colour word)
        enum PrimitiveFillType
        {
            PrimFill_None
        };

        // src: PDB 1.10.155 (struct, member Raw)
        struct Color
        {
            unsigned long ToColor32() const { return Raw; }

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (struct, member Fill)
        struct ImageFillMode
        {
            unsigned char Fill;
        };

        // src: PDB 1.10.155 (class, referred to through pointers only)
        class Texture;

        // src: PDB 1.10.155 (class template, member pObject)
        template <class ObjT>
        class Ptr
        {
        public:
            ObjT* GetPtr() const { return pObject; }

            ObjT* pObject;
        };

        // src: PDB 1.10.155 (class, member Size)
        class VertexFormat
        {
        public:
            unsigned Size;
        };

        // src: PDB 1.10.155 (struct, members Type, SolidColor, FillModes, Textures, pFormat and the comparison)
        struct PrimitiveFillData
        {
            size_t GetHashValue() const
            {
                return Type ^ SolidColor.ToColor32() ^
                       (FillModes[0].Fill << 2) ^ (FillModes[1].Fill << 4) ^
                       (((size_t)Textures[0].GetPtr()) >> 2) ^ ((size_t)Textures[1].GetPtr()) ^
                       pFormat->Size;
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            unsigned char unknown00a[6];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (class, member Data after the reference-counting head, the hash functor)
        class PrimitiveFill
        {
        public:
            struct PtrHashFunctor
            {
                size_t operator()(const PrimitiveFill* fill) const { return fill->GetHashValue(); }
                size_t operator()(const PrimitiveFillData& data) const { return data.GetHashValue(); }
            };

            size_t GetHashValue() const { return Data.GetHashValue(); }
            const PrimitiveFillData& GetData() const { return Data; }

            unsigned char unknown000[0x10];
            PrimitiveFillData Data;
        };

    }

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class KeyT>
        void RemoveAlt(const KeyT& key);

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };
        TableType* pTable;

    private:
        EntryT& E(size_t index) { return *(((EntryT*)(pTable + 1)) + index); }
    };

    template <>
    template <>
    void HashSetBase<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor, Render::PrimitiveFill::PtrHashFunctor,
        AllocatorLH<Render::PrimitiveFill*, 2>, HashsetCachedEntry<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> >::
        RemoveAlt<Render::PrimitiveFill*>(Render::PrimitiveFill* const& key)
    {
        typedef HashsetCachedEntry<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> Entry;

        if (pTable == 0)
            return;

        size_t hashValue = Render::PrimitiveFill::PtrHashFunctor()(key);
        ptrdiff_t index = hashValue & pTable->SizeMask;

        Entry* entry = &E(index);
        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != (size_t)index))
            return;

        ptrdiff_t homeIndex = index;
        ptrdiff_t priorIndex = -1;

        while ((entry->GetCachedHash(pTable->SizeMask) != (size_t)homeIndex) || !(entry->Value == key))
        {
            priorIndex = index;
            index = entry->NextInChain;
            if (index == -1)
                return;
            entry = &E(index);
        }

        if (homeIndex == index)
        {
            if (!entry->IsEndOfChain())
            {
                Entry* follower = &E(entry->NextInChain);
                entry->Clear();
                new (entry) Entry(*follower);
                entry = follower;
            }
        }
        else
        {
            E(priorIndex).NextInChain = entry->NextInChain;
        }

        entry->Clear();
        pTable->EntryCount--;
    }
}
}   // namespace f4m_142329870

// @f4 0x142329980
namespace f4m_142329980 {
extern void FUN_14232efe0(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {



struct Entry_142329980 {
    intptr_t NextInChain;
    size_t HashValue;
    uint64_t Value;
    Entry_142329980(const Entry_142329980& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType_142329980 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_142329980 {
    TableType_142329980* pTable;
    Entry_142329980& E(size_t index) { return ((Entry_142329980*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x142329980
void HashSetBase_142329980::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_14232efe0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_14232efe0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142329980* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142329980* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142329980(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142329980* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142329980(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142329980

// @f4 0x142329ad0
namespace f4m_142329ad0 {
extern void FUN_14232f110(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {



struct Entry_142329ad0 {
    intptr_t NextInChain;
    size_t HashValue;
    uint64_t Value;
    Entry_142329ad0(const Entry_142329ad0& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType_142329ad0 {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase_142329ad0 {
    TableType_142329ad0* pTable;
    Entry_142329ad0& E(size_t index) { return ((Entry_142329ad0*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x142329ad0
void HashSetBase_142329ad0::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_14232f110(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_14232f110(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142329ad0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142329ad0* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142329ad0(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142329ad0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142329ad0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace f4m_142329ad0

// @f4 0x142329c20
namespace f4m_142329c20 {
// A lookup key: an object to identify and a float value.  src: reasoned name
struct LookupKey {
    void* object;   // +0x00
    float value;    // +0x08
};

uint64_t FUN_142367d30(void* object, float value);
int64_t FUN_142329ce0(void** table, LookupKey* key, uint64_t filter);

// Looks a key up in the table's hash chain.  src: reasoned name
int64_t FUN_142329c20(void** table, LookupKey* key)
{
    if (*table == NULL)
        return -1;

    uint64_t hash = FUN_142367d30(key->object, key->value);
    uint64_t filter = ((uint64_t*)*table)[1];
    return FUN_142329ce0(table, key, filter & hash);
}
}   // namespace f4m_142329c20

// @f4 0x142329ce0
namespace f4m_142329ce0 {
// src: PC_PDB_2019 0x142329ce0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class template, members NextInChain, HashValue, Value)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        size_t GetCachedHash(size_t) const { return HashValue; }

        ptrdiff_t NextInChain;
        size_t HashValue;
        ValT Value;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, members pMorphTo and the comparison, a kept copy)
        class GradientData
        {
        public:
            bool operator==(const GradientData& other) const;
            const GradientData* GetMorphTo() const { return pMorphTo; }

            unsigned char unknown000[0x28];
            const GradientData* pMorphTo;
        };

        // src: PDB 1.10.155 (struct, members pData and MorphRatio)
        struct GradientKey
        {
            const GradientData* pData;
            float MorphRatio;
        };

        // src: PDB 1.10.155 (class, members pData and MorphRatio, the hash functor; gaps named by offset)
        class GradientImage
        {
        public:
            struct PtrHashFunctor
            {
                size_t operator()(const GradientImage* image) const;
                size_t operator()(const GradientKey& key) const;
            };

            const GradientData* GetGradientData() const { return pData; }
            float GetMorphRatio() const { return MorphRatio; }

            unsigned char unknown000[0x30];
            const GradientData* pData;
            unsigned char unknown038[8];
            float MorphRatio;
        };

        // The image matches a key when the gradient data match and, if the key's data morphs, the morph ratios match too.
        inline bool operator==(const GradientImage* image, const GradientKey& key)
        {
            return (*image->GetGradientData()) == (*key.pData) &&
                   (key.pData->GetMorphTo() == 0 || image->GetMorphRatio() == key.MorphRatio);
        }
    }

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class KeyT>
        ptrdiff_t findIndexCore(const KeyT& key, size_t hashValue) const;

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };
        TableType* pTable;

    private:
        const EntryT& E(size_t index) const { return *(((const EntryT*)(pTable + 1)) + index); }
    };

    template <>
    template <>
    ptrdiff_t HashSetBase<Render::GradientImage*, Render::GradientImage::PtrHashFunctor, Render::GradientImage::PtrHashFunctor,
        AllocatorLH<Render::GradientImage*, 2>, HashsetCachedEntry<Render::GradientImage*, Render::GradientImage::PtrHashFunctor> >::
        findIndexCore<Render::GradientKey>(const Render::GradientKey& key, size_t hashValue) const
    {
        size_t index = hashValue;
        const HashsetCachedEntry<Render::GradientImage*, Render::GradientImage::PtrHashFunctor>* entry = &E(index);

        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                return index;

            index = entry->NextInChain;
            if (index == (size_t)-1)
                break;

            entry = &E(index);
        }
        return -1;
    }
}
}   // namespace f4m_142329ce0

// @f4 0x142329da0
namespace f4m_142329da0 {
// Scaleform::HashSetBase<PrimitiveFill*, ...>::findIndexCore<PrimitiveFillData>
// Original source: Scaleform/Render/Render_Primitive.cpp (template in Kernel/SF_Hash.h).

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

template <class T>
class Ptr
{
    T* pObject;

public:
    bool operator==(const Ptr& other) const { return pObject == other.pObject; }
};

namespace Render
{
enum PrimitiveFillType : int;

class Color
{
public:
    unsigned int Raw;

    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    bool operator==(Color c) const { return Raw == c.Raw; }
};

struct ImageFillMode
{
    unsigned char Fill;

    ImageFillMode() {}
    ImageFillMode(const ImageFillMode& src) : Fill(src.Fill) {}
    bool operator==(ImageFillMode other) const { return Fill == other.Fill; }
};

class Texture;
struct VertexFormat;

// VertexFormat::operator== at 0x14232b6a0 (unnamed in the shared symbol map).
bool FUN_14232b6a0(const VertexFormat* a, const VertexFormat* b);

struct PrimitiveFillData
{
    PrimitiveFillType   Type;
    Color               SolidColor;
    ImageFillMode       FillModes[2];
    Ptr<Texture>        Textures[2];
    const VertexFormat* pFormat;

    bool operator==(const PrimitiveFillData& other) const
    {
        return (Type == other.Type) &&
               (SolidColor == other.SolidColor) &&
               (FillModes[0] == other.FillModes[0]) &&
               (FillModes[1] == other.FillModes[1]) &&
               (Textures[0] == other.Textures[0]) &&
               (Textures[1] == other.Textures[1]) &&
               ((pFormat == other.pFormat) || FUN_14232b6a0(pFormat, other.pFormat));
    }
};

class PrimitiveFill
{
public:
    struct PtrHashFunctor;

    void*             vfptr;
    unsigned int      RefCount;
    PrimitiveFillData Data;     // +0x10

    const PrimitiveFillData& GetData() const { return Data; }
};
} // namespace Render

template <class T, unsigned LH = 2>
struct AllocatorLH;

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    enum
    {
        FreeMask = -2,
        NullMask = -1
    };

    SPInt NextInChain;
    UPInt HashValue;
    C     Value;

    bool  IsEmpty() const { return NextInChain == FreeMask; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
};

template <class C, class HashF, class AltHashF = HashF,
          class Allocator = AllocatorLH<C>, class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const; // src: PC_PDB_2019 0x142329da0

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
SPInt HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(const K& key, UPInt hashValue) const
{
    // Q14: In Render_Primitive.cpp, VertexFormat::operator== (0x14232b6a0) is visible in the
    // same TU and read-only, so pTable is kept in rbp across the call without reloading this->pTable.
    const TableType* ptable = pTable;
    UPInt index = hashValue;
    const Entry* e = (const Entry*)(ptable + 1) + index;

    if (e->IsEmpty() || (e->GetCachedHash(ptable->SizeMask) != index))
        return -1;

    for (;;)
    {
        if (e->GetCachedHash(ptable->SizeMask) == hashValue && (e->Value->GetData() == key))
            return (SPInt)index;

        index = (UPInt)e->NextInChain;
        if (index == (UPInt)-1)
            break;

        e = (const Entry*)(ptable + 1) + index;
    }
    return -1;
}

typedef HashSetBase<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> PrimitiveFillSet;
template SPInt PrimitiveFillSet::findIndexCore<Render::PrimitiveFillData>(const Render::PrimitiveFillData& key, UPInt hashValue) const;
} // namespace Scaleform
}   // namespace f4m_142329da0
