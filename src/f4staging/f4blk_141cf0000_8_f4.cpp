// src/f4staging/f4blk_141cf0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>

// @f4 0x141cf8d50
namespace f4m_141cf8d50 {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void ReadBytes(void* data, size_t size) {
        position += DoRead(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x398];
    NiBinaryStream* input;
};

class NiExtraData {
public:
    uint8_t objectData[0x18];
    void LoadBinary(NiStream& stream) throw();
};

// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

extern const char DAT_142c4bb83[];

struct BoneLOD_141cf8d50 {
    uint32_t value;             // 0x00
    uint32_t pad04;
    BSFixedString* name;        // 0x08
};

struct BoneLODList_141cf8d50 {
    BoneLOD_141cf8d50* data;
    uint32_t size;

    void FUN_141cf9980(uint32_t count) throw();
};

void FUN_141bb9a50(NiStream& stream, BSFixedString& name) throw();
void FUN_141b41ed0(void* dst, const void* src) throw();

class BSBoneLODExtraData : public NiExtraData {
public:
    BoneLODList_141cf8d50 bones;    // 0x18
};

void FUN_141cf8d50(BSBoneLODExtraData* self, NiStream& stream, void* unused3, void* unused4)
{
    self->NiExtraData::LoadBinary(stream);
    uint32_t count;
    stream.input->ReadBytes(&count, 4);
    if (count != 0)
    {
        self->bones.FUN_141cf9980(count);
        uint32_t value = 0;
        BSFixedString name(DAT_142c4bb83);
        for (uint32_t i = 0; i < count; ++i)
        {
            stream.input->ReadBytes(&value, 4);
            FUN_141bb9a50(stream, name);
            BoneLOD_141cf8d50* e = &self->bones.data[i];
            e->value = value;
            FUN_141b41ed0(&e->name, &name);
        }
    }
}
}   // namespace f4m_141cf8d50

// @f4 0x141cf8f90
namespace f4m_141cf8f90 {
extern unsigned int DAT_1438cce00, DAT_1458d4178;
extern char DAT_1438cc980[];
extern unsigned char DAT_142e33ad8[];
extern unsigned char DAT_14609bdd8[];
extern unsigned char DAT_1458d4170[];
extern const char DAT_142c4bb83[];
extern void DAT_142b57d10();

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b965e0(void*);
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_141b966c0(void*, void*);
void FUN_141b41d40(void*, const char*);

struct Alloc {
    void* data; // +0x0
    uint32_t capacity; // +0x8
};

struct Count {
    uint32_t size; // +0x0
};

struct MarkerArray {
    Alloc allocator; // +0x0
    Count base; // +0x10
    __forceinline MarkerArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~MarkerArray();
};

struct NodeBase {
    void* vtable; // +0x0
    uint64_t refCount; // +0x8
    void* name; // +0x10
    __forceinline NodeBase() {
        FUN_141b965e0(this);
        ((void**)this)[0] = DAT_142e33ad8;
    }
};

struct Node : NodeBase {
    MarkerArray markers; // +0x18
    __forceinline Node() {
        FUN_141b966c0(this, DAT_14609bdd8);
    }
};

Node* FUN_141cf8f90()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = FUN_141b0efd0(DAT_1438cc980, sizeof(Node), 0, false);
    Node* node = storage ? new(storage) Node : 0;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    FUN_141b966c0(node, DAT_1458d4170);
    return node;
}
}   // namespace f4m_141cf8f90
