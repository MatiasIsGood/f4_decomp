// src/f4staging/f4blk_142420000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142425060
namespace f4m_142425060 {
class Manager_142425060
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern const char DAT_142f1ae58;
extern "C" void* DAT_146577eb0;

struct TableHeader_142425060
{
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct TableEntry18_142425060
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct TableEntry20_142425060
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table18_142425060
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry18_142425060 entries[1];
};

struct Table20_142425060
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry20_142425060 entries[1];
};

struct TableRef18_142425060
{
    TableHeader_142425060* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->sizeMask;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry18_142425060* e = (TableEntry18_142425060*)(table + 1) + index;
                if (e->key != -2)
                    e->key = -2;
            }
            if (table)
            {
                Manager_142425060* manager = (Manager_142425060*)DAT_146577eb0;
                manager->unk60(table);
            }
            table = 0;
        }
    }
};

struct TableRef20_142425060
{
    TableHeader_142425060* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->sizeMask;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry20_142425060* base = (TableEntry20_142425060*)(table + 1);
                if (base[index].key != -2)
                    base[index].key = -2;
            }
            if (table)
            {
                Manager_142425060* manager = (Manager_142425060*)DAT_146577eb0;
                manager->unk60(table);
            }
            table = 0;
        }
    }
};

extern "C" void FUN_142425d30(void* member);
extern "C" void FUN_142425cb0(void* field);
extern "C" void FUN_142425db0(void* field);
extern "C" void FUN_142425c30(void* field);
extern "C" void FUN_14210eae0(void* object);

struct Object_142425060
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TableRef20_142425060 first;
    TableRef20_142425060 second;
    uint8_t member30[0x28];
    uint8_t member58[0x28];
    uint8_t member80[0x28];
    TableRef18_142425060 third;
    uint8_t memberB0[0x28];
    uint64_t memberD8;
};

// src: PC_PDB_2019 0x142425060
void FUN_142425060(Object_142425060* object)
{
    object->vtable = &DAT_142f1ae58;
    FUN_142425d30(&object->memberD8);
    FUN_142425cb0(&object->memberB0);
    object->third.Clear();
    FUN_142425db0(&object->member80);
    FUN_142425c30(&object->member58);
    FUN_142425db0(&object->member30);
    object->second.Clear();
    object->first.Clear();
    FUN_14210eae0(object);
}
}   // namespace f4m_142425060

// @f4 0x1424252d0
namespace f4m_1424252d0 {
int64_t FUN_1424252d0(uint64_t argument1,int64_t argument2)



{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  

  value2 = 0x1505;

  value3 = 2;

  do {

    value1 = value3 + -1;

    value3 = value3 + -1;

    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument2);

  } while (value3 != 0);

  return value2;

}
}   // namespace f4m_1424252d0

// @f4 0x142425300
namespace f4m_142425300 {
struct Record_142425300
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_142425300(const void* context, const Record_142425300* record)
{
    return record->unk08;
}
}   // namespace f4m_142425300

// @f4 0x142425310
namespace f4m_142425310 {
struct Record_142425310
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_142425310(const void* context, const Record_142425310* record)
{
    return record->unk08;
}
}   // namespace f4m_142425310

// @f4 0x142425320
namespace f4m_142425320 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210eae0(void* apThis);

