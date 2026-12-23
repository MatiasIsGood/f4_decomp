// src/f4staging/f4blk_1405c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"

// @f4 0x1405c7000
namespace f4m_1405c7000 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_33965105ef21ca454555009f7c8a115d_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1405c7000(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_33965105ef21ca454555009f7c8a115d_: the work done on each entry (its type has no name in C++).
struct Work33965105 {
    // _lambda_33965105ef21ca454555009f7c8a115d_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_1405c20b0(uint32_t key, float value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return FUN_1405c20b0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::FUN_1405c7000<Work33965105>(Work33965105& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1405c7000

// @f4 0x1405c70a0
namespace f4m_1405c70a0 {
namespace BGSCharacterMorph
{

struct Transform
{
    Transform(const Transform& other)
    {
        Position.x = other.Position.x;
        Position.y = other.Position.y;
        Position.z = other.Position.z;
        Rotation.x = other.Rotation.x;
        Rotation.y = other.Rotation.y;
        Rotation.z = other.Rotation.z;
        Scale.x = other.Scale.x;
        Scale.y = other.Scale.y;
        Scale.z = other.Scale.z;
    }

    NiPoint3 Position;
    NiPoint3 Rotation;
    NiPoint3 Scale;
};

}

class BGSSaveGameBuffer
{
public:
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiUnused);

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4) {
            unsigned int uiValue = *reinterpret_cast<const unsigned int*>(apData);
            unsigned int uiNewPos = uiBufferPosition + 4;
            if (uiNewPos > uiSize)
                ExpandBuffer(uiNewPos);
            *reinterpret_cast<unsigned int*>(pBuffer + uiBufferPosition) = uiValue;
            uiBufferPosition = uiNewPos;
        } else {
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
        }
    }

    void* pVftable;
    uint8_t* pBuffer;
    unsigned int uiSize;
    unsigned int uiBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiNewSize);
};

struct MorphEntry
{
    unsigned int key;
    BGSCharacterMorph::Transform value;
    MorphEntry* pNext;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

struct MorphTable
{
    struct iterator
    {
        MorphEntry* pCur;
        MorphEntry* pEnd;
        iterator(MorphEntry* apEntries, unsigned int auiCapacity) : pCur(0), pEnd(0)
        {
            if (apEntries) {
                pCur = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCur;
            }
        }
        bool IsEmptySlot() const { return pCur < pEnd && !pCur->pNext; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& other) const
        {
            return pCur != other.pCur;
        }
    };
    iterator begin() const
    {
        return iterator(pTable, uiSize);
    }
    MorphEntry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
    uint32_t f00;
    uint32_t uiSize;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    MorphEntry* pTable;
};

// The closure of the save lambda: it captures the save buffer by reference.
struct SaveMorphFunctor
{
    BGSSaveGameBuffer** ppBuf;
    void operator()(unsigned int auiKey, BGSCharacterMorph::Transform aTransform) const
    {
        (*ppBuf)->SaveData(&auiKey, sizeof(auiKey), 1, 0);
        (*ppBuf)->SaveData(&aTransform, sizeof(aTransform), 1, 0);
    }
};

// src: PC_PDB_2019 0x1405c70a0
void FUN_1405c70a0(const MorphTable* apTable, const SaveMorphFunctor* apFunctor)
{
    MorphTable::iterator iter = apTable->begin();
    MorphEntry* end = apTable->end();
    while (iter.pCur != end) {
        (*apFunctor)(iter.pCur->key, iter.pCur->value);
        ++iter;
    }
}
}   // namespace f4m_1405c70a0

// @f4 0x1405c7220
namespace f4m_1405c7220 {
// FUN_1405c7220
// src: PC_PDB_2019 0x1405c7220


namespace BGSCharacterMorph {
    struct Preset;
    struct Group;
}

class TESRace {
public:
    BGSCharacterMorph::Preset* GetMorphPreset(uint32_t key) const;
    const BGSCharacterMorph::Group* GetOwnerMorphGroupForPreset(uint32_t key) const;
};

struct MorphRaceOwner {
    uint8_t pad00[0x1b8];
    TESRace* race;

    TESRace* GetRace() const {
        return race;
    }
};

struct MorphParam {
    MorphRaceOwner* owner;
    const BGSCharacterMorph::Group** groupRef;
    bool* out;
};

struct MorphIterEntry {
    uint32_t key;
    uint32_t pad04;
    MorphIterEntry* next;
};

struct MorphIter {
    MorphIterEntry* cur;
    MorphIterEntry* end;

    __forceinline MorphIter(MorphIterEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        ++cur;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
};

struct MorphIterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    MorphIterEntry* entries;

    void ForEachMorph(MorphParam* p);
};

void MorphIterTable::ForEachMorph(MorphParam* p) {
    MorphIter it(entries, capacity);
    MorphIterEntry* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;

    while (it.cur != endPtr && cont == 1) {
        uint32_t key = it.cur->key;
        if (p->owner->GetRace()->GetMorphPreset(key)) {
            if (p->owner->GetRace()->GetOwnerMorphGroupForPreset(key) == *p->groupRef) {
                *p->out = false;
            }
        }

        cont = (*p->out != false) ? 1 : 0;
        it.Advance();
    }
}
}   // namespace f4m_1405c7220

