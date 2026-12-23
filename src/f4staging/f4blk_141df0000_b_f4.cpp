// src/f4staging/f4blk_141df0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x141dfb660
namespace f4m_141dfb660 {
// FUN_141dfb660: finishes a loaded hclCopyVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfb660 {
    NameString_141dfb660(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfb660 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclCopyVerticesOperator : public hclOperator {
public:
    hclCopyVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 4; }
    virtual ~hclCopyVerticesOperator();
};

void FUN_141dfb660(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclCopyVerticesOperator(a_flag);
}
}   // namespace f4m_141dfb660

// @f4 0x141dfb840
namespace f4m_141dfb840 {
// FUN_141dfb840: finishes a loaded hclGatherAllVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfb840 {
    NameString_141dfb840(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfb840 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclGatherAllVerticesOperator : public hclOperator {
public:
    hclGatherAllVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 2; }
    virtual ~hclGatherAllVerticesOperator();
};

void FUN_141dfb840(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclGatherAllVerticesOperator(a_flag);
}
}   // namespace f4m_141dfb840

// @f4 0x141dfb900
namespace f4m_141dfb900 {
extern const unsigned char DAT_142c4a7c0[];
extern const unsigned char DAT_142e858f8[];
extern const unsigned char DAT_142e885b8[];
extern unsigned __int64 DAT_14382a4d0;
extern "C" void FUN_1414b01c0(void* name);

// Havok memory allocator: bufFree is the fifth virtual, at offset 0x20.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkArray<short, hkContainerHeapAllocator>  // src: PDB 1.10.155
struct hkArrayShort
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArrayShort()
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        int capacity = m_capacityAndFlags;
        m_size = 0;
        if (capacity >= 0)
        {
            hkMemoryAllocator& allocator = *(hkMemoryAllocator*)&DAT_14382a4d0;
            allocator.bufFree(m_data, 2 * (capacity & 0x3FFFFFFF));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

// hclOperator  // src: PDB 1.10.155
struct hclOperator
{
    const unsigned char* __vftable; // 0x00
    unsigned __int64 reserved;      // 0x08
    char* m_name;                   // 0x10
    unsigned __int64 reserved2;     // 0x18

    __forceinline ~hclOperator()
    {
        __vftable = DAT_142e858f8;
        FUN_1414b01c0(&m_name);
        __vftable = DAT_142c4a7c0;
    }
};

// hclGatherAllVerticesOperator  // src: PDB 1.10.155
struct hclGatherAllVerticesOperator : hclOperator
{
    hkArrayShort m_vertexInputFromVertexOutput; // 0x20
    unsigned int m_inputBufferIdx;    // 0x30
    unsigned int m_outputBufferIdx;   // 0x34
    unsigned char m_gatherNormals;    // 0x38
    unsigned char m_partialGather;    // 0x39

    __forceinline ~hclGatherAllVerticesOperator()
    {
        __vftable = DAT_142e885b8;
    }
};

// hclGatherAllVerticesOperator::~hclGatherAllVerticesOperator  // src: PDB 1.10.155
void FUN_141dfb900(hclGatherAllVerticesOperator* self)
{
    self->~hclGatherAllVerticesOperator();
}
}   // namespace f4m_141dfb900

// @f4 0x141dfba70
namespace f4m_141dfba70 {
// FUN_141dfba70: finishes a loaded hclGatherSomeVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfba70 {
    NameString_141dfba70(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfba70 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclGatherSomeVerticesOperator : public hclOperator {
public:
    hclGatherSomeVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 3; }
    virtual ~hclGatherSomeVerticesOperator();
};

void FUN_141dfba70(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclGatherSomeVerticesOperator(a_flag);
}
}   // namespace f4m_141dfba70

// @f4 0x141dfbe00
namespace f4m_141dfbe00 {
// FUN_141dfbe00: finishes a loaded hclInputConvertOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfbe00 {
    NameString_141dfbe00(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfbe00 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 14; }
    virtual ~hclInputConvertOperator();
};

void FUN_141dfbe00(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclInputConvertOperator(a_flag);
}
}   // namespace f4m_141dfbe00

// @f4 0x141dfbe50
namespace f4m_141dfbe50 {
// FUN_141dfbe50: returns the vtable of hclInputConvertOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfbe50 {
    NameString_141dfbe50(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfbe50 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclInputConvertOperator();
};

const void* FUN_141dfbe50()
{
    uint64_t buffer[12];
    hclInputConvertOperator* object = ::new (buffer) hclInputConvertOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfbe50