void* FUN_142425320(void* apThis, unsigned int auiFlags)
{
	FUN_14210eae0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142425320

// @f4 0x142425360
namespace f4m_142425360 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_142425060(void* apThis);

void* FUN_142425360(void* apThis, unsigned int auiFlags)
{
	FUN_142425060(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142425360

// @f4 0x1424253a0
namespace f4m_1424253a0 {
// src: PC_PDB_2019 0x1424253a0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseGH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedGH_POD : AllocatorBaseGH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class Elem>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* buffer, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(buffer);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const Elem& data) const { return SDBM_Hash(&data, sizeof(Elem)); }
    };

    template <class Elem, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class Elem, class Hashing>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Elem Value;
    };

    // src: PDB 1.10.155 (member, TableType, Get, E, findIndex, findIndexCore)
    template <class Elem, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Arg>
        const Elem* Get(const Arg& key) const
        {
            __int64 index = findIndex(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        template <class Arg>
        __int64 findIndex(const Arg& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = Hasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }
    };

    // src: PDB 1.10.155 (base)
    template <class Elem, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<Elem, Hasher, AltHasher, Allocation, EntryType>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, KerningPairType, AddKerningPair)
        class FontCompactor
        {
        public:
            struct KerningPairType
            {
                unsigned short Char1;
                unsigned short Char2;
                int Adjustment;
            };

            void AddKerningPair(unsigned char1, unsigned char2, int adjustment);

            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>,
                    HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > > GlyphCodes;
            uint8_t unknown0b0[0x28];
            ArrayPagedPOD<KerningPairType, 6, 64, 261> KerningTable;
        };

        void FontCompactor::AddKerningPair(unsigned char1, unsigned char2, int adjustment)
        {
            // Keep the pair only when the font has both glyphs.
            if (GlyphCodes.Get((unsigned short)char1) && GlyphCodes.Get((unsigned short)char2))
            {
                KerningPairType kp;
                kp.Char1 = (unsigned short)char1;
                kp.Char2 = (unsigned short)char2;
                kp.Adjustment = adjustment;
                KerningTable.PushBack(kp);
            }
        }
    }
}
}   // namespace f4m_1424253a0

// @f4 0x142425570
namespace f4m_142425570 {
class DispatchInterface142425570_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_142425570(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint64_t value1 = DAT_146577eb0;
    outputValue1 = 0x105;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142425570_1b*>(value1)->Invoke(arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4);
    return callResult1;
}
}   // namespace f4m_142425570

// @f4 0x1424255a0
namespace f4m_1424255a0 {
void FUN_1424255a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if (!(static_cast<uint64_t>(static_cast<uint32_t>(arg2)) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xd0);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) >> 6) * 8));
        *reinterpret_cast<uint16_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) & 0x3f)) * 8) + 0x2) = static_cast<uint16_t>(arg3);
    }
}
}   // namespace f4m_1424255a0

// @f4 0x1424255d0
namespace f4m_1424255d0 {
// src: PC_PDB_2019 0x1424255d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    template <class Item> class FixedSizeHash;
    template <class Item, int Id> struct AllocatorGH;
    template <class Item, class Hasher> class HashsetCachedEntry;
    template <class Item, class Hasher, class AltHasher, class Heap, class Slot> class HashSetBase;
    template <class Item, class Hasher, class AltHasher, class Heap, class Slot> class HashSet;

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <>
    class FixedSizeHash<unsigned short>
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data, unsigned __int64 size, unsigned __int64 seed)
        {
            const unsigned char* bytes = static_cast<const unsigned char*>(data);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                --size;
                hash = (hash << 16) + (hash << 6) - hash + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const unsigned short& data) const
        {
            return SDBM_Hash(&data, sizeof(data), 5381);
        }
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <>
    class HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> >
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        unsigned short Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, findIndex, findIndexCore, Add, add)
    template <>
    class HashSetBase<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                      AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
    {
    public:
        typedef HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > Element;

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        Element& E(unsigned __int64 index) const { return reinterpret_cast<Element*>(pTable + 1)[index]; }

        unsigned short* Get(const unsigned short& key)
        {
            __int64 index = findIndex(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        __int64 findIndex(const unsigned short& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = FixedSizeHash<unsigned short>()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        __int64 findIndexCore(const unsigned short& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const Element* entry = &E(index);
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }
            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }
                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }
                entry = &E(index);
            }
            return -1;
        }

        void Add(void* heapAddr, const unsigned short& key)
        {
            unsigned __int64 hashValue = FixedSizeHash<unsigned short>()(key);
            add(heapAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        template <class Ref>
        void add(void* heapAddr, const Ref& key, unsigned __int64 hashValue);
    };

    // src: PDB 1.10.155 (base, Add)
    template <>
    class HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                  AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
        : public HashSetBase<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                             AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
    {
    public:
        void Add(const unsigned short& key) { HashSetBase::Add(this, key); }
    };

    // src: PDB 1.10.155 (empty bases)
    template <int Id> struct AllocatorBaseGH
    {
    };

    template <class Item> struct ConstructorPagedPOD
    {
    };

    template <class Item, int Id>
    struct AllocatorPagedGH_POD : public AllocatorBaseGH<Id>, public ConstructorPagedPOD<Item>
    {
    };

    // src: PDB 1.10.155 (base, members, GetSize, operator[])
    template <class Item, int Shift, int PoolStep, class Heap>
    class ArrayPagedBase : public Heap
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        Item& operator[](unsigned __int64 index)
        {
            // pages hold 64 items each
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Item** Pages;
    };

    template <class Item, int Shift, int PoolStep, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<Item, Shift, PoolStep, AllocatorPagedGH_POD<Item, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members up to GlyphInfoTable, nested type, AssignGlyphCode)
        class FontCompactor
        {
        public:
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            void AssignGlyphCode(unsigned int glyphIndex, unsigned int glyphCode);

        private:
            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>,
                    HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
                GlyphCodes;
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
        };

        void FontCompactor::AssignGlyphCode(unsigned int glyphIndex, unsigned int glyphCode)
        {
            if (glyphIndex < GlyphInfoTable.GetSize())
            {
                GlyphInfoTable[glyphIndex].GlyphCode = (unsigned short)glyphCode;
                // remember each code once
                if (GlyphCodes.Get((unsigned short)glyphCode) == 0)
                {
                    GlyphCodes.Add((unsigned short)glyphCode);
                }
            }
        }
    }
}
}   // namespace f4m_1424255d0

