// src/f4staging/f4blk_140b80000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140b89530
namespace f4m_140b89530 {
// Fills a Scaleform object for one shown Pipboy map marker (name, type, state
// flags, workshop numbers), fixes up marker indices and appends it to an array.

struct GFxValue;
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

struct MemberValue
{
    void*    vtable;
    uint64_t unk08[2];
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        FUN_141b10830(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};


void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
const char* FUN_141b42900(const FixedText* text);
uint32_t FUN_141b42a90(const FixedText* text);

extern FixedText DAT_145a69e00;
extern FixedText DAT_145a69e08;
extern FixedText DAT_145a69e10;
extern FixedText DAT_145a69e18;

struct TextBase_FUN_141b427e0 : FixedText
{
    ~TextBase_FUN_141b427e0();
};

struct TextCopy_FUN_141b42770 : TextBase_FUN_141b427e0
{
    TextCopy_FUN_141b42770(const TextCopy_FUN_141b42770& source);
};

struct TextRef_FUN_141b427c0 : TextBase_FUN_141b427e0
{
    TextRef_FUN_141b427c0(const FixedText& source);
    const char* c_str() const { return FUN_141b42900(this); }
};
void FUN_1420ff480(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void FUN_1420ff050(void* movie, GFxValue* out);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
ObjectWithValue28* FUN_140b85640(PipboyObject* object, FixedText* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    GFxValue(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
};


uint32_t FUN_1420a1e60(void* objInterface, void* data);

inline uint32_t ArraySize(GFxValue* list)
{
    return FUN_1420a1e60(list->pObjectInterface, list->value.pData);
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct IndexPair
{
    uint32_t first;
    uint32_t second;
};

struct IndexPairArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        IndexPair* ptr;
        iterator(IndexPair* p) : ptr(p) {}
        IndexPair* operator->() const { return ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<IndexPair*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<IndexPair*>(data) + size); }
};

struct MarkerContext
{
    void**          movie;       // 00
    GFxValue*       entry;       // 08
    IndexPairArray* pairs;       // 10
    GFxValue*       list;        // 18
};

PrimitiveValue<TextCopy_FUN_141b42770>* FUN_140b85760(PipboyObject* object, FixedText* name);
PrimitiveValue<uint32_t>* FUN_140b8ad80(PipboyObject* object, FixedText* name);
PrimitiveValue<bool>* FUN_1409fc310(PipboyObject* object, FixedText* name);
PrimitiveValue<float>* FUN_1409fc280(PipboyObject* object, FixedText* name);
void FUN_140b87550(GFxValue* target, PipboyObject* object, const char* name, uint32_t type);

extern FixedText DAT_145a696f8;
extern FixedText DAT_145a696c8;
extern FixedText DAT_145a696d0;
extern FixedText DAT_145a69710;
extern FixedText DAT_145a69730;
extern FixedText DAT_145a69738;
extern FixedText DAT_145a69740;
extern FixedText DAT_145a69748;
extern FixedText DAT_145a69700;

int FUN_140b89530(MarkerContext* ctx, void* key, PipboyObject* object)
{
    if (FindMember<bool>(object, DAT_145a696f8)->value) {
        FUN_1420ff480(*ctx->movie, ctx->entry, 0, 0, 0);
        {
            TextCopy_FUN_141b42770 name = FUN_140b85760(object, &DAT_145a696c8)->GetValue();
            uint32_t type = FUN_140b8ad80(object, &DAT_145a696d0)->value;
            FUN_140b87550(ctx->entry, object, TextRef_FUN_141b427c0(name).c_str(), type);
        }
        ctx->entry->SetMember("undiscovered", !FUN_1409fc310(object, &DAT_145a69710)->GetValue());
        PrimitiveValue<bool>* cleared = FUN_1409fc310(object, &DAT_145a69730);
        if (cleared)
            ctx->entry->SetMember("dungeonCleared", cleared->value);
        PrimitiveValue<bool>* owned = FUN_1409fc310(object, &DAT_145a69738);
        if (owned)
            ctx->entry->SetMember("workshopOwned", owned->value);
        PrimitiveValue<uint32_t>* population = FUN_140b8ad80(object, &DAT_145a69740);
        if (population)
            ctx->entry->SetMember("workshopPopulation", population->value);
        PrimitiveValue<float>* happy = FUN_1409fc280(object, &DAT_145a69748);
        if (happy)
            ctx->entry->SetMember("workshopHappyPct", (double)happy->value);
        if (FUN_140b8ad80(object, &DAT_145a69700)) {
            uint32_t id = FUN_140b8ad80(object, &DAT_145a69700)->value;
            if (id != 0xffffffff) {
                IndexPairArray& pairs = *ctx->pairs;
                for (IndexPairArray::iterator it = pairs.begin(), end = pairs.end(); it != end; ++it) {
                    if (it->first == id)
                        it->first = ArraySize(ctx->list);
                    if (it->second == id)
                        it->second = ArraySize(ctx->list);
                }
            }
        }
        ctx->list->PushBack(*ctx->entry);
    }
    return 1;
}
}   // namespace f4m_140b89530

// @f4 0x140b89950
namespace f4m_140b89950 {
// src: RTTI and the handle reference count's low ten bits
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: RTTI and the reference's handle-counted base
class BGSLocation;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSLocation* GetCurrentLocation() const;  // src: PC_PDB_2019 0x14040eff0
};

// src: the handle resolver's output
struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : pointer(nullptr) {}

