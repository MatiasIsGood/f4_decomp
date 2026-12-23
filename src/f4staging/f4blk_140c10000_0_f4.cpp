// src/f4staging/f4blk_140c10000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c10240
namespace f4m_140c10240 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

class BSFixedString {
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* GetData() const { return data; }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parentValue;
};

template <class T>
class BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

class PipboyArray : public PipboyValue {
public:
    explicit PipboyArray(PipboyValue* parent);

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

private:
    struct AddedIdEntry {
        uint32_t id;
        AddedIdEntry* next;
    };

    struct AddedIdSet {
        uint32_t flags;
        uint32_t capacity;
        uint32_t freeEntries;
        uint32_t freeIndex;
        const AddedIdEntry* endOfChain;
        uint64_t allocatorState;
        AddedIdEntry* entries;
    };

    BSTArray<PipboyValue*> children;
    unsigned char arrayState[8];
    AddedIdSet addedIds;
    BSTArray<uint32_t> removedIds;
    bool orderChanged;
};

class PipboyMemberMap {
    struct MemberEntry {
        BSFixedString name;
        PipboyValue* value;
        MemberEntry* next;
    };

    MemberEntry* FindMember(const BSFixedString& name)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(name.GetData()), 0);
        MemberEntry* match = nullptr;
        if (entries) {
            MemberEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->name == name) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const BSFixedString& name, T*& value)
    {
        if (MemberEntry* entry = FindMember(name)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }

private:
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int freeIndex;
    MemberEntry* endOfChain;
    uint64_t allocatorState;
    MemberEntry* entries;
};

class PipboyObject : public PipboyValue {
    friend class PipboyInventoryData;

    void AddMember(const BSFixedString& name, PipboyValue* value);

public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        T* value = nullptr;
        memberMap.GetAt(name, value);
        return value;
    }

private:
    unsigned char memberState[8];
    PipboyMemberMap memberMap;
};

class PipboyInventoryData {
    PipboyArray* RetrievePipboyArrayFromItem(const BGSInventoryItem* item);

    unsigned char dataGroupState[0xe8];
    PipboyObject* inventory;
};

// src: PC_PDB_2019 0x140c10240
PipboyArray* PipboyInventoryData::RetrievePipboyArrayFromItem(const BGSInventoryItem* item)
{
    char formTypeText[10];
    FormatTextBuffer(formTypeText, sizeof(formTypeText), "%d", item->object->GetFormType());
    const BSFixedString name(formTypeText);
    PipboyArray* array = inventory->GetMember<PipboyArray>(name);
    if (array == nullptr) {
        PipboyObject* parent = inventory;
        array = new PipboyArray(parent);
        parent->AddMember(name, array);
    }
    return array;
}
}   // namespace f4m_140c10240
