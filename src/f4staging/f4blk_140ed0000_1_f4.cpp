// src/f4staging/f4blk_140ed0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140ed1310
namespace f4m_140ed1310 {
class RefObject
{
public:
    virtual ~RefObject();

    long refCount;      // 08
    uint32_t unk0C;     // 0C
};

class IndexedObject : public RefObject
{
public:
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint64_t unk40;     // 40
    uint64_t unk48;     // 48
    uint64_t unk50;     // 50
    uint64_t unk58;     // 58
    uint64_t unk60;     // 60
    uint64_t unk68;     // 68
    uint64_t unk70;     // 70
    uint64_t unk78;     // 78
    uint64_t unk80;     // 80
    uint64_t unk88;     // 88
    uint64_t unk90;     // 90
    uint64_t unk98;     // 98
    uint64_t unkA0;     // A0
    uint64_t unkA8;     // A8
    uint64_t unkB0;     // B0
    uint64_t unkB8;     // B8
    uint64_t unkC0;     // C0
    uint64_t unkC8;     // C8
    uint64_t unkD0;     // D0
    uint32_t index;     // D8
};

class IndexedHandle
{
public:
    IndexedHandle() : ptr(nullptr) {}
    ~IndexedHandle()
    {
        RefObject* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    IndexedObject* ptr;
};

class Source
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Lookup(IndexedHandle& out);
};

class Owner
{
public:
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Source source;   // 48
};

bool FUN_140ed1230(IndexedHandle* handle, uint32_t index, void* arg);

inline uint32_t GetIndex(const IndexedHandle& handle)
{
    uint32_t id = 0;
    if (handle.ptr)
        id = handle.ptr->index;
    return id;
}

bool FUN_140ed1310(Owner* owner, void* arg, uint32_t index)
{
    IndexedHandle handle;
    owner->source.Lookup(handle);
    return FUN_140ed1230(&handle, index != 0xFFFFFFFF ? index : GetIndex(handle), arg);
}
}   // namespace f4m_140ed1310

// @f4 0x140ed1480
namespace f4m_140ed1480 {

class RefObject
{
public:
    virtual ~RefObject();

    long refCount;      // 08
    uint32_t unk0C;     // 0C
};

class IndexedObject_140ed1480 : public RefObject
{
public:
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint64_t unk40;     // 40
    uint64_t unk48;     // 48
    uint64_t unk50;     // 50
    uint64_t unk58;     // 58
    uint64_t unk60;     // 60
    uint64_t unk68;     // 68
    uint64_t unk70;     // 70
    uint64_t unk78;     // 78
    uint64_t unk80;     // 80
    uint64_t unk88;     // 88
    uint64_t unk90;     // 90
    uint64_t unk98;     // 98
    uint64_t unkA0;     // A0
    uint64_t unkA8;     // A8
    uint64_t unkB0;     // B0
    uint64_t unkB8;     // B8
    uint64_t unkC0;     // C0
    uint64_t unkC8;     // C8
    uint64_t unkD0;     // D0
    uint32_t index;     // D8
};

class IndexedHandle_140ed1480
{
public:
    IndexedHandle_140ed1480() : ptr(nullptr) {}
    ~IndexedHandle_140ed1480()
    {
        RefObject* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    IndexedObject_140ed1480* ptr;
};

class Source
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Lookup(IndexedHandle_140ed1480& out);
};

class Owner
{
public:
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Source source;   // 48
};

bool FUN_140ed13a0(IndexedHandle_140ed1480* handle, uint32_t index, void* arg);

inline uint32_t GetIndex(const IndexedHandle_140ed1480& handle)
{
    uint32_t id = 0;
    if (handle.ptr)
        id = handle.ptr->index;
    return id;
}

bool FUN_140ed1480(Owner* owner, void* arg, uint32_t index)
{
    IndexedHandle_140ed1480 handle;
    owner->source.Lookup(handle);
    return FUN_140ed13a0(&handle, index != 0xFFFFFFFF ? index : GetIndex(handle), arg);
}
}   // namespace f4m_140ed1480