    TESObjectREFR* pointer;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

// src: the location's map marker handle
struct ObjectRefHandle {
    uint32_t value;

    bool GetSmartPointer(SmartPtr_14000ac90& result) const
    {
        return ResolveHandle_14000ac90(&value, result);
    }
};

static inline TESObjectREFR* ResolveMarkerReference(ObjectRefHandle handle)
{
    SmartPtr_14000ac90 resolved;
    handle.GetSmartPointer(resolved);
    return resolved.pointer;
}

class BGSLocation : public TESForm {
public:
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    ObjectRefHandle worldLocationMarker;
};

// src: ownership of one resolved marker reference
class MarkerReference {
public:
    explicit MarkerReference(TESObjectREFR* reference) : pointer(reference) {}
    ~MarkerReference()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    TESObjectREFR* const pointer;
};

TESForm* FUN_140152c90(uint32_t formID);

namespace BSCRC32 {
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed) throw();  // Q14: The hash call has no unwind path.
}

namespace Scaleform { namespace GFx {
    // src: the array-size call and its object data
    class Value {
    public:
        class ObjectInterface {
        public:
            unsigned int GetArraySize(void* data) const throw();  // Q14: The size query has no unwind path.
        };

        unsigned int GetArraySize() const throw() { return objectInterface->GetArraySize(objectData); }

        ObjectInterface* objectInterface;
        uint32_t type;
        void* objectData;
    };
}}

// src: RTTI and PipboyValue's parent and identifier operations
class PipboyValue {
public:
    virtual ~PipboyValue();
    PipboyValue* parent;
    uint32_t id;
    uint32_t unknown14;
};

// src: PipboyObject::GetPrimitiveMember and its typed payload
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

extern const BSFixedString DAT_145a69708;
extern const BSFixedString DAT_145a696f8;

// src: the marker's property table and chained buckets
class PipboyObject : public PipboyValue {
public:
    struct Entry {
        BSFixedString name;
        PipboyValue* property;
        const Entry* next;
    };

