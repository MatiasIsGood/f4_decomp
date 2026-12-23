// src/f4staging/f4blk_140570000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14057d2f0
namespace f4m_14057d2f0 {
class TESForm;
class TESQuest;
class BGSRefAlias;
struct BoundFormMethods {
    void *baseOperations[0x2e];
    bool (*IsBoundObject)(const TESForm *);
};
class TESForm {
  public:
    enum Type { Enchantment = 0x18, Package = 0x52 };
    virtual ~TESForm();
    const void *sourceFiles;
    unsigned flags, formID;
    bool isInitialized() const { return ((flags >> 3) & 1) != 0; }
    unsigned short changeFlags;
    unsigned char formType;
    bool isBoundObject() const {
        return (*reinterpret_cast<BoundFormMethods *const *>(this))->IsBoundObject(this);
    }
};
class TESQuest : public TESForm {};
class BGSLocationRefType : public TESForm {};
class TESBoundObject : public TESForm {};
class TESNPC : public TESForm {
  public:
    char actorData[0x70 - sizeof(TESForm)];
    unsigned actorFlags;
    bool isUnique() const { return ((actorFlags >> 5) & 1) != 0; }
};
class TESPackage : public TESForm {
  public:
    char packageData[0x70 - sizeof(TESForm)];
    TESQuest *ownerQuest;
    unsigned resolvedOwnerID();
};
class BGSMessage : public TESForm {};
class BGSKeyword : public TESForm {};
class SpellItem : public TESForm {};
class TESFaction : public TESForm {};
class TESLevItem : public TESForm {};
class BGSVoiceType : public TESForm {};

struct TESFile;
extern TESFile *FUN_140153690(TESForm *, int);
extern void FUN_1401549f0(unsigned &, TESFile *);
extern TESForm *FUN_140152c90(unsigned);
extern bool FUN_14014f1f0(unsigned);
inline unsigned TESPackage::resolvedOwnerID() {
    unsigned ownerID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(ownerQuest));
    FUN_1401549f0(ownerID, FUN_140153690(this, -1));
    return ownerID;
}
struct TESCondition;
extern void FUN_14072aae0(TESCondition *, TESQuest *);

template <class T> static inline void resolve(T *&value, TESForm *context, unsigned &id) {
    id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(value));
    if (id && context) {
        FUN_1401549f0(id, FUN_140153690(context, -1));
        value = dynamic_cast<T *>(FUN_140152c90(id));
    }
}
struct AliasComponent {
    void **vtable;
    void link(TESQuest *quest) {
        typedef void (*Link)(AliasComponent *, TESQuest *);
        reinterpret_cast<Link>(vtable[4])(this, quest);
    }
};
extern void FUN_140146090(AliasComponent *, TESQuest *);
struct KeywordEntry {
    BGSKeyword *keyword;
    void *data;
};
template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
    T &at(unsigned index) const { return static_cast<T *>(data)[index]; }
};
template <class T> struct AliasMap {
    struct Entry {
        BGSRefAlias *key;
        T value;
        Entry *next;
        void assign(BGSRefAlias *source, T data, Entry *link) {
            key = source;
            value = data;
            next = link;
        }
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    unsigned bucketMask() const { return capacity - 1; }
    Entry *bucketFromHash(unsigned hash, unsigned mask) const {
        return entries + (static_cast<size_t>(hash) & mask);
    }
    Entry *bucket(BGSRefAlias *key) const {
        unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
        return entries + (static_cast<size_t>(hash) & (capacity - 1));
    }
    Entry *find(BGSRefAlias *key) const {
        if (!entries)
            return 0;
        Entry *entry = bucket(key);
        if (!entry || !entry->next)
            return 0;
        while (entry) {
            if (entry->key == key)
                break;
            entry = entry->next;
            if (entry && entry == sentinel)
                return 0;
        }
        return entry;
    }
    bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
        do {
            if (entry->key == key) {
                entry->value = value;
                return true;
            }
            entry = entry->next;
        } while (entry != sentinel);
        return false;
    }
    T get(BGSRefAlias *key) const {
        T value = 0;
        Entry *entry = find(key);
        if (entry)
            value = entry->value;
        return value;
    }
};
extern void FUN_140585f90(AliasMap<BGSMessage *> *);
extern AliasMap<BGSMessage *> DAT_143714288;
extern AliasMap<AliasComponent *> DAT_143714258, DAT_143714198, DAT_1437142b8;
extern AliasMap<AliasArray<KeywordEntry> *> DAT_1437142e8;
extern AliasMap<AliasArray<SpellItem *> *> DAT_1437141c8;
extern AliasMap<AliasArray<TESFaction *> *> DAT_1437141f8;
extern AliasMap<AliasArray<TESPackage *> *> DAT_143714228;
extern AliasMap<TESLevItem *> DAT_143714350;
extern AliasMap<BGSVoiceType *> DAT_143714380;
extern void FUN_14057e260(BGSRefAlias *, TESLevItem *);
extern void FUN_14057e4a0(BGSRefAlias *, BGSVoiceType *);

