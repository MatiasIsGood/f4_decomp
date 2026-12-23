// src/f4staging/f4blk_1402d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402d6100
namespace f4m_1402d6100 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSFixedStringCS
{
public:
    // src: PC_PDB_2019
    ~BSFixedStringCS();

    uint64_t unk00;
};

// src: PC_PDB_2019 (class name)
class BGSKeywordForm
{
public:
    // src: PC_PDB_2019
    virtual ~BGSKeywordForm();
};

class BGSInstanceNamingRules
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    class RuleData
    {
    public:
        BSFixedStringCS unk00;
        BGSKeywordForm unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1402d6100
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_1402d6100

// @f4 0x1402d6ad0
namespace f4m_1402d6ad0 {
extern const float DAT_142c48d68;

void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // BSCRC32::GenerateCRC

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    void* pData;
};

struct Entry
{
    BSFixedString texture;      // 0x00
    float fRemappingIndex;      // 0x08
};

struct MapEntry
{
    BSFixedString key;          // 0x00
    Entry value;                // 0x08
    MapEntry* next;             // 0x18: null when the slot is empty
};

class BGSMaterialSwap
{
public:
    char pad00[0x2c];
    uint32_t capacity;          // 0x2c
    char pad30[8];
    MapEntry* sentinel;         // 0x38
    char pad40[8];
    MapEntry* entries;          // 0x48

    float GetColorRemappingIndex(const BSFixedString& arcBaseMaterial) const;

    MapEntry* Find(const BSFixedString& key, uint32_t hash) const
    {
        MapEntry* result = 0;
        if (entries)
        {
            MapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

};

// src: PC_PDB_2019 0x1402d6ad0
float BGSMaterialSwap::GetColorRemappingIndex(const BSFixedString& arcBaseMaterial) const
{
    Entry kentry;
    kentry.fRemappingIndex = DAT_142c48d68;
    uint32_t hash;
    FUN_141b10830(hash, (uint64_t)arcBaseMaterial.pData, 0);
    MapEntry* found = Find(arcBaseMaterial, hash);
    if (found)
        kentry = found->value;
    return kentry.fRemappingIndex;
}
}   // namespace f4m_1402d6ad0

// @f4 0x1402d6cf0
namespace f4m_1402d6cf0 {
// The script context id of the running thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's script context id for the life of a scope.
class Unknown1402d6cf0ContextScope {
public:
    explicit Unknown1402d6cf0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1402d6cf0ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// A form; only the type byte is used here.  src: modding community (TESForm::formType at 0x1A)
struct Unknown1402d6cf0Form {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

// The event this handler receives.
struct Unknown1402d6cf0Event {
    Unknown1402d6cf0Form* form;
    uint32_t flags;
};

// A position in an Unknown1402d6cf0List.
struct Unknown1402d6cf0Iterator {
    Unknown1402d6cf0Iterator(Unknown1402d6cf0Form** pos) : pos(pos) {}

    Unknown1402d6cf0Form** pos;
};

// A BSTArray of forms.
struct Unknown1402d6cf0List {
    Unknown1402d6cf0Form** Data() { return static_cast<Unknown1402d6cf0Form**>(allocator.data); }
    Unknown1402d6cf0Iterator begin()
    {
        Unknown1402d6cf0Form** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown1402d6cf0Iterator(first);
    }
    Unknown1402d6cf0Iterator end()
    {
        Unknown1402d6cf0Form** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown1402d6cf0Iterator(last);
    }
    uint32_t IndexOf(Unknown1402d6cf0Iterator it) { return (uint32_t)(it.pos - Data()); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(Unknown1402d6cf0Form*));
            --base.size;
        }
    }

    Unknown1402d6cf0Iterator Erase(const Unknown1402d6cf0Iterator& pos)
    {
        uint32_t index = IndexOf(pos);
        RemoveAt(index);
        if (base.size == 0) {
            return Unknown1402d6cf0Iterator(0);
        }
        Unknown1402d6cf0Iterator result(Data() + index);
        return Unknown1402d6cf0Iterator(result);
    }


    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Keeps a list of forms of one type in step with add/remove events; the class is not identified yet.
class Unknown1402d6cf0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual Unknown1402d6cf0List* Unk50();
    virtual void Unk58();
    virtual void Unk60();

    void FUN_1402d6cf0(const Unknown1402d6cf0Event& event);
};

// Mode 0 replaces the list with the form, mode 1 removes the form, mode 2 adds it; an emptied list is reported.
void Unknown1402d6cf0::FUN_1402d6cf0(const Unknown1402d6cf0Event& event)
{
    Unknown1402d6cf0Form* form = event.form;
    if (form && form->formType == 0x91) {
        Unknown1402d6cf0ContextScope scope(0x57);
        Unknown1402d6cf0List* list = Unk50();
        if (!list && (event.flags & 0x1800) != 0x800) {
            Unk60();
            list = Unk50();
        }
        if (list) {
        switch (int(event.flags >> 11 & 3)) {
        case 1:
            for (Unknown1402d6cf0Iterator it = list->begin(); it.pos != list->end().pos;) {
                if (*it.pos == form) {
                    it = list->Erase(it);
                } else {
                    ++it.pos;
                }
            }
            break;
        case 0:
            list->Clear();
            // fall through
        case 2: {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
            uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(Unknown1402d6cf0Form*));
            if (index != 0xFFFFFFFF) {
                Unknown1402d6cf0Form** slot = &list->Data()[index];
                if (slot) {
                    *slot = form;
                }
            }
            break;
        }
        default:
            break;
        }
        if (list->base.size == 0) {
            Unk58();
        }
        }
    }
}
}   // namespace f4m_1402d6cf0
