// src/f4staging/f4blk_140f40000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f42080
namespace f4m_140f42080 {
class IMovementPlayIdleResult
{
public:
    virtual ~IMovementPlayIdleResult();
    virtual void v08();
    virtual void IncRef();
    virtual int DecRef();
};

struct IMovementPlayIdleResultDummyFactory
{
};

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    void* data;
    uint32_t capacity;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* p) { p->IncRef(); }
    template <class T> static void Release(T* p) { if (!p->DecRef()) delete p; }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* p = rhs.pPtr;
        if (p) RefManager::Acquire(p);
        T* old = pPtr;
        pPtr = p;
        if (old) RefManager::Release(old);
        return *this;
    }

    T* pPtr;
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void WriteUInt32(uint32_t a);
};

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    typedef BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> SP;

    bool Write(BSPathingStreamWrite& arStream, const SP& aspObject);

private:
    void SetAt(T* const& key, const SP& value);

    __forceinline bool GetAt(T* key, SP& out)
    {
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < size && idx == (uint32_t)-1; ++i)
        {
            if (key == static_cast<BSTTuple<T*, SP>*>(alloc.data)[i].first)
                idx = i;
        }
        bool found = idx != (uint32_t)-1;
        if (found)
            out = static_cast<BSTTuple<T*, SP>*>(alloc.data)[idx].second;
        return found;
    }

    Allocator alloc;
    uint32_t size;
};

// src: PC_PDB_2019 0x140f42080
template <class T, class Factory, class Allocator>
bool BSTPathingSmartPointerMap<T, Factory, Allocator>::Write(BSPathingStreamWrite& arStream, const SP& aspObject)
{
    T* const p = aspObject.pPtr;
    T* pptr = p;
    arStream.WriteUInt32((uint32_t)(uintptr_t)p);
    if (p)
    {
        SP spFound;
        if (!GetAt(p, spFound))
            SetAt(pptr, aspObject);
    }
    return true;
}

template bool BSTPathingSmartPointerMap<IMovementPlayIdleResult, IMovementPlayIdleResultDummyFactory, BSScrapArrayAllocator>::Write(BSPathingStreamWrite&, const SP&);
}   // namespace f4m_140f42080

// @f4 0x140f42a90
namespace f4m_140f42a90 {
extern void* DAT_1458d0780;
extern void* DAT_1458ceb28;

bool FUN_141b20ce0(void* settings, int id);
bool FUN_141b20d70(void* settings, int id);

class Part
{
public:
    virtual void Unused();
    virtual void Destroy();
    uint32_t refCount;
};

class Sub
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused0A();
    virtual void Unused0B();
    virtual void Unused0C();
    virtual void Unused0D();
    virtual void Unused0E();
    virtual void Unused0F();
    virtual void Unused10();
    virtual bool GetFlag(uint32_t id, uint8_t* value);
};

class EntryBase
{
public:
    virtual void Unused();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Part part;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class Entry : public EntryBase, public Sub
{
public:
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
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t flags;
};

struct Globals
{
    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint32_t limit;
};

extern Globals* DAT_1458d0898;

bool FUN_14124d2e0(void* source, Entry** out);

struct EntryRef
{
    EntryRef() : ptr(0) {}
    ~EntryRef()
    {
        if (ptr) {
            Part* part = &ptr->part;
            if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
                part->Destroy();
        }
    }
    Entry* ptr;
};

bool FUN_140f42a90(void* self)
{
    EntryRef entry;
    uint8_t flag = 0;
    if (!FUN_141b20ce0(DAT_1458d0780, 0x20))
        return false;
    if (!FUN_141b20d70(DAT_1458d0780, 8))
        return false;
    if (FUN_14124d2e0(DAT_1458ceb28, &entry.ptr)) {
        if (!(((entry.ptr->flags >> 14) & 0xf) - 6 & 0xfffffffd))
            return false;
        if (entry.ptr->GetFlag(0x12, &flag) && flag)
            return false;
    }
    if (DAT_1458d0898->limit > 0)
        return false;
    return true;
}
}   // namespace f4m_140f42a90