// @f4 0x142425700
namespace f4m_142425700 {
// src: PC_PDB_2019 0x142425700 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        // multiplicative hash over the value's bytes, last byte first
        unsigned __int64 operator()(const T& value) const
        {
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
            unsigned __int64 remaining = sizeof(T);
            unsigned __int64 hash = 5381;
            while (remaining > 0)
            {
                remaining--;
                hash = hash * 65599 + bytes[remaining];
            }
            return hash;
        }
    };

    template <class T, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, Get, Add, findIndex, findIndexCore, add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Key>
        T* Get(const Key& key)
        {
            __int64 found = findIndex(key);
            if (found >= 0)
            {
                return &E(found).Value;
            }
            return 0;
        }

        template <class Ref>
        void Add(void* pmemAddr, const Ref& key)
        {
            add(pmemAddr, key, Hasher()(key));
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const
        {
            return reinterpret_cast<const EntryType*>(pTable + 1)[index];
        }

        template <class Key>
        __int64 findIndex(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            return findIndexCore(key, Hasher()(key) & pTable->SizeMask);
        }

        // walks the chain that starts at the key's natural slot
        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 home) const
        {
            unsigned __int64 slot = home;
            const EntryType* entry = &E(slot);
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != slot)
            {
                return -1;
            }
            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == home && entry->Value == key)
                {
                    return slot;
                }
                slot = entry->NextInChain;
                if (slot == static_cast<unsigned __int64>(-1))
                {
                    return -1;
                }
                entry = &E(slot);
            }
        }

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hash);
    };

    // src: PDB 1.10.155 (base, Add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    public:
        template <class Ref>
        void Add(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>::Add(this, key);
        }
    };

    template <class T, int Id>
    struct AllocatorPagedGH_POD
    {
    };

    // src: PDB 1.10.155 (base, members, GetSize, operator[])
    template <class T, int Shift, int PoolGrowth, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index)
        {
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, GlyphInfoType, AssignGlyphInfo)
        class FontCompactor
        {
        public:
            // src: PDB 1.10.155 (members)
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            void AssignGlyphInfo(unsigned int glyphIndex, unsigned int glyphCode, int advanceX);

            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                    AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
                GlyphCodes;
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
            uint8_t unknown0d8[0x38];
        };

        void FontCompactor::AssignGlyphInfo(unsigned int glyphIndex, unsigned int glyphCode, int advanceX)
        {
            if (glyphIndex >= GlyphInfoTable.GetSize())
            {
                return;
            }

            GlyphInfoType& info = GlyphInfoTable[glyphIndex];
            info.GlyphCode = static_cast<unsigned short>(glyphCode);
            info.AdvanceX = static_cast<short>(advanceX);

            // remember each glyph code once
            if (!GlyphCodes.Get(static_cast<unsigned short>(glyphCode)))
            {
                GlyphCodes.Add(static_cast<unsigned short>(glyphCode));
            }
        }
    }
}
}   // namespace f4m_142425700

