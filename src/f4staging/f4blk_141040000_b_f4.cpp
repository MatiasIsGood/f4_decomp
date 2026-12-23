// src/f4staging/f4blk_141040000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14104bb00
namespace f4m_14104bb00 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}
    NiPointer(T* p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NiPointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    operator T*() const { return object; }

    T* object;
};

struct ObjectArray
{
    NiRefObject** data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct ObjectTable
{
    void* unk00;
    ObjectArray arrays[4];

    NiRefObject* FUN_14104bb00(int32_t type, uint32_t index);
};

// Returns the object at index in the array for type, or null when out of range.
NiRefObject* ObjectTable::FUN_14104bb00(int32_t type, uint32_t index)
{
    const ObjectArray& array = arrays[type];
    return array.size > index ? NiPointer<NiRefObject>(array.data[index]) : NiPointer<NiRefObject>();
}
}   // namespace f4m_14104bb00

// @f4 0x14104bcb0
namespace f4m_14104bcb0 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
bool FUN_140080710(void* object, uint8_t key);

struct LockedOwner_14104bcb0 {
    uint8_t unk00[8];
    void* object;       
    uint8_t unk10[0x10];
    uint8_t lock[8];    
};

struct ReadGuard_14104bcb0 {
    void* lock;
    explicit ReadGuard_14104bcb0(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_14104bcb0() { if (lock) FUN_141b10bf0(lock); }
};

bool FUN_14104bcb0(LockedOwner_14104bcb0* owner)
{
    ReadGuard_14104bcb0 guard(owner->lock);
    return FUN_140080710(&owner->object, 0x5c);
}
}   // namespace f4m_14104bcb0
