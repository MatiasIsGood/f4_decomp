// src/f4staging/f4blk_140c30000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c38370
namespace f4m_140c38370 {
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_145a698f0;
extern uint64_t DAT_145a698f8;
extern uint64_t DAT_145a69928;

class BSFixedStringCS {
public:
    const char* data;

    BSFixedStringCS(const char* text);
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);
};

struct BSString;
struct TESQuest;
struct PipboyObject;
struct PipboyBoolValue;
struct PipboyStringValue;

void FUN_141b0f450(char* buffer, uint32_t* initFence);
void FUN_141b0f2e0(char* buffer, void* ptr, bool aligned);
bool FUN_1405d6aa0(const TESQuest* quest);
void FUN_1405dd770(const TESQuest* quest, BSString* outText);
PipboyStringValue* FUN_140b992a0(PipboyObject* object, const uint64_t* memberName);
PipboyBoolValue* FUN_140b99330(PipboyObject* object, const uint64_t* memberName);

inline void DeallocateMemory(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}

struct BSString {
    char* text;
    uint16_t length;
    uint16_t capacity;

    BSString() : text(0), length(0), capacity(0) {}

    ~BSString() {
        if (text) {
            DeallocateMemory(text);
        }
    }

    const char* c_str() const {
        return text ? text : "";
    }
};

struct TESQuest {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint32_t unkF0;
    uint16_t flags;
    uint8_t unkF6;
    uint8_t questType;

    bool IsCompleted() const {
        return (static_cast<uint8_t>(flags >> 1) & 1) != 0;
    }
};

struct PipboyValueBase {
    virtual void VFunc0() = 0;
    virtual void VFunc1() = 0;
    virtual void VFunc2() = 0;
    virtual void VFunc3() = 0;
    virtual void VFunc4() = 0;
    virtual void NotifyChanged() = 0;
    uint64_t unk08;
    uint64_t unk10;
};

struct PipboyBoolValue : PipboyValueBase {
    bool value;

    void SetValue(bool newValue) {
        if (value != newValue) {
            value = newValue;
            NotifyChanged();
        }
    }
};

struct PipboyStringValue : PipboyValueBase {
    BSFixedStringCS value;

    void SetValue(BSFixedStringCS newValue) {
        if (value.data != newValue.data) {
            value = newValue;
            NotifyChanged();
        }
    }
};

struct PipboyObject {
    void SetMemberValue(const uint64_t& name, bool value) {
        PipboyBoolValue* member = FUN_140b99330(this, &name);
        member->SetValue(value);
    }

    void SetMemberValue(const uint64_t& name, const BSFixedStringCS& value) {
        PipboyStringValue* member = FUN_140b992a0(this, &name);
        member->SetValue(value);
    }
};

struct QuestUpdateEvent {
    int32_t eventType;
    uint32_t pad04;
    const TESQuest* quest;
};

struct QuestUpdateClosure {
    const QuestUpdateEvent* event;
};

int32_t FUN_140c38370(const QuestUpdateClosure* self, PipboyObject* apUpdatedObject) {
    const QuestUpdateEvent* event = self->event;
    switch (event->eventType) {
    case 0: {
        bool active = FUN_1405d6aa0(event->quest);
        apUpdatedObject->SetMemberValue(DAT_145a698f0, active);
        break;
    }
    case 1:
        if (event->quest->IsCompleted()) {
            apUpdatedObject->SetMemberValue(DAT_145a698f8, false);
        }
        break;
    case 2: {
        const TESQuest* quest = event->quest;
        if (quest && quest->questType == 6) {
            break;
        }
        BSString strquestDesc;
        FUN_1405dd770(quest, &strquestDesc);
        FUN_140b992a0(apUpdatedObject, &DAT_145a69928)->SetValue(BSFixedStringCS(strquestDesc.c_str()));
        break;
    }
    }
    return 1;
}
}   // namespace f4m_140c38370

// @f4 0x140c38b30
namespace f4m_140c38b30 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class BSFixedString {
public:
    const char* data;
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* text);
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);

    bool operator==(const BSFixedStringCS& other) const { return data == other.data; }

    const char* data;
};