// @f4 0x142425a10
namespace f4m_142425a10 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142425a10(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142425a10

// @f4 0x142425a70
namespace f4m_142425a70 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct WideTableEntry_142425a70
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142425a70
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142425a70 entries[1];
};

struct WideTableOwner_142425a70
{
    TableData_1420691b0_142425a70* data;
};

void FUN_142425a70(WideTableOwner_142425a70* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            DAT_146577eb0->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142425a70

// @f4 0x142425ad0
namespace f4m_142425ad0 {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct WideTableEntry_142425ad0
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData_1420691b0_142425ad0
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry_142425ad0 entries[1];
};

struct WideTableOwner_142425ad0
{
    TableData_1420691b0_142425ad0* data;
};

void FUN_142425ad0(WideTableOwner_142425ad0* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            DAT_146577eb0->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace f4m_142425ad0

// @f4 0x142425b70
namespace f4m_142425b70 {
struct Entry_142425b70 {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table_142425b70 {
    uint64_t unk00;
    uint64_t lastIndex;
    Entry_142425b70 entries[1];
};

struct Inner_142425b70 {
    uint64_t unk00;
    uint64_t value;
};

class Manager_142425b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

class HandleManager_142425b70;
extern HandleManager_142425b70* DAT_146577eb0;

struct Object_142425b70 {
    uint64_t unk00;
    uint64_t unk08;
    Inner_142425b70* inner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t field38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t field60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    Table_142425b70* table;
    uint64_t unkb0;
    uint64_t fieldB8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t fieldE0;
};

void FUN_142425b70(Object_142425b70* object)
{
    object->inner->value = 0;
    object->field38 = 0;
    (&object->field60)[0] = 0;

    if (object->table)
    {
        uint64_t last = object->table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Table_142425b70* table = object->table;
            if (table->entries[index].key != -2)
                table->entries[index].key = -2;
        }
        if (object->table)
        {
            HandleManager_142425b70* manager = DAT_146577eb0;
            ((Manager_142425b70*)manager)->unk60(object->table);
        }
        object->table = 0;
    }

    object->fieldB8 = 0;
    object->fieldE0 = 0;
}
}   // namespace f4m_142425b70

// @f4 0x142425c30
namespace f4m_142425c30 {
// FUN_142425c30: empties a paged array and gives its memory back: every page from the last to the first, then the
// page table, goes to the global heap in DAT_146577eb0 (its virtual at +0x60); all counts and the table pointer are
// reset. Written after the Scaleform GFx source (private reference); the array and the heap are private stand-ins with
// names of our own.

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* block);   // gives a block back
};

extern MemoryHeap* DAT_146577eb0;   // the global heap

inline void FreeBlock(void* block)
{
    if (block)
        DAT_146577eb0->unknown060(block);
}

struct PagedArray
{
    void FUN_142425c30();

    uint8_t unknown000[0x8];
    uint64_t size;
    uint64_t pageCount;
    uint64_t pageCapacity;
    void** pages;
};

void PagedArray::FUN_142425c30()
{
    if (pageCount)
    {
        void** page = pages + pageCount - 1;
        while (pageCount--)
        {
            FreeBlock(*page);
            --page;
        }
        FreeBlock(pages);
    }
    pageCapacity = 0;
    pageCount = 0;
    size = 0;
    pages = 0;
}
}   // namespace f4m_142425c30

