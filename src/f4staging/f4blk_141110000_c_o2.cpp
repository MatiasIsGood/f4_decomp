// src/f4staging/f4blk_141110000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14111c190
namespace f4m_14111c190 {
class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;
};

class CombatNavmeshSearchNode {
public:
    const NiPoint3& GetPosition() const { return location.point; }

private:
    BSFastNavmeshTriLocation location;
    float cost;
    unsigned short index;
    unsigned char edge;
    unsigned char flags;
};

template <class Node, class Edge> class AStarNode {
public:
    uint64_t GetKey() const { return key; }

private:
    float cost;
    float heuristic;
    Node node;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
    AStarNode** previous;
    AStarNode* next;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

class CombatNavmeshSearch {
public:
    const CombatAStarNode* GetFallbackNode() const { return fallbackNode; }

private:
    unsigned char searchState[0x118];
    const CombatAStarNode* fallbackNode;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;

    BSTTuple& operator=(const BSTTuple& other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }
};

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value> class BSTHashMap {
    typedef BSTScatterTableEntry<Key, Value> Entry;

public:
    bool Get(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = Find(key, hash);
        const bool found = entry != nullptr;
        if (found && &entry->value != &value)
            value = entry->value;
        return found;
    }

private:
    const Entry* Find(const Key& key, unsigned int hash) const
    {
        const Entry* found = nullptr;
        const Entry* table = entries;
        if (table) {
            const Entry* entry = &table[hash & (size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    unsigned int tableFlags;
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    unsigned int allocatorState;
    Entry* entries;
};

class CombatPathingRequest;
class CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(const CombatNavmeshSearchNode& source, const CombatNavmeshSearchNode& destination,
                        const BSFastNavmeshEdgeHandle& edge, float distance) const;

protected:
    CombatNavmeshSearch* search;
    CombatPathingRequest* request;
    uint8_t traversalFlags[8];
};

class CombatFlankingSearchData;
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(const CombatNavmeshSearchNode& source, const CombatNavmeshSearchNode& destination,
                        const BSFastNavmeshEdgeHandle& edge, float distance);

private:
    CombatFlankingSearchData* flankingData;
    unsigned char flankingState[0x10];
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>> visitedLocations;
};

extern "C" const float DAT_14371f4a8;
extern "C" const float DAT_14371f4c0;
extern "C" const float DAT_14371f4d8;
extern "C" const float DAT_142c48d60;

struct FlankGridKey {
    unsigned int tier : 4;
    unsigned int y : 14;
    unsigned int x : 14;

    unsigned int GetWord() const
    {
        unsigned int word;
        static_assert(sizeof(word) == sizeof(FlankGridKey), "flank grid key is one word");
        memcpy(&word, this, sizeof(word));
        return word;
    }
};

// src: PC_PDB_2019 0x14111c190
float CombatPathingSearchPolicyFlank::CalculateCost(const CombatNavmeshSearchNode& source,
                                                   const CombatNavmeshSearchNode& destination,
                                                   const BSFastNavmeshEdgeHandle& edge, float distance)
{
    float cost = CombatPathingSearchPolicyStandard::CalculateCost(source, destination, edge, distance);
    const unsigned int tier = static_cast<unsigned int>(search->GetFallbackNode()->GetKey()) & 0xf;
    const unsigned int scaledTier = tier / 2;
    if (scaledTier != 0)
        cost *= ((scaledTier + 1) / 2) * DAT_14371f4a8;

    const float inverseGridSize = DAT_142c48d60 / DAT_14371f4d8;
    const NiPoint3& position = destination.GetPosition();
    const unsigned int x = static_cast<int>(inverseGridSize * position.x);
    const unsigned int y = static_cast<int>(inverseGridSize * position.y);
    const FlankGridKey gridKey = {tier, y, x};
    const unsigned int key = gridKey.GetWord();
    BSTTuple<unsigned char, bool> visits;
    if (visitedLocations.Get(key, visits) && visits.first != 0)
        cost *= ((visits.first + 1) / 2) * DAT_14371f4c0;
    return cost;
}
}   // namespace f4m_14111c190

// @f4 0x14111c770
namespace f4m_14111c770 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void FUN_1411ece80();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_14111c770(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411ece80();
	FUN_14108bbf0(auiArg1, apThis->u20);
	FUN_14108bbf0(auiArg1, apThis->u18);
}
}   // namespace f4m_14111c770

// @f4 0x14111c7b0
namespace f4m_14111c7b0 {
class RefObject {
public:
    virtual void Unknown();
    virtual void Destroy();
    void DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }

    long refCount;
};

struct RefPointer {
    RefObject* object;
    RefPointer& operator=(RefObject* value)
    {
        RefObject* previous = object;
        if (previous != value) {
            if (value) {
                _InterlockedIncrement(&value->refCount);
            }
            object = value;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }
};

struct ObjectHolder {
    void* vtable;
    uint64_t field08;
    uint64_t field10;
    RefPointer first;
    RefPointer second;
    void FUN_14111c7b0(void* source);
};

void FUN_1411ecfc0(ObjectHolder* holder, void* source);
RefObject* FUN_14108b190(void* source);

void ObjectHolder::FUN_14111c7b0(void* source)
{
    FUN_1411ecfc0(this, source);
    second = FUN_14108b190(source);
    first = FUN_14108b190(source);
}
}   // namespace f4m_14111c7b0

// @f4 0x14111c840
namespace f4m_14111c840 {
// src: PC_PDB_2019 0x14111c840 (declaration types; members are read and written at byte offsets)

void FUN_140857030(uint8_t*, uint8_t*);

void FUN_14111c840(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    *(uint64_t*)(self) = *(uint64_t*)(a1);
    *(uint64_t*)(self + 0x8) = *(uint64_t*)(a1 + 0x8);
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(a1 + 0x10);
    t0 = *(uint64_t*)(self + 0x20);
    t1 = *(uint64_t*)(a1 + 0x20);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x20) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x18);
    t4 = *(uint64_t*)(a1 + 0x18);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x18) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    FUN_140857030((a1 + 0x28), (self + 0x28));
}
}   // namespace f4m_14111c840