inline void Free(void* memory)
{
    MemoryManager::GetSingleton().Deallocate(memory, false);
}

// The empty string.
extern const char DAT_142c4bb83[];

class DynamicMemoryManagementPol;

template <class CharT, int MAX_LENGTH, class Policy>
class BSStringT {
public:
    BSStringT() : data(0), size(0), capacity(0) {}
    ~BSStringT() {
        if (data) {
            Free(data);
            data = 0;
        }
    }
    const CharT* c_str() const { return data ? data : DAT_142c4bb83; }

    CharT* data;
    uint16_t size;
    uint16_t capacity;
};

class TESQuest {
public:
    void GetCurrentJournalText(BSStringT<char, -1, DynamicMemoryManagementPol>& text) const;
    bool GetActive() const;
    bool GetFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    char unknown00[0xf4];
    uint16_t flags;
    char unknownF6[1];
    uint8_t questType;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void SetDirty();

    uint32_t id;
    bool isDirty;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T newValue) {
        if (!(value == newValue)) {
            value = newValue;
            SetDirty();
        }
    }

    T value;
};

template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    Entry* Find(const Key& key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        Entry* entry = entries ? &entries[hash & (capacity - 1)] : 0;
        if (!entry || !entry->next) {
            return 0;
        }
        Entry* found = 0;
        do {
            if (entry->key.data == key.data) {
                found = entry;
                break;
            }
            entry = entry->next;
            if (!entry) {
                return 0;
            }
        } while (entry != sentinel);
        return found;
    }

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    Entry* sentinel;
    uint64_t allocatorUnknown;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
public:
    bool GetMember(const BSFixedString& name, PipboyValue*& value) const {
        BSTHashMap<BSFixedString, PipboyValue*>::Entry* entry = members.Find(name);
        bool found = entry != 0;
        if (found) {
            value = entry->value;
        }
        return found;
    }

    BSTHashMap<BSFixedString, PipboyValue*> members;
};

extern BSFixedString DAT_145a698f0;
extern BSFixedString DAT_145a698f8;
extern BSFixedString DAT_145a69928;

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct QuestChangedEvent {
    uint32_t type;
    TESQuest* quest;
};

struct QuestChangedFunctor {
    const QuestChangedEvent* event;
};

// The pipboy's quest objects, in pages of 32.
class PipboyQuestObjects {
public:
    struct Page {
        PipboyObject* objects[32];
        Page* next;
    };

    BSContainer::ForEachResult FUN_140c38b30(const QuestChangedFunctor& functor);

    uint64_t unknown00;
    Page* firstPage;
    char unknown10[0x20];
    PipboyObject** first;
    uint32_t count;
};

BSContainer::ForEachResult PipboyQuestObjects::FUN_140c38b30(const QuestChangedFunctor& functor)
{
    Page* page = firstPage;
    uint32_t remaining = count;
    PipboyObject** current = first;
    PipboyObject** pageEnd = page->objects + 32;
    while (remaining) {
        PipboyObject* object = *current;
        --remaining;
        switch (functor.event->type) {
        case 0: {
            PipboyValue* value = 0;
            object->GetMember(DAT_145a698f0, value);
            static_cast<PipboyPrimitiveValue<bool>*>(value)->SetValue(functor.event->quest->GetActive());
            break;
        }
        case 1:
            if (functor.event->quest->GetFlag(1)) {
                PipboyValue* value = 0;
                object->GetMember(DAT_145a698f8, value);
                static_cast<PipboyPrimitiveValue<bool>*>(value)->SetValue(false);
            }
            break;
        case 2: {
            TESQuest* quest = functor.event->quest;
            if (!quest || quest->questType != 6) {
                BSStringT<char, -1, DynamicMemoryManagementPol> text;
                quest->GetCurrentJournalText(text);
                const char* journalText = text.c_str();
                PipboyValue* value = 0;
                object->GetMember(DAT_145a69928, value);
                static_cast<PipboyPrimitiveValue<BSFixedStringCS>*>(value)->SetValue(BSFixedStringCS(journalText));
            }
            break;
        }
        }
        if (++current >= pageEnd) {
            page = page->next;
            if (page) {
                current = page->objects;
                pageEnd = page->objects + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c38b30
