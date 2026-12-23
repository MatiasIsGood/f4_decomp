// src/f4staging/f4blk_140c40000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c492b0
namespace f4m_140c492b0 {
// src: PC_PDB_2019 0x140c492b0
class TESObjectREFR;
class PipboyArray;

class ActorValueInfo
{
public:
    const char* GetActorValueName() const;
};

class BGSDefaultObject
{
public:
    char pad[0x20];
    ActorValueInfo* pObject; // 0x20 (the default object's form)
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    void* pData;
};

class PipboyWorkshopData
{
private:
    void PopulateEntry(const TESObjectREFR& arWorkshop, const BGSDefaultObject& arObject, unsigned int (*const& apFunc)(const TESObjectREFR&), PipboyArray& arData);
    static void PopulateEntry(const TESObjectREFR& arWorkshop, const BSFixedStringCS& arName, unsigned int auiValue, int aiExtra, PipboyArray& arData);
};

void PipboyWorkshopData::PopulateEntry(const TESObjectREFR& arWorkshop, const BGSDefaultObject& arObject, unsigned int (*const& apFunc)(const TESObjectREFR&), PipboyArray& arData)
{
    ActorValueInfo* pInfo = arObject.pObject;
    if (pInfo)
    {
        BSFixedStringCS name(pInfo->GetActorValueName());
        PopulateEntry(arWorkshop, name, apFunc(arWorkshop), 0, arData);
    }
}
}   // namespace f4m_140c492b0

// @f4 0x140c49320
namespace f4m_140c49320 {
struct NameSource;
struct NameTarget;

const char* FUN_14069f620(NameSource* source);

// A counted name string.
struct NameString {
    explicit NameString(const char* text) { FUN_141b42740(this, text); }
    ~NameString() { FUN_141b427e0(this); }

    static void FUN_141b42740(NameString* string, const char* text);
    static void FUN_141b427e0(NameString* string);

    const char* data;
};

void FUN_140c49390(NameTarget* target, const NameString& name, uint32_t value, void* unused, void* extra);

typedef uint32_t (*ValueGetter)(NameTarget* target);

// Applies the source's name with the getter's value to target.
void FUN_140c49320(void* unused, NameTarget* target, NameSource* source, ValueGetter* getter, void* extra) {
    NameString name(FUN_14069f620(source));
    FUN_140c49390(target, name, (*getter)(target), 0, extra);
}
}   // namespace f4m_140c49320

// @f4 0x140c49390
namespace f4m_140c49390 {
class BSFixedString;
class BSFixedStringCS {
    const char* data;
};
class BGSKeyword;

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual unsigned char HasKeyword(const BGSKeyword* keyword, const void* context) const;
};

class TESObjectREFR {
    unsigned char referenceBase[0x50];
public:
    BGSKeywordForm keywords;
};

extern const BGSKeyword* DAT_1459dd7f0;
extern const BSFixedString DAT_145a69da0;
extern const BSFixedString DAT_145a69da8;
extern const BSFixedString DAT_145a69db0;
extern const BSFixedString DAT_145a69db8;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class PipboyValue {
public:
    explicit PipboyValue(uint64_t parent);
    virtual ~PipboyValue();

private:
    unsigned int id;
    bool dirtyToGame;
    bool dirtyToPipboy;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(const T& value, PipboyValue* parent) : PipboyValue(reinterpret_cast<uint64_t>(parent)), value(value) {}
    virtual ~PipboyPrimitiveValue();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory);

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& name, const T& value) {
        auto* member = new PipboyPrimitiveValue<T>(value, this);
        AddMember(name, member);
        return *member;
    }

private:
    void AddMember(const BSFixedString& name, PipboyValue* value);
};

template <>
PipboyPrimitiveValue<BSFixedStringCS>& PipboyObject::CreateMember(const BSFixedString& name, const BSFixedStringCS& value);

class PipboyArray : public PipboyValue {
public:
    template <class T> T& CreateElement();
};

class PipboyWorkshopData {
private:
    static void PopulateEntry(const TESObjectREFR& workshop, const BSFixedStringCS& name,
                              unsigned int id, int rating, PipboyArray& entries);
};

// src: PC_PDB_2019 0x140c49390
void PipboyWorkshopData::PopulateEntry(const TESObjectREFR& workshop, const BSFixedStringCS& name,
                                      unsigned int id, int rating, PipboyArray& entries) {
    auto& entry = entries.CreateElement<PipboyObject>();
    entry.CreateMember(DAT_145a69da0, name);
    entry.CreateMember(DAT_145a69da8, id);
    entry.CreateMember(DAT_145a69db0, rating);
    entry.CreateMember(DAT_145a69db8, workshop.keywords.HasKeyword(DAT_1459dd7f0, nullptr) != 0);
}
}   // namespace f4m_140c49390

// @f4 0x140c49550
namespace f4m_140c49550 {
class TESObjectREFR;

class ActorValueInfo {
public:
    const char* GetActorValueName() const;
};

class BSFixedStringCS {
public:
    explicit BSFixedStringCS(const char* text);
    ~BSFixedStringCS();

    uintptr_t InternedKey() const { return reinterpret_cast<uintptr_t>(entry); }

private:
    const char* entry;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits> struct BSTScatterTableTraits;

template <class Traits> class BSTScatterTableKernel;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumBits>> {
public:
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, uint32_t hash, const K& key, const V& value, PreviousValueFunctor& previous);

protected:

    char tableState[0x20];
    Entry* entries;
    uint32_t allocationState;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();

    static uint32_t Hash(const BSFixedStringCS& key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key.InternedKey(), 0);
        return hash;
    }

public:
    template <class K, class V>
    void SetAt(const K& key, const V& value)
    {
        const uint32_t hash = Hash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        if (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous)) {
            do {
                Rehash();
            } while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous));
        }
    }
};

template <class V>
struct WorkshopFunctionTable {
    typedef BSFixedStringCS Key;
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableEntry<Key, V, Storage> Entry;
    typedef BSTScatterTableTraits<Key, V, Storage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<Entry>, 8> Traits;
    typedef BSTScatterTableBase<Traits> Type;
};

class PipboyWorkshopData {
    typedef int (*RatingFunction)(const TESObjectREFR&);
    typedef unsigned (*GetFunction)(const TESObjectREFR&);

    void SetRatingAndGetFunctions(const ActorValueInfo& actorValue, const RatingFunction& rating, const GetFunction& get);

    char workshopData[0xE8];
    WorkshopFunctionTable<RatingFunction>::Type ratingFunctions;
    WorkshopFunctionTable<GetFunction>::Type getFunctions;
};

// src: PC_PDB_2019 0x140c49550
void PipboyWorkshopData::SetRatingAndGetFunctions(const ActorValueInfo& actorValue, const RatingFunction& rating, const GetFunction& get)
{
    const BSFixedStringCS name(actorValue.GetActorValueName());
    ratingFunctions.SetAt(name, rating);
    getFunctions.SetAt(name, get);
}
}   // namespace f4m_140c49550