// @f4 0x14111c990
namespace f4m_14111c990 {
// FUN_14111c990: writes a record into a save buffer: the three floats at +0x8, the three at +0x14 and the float at
// +0x20. Each value is copied first, the buffer grows (FUN_140d0a110) when the write would pass its capacity, then the
// value is stored at the write position, which moves past it. The record, the buffer and the vector are private
// stand-ins in own words.

// A point of three floats that copies its components one by one, as the engine's 3-float point does in the New Vegas
// decompilation (member-wise copy constructor) and the Skyrim SE decompilation (member-wise assignment).
struct Vector3
{
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
    Vector3& operator=(const Vector3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class SaveBuffer
{
public:
    void FUN_140d0a110(uint32_t size);   // grows the data to hold at least size bytes

    template <class T>
    void Write(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            FUN_140d0a110(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

    uint8_t unknown000[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

class Record
{
public:
    void FUN_14111c990(SaveBuffer* buffer) const;

    uint8_t unknown000[0x8];
    Vector3 unknown008;
    Vector3 unknown014;
    float unknown020;
};

void Record::FUN_14111c990(SaveBuffer* buffer) const
{
    buffer->Write(unknown008);
    buffer->Write(unknown014);
    buffer->Write(unknown020);
}
}   // namespace f4m_14111c990

// @f4 0x14111ca80
namespace f4m_14111ca80 {
struct RecordWriter;
struct Point3
{
    float x;
    float y;
    float z;
};

void FUN_140d06e20(RecordWriter* writer, const void* value, uint32_t bytes, uint32_t elementSize);

struct SegmentRecord
{
    void* dispatch;
    Point3 start;
    Point3 end;
    float radius;

    void FUN_14111ca80(RecordWriter* writer) const;
};

void SegmentRecord::FUN_14111ca80(RecordWriter* writer) const
{
    FUN_140d06e20(writer, &start, sizeof(start), sizeof(start.x));
    FUN_140d06e20(writer, &end, sizeof(end), sizeof(end.x));
    FUN_140d06e20(writer, &radius, sizeof(radius), sizeof(radius));
}
}   // namespace f4m_14111ca80

// @f4 0x14111cb10
namespace f4m_14111cb10 {
extern "C" void* FUN_14108b190(void* self);

struct RefCounted_14111cb10 {
    void* vtable;
    long refCount;
};

struct Object_14111cb10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RefCounted_14111cb10* unk28;
};

extern "C" void FUN_14111cb10(Object_14111cb10* self, void* arg)
{
    RefCounted_14111cb10* newPtr = static_cast<RefCounted_14111cb10*>(FUN_14108b190(arg));
    RefCounted_14111cb10* oldPtr = self->unk28;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->unk28 = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(oldPtr);
                typedef void (*ReleaseFunc)(RefCounted_14111cb10*);
                ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtbl[1]);
                release(oldPtr);
            }
        }
    }
}
}   // namespace f4m_14111cb10