// @f4 0x142425cb0
namespace f4m_142425cb0 {
struct ScrapAllocator {
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void Fn06();
    virtual void Fn07();
    virtual void Fn08();
    virtual void Fn09();
    virtual void Fn0A();
    virtual void Fn0B();
    virtual void Deallocate(void* block);
};

extern ScrapAllocator* DAT_146577eb0;

struct PointerStack {
    uint64_t unk00;
    uint64_t capacity;
    uint64_t count;
    uint64_t unk18;
    void** data;
};

void FUN_142425cb0(PointerStack* stack)
{
    if (stack->count) {
        void** item = &stack->data[stack->count - 1];
        while (stack->count--) {
            if (*item) {
                DAT_146577eb0->Deallocate(*item);
            }
            --item;
        }
        if (stack->data) {
            DAT_146577eb0->Deallocate(stack->data);
        }
    }
    stack->unk18 = 0;
    stack->count = 0;
    stack->capacity = 0;
    stack->data = 0;
}
}   // namespace f4m_142425cb0

// @f4 0x142425d30
namespace f4m_142425d30 {
// Paged array of KerningPairType entries, six entries per page (GFx font compaction).
struct ArrayPagedBase {
    char allocator[0x08];      // +0x00 paged allocator subobject
    unsigned __int64 Size;     // +0x08 number of live entries
    unsigned __int64 NumPages; // +0x10 number of allocated pages
    unsigned __int64 MaxPages; // +0x18 capacity in pages
    void** Pages;              // +0x20 page pointer table
};

// Scaleform memory heap; slot 12 of the vtable releases a block.
struct MemoryHeap {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void Free(void* block);
};

extern "C" MemoryHeap* DAT_146577eb0;

// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::KerningPairType,6,64,
//     Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::KerningPairType,261> >::ClearAndRelease
// src: PDB 1.10.155
// Frees every page from the last one down, then the page table, and resets the array.
void FUN_142425d30(ArrayPagedBase* self)
{
    if (self->NumPages != 0)
    {
        void** page = &self->Pages[self->NumPages - 1];
        while (self->NumPages != 0)
        {
            --self->NumPages;
            if (*page != nullptr)
                DAT_146577eb0->Free(*page);
            --page;
        }
        void** pages = self->Pages;
        --self->NumPages;
        if (pages != nullptr)
            DAT_146577eb0->Free(pages);
    }
    self->MaxPages = 0;
    self->NumPages = 0;
    self->Size = 0;
    self->Pages = nullptr;
}
}   // namespace f4m_142425d30

// @f4 0x142425db0
namespace f4m_142425db0 {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    ResourceHeapDispatch* dispatch;

    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* DAT_146577eb0;

struct ResourceArray
{
    void* owner;
    size_t capacity;
    size_t count;
    size_t growth;
    void** entries;

    void FUN_142425db0();
};

void ResourceArray::FUN_142425db0()
{
    if (count)
    {
        void** cursor = entries + (count - 1);
        while (count--)
        {
            void* entry = *cursor;
            if (entry)
                DAT_146577eb0->Free(entry);
            --cursor;
        }

        void** storage = entries;
        if (storage)
            DAT_146577eb0->Free(storage);
    }

    growth = 0;
    count = 0;
    capacity = 0;
    entries = 0;
}
}   // namespace f4m_142425db0

// @f4 0x142425e30
namespace f4m_142425e30 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;
    typedef unsigned __int64 UPInt;

    template <class T, int SH, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD
    {
    public:
        enum { PageShift = SH, PageSize = 1 << SH, PageMask = PageSize - 1 };

        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

        char pad00[0x20];
        T** Pages;              // 0x20
    };

    namespace GFx
    {
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            const ContainerType* Data;
        };

        typedef ArrayPagedLH_POD<UByte, 12, 256, 261> ContainerType;

        class FontCompactor
        {
        public:
            unsigned long ComputeGlyphHash(unsigned pos) const;

        private:
            unsigned navigateToEndGlyph(unsigned pos) const;

        public:
            char pad00[0x10];
            void* Encoder;                              // 0x10
            PathDataDecoder<ContainerType> Decoder;     // 0x18
        };
    }
}

// src: PC_PDB_2019 0x142425e30
unsigned long Scaleform::GFx::FontCompactor::ComputeGlyphHash(unsigned pos) const
{
    unsigned long hash = 0;
    unsigned endGlyph = navigateToEndGlyph(pos);
    for (; pos < endGlyph; ++pos)
        hash = (hash * 33) ^ (*Decoder.Data)[pos];
    return hash;
}
}   // namespace f4m_142425e30
