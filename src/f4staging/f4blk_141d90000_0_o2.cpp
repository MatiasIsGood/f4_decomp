// src/f4staging/f4blk_141d90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141d90040
namespace f4m_141d90040 {
struct Holder;

// Reference-counted object stored in the holder; slot 40 attaches it to a holder.
struct Attachment
{
    virtual ~Attachment();
    virtual void DeleteThis();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Attach(Holder* holder);

    long refCount;
    Holder* owner;
};

struct Holder
{
    uint8_t unk000[0x100];
    Attachment* attachment;
};

struct HolderVisitor
{
    uint32_t FUN_141d90040(Holder* holder);
};

// Releases the holder's attachment, then re-attaches whatever it holds afterwards.
uint32_t HolderVisitor::FUN_141d90040(Holder* holder)
{
    Attachment* old = holder->attachment;
    if (old)
    {
        holder->attachment = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    Attachment* current = holder->attachment;
    if (current && current->owner != holder)
        current->Attach(holder);
    return 0;
}
}   // namespace f4m_141d90040

// @f4 0x141d900a0
namespace f4m_141d900a0 {
struct Cls_141d73f90;

struct RefCounted_141d73f90 {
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
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140(Cls_141d73f90* obj);

    volatile long refCount;
    uint32_t unk0c;
    Cls_141d73f90* owner;
};

struct Cls_141d73f90 {
    uint8_t unk00[0x100];
    RefCounted_141d73f90* ptr100;
};

extern "C" uint32_t FUN_141d900a0(Cls_141d73f90* self)
{
    RefCounted_141d73f90* p = self->ptr100;
    if (p != nullptr) {
        self->ptr100 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            p->Unk08();
        }
    }
    RefCounted_141d73f90* q = self->ptr100;
    if (q != nullptr && q->owner != self) {
        q->Unk140(self);
    }
    return 0;
}
}   // namespace f4m_141d900a0