class BGSRefAlias {
  public:
    virtual ~BGSRefAlias();
    virtual bool Load();
    // src: RTTI BGSRefAlias and BGSRefCollectionAlias, public BGSBaseAlias virtual slot 2.
    virtual void InitItem(TESQuest *quest);
    virtual const void *QType() const;
    virtual TESQuest *QExternalQuest() const;
    const char *aliasName;
    TESQuest *owningQuest;
    unsigned aliasID, flags;
    enum FillType { FromAlias = 2, Created = 4, External = 5, UniqueActor = 6 };
    unsigned short fillType;
    struct CreatedData {
        TESBoundObject *object;
        unsigned level;
    };
    union FillData {
        struct {
            uintptr_t alias;
            BGSLocationRefType *type;
        } fromAlias;
        CreatedData created;
        TESNPC *actor;
        TESQuest *quest;
        uintptr_t raw[3];
    } fill;
    TESCondition *conditions;
    CreatedData *created() { return fillType == Created ? &fill.created : 0; }
};
void BGSRefAlias::InitItem(TESQuest *quest) {
    if (conditions)
        FUN_14072aae0(conditions, quest);
    unsigned id = 0;
    if (fillType == FromAlias && fill.fromAlias.type)
        resolve(fill.fromAlias.type, quest, id);
    if (fillType == Created && fill.created.object)
        resolve(fill.created.object, quest, id);
    if (fillType == Created && fill.created.object &&
        (!fill.created.object->isBoundObject() ||
         (fillType == Created ? fill.created.object : 0)->formType == TESForm::Enchantment))
        created()->object = 0;
    if (fillType == Created) {
        CreatedData &creation = *created();
        if (creation.level != ~0u && static_cast<int>(creation.level) < 0 && creation.object &&
            !FUN_14014f1f0(creation.object->formType))
            created()->object = 0;
    }
    if (fillType == UniqueActor && fill.actor)
        resolve(fill.actor, quest, id);
    if (fillType == UniqueActor && fill.actor && !fill.actor->isUnique())
        fill.actor = 0;
    if (QExternalQuest()) {
        TESQuest **external = fillType == External ? &fill.quest : 0;
        resolve(*external, quest, id);
    }
    BGSMessage *message = DAT_143714288.get(this);
    resolve(message, quest, id);
    AliasMap<BGSMessage *> &messages = DAT_143714288;
    typedef AliasMap<BGSMessage *>::Entry Entry;
    if (message) {
        const unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(this) >> 3);

        for (;;) {
            if (messages.entries) {
                const unsigned mask = messages.capacity - 1;
                Entry *entry = messages.bucketFromHash(hash, messages.bucketMask());
                if (!entry->next) {
                    entry->assign(this, message, messages.sentinel);
                    --messages.freeCount;
                    break;
                }
                if (messages.updateExisting(entry, this, message))
                    break;
                Entry *slot = 0;
                if (!messages.freeCount) {
                    goto growMessageMap;
                }
                do {
                    --messages.freeIndex;
                    messages.freeIndex &= mask;
                    if (!messages.entries[messages.freeIndex].next)
                        slot = messages.entries + messages.freeIndex;
                } while (!slot);
                --messages.freeCount;
                Entry *home = messages.bucket(entry->key);
                if (entry == home) {
                    slot->assign(this, message, entry->next);
                    entry->next = slot;
                } else {
                    while (home->next != entry)
                        home = home->next;
                    memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
                    home->next = slot;
                    entry->next = messages.sentinel;
                    entry->key = this;
                    entry->value = message;
                }

                break;
            }
        growMessageMap:
            FUN_140585f90(&messages);
        }
    } else if (messages.entries) {

        Entry *entry = messages.bucket(this);
        if (entry->next) {
            Entry *previous = 0;
            do {
                if (entry->key == this) {
                    Entry *next = entry->next;
                    if (next == messages.sentinel) {
                        if (previous)
                            previous->next = messages.sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++messages.freeCount;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != messages.sentinel);
        }
    }
    AliasComponent *first = DAT_143714258.get(this);
    AliasComponent *second = DAT_143714198.get(this);
    AliasComponent *third = DAT_1437142b8.get(this);
    AliasArray<KeywordEntry> *keywords = DAT_1437142e8.get(this);
    AliasArray<SpellItem *> *spells = DAT_1437141c8.get(this);
    AliasArray<TESFaction *> *factions = DAT_1437141f8.get(this);
    AliasArray<TESPackage *> *packages = DAT_143714228.get(this);
    if (first)
        first->link(quest);
    if (second)
        second->link(quest);
    if (third) {
        third->link(quest);
        FUN_140146090(third, quest);
    }
    if (keywords) {
        unsigned count = keywords->size;
        for (unsigned index = 0; index < count; ++index) {
            id = 0;
            KeywordEntry &entry = keywords->at(index);
            id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(entry.keyword));
            if (id && quest) {
                FUN_1401549f0(id, FUN_140153690(quest, -1));
                entry.keyword = dynamic_cast<BGSKeyword *>(FUN_140152c90(id));
                if (!entry.keyword) {
                    if (keywords->size == 1) {
                        if (keywords->data)
                            keywords->size = 0;
                    } else {
                        keywords->MoveItems(keywords->data, index, index + 1, keywords->size - index - 1,
                                            sizeof(KeywordEntry));
                        --keywords->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (spells) {
        unsigned count = spells->size;
        for (unsigned index = 0; index < count; ++index) {
            SpellItem *item = spells->at(index);
            if (item) {
                resolve(item, quest, id);
                if (item)
                    spells->at(index) = item;
                else {
                    if (spells->size == 1) {
                        if (spells->data)
                            spells->size = 0;
                    } else {
                        spells->MoveItems(spells->data, index, index + 1, spells->size - index - 1,
                                          sizeof(SpellItem *));
                        --spells->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (factions) {
        unsigned count = factions->size;
        for (unsigned index = 0; index < count; ++index) {
            TESFaction *item = factions->at(index);
            if (item) {
                resolve(item, quest, id);
                if (item)
                    factions->at(index) = item;
                else {
                    if (factions->size == 1) {
                        if (factions->data)
                            factions->size = 0;
                    } else {
                        factions->MoveItems(factions->data, index, index + 1, factions->size - index - 1,
                                            sizeof(TESFaction *));
                        --factions->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (packages) {
        unsigned count = packages->size;
        for (unsigned index = 0; index < count; ++index) {
            unsigned packageID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(packages->at(index)));
            if (!packageID)
                continue;
            FUN_1401549f0(packageID, FUN_140153690(quest, -1));
            TESForm *form = FUN_140152c90(packageID);
            TESPackage *package =
                form && form->formType == TESForm::Package ? static_cast<TESPackage *>(form) : 0;
            bool valid = true;
            if (package && package->ownerQuest && package->ownerQuest != quest) {
                if (package->isInitialized())
                    valid = false;
                else if (package->resolvedOwnerID() != quest->formID)
                    valid = false;
            }
            valid = package && valid;
            if (valid)
                packages->at(index) = package;
            else {
                if (packages->size == 1) {
                    if (packages->data)
                        packages->size = 0;
                } else {
                    packages->MoveItems(packages->data, index, index + 1, packages->size - index - 1,
                                        sizeof(TESPackage *));
                    --packages->size;
                }
                --index;
                --count;
            }
        }
    }
    TESLevItem *item = DAT_143714350.get(this);
    if (item) {
        resolve(item, quest, id);
        FUN_14057e260(this, item);
    }
    BGSVoiceType *voice = DAT_143714380.get(this);
    if (voice) {
        resolve(voice, quest, id);
        FUN_14057e4a0(this, voice);
    }
}
}   // namespace f4m_14057d2f0