    const Entry* FindEntry(uint32_t crc, const BSFixedString& name) const throw()
    {
        if (!entries)
            return nullptr;
        const Entry* entry = &entries[crc & (capacity - 1)];
        const Entry* match = nullptr;
        if (entry && entry->next) {
            do {
                if (entry->name.pData == name.pData) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return match;
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const throw()
    {
        const PipboyValue* property = nullptr;
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(name.pData), 0);
        if (const Entry* entry = FindEntry(crc, name))
            property = entry->property;
        return static_cast<const PipboyPrimitiveValue<T>*>(property);
    }

    uint64_t unknown18;
    uint32_t unknown20;
    uint32_t capacity;
    uint64_t unknown28;
    const Entry* sentinel;
    uint64_t unknown38;
    const Entry* entries;
};

// src: the captured map references and marker indices
struct MarkerReferences {
    struct Entry {
        TESObjectREFR* reference;
        uint64_t unknown08;
        uint64_t unknown10;
    };
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    Entry* entries;
};

struct MarkerIndices {
    uint32_t first;
    uint32_t second;
};

namespace BSContainer {
    // src: Pip-Boy array visitor symbols and the continuation convention
    enum ForEachResult { kStop, kContinue };
}

struct lambda_f1f1bb7acb73fefcb8df7877b23d295a {
    BSContainer::ForEachResult operator()(uint32_t, const PipboyObject* apTravelLocationMarker) const;

    const MarkerReferences& references;
    const uint32_t& referenceIndex;
    MarkerIndices*& markerIndices;
    const uint32_t& locationIndex;
    const Scaleform::GFx::Value& markerArray;
    uint32_t& markerIndex;
};

// src: PC_PDB_2019 0x140b89950
BSContainer::ForEachResult lambda_f1f1bb7acb73fefcb8df7877b23d295a::operator()(uint32_t, const PipboyObject* apTravelLocationMarker) const
{
    const auto* formProperty = apTravelLocationMarker->GetPrimitiveMember<uint32_t>(DAT_145a69708);
    TESForm* markerForm = FUN_140152c90(formProperty->value);
    BGSLocation* location = references.entries[referenceIndex].reference->GetCurrentLocation();
    const MarkerReference spmarkerRef(ResolveMarkerReference(location->worldLocationMarker));
    if (spmarkerRef.pointer == markerForm) {
        const MarkerIndices& indices = markerIndices[locationIndex];
        uint32_t arraySize = markerArray.GetArraySize();
        if (indices.first >= arraySize)
            markerIndices[locationIndex].first = markerIndex;
        else
            markerIndices[locationIndex].second = markerIndex;
    }

    const auto* countProperty = apTravelLocationMarker->GetPrimitiveMember<bool>(DAT_145a696f8);
    if (countProperty->value)
        ++markerIndex;

    const MarkerIndices& firstIndices = markerIndices[locationIndex];
    const uint32_t firstSize = markerArray.GetArraySize();
    if (firstIndices.first < firstSize) {
        const MarkerIndices& secondIndices = markerIndices[locationIndex];
        const uint32_t secondSize = markerArray.GetArraySize();
        if (secondIndices.second < secondSize)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b89950

// @f4 0x140b89b70
namespace f4m_140b89b70 {
// src: PC_PDB_2019 0x140b89b70

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    void* pData;
};

class BGSLocalizedString : public BSFixedStringCS
{
public:
    BGSLocalizedString(const BSFixedStringCS& arString) : BSFixedStringCS(arString) {}
    const char* QString() const;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool PushBack(void* apData, const Value& arValue);
            };

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(pData, arValue);
            }

            ObjectInterface* pObjectInterface;
            unsigned int uiType;
            void* pData;
        };

        class Movie;
    }
}

void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName,
    const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

class PipboyValue
{
public:
    virtual ~PipboyValue();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad08[0x10];
    T Value;   // +0x18
    T GetValue() const { return Value; }
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<const PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad08[0x18 - 0x08];
    PipboyMemberMap Members;   // +0x18
};

template <>
const PipboyPrimitiveValue<BGSLocalizedString>* PipboyObject::GetPrimitiveMember<BGSLocalizedString>(const BSFixedString& arName) const;

enum MARKER_TYPE { MT_DOOR = 0x51 };

class PipboyMapMenu
{
public:
    static void UpdateMarker(Scaleform::GFx::Value& arMarker, const PipboyObject& arObject, const char* apName, MARKER_TYPE aeType);
};

extern "C" BSFixedString DAT_145a696f8;   // visibility member name
extern "C" BSFixedString DAT_145a696c8;   // name member name

struct DoorMarkerClosure
{
    Scaleform::GFx::Movie*& rpMovie;
    Scaleform::GFx::Value& rMarker;
    Scaleform::GFx::Value& rMarkerArray;
};

int FUN_140b89b70(const DoorMarkerClosure& arClosure, const PipboyObject* apDoorMarker)
{
    if (apDoorMarker->GetPrimitiveMember<bool>(DAT_145a696f8)->Value) {
        FUN_1420ff480(arClosure.rpMovie, &arClosure.rMarker, 0, 0, 0);
        {
            BSFixedStringCS kName(apDoorMarker->GetPrimitiveMember<BGSLocalizedString>(DAT_145a696c8)->Value);
            PipboyMapMenu::UpdateMarker(arClosure.rMarker, *apDoorMarker, BGSLocalizedString(kName).QString(), MT_DOOR);
        }
        arClosure.rMarkerArray.PushBack(arClosure.rMarker);
    }
    return 1;
}
}   // namespace f4m_140b89b70