// @f4 0x141d905c0
namespace f4m_141d905c0 {
// <lambda_352b0f28734a2e5dbd1d1a1d8945e53e>::operator()
// src: PC_PDB_2019 0x141d905c0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& o) : m_serialAndIndex(o.m_serialAndIndex) {}
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    bool operator==(const hknpBodyId& o) const { return m_serialAndIndex == o.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& o) const { return m_serialAndIndex != o.m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

template <class T> class hkArray
{
public:
    int indexOf(const T& t, int startIdx = 0, int endIdx = -1) const
    {
        if (endIdx < 0)
            endIdx = m_size;
        for (int i = startIdx; i < endIdx; ++i)
        {
            if (m_data[i] == t)
                return i;
        }
        return -1;
    }
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        new (m_data + m_size) T(e);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
};

struct Lambda_141d905c0
{
    hkArray<hknpBodyId>& rBodies;
    const bhkPhysicsSystem* pSystem;
    hknpBodyId kExclude;
    BSContainer::ForEachResult operator()(unsigned int auiIndex) const;
};

BSContainer::ForEachResult Lambda_141d905c0::operator()(unsigned int auiIndex) const
{
    hknpBodyId bodyId = pSystem->GetBodyId(auiIndex);
    if (bodyId.isValid() && kExclude != bodyId)
    {
        if (rBodies.indexOf(bodyId) == -1)
            rBodies.pushBack(bodyId);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141d905c0

// @f4 0x141d90670
namespace f4m_141d90670 {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

private:
    char m_data[0x10];
};

class ReadGuard
{
public:
    explicit ReadGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~ReadGuard()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

struct hknpBody
{
    char m_pad0[0x64];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    char m_pad6c[0x90 - 0x6c];
};

struct hknpMotion
{
    char m_pad0[0x28];
    hknpBodyId m_firstAttachedBodyId;
    char m_pad2c[0x80 - 0x2c];
};

struct hknpMotionManager
{
    char m_pad0[8];
    hkArray<hknpMotion> m_motions;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        ReadGuard guard(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId id) const
    {
        ReadGuard guard(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }

private:
    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0xd8 - 0x30];
    hknpMotionManager m_motionManager;
    char m_padf0[0x690 - 0xf0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld
{
};

typedef hkArray<hknpBodyId, hkContainerHeapAllocator> BodyIdArray;

extern "C" void FUN_141d90260(const hknpBSWorld&, hknpBodyId, BodyIdArray&);

// src: PC_PDB_2019 0x141d90670
void GatherConnectedBodies(const hknpBSWorld& arWorld, hknpBodyId aBodyId,
                           BodyIdArray& arAttachedAndConstrainedBodies)
{
    const hknpBodyId first = arWorld.getMotion(arWorld.getBody(aBodyId).m_motionId).m_firstAttachedBodyId;
    hknpBodyId current = first;
    do
    {
        if (current.isValid() && aBodyId != current &&
            arAttachedAndConstrainedBodies.indexOf(current) == -1)
        {
            arAttachedAndConstrainedBodies.pushBack(current);
        }
        current = arWorld.getBody(current).m_nextAttachedBodyId;
    } while (current != first);

    FUN_141d90260(arWorld, aBodyId, arAttachedAndConstrainedBodies);
}
}   // namespace f4m_141d90670

// @f4 0x141d90aa0
namespace f4m_141d90aa0 {
struct MaterialData
{
    uint32_t uiFilterInfo;
    uint32_t uiMaterialID;
};

struct ShapeMaterial
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t filterInfo;
    uint32_t materialId;
};

struct ShapeProperty
{
    void* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t unk0c;
    ShapeMaterial* entries;
    int numEntries;
};

void* FUN_1414d7700(void* properties, unsigned short key);

struct Shape
{
    void* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t unk0c;
    uint16_t flags;
    uint8_t numShapeKeyBits;
    uint8_t dispatchType;
    float convexRadius;
    uint64_t userData;
    void* properties;

    inline ShapeProperty* GetMaterialProperty() const;
};

inline ShapeProperty* Shape::GetMaterialProperty() const
{
    if (!properties)
        return 0;
    return static_cast<ShapeProperty*>(FUN_1414d7700(properties, 0xf601));
}

namespace
{

// src: PC_PDB_2019 0x141d90aa0
void GetMaterial(const Shape* apParentShape, const Shape* apChildShape, unsigned short aShapeTag,
    unsigned int aRootFilterInfo, MaterialData& arMaterialOut)
{
    ShapeProperty* materialProperty = apParentShape ? apParentShape->GetMaterialProperty() : 0;
    if (materialProperty && materialProperty->numEntries > 0)
    {
        arMaterialOut.uiFilterInfo = materialProperty->entries[aShapeTag].filterInfo;
        uint32_t materialId = materialProperty->entries[aShapeTag].materialId;
        if (materialId == 0)
            materialId = static_cast<uint32_t>(apParentShape->userData);
        arMaterialOut.uiMaterialID = materialId;
    }
    else if (apChildShape)
    {
        arMaterialOut.uiFilterInfo = aRootFilterInfo;
        arMaterialOut.uiMaterialID = static_cast<uint32_t>(apChildShape->userData);
    }
}

} // namespace
}   // namespace f4m_141d90aa0

// @f4 0x141d90bf0
namespace f4m_141d90bf0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_141d90bf0(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_141d90bf0

// @f4 0x141d90ca0
namespace f4m_141d90ca0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141d90ca0: hash a 64-bit value with the supplied seed.
uint32_t FUN_141d90ca0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141d90ca0

// @f4 0x141d90cc0
namespace f4m_141d90cc0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_141d90cc0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141d90cc0

// @f4 0x141d90d40
namespace f4m_141d90d40 {
// An array of pointers, laid out as the engine's dynamic array.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }
};

struct Owner {
    int32_t FUN_141d90d40(void* const& item, uint32_t start);

    void* unk00;
    PointerArray items;
};

// Returns the index of the first entry equal to `item` at or after `start`, or -1.
int32_t Owner::FUN_141d90d40(void* const& item, uint32_t start)
{
    int32_t found = -1;
    uint32_t count = items.size;
    for (uint32_t i = start; i < count && found == -1; ++i) {
        if (items[i] == item) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_141d90d40

// @f4 0x141d90d90
namespace f4m_141d90d90 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_141d90d90(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_141d90d90

// @f4 0x141d90e00
namespace f4m_141d90e00 {
uint64_t FUN_141d905c0(uint64_t, uint32_t);
uint64_t FUN_141d91140(uint64_t, uint64_t);

void FUN_141d90e00(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    outputValue1 = arg2;
    if (value61 == 0) {
        return;
    } else {
        const uint32_t value251 = *reinterpret_cast<const uint32_t*>(value61 + 0x68);
        if (value251 == 0) {
            return;
        } else {
            uint64_t loopValue1 = value61;
            uint64_t loopValue2 = value61 + 0x20;
            uint32_t loopValue3 = value251;
            for (;;) {
                const uint64_t value481 = *reinterpret_cast<const uint64_t*>(loopValue2);
                if (value481 == 0) {
                    const uint32_t value711 = *reinterpret_cast<const uint32_t*>(loopValue1);
                    const uint64_t value731 = outputValue1;
                    const uint64_t callResult781 = FUN_141d905c0(value731, value711);
                    if (static_cast<uint32_t>(callResult781) != 1) {
                        return;
                    } else {
                        loopValue1 = (loopValue1 + 4);
                        loopValue2 = (loopValue2 + 8);
                        loopValue3 = (loopValue3 - 1);
                        if (loopValue3 != 0) {
                            continue;
                        } else {
                            const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(loopValue2);
                            if (!(value1001 == 0)) {
                                const uint64_t callResult1131 = FUN_141d91140(value1001, reinterpret_cast<uintptr_t>(&outputValue1));
                            }
                            return;
                        }
                    }
                } else {
                    const uint64_t callResult611 = FUN_141d91140(value481, reinterpret_cast<uintptr_t>(&outputValue1));
                    if (static_cast<uint32_t>(callResult611) != 1) {
                        return;
                    } else {
                        const uint32_t value711 = *reinterpret_cast<const uint32_t*>(loopValue1);
                        const uint64_t value731 = outputValue1;
                        const uint64_t callResult781 = FUN_141d905c0(value731, value711);
                        if (static_cast<uint32_t>(callResult781) != 1) {
                            return;
                        } else {
                            loopValue1 = (loopValue1 + 4);
                            loopValue2 = (loopValue2 + 8);
                            loopValue3 = (loopValue3 - 1);
                            if (loopValue3 != 0) {
                                continue;
                            } else {
                                const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(loopValue2);
                                if (!(value1001 == 0)) {
                                    const uint64_t callResult1131 = FUN_141d91140(value1001, reinterpret_cast<uintptr_t>(&outputValue1));
                                }
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141d90e00

// @f4 0x141d90ea0
namespace f4m_141d90ea0 {
struct SlotRecord
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint32_t first;
    uint32_t second;
};

struct SlotRecordArray
{
    void* unk00;
    void* unk08;
    SlotRecord* data;
};

struct SlotValue
{
    uint32_t first;
    uint32_t second;
    uint16_t index;
};

struct SlotEntry
{
    SlotValue value;
    SlotEntry* next;
};

// Scatter table of 0x18-byte entries (empty slots have a null next link).
struct SlotTable
{
    struct iterator
    {
        SlotEntry* entry;
        SlotEntry* last;

        iterator(SlotEntry* e, SlotEntry* l) : entry(e), last(l) {}
        explicit iterator(SlotEntry* e) : entry(e), last(e) {}
        SlotValue& operator*() const { return entry->value; }
        iterator& operator++()
        {
            do
            {
                ++entry;
            } while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SlotEntry* sentinel;
    void* allocator;
    SlotEntry* entries;

    iterator begin()
    {
        SlotEntry* first = 0;
        SlotEntry* last = 0;
        if (entries)
        {
            last = entries + capacity;
            first = entries;
            bool found = false;
            while (!found && first < last) { if (first->next) found = true; else ++first; }
        }
        return iterator(first, last);
    }
    iterator end() { SlotEntry* last = 0; if (entries) last = entries + capacity; return iterator(last); }

    void FUN_141d90ea0(SlotRecordArray** records);
};

// Copies each entry's two values into the record its index selects.
void SlotTable::FUN_141d90ea0(SlotRecordArray** records)
{
    for (SlotValue& value : *this)
    {
        uint16_t index = value.index;
        (*records)->data[index].first = value.first;
        (*records)->data[index].second = value.second;
    }
}
}   // namespace f4m_141d90ea0

// @f4 0x141d90f40
namespace f4m_141d90f40 {
struct SlotRecord
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint32_t first;
    uint32_t second;
};

struct SlotRecordArray
{
    void* unk00;
    void* unk08;
    SlotRecord* data;
};

struct SlotValue
{
    uint32_t first;
    uint32_t second;
    uint16_t index;
};

struct SlotEntry
{
    SlotValue value;
    SlotEntry* next;
};

// Scatter table of 0x18-byte entries (empty slots have a null next link).
struct SlotTable
{
    struct iterator
    {
        SlotEntry* entry;
        SlotEntry* last;

        iterator(SlotEntry* e, SlotEntry* l) : entry(e), last(l) {}
        explicit iterator(SlotEntry* e) : entry(e), last(e) {}
        SlotValue& operator*() const { return entry->value; }
        iterator& operator++()
        {
            do
            {
                ++entry;
            } while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SlotEntry* sentinel;
    void* allocator;
    SlotEntry* entries;

    iterator begin()
    {
        SlotEntry* first = 0;
        SlotEntry* last = 0;
        if (entries)
        {
            last = entries + capacity;
            first = entries;
            bool found = false;
            while (!found && first < last) { if (first->next) found = true; else ++first; }
        }
        return iterator(first, last);
    }
    iterator end() { SlotEntry* last = 0; if (entries) last = entries + capacity; return iterator(last); }

    void FUN_141d90f40(SlotRecordArray** records);
};

// Copies each entry's two values into the record its index selects.
void SlotTable::FUN_141d90f40(SlotRecordArray** records)
{
    for (SlotValue& value : *this)
    {
        uint16_t index = value.index;
        (*records)->data[index].first = value.first;
        (*records)->data[index].second = value.second;
    }
}
}   // namespace f4m_141d90f40

// @f4 0x141d90ff0
namespace f4m_141d90ff0 {
struct HashEntry_141d90ff0 {
    uint32_t key0;    
    uint32_t key1;    
    uint16_t value;   
    uint16_t unk0a;   
    uint32_t unk0c;   
    HashEntry_141d90ff0* next;  
};

struct HashTable_141d90ff0 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry_141d90ff0* end;       
};

bool FUN_141d90ff0(HashTable_141d90ff0* table, HashEntry_141d90ff0* buckets, uint32_t hash, const uint32_t* key, uint16_t* out)
{
    HashEntry_141d90ff0* found = 0;
    if (buckets != 0) {
        HashEntry_141d90ff0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            do {
                if (entry->key0 == key[0] && entry->key1 == key[1]) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_141d90ff0