// @f4 0x1405c7310
namespace f4m_1405c7310 {
// BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    float value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// TESNPC::SaveGame lambda functor  // src: PDB 1.10.155
struct SaveGameFunctor
{
    void* apSaveGameBuffer;
};

// <lambda_5638f28cd1535fecfc4581d5c19b9dc0>::operator()  // src: PDB 1.10.155
int FUN_1405c1d10(void** saveGameBuffer, unsigned int key, float value);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void FUN_1405c7310(ScatterTable* table, SaveGameFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
    {
        end = &table->pTable[table->uiSize];
    }

    int result = 1;
    while (current != end)
    {
        if (result != 1)
            break;
        result = FUN_1405c1d10(&functor->apSaveGameBuffer, current->key, current->value);
        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace f4m_1405c7310

// @f4 0x1405c73b0
namespace f4m_1405c73b0 {
struct BSFixedString;   // src: PDB 1.10.155
struct TESRace;         // src: PDB 1.10.155

// BGSCharacterMorph::Transform  // src: PDB 1.10.155
struct Transform
{
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
};

// BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    Transform value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// TESNPC::CalcFacialBoneTransform lambda  // src: PDB 1.10.155
struct MorphFunctor
{
    TESRace** race;
    Transform* regionTransform;
    const BSFixedString* bone;
    float* intensity;
    unsigned int* regionCount;
    Transform* accumulatedTransform;
};

// TESRace::CalcFacialBoneTransform  // src: PDB 1.10.155
bool FUN_140604cd0(TESRace* race, Transform* regionTransform, const BSFixedString* bone,
                   unsigned int key, const Transform& weights, float intensity);

// BGSCharacterMorph::Transform::operator+=  // src: PDB 1.10.155
void FUN_1402a2ce0(Transform* accumulated, const Transform* region);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void FUN_1405c73b0(ScatterTable* table, const MorphFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
    {
        end = &table->pTable[table->uiSize];
    }

    while (current != end)
    {
        Transform weights;
        weights.positionX = current->value.positionX;
        weights.positionY = current->value.positionY;
        weights.positionZ = current->value.positionZ;
        weights.rotationX = current->value.rotationX;
        weights.rotationY = current->value.rotationY;
        weights.rotationZ = current->value.rotationZ;
        weights.scaleX = current->value.scaleX;
        weights.scaleY = current->value.scaleY;
        weights.scaleZ = current->value.scaleZ;

        if (FUN_140604cd0(*functor->race, functor->regionTransform, functor->bone,
                          current->key, weights, *functor->intensity))
        {
            ++*functor->regionCount;
            FUN_1402a2ce0(functor->accumulatedTransform, functor->regionTransform);
        }
        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace f4m_1405c73b0

// @f4 0x1405c7510
namespace f4m_1405c7510 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_7372973e9a441d4153c85177c9482501_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1405c7510(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_7372973e9a441d4153c85177c9482501_: the work done on each entry (its type has no name in C++).
struct Work7372973e {
    // _lambda_7372973e9a441d4153c85177c9482501_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_1405c1fa0(uint32_t key, float value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return FUN_1405c1fa0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::FUN_1405c7510<Work7372973e>(Work7372973e& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1405c7510

// @f4 0x1405c75b0
namespace f4m_1405c75b0 {
// BGSCharacterMorph::Transform  // src: PDB 1.10.155
struct Transform
{
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
};

// BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    Transform value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// BSStreamer::BGSFormStreamer::Streamer  // src: PDB 1.10.155
struct SaveStream
{
    __int64 pad00;
    __int64 pad08;
    unsigned char* pLoc;
};

// TESNPC::SaveSharedPlayerData lambda  // src: PDB 1.10.155
struct SaveFunctor
{
    SaveStream* arStreamer;
};

// BGSCharacterMorph::Transform::SaveTo  // src: PDB 1.10.155
extern "C" void FUN_1402a2df0(const Transform* transform, SaveStream* stream);


// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
// src: PC_PDB_2019 0x1405c75b0
void FUN_1405c75b0(ScatterTable* table, const SaveFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = &table->pTable[table->uiSize];

    while (current != end)
    {
        const unsigned int key = current->key;
        SaveStream* stream = functor->arStreamer;
        Transform transform;
        const Transform& src = current->value;
        transform.positionX = src.positionX;
        transform.positionY = src.positionY;
        transform.positionZ = src.positionZ;
        transform.rotationX = src.rotationX;
        transform.rotationY = src.rotationY;
        transform.rotationZ = src.rotationZ;
        transform.scaleX = src.scaleX;
        transform.scaleY = src.scaleY;
        transform.scaleZ = src.scaleZ;
        const unsigned char* const keyBytes = reinterpret_cast<const unsigned char*>(&key);
        *stream->pLoc++ = keyBytes[0];
        *stream->pLoc++ = keyBytes[1];
        *stream->pLoc++ = keyBytes[2];
        *stream->pLoc++ = keyBytes[3];
        FUN_1402a2df0(&transform, functor->arStreamer);

        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace f4m_1405c75b0

// @f4 0x1405c7700
namespace f4m_1405c7700 {
struct Entry_FUN_14071dca0 {
    uint8_t unk00[8];
};
bool FUN_14071dca0(Entry_FUN_14071dca0* entry, void* key);

struct Query_FUN_1405c7700 {
    Entry_FUN_14071dca0* result;  // +0x00
    void* key;                    // +0x08
};

struct EntryArray_FUN_1405c7700 {
    Entry_FUN_14071dca0** begin() { return size == 0 ? 0 : data; }
    Entry_FUN_14071dca0** end() { return size == 0 ? 0 : data + size; }

    Entry_FUN_14071dca0** data;  // +0x00
    uint64_t capacity;
    uint32_t size;               // +0x10
};

struct List_FUN_1405c7700 {
    uint8_t unk00[0x20];
    EntryArray_FUN_1405c7700 array;  // +0x20

    void FindMatch(Query_FUN_1405c7700* query);
};

void List_FUN_1405c7700::FindMatch(Query_FUN_1405c7700* query)
{
    Entry_FUN_14071dca0** it = array.begin();
    Entry_FUN_14071dca0** last = array.end();
    for (; it != last; ++it) {
        Entry_FUN_14071dca0* entry = *it;
        if (entry && FUN_14071dca0(entry, query->key)) {
            query->result = entry;
            break;
        }
    }
}
}   // namespace f4m_1405c7700

// @f4 0x1405c7780
namespace f4m_1405c7780 {
struct Source
{
    uint16_t* values;
    uint32_t count;
};

struct TargetData
{
    uint8_t unknown000[0x228];
    uint8_t unknown228;
};

struct Target
{
    TargetData* unknown000;
};

uint64_t FUN_140569070(uint32_t mode, uint16_t value);
void FUN_1405d24f0(void* destination, uint64_t value);

void FUN_1405c7780(Source* source, Target* target)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        uint64_t value = FUN_140569070(2, source->values[index]);
        FUN_1405d24f0(&target->unknown000->unknown228, value);
    }
}
}   // namespace f4m_1405c7780

// @f4 0x1405c77e0
namespace f4m_1405c77e0 {
struct Source
{
    uint16_t* values;
    uint32_t count;
};

struct TargetData
{
    uint8_t unknown000[0x228];
    uint8_t unknown228;
};

struct Target
{
    TargetData* unknown000;
};

uint64_t FUN_140569070(uint32_t mode, uint16_t value);
void FUN_1405ce410(void* destination, uint64_t value);

void FUN_1405c77e0(Source* source, Target* target)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        uint64_t value = FUN_140569070(2, source->values[index]);
        FUN_1405ce410(&target->unknown000->unknown228, value);
    }
}
}   // namespace f4m_1405c77e0

// @f4 0x1405c7840
namespace f4m_1405c7840 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1405c7880(void* owner, void* value);

void FUN_1405c7840(void* owner, void* value)
{
    void* saved = value;
    FUN_1405c7880(owner, &saved);
}
}   // namespace f4m_1405c7840

// @f4 0x1405c7860
namespace f4m_1405c7860 {
// Second argument points at an 8-byte value the callee reads.
void FUN_1405c7950(void* owner, void* value);

void FUN_1405c7860(void* owner, void* value)
{
    void* saved = value;
    FUN_1405c7950(owner, &saved);
}
}   // namespace f4m_1405c7860

// @f4 0x1405c7880
namespace f4m_1405c7880 {
void* FUN_14003ca20(uint32_t formId);

struct RecordTable_1405c7880 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_1405c7880 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_1405c7880 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_1405c7880* table;   
};

int FUN_1405c41d0(void* context, void* record, TableEntry_1405c7880* entry);

void FUN_1405c7880(void* object, void* contextPtr)
{
    TableOwner_1405c7880* owner = (TableOwner_1405c7880*)object;
    void** context = (void**)contextPtr;
    RecordTable_1405c7880* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_1405c7880* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1405c7880*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_1405c7880* entry = &entries[index];
        void* record = FUN_14003ca20(entry->formId);
        if (record != 0)
        {
            if (FUN_1405c41d0(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_1405c7880

// @f4 0x1405c7950
namespace f4m_1405c7950 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_1405c3f70(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_1405c7950(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_1405c3f70(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1405c7950

// @f4 0x1405c7f50
namespace f4m_1405c7f50 {
struct RecordTable_1405c7f50 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_1405c7f50 {
    uint64_t unk00;     
    uint64_t unk08;     
};

int FUN_1405c3ea0(void* context, TableEntry_1405c7f50* entry);

int FUN_1405c7f50(RecordTable_1405c7f50* table, void* context)
{
    uint32_t count = 0;
    TableEntry_1405c7f50* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_1405c7f50*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = FUN_1405c3ea0(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace f4m_1405c7f50
