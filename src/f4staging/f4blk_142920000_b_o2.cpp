// src/f4staging/f4blk_142920000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <algorithm>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14292b000
namespace f4m_14292b000 {
// src: PC_PDB_2019 0x14292b000

// Byte-reverses a 32-bit field, in place.
inline void BSByteSwap32(char* pBytes)
{
    std::swap(pBytes[0], pBytes[3]);
    std::swap(pBytes[1], pBytes[2]);
}

// Byte-reverses a 64-bit field, in place.
inline void BSByteSwap64(char* pBytes)
{
    std::swap(pBytes[0], pBytes[7]);
    std::swap(pBytes[1], pBytes[6]);
    std::swap(pBytes[2], pBytes[5]);
    std::swap(pBytes[3], pBytes[4]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
    unsigned int uiMessageExtra;     // 0x0c
};

namespace AddressSpaceInfo
{
enum TYPE
{
    TYPE_UNKNOWN = 0
};
}

class BSSystemMonitorMessageMemoryCaptureAddressSpace : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    unsigned __int64    uiAddress;          // 0x10
    char                NameA[128];         // 0x18
    AddressSpaceInfo::TYPE eType;           // 0x98
    unsigned int        uiReserved;         // 0x9c
    unsigned __int64    uiPageSize;         // 0xa0
    unsigned __int64    uiNumPages;         // 0xa8
    bool                bPagingEnabled;     // 0xb0
};

void BSSystemMonitorMessageMemoryCaptureAddressSpace::DoEndianConvert()
{
    BSByteSwap32((char*)&uiMessageType);
    BSByteSwap32((char*)&uiMessageSize);
    BSByteSwap32((char*)&uiMessageFlags);
    BSByteSwap64((char*)&uiAddress);
    BSByteSwap32((char*)&uiPageSize);
    BSByteSwap32((char*)&uiNumPages);
}
}   // namespace f4m_14292b000

// @f4 0x14292b130
namespace f4m_14292b130 {
struct ByteBlock_14292b130 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
};

template <class T>
static inline void Swap_14292b130(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

void FUN_14292b130(ByteBlock_14292b130* block)
{
    Swap_14292b130(block->unk00, block->unk03);
    Swap_14292b130(block->unk01, block->unk02);
    Swap_14292b130(block->unk04, block->unk07);
    Swap_14292b130(block->unk05, block->unk06);
    Swap_14292b130(block->unk08, block->unk0b);
    Swap_14292b130(block->unk09, block->unk0a);
    Swap_14292b130(block->unk10, block->unk17);
    Swap_14292b130(block->unk11, block->unk16);
    Swap_14292b130(block->unk12, block->unk15);
    Swap_14292b130(block->unk13, block->unk14);
    Swap_14292b130(block->unk18, block->unk1b);
    Swap_14292b130(block->unk19, block->unk1a);
}
}   // namespace f4m_14292b130

// @f4 0x14292b210
namespace f4m_14292b210 {
struct Bytes_14292b210 {
    uint8_t data[0xa4];
};

static inline void SwapBytes_14292b210(uint8_t* a, uint8_t* b)
{
    uint8_t t = *a;
    *a = *b;
    *b = t;
}

static inline void Reverse4_14292b210(uint8_t* p)
{
    SwapBytes_14292b210(p + 0, p + 3);
    SwapBytes_14292b210(p + 1, p + 2);
}

void FUN_14292b210(Bytes_14292b210* self)
{
    uint8_t* p = self->data;
    Reverse4_14292b210(p + 0x00);
    Reverse4_14292b210(p + 0x04);
    Reverse4_14292b210(p + 0x08);
    SwapBytes_14292b210(p + 0x10, p + 0x17);
    SwapBytes_14292b210(p + 0x11, p + 0x16);
    SwapBytes_14292b210(p + 0x12, p + 0x15);
    SwapBytes_14292b210(p + 0x13, p + 0x14);
    Reverse4_14292b210(p + 0x18);
    Reverse4_14292b210(p + 0xa0);
}
}   // namespace f4m_14292b210

// @f4 0x14292b330
namespace f4m_14292b330 {
__forceinline void SwapBytes(uint8_t& left, uint8_t& right) {
    uint8_t temp = left;
    left = right;
    right = temp;
}

__forceinline void SwapEndian32(uint8_t* bytes) {
    SwapBytes(bytes[0], bytes[3]);
    SwapBytes(bytes[1], bytes[2]);
}

struct PackedHeader {
    void FUN_14292b330();

    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint32_t unk0c;
    uint8_t offset[4];
    uint32_t unk14;
    uint8_t count[4];
};

// Converts the big-endian header fields in place.
void PackedHeader::FUN_14292b330() {
    SwapEndian32(magic);
    SwapEndian32(version);
    SwapEndian32(size);
    SwapEndian32(offset);
    SwapEndian32(count);
}
}   // namespace f4m_14292b330

// @f4 0x14292b3f0
namespace f4m_14292b3f0 {
struct ByteSwapTarget_14292b3f0
{
    uint8_t unk00;   
    uint8_t unk01;   
    uint8_t unk02;   
    uint8_t unk03;   
    uint8_t unk04;   
    uint8_t unk05;   
    uint8_t unk06;   
    uint8_t unk07;   
    uint8_t unk08;   
    uint8_t unk09;   
    uint8_t unk0A;   
    uint8_t unk0B;   
    uint8_t unk0C;   
    uint8_t unk0D;   
    uint8_t unk0E;   
    uint8_t unk0F;   
    uint8_t unk10;   
    uint8_t unk11;   
    uint8_t unk12;   
    uint8_t unk13;   
};

static inline void SwapBytes_14292b3f0(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

void FUN_14292b3f0(ByteSwapTarget_14292b3f0* target)
{
    SwapBytes_14292b3f0(target->unk00, target->unk03);
    SwapBytes_14292b3f0(target->unk01, target->unk02);
    SwapBytes_14292b3f0(target->unk08, target->unk0B);
    SwapBytes_14292b3f0(target->unk09, target->unk0A);
    SwapBytes_14292b3f0(target->unk10, target->unk13);
    SwapBytes_14292b3f0(target->unk11, target->unk12);
}
}   // namespace f4m_14292b3f0

// @f4 0x14292b460
namespace f4m_14292b460 {
// Exchanges two bytes.
inline void SwapByte(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

// Reverses the byte order of the 32-bit value at bytes.
inline void SwapBytes32(uint8_t* bytes)
{
    SwapByte(bytes[0], bytes[3]);
    SwapByte(bytes[1], bytes[2]);
}

// One 32-byte record: three 32-bit fields at 0, 8 and 16 need swapping.
struct SwapRecord {
    uint32_t a;
    uint32_t pad04;
    uint32_t b;
    uint32_t pad0c;
    uint32_t c;
    uint8_t pad14[0xc];
};

// A header of four 32-bit fields (the last is the record count) followed by the records.
struct SwapTable {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t count;
    SwapRecord records[1];
};

// Converts the table between byte orders: the header first, then each record's three fields.
void FUN_14292b460(SwapTable* table)
{
    SwapBytes32((uint8_t*)&table->field0);
    SwapBytes32((uint8_t*)&table->field4);
    SwapBytes32((uint8_t*)&table->field8);
    SwapBytes32((uint8_t*)&table->count);
    for (uint32_t i = 0; i < table->count; ++i) {
        SwapRecord& record = table->records[i];
        SwapBytes32((uint8_t*)&record.a);
        SwapBytes32((uint8_t*)&record.b);
        SwapBytes32((uint8_t*)&record.c);
    }
}
}   // namespace f4m_14292b460

// @f4 0x14292b570
namespace f4m_14292b570 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords_14292b570(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace f4m_14292b570

// @f4 0x14292b5e0
namespace f4m_14292b5e0 {
struct Request_14292b5e0 {
    uint32_t kind;   // 00
    uint32_t a;      // 04
    uint32_t b;      // 08
    char pad0c[4];
    void* x;         // 10
    void* y;         // 18
    void* z;         // 20
    uint32_t c;      // 28
};

// Initializes a kind-1 request (240, 29) with the three pointers.
Request_14292b5e0* FUN_14292b5e0(Request_14292b5e0* request, void* x, void* y, void* z)
{
    request->a = 0xF0;
    request->b = 0x1D;
    request->kind = 1;
    request->x = x;
    request->y = y;
    request->z = z;
    request->c = 0;
    return request;
}
}   // namespace f4m_14292b5e0

// @f4 0x14292b620
namespace f4m_14292b620 {
// src: PC_PDB_2019 0x14292b620

// Byte-reverses a 32-bit field, in place.
inline void BSByteSwap32(char* pBytes)
{
    std::swap(pBytes[0], pBytes[3]);
    std::swap(pBytes[1], pBytes[2]);
}

// Byte-reverses a 64-bit field, in place.
inline void BSByteSwap64(char* pBytes)
{
    std::swap(pBytes[0], pBytes[7]);
    std::swap(pBytes[1], pBytes[6]);
    std::swap(pBytes[2], pBytes[5]);
    std::swap(pBytes[3], pBytes[4]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
    unsigned int uiMessageExtra;     // 0x0c
};

// The stack a page fault was taken on: a depth and that many 32-bit frames.
class BSSystemMonitorStackTrace
{
public:
    void DoEndianConvert()
    {
        BSByteSwap32((char*)&uiDepth);

        for (unsigned int i = 0; i < uiDepth; i++)
            BSByteSwap32((char*)&uiFrames[i]);
    }

    unsigned int uiDepth;            // 0x00
    unsigned int uiFrames[45];       // 0x04
};

class BSSystemMonitorMessagePageFault : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    unsigned __int64        uiThreadID;             // 0x10
    unsigned __int64        uiAddress;              // 0x18
    unsigned __int64        uiAddressSpaceStart;    // 0x20
    BSSystemMonitorStackTrace StackTrace;           // 0x28
};

void BSSystemMonitorMessagePageFault::DoEndianConvert()
{
    BSByteSwap32((char*)&uiMessageType);
    BSByteSwap32((char*)&uiMessageSize);
    BSByteSwap32((char*)&uiMessageFlags);
    BSByteSwap64((char*)&uiThreadID);
    BSByteSwap64((char*)&uiAddress);
    BSByteSwap64((char*)&uiAddressSpaceStart);
    StackTrace.DoEndianConvert();
}
}   // namespace f4m_14292b620

// @f4 0x14292b7d0
namespace f4m_14292b7d0 {
// Swaps two bytes.
void FUN_14292b7d0(uint8_t* a, uint8_t* b)
{
    uint8_t t = *a;
    *a = *b;
    *b = t;
}
}   // namespace f4m_14292b7d0

// @f4 0x14292b7f0
namespace f4m_14292b7f0 {
inline void swapByte(char& a,char& b){char hi=b;char lo=a;a=hi;b=lo;} void FUN_14292b7f0(char* p){swapByte(p[0],p[3]);swapByte(p[1],p[2]);}
}   // namespace f4m_14292b7f0

// @f4 0x14292b820
namespace f4m_14292b820 {
// Reverses the eight bytes of the buffer in place.
void FUN_14292b820(uint8_t* a)
{
    std::swap(a[0], a[7]);
    std::swap(a[1], a[6]);
    std::swap(a[2], a[5]);
    std::swap(a[3], a[4]);
}
}   // namespace f4m_14292b820

// @f4 0x14292b870
namespace f4m_14292b870 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BSGameDataSystemUtility;
struct Object2_14292b870;
struct Object3_14292b870;
struct Object4_14292b870;
struct Object5_14292b870;
struct Object6_14292b870;

struct BSGameDataSystemUtility
{
    ~BSGameDataSystemUtility();
    void* m0; // +0x0
    uint8_t pad8[0x650];
    unsigned char m658; // +0x658
    uint8_t pad659[0x1f];
    unsigned char m678; // +0x678
    uint8_t pad679[0x37];
    unsigned char m6b0; // +0x6b0
    uint8_t pad6b1[0x17];
    unsigned char m6c8; // +0x6c8
};

struct Object2_14292b870
{
    Object3_14292b870* m0; // +0x0
    uint8_t pad8[0x30];
    unsigned char m38; // +0x38
};

struct Object3_14292b870
{
    virtual void* vf0(int);
};

struct Object4_14292b870
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object5_14292b870
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object6_14292b870
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_1430a1db8[];
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_141b41e60(void*);

// src: PC_PDB_2019 0x14292b870
BSGameDataSystemUtility::~BSGameDataSystemUtility()
{
    Object2_14292b870* sub = (Object2_14292b870*)&this->m678;
    this->m0 = DAT_1430a1db8;
    Object2_14292b870* value4 = sub;
    if ((void*)sub != (void*)&sub->m38)
    {
        Object2_14292b870* cur = sub;
        do
        {
            if (cur->m0 != 0)
            {
                cur->m0->vf0(1);
            }
            cur = (Object2_14292b870*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != (void*)&sub->m38);
        value4 = cur;
    }
    Object4_14292b870* sub2 = (Object4_14292b870*)&this->m6c8;
    void* value13 = sub2->m0;
    if (sub2->m0 != 0)
    {
        void* value11 = sub2->m0;
        if (sub2->m10 != 0)
        {
            void* value6 = sub2->m0;
            int value7 = sub2->m10;
            void* cur2 = value6;
            unsigned __int64 cur3 = (unsigned int)value7;
            do
            {
                FUN_141b41e60(cur2);
                cur2 = (uint8_t*)cur2 + 0x8;
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value11 = cur2;
        }
        FUN_141b111f0(sub2);
        sub2->m10 = 0;
        value13 = value11;
    }
    FUN_141b10fc0(&sub2->m10);
    FUN_141b11250(sub2);
    Object5_14292b870* sub3 = (Object5_14292b870*)&this->m6b0;
    void* value24 = sub3->m0;
    if (sub3->m0 != 0)
    {
        void* value22 = sub3->m0;
        if (sub3->m10 != 0)
        {
            void* value17 = sub3->m0;
            int value18 = sub3->m10;
            void* cur4 = value17;
            unsigned __int64 cur5 = (unsigned int)value18;
            do
            {
                FUN_141b41e60(cur4);
                cur4 = (uint8_t*)cur4 + 0x8;
                cur5 = cur5 - 1;
            } while ((cur5) != 0);
            value22 = cur4;
        }
        FUN_141b111f0(sub3);
        sub3->m10 = 0;
        value24 = value22;
    }
    FUN_141b10fc0(&sub3->m10);
    FUN_141b11250(sub3);
    Object6_14292b870* sub4 = (Object6_14292b870*)&this->m658;
    void* value35 = sub4->m0;
    if (sub4->m0 != 0)
    {
        void* value33 = sub4->m0;
        if (sub4->m10 != 0)
        {
            void* value28 = sub4->m0;
            int value29 = sub4->m10;
            void* cur6 = value28;
            unsigned __int64 cur7 = (unsigned int)value29;
            do
            {
                FUN_141b41e60(cur6);
                cur6 = (uint8_t*)cur6 + 0x8;
                cur7 = cur7 - 1;
            } while ((cur7) != 0);
            value33 = cur6;
        }
        FUN_141b111f0(sub4);
        sub4->m10 = 0;
        value35 = value33;
    }
    FUN_141b10fc0(&sub4->m10);
    FUN_141b11250(sub4);
}
}   // namespace f4m_14292b870

// @f4 0x14292b9c0
namespace f4m_14292b9c0 {
class DispatchInterface14292b9c0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14292b9c0_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14292be40();

uint64_t FUN_14292b9c0(uint64_t arg1)
{
    reinterpret_cast<DispatchInterface14292b9c0_c*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface14292b9c0_15*>(arg1)->Invoke();
    return FUN_14292be40();
}
}   // namespace f4m_14292b9c0

// @f4 0x14292b9f0
namespace f4m_14292b9f0 {
class BSGameDataSystemUtility {
public:
    virtual ~BSGameDataSystemUtility();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void DoDestroy();
    void Destroy();
};

// src: PC_PDB_2019 0x14292b9f0
void BSGameDataSystemUtility::Destroy() {
    DoDestroy();
}
}   // namespace f4m_14292b9f0

// @f4 0x14292ba00
namespace f4m_14292ba00 {
class FUN_14292ba00_Object {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Update();

    uint8_t pad[1];
    uint8_t busy;
};

// Runs the update once, ignoring re-entrant calls made while it is running.
void FUN_14292ba00(FUN_14292ba00_Object* object)
{
    if (!object->busy) {
        object->busy = 1;
        object->Update();
        object->busy = 0;
    }
}
}   // namespace f4m_14292ba00

// @f4 0x14292ba30
namespace f4m_14292ba30 {
class DispatchInterface14292ba30_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14292ba30(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x9);
    if (value1 != 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = 1;
    reinterpret_cast<DispatchInterface14292ba30_16*>(arg1)->Invoke();
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = 0;
    return;
}
}   // namespace f4m_14292ba30

// @f4 0x14292ba90
namespace f4m_14292ba90 {
// mov eax, dword ptr [rip -> DAT_146733988]. // src: reasoned name

extern "C" { extern int DAT_146733988; }

int FUN_14292ba90(void)
{
    return DAT_146733988;
}
}   // namespace f4m_14292ba90

// @f4 0x14292baa0
namespace f4m_14292baa0 {
extern unsigned char DAT_146733978[];
extern unsigned char DAT_146733988[];
void FUN_141b41d40(__int64, __int64);
void FUN_141b41e60(__int64, __int64, __int64);

int FUN_14292baa0(__int64 filename)
{
    unsigned char found;
    __int64 arg;
    __int64 target;
    __int64 array;
    __int64 count;
    __int64 zero;
    __int64 begin;
    __int64 end;
    __int64 key;
    __int64 search;
    __int64 shift;
    found = (unsigned char)((unsigned char)0);
    arg = (__int64)(filename);
    target = (__int64)&search;
    if (arg != (__int64)0) {
        if (*(unsigned char*)arg != found) {
            FUN_141b41d40(target, arg);
            array = (__int64)((__int64)(*(__int64*)DAT_146733978));
            count = (unsigned int)((int)(*(int*)DAT_146733988));
            zero = (unsigned int)((unsigned int)0);
            begin = (__int64)(((unsigned int)(count) == (unsigned int)0) ? zero : array);
            end = zero;
            if ((unsigned int)(count) != (unsigned int)0) {
                shift = (__int64)(count << (int)3);
                end = (__int64)(array + shift);
            }
            if (begin != end) {
                key = (__int64)(search);
                do {
                    if ((__int64)*(__int64*)((char*)(begin)) == key) {
                        found = (unsigned char)((unsigned char)1);
                        break;
                    }
                    begin = (__int64)(begin + (__int64)8);
                } while (begin != end);
            }
            target = (__int64)&search;
            FUN_141b41e60(target, end, array);
        }
    }
    return (int)((int)((unsigned int)(found)));
}
}   // namespace f4m_14292baa0

// @f4 0x14292bb30
namespace f4m_14292bb30 {
extern unsigned int DAT_146733988;
extern unsigned __int64 DAT_146733978;
unsigned int FUN_141b41fe0(unsigned __int64);

unsigned int FUN_14292bb30(unsigned int auiArg0)
{
	if ((unsigned int)auiArg0 < DAT_146733988)
	{
	return FUN_141b41fe0(DAT_146733978 + ((unsigned __int64)((unsigned int)auiArg0) * 8));

	}
	return 0;
}
}   // namespace f4m_14292bb30

// @f4 0x14292bb60
namespace f4m_14292bb60 {
extern "C" const char* DAT_1438cbee0[7];

bool FUN_14292bb60(const char* name) {    int found = -1;
    uint32_t i = 0;
    do {
        if (i >= 7) {
            break;
        }
        const char* entry = DAT_1438cbee0[i];
        if (_stricmp(entry, name) == 0) {
            found = i;
        }
        ++i;
    } while (found == -1);
    return found != -1;
}
}   // namespace f4m_14292bb60

// @f4 0x14292bbe0
namespace f4m_14292bbe0 {
bool FUN_14292bb60(void* object);
bool FUN_14292baa0(void* object);

// True when either check holds.
bool FUN_14292bbe0(void* object)
{
    return FUN_14292bb60(object) || FUN_14292baa0(object);
}
}   // namespace f4m_14292bbe0

// @f4 0x14292bc20
namespace f4m_14292bc20 {
extern uint8_t DAT_1438cbf50[];
extern uint8_t DAT_1438cbf60[];
uint64_t FUN_140053f30(uint64_t, uint64_t);

uint8_t FUN_14292bc20(char *argument1)



{

  int64_t value1;

  uint64_t *value2;

  

  if ((argument1 != (char *)0x0) && (*argument1 != '\0')) {

    value2 = (uint64_t *)reinterpret_cast<uintptr_t>(DAT_1438cbf50);

    do {

      value1 = FUN_140053f30((uint64_t)(argument1),(uint64_t)(*value2));

      if (value1 != 0) {

        return 1;

      }

      value2 = value2 + 1;

    } while (value2 != (uint64_t *)reinterpret_cast<uintptr_t>(DAT_1438cbf60));

    return 0;

  }

  return 0;

}
}   // namespace f4m_14292bc20

// @f4 0x14292bca0
namespace f4m_14292bca0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cbee0[];

uint64_t FUN_14292bca0(uint64_t arg1)
{
    if (!(static_cast<uint32_t>(arg1) >= 7)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_1438cbee0) + (static_cast<uint64_t>(static_cast<uint32_t>(arg1)) * 8));
        return value1;
    }
    return reinterpret_cast<uintptr_t>(DAT_142c4bb83);
}
}   // namespace f4m_14292bca0

// @f4 0x14292bcd0
namespace f4m_14292bcd0 {
extern const char* const DAT_1438cbee0[7];
extern const char* const DAT_1438cbf18[7];

const char* FUN_14292bcd0(const char* name)
{
    uint32_t found = 0xffffffff;
    uint32_t i = 0;
    do
    {
        if (i >= 7)
            break;
        if (_stricmp(DAT_1438cbee0[i], name) == 0)
            found = i;
        ++i;
    } while (found == 0xffffffff);
    if (found < 7)
        return DAT_1438cbf18[found];
    return 0;
}
}   // namespace f4m_14292bcd0

// @f4 0x14292bd50
namespace f4m_14292bd50 {
// src: PC_PDB_2019 0x14292bd50
// BSSystemUtilities/BSGameDataSystemUtility.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

class BSFixedString;

namespace BSResource
{
    class LooseFileLocation;
}

class BSGameDataSystemUtility
{
public:
    enum GAMEDATA_STATUS
    {
        GAMEDATA_STATUS_NONE = 0
    };

protected:
    BSGameDataSystemUtility();
    virtual ~BSGameDataSystemUtility();

    bool bBootCheck;
    bool bIsActive;
    bool bNewGameData;
    volatile GAMEDATA_STATUS eGameDataStatus_;
    char cGameDataDir[1055];
    unsigned int _TotalModSpaceKB;
    unsigned int uiErrNeedSizeKB;
    const char** pcCacheDrivePartitionPrefixesA;
    unsigned int uiNumCacheDrivePartitions;
    unsigned int uiAppType;
    unsigned int uiAttributes;
    char cModsStagingDirectory[260];
    char cTempDownloadDirectory[260];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> PatchFiles;
    bool bPatchBoot;
    bool DLCNewlyInstalled;
    unsigned int UnreservedDLCLocationsIndex;
    BSResource::LooseFileLocation* DLCLocations[7];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> DLCArchives;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> DLCMasterFilesAndPlugins;
};

BSGameDataSystemUtility::BSGameDataSystemUtility()
    : bBootCheck(false), bIsActive(false), bNewGameData(false), eGameDataStatus_(GAMEDATA_STATUS_NONE), _TotalModSpaceKB(0),
      uiErrNeedSizeKB(0), pcCacheDrivePartitionPrefixesA(0), uiNumCacheDrivePartitions(0), uiAppType(0), uiAttributes(0),
      bPatchBoot(false), DLCNewlyInstalled(false), UnreservedDLCLocationsIndex(0)
{
    cGameDataDir[0] = 0;
    cModsStagingDirectory[0] = 0;
    cTempDownloadDirectory[0] = 0;
    BSResource::LooseFileLocation** ppLocation = DLCLocations;
    BSResource::LooseFileLocation** ppEnd = ppLocation + 7;
    for (; ppLocation != ppEnd; ++ppLocation)
        *ppLocation = 0;
}
}   // namespace f4m_14292bd50

// @f4 0x14292be40
namespace f4m_14292be40 {
extern const char DAT_142c6d3b8[];
extern const char* DAT_1438cbed8;
extern BSTArrayHeapAllocator DAT_146733978;
extern unsigned DAT_146733988;

struct BSFixedString
{
    ~BSFixedString();

    void* data;
};

// BSResource::Stream interface.  src: PDB 1.10.155
struct Stream
{
    virtual void dtr_StreamBase(int flags) = 0;
    virtual int DoOpen() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual int DoRead(void* buffer, uint32_t size, uint64_t* bytesRead) = 0;

    uint32_t uiTotalSize;
    long uiFlags;
};

struct AutoScrapBuffer
{
    void* pPtr;
};

struct StreamPtr
{
    Stream* pPtr;
};

void FUN_141b0ecc0(AutoScrapBuffer* buffer, uint64_t size, uint64_t alignment);
void FUN_141b0ed40(AutoScrapBuffer* buffer);
uint32_t FUN_141b7d440(const char* filename, StreamPtr* out, bool flag, void* location);
void FUN_140172f50(char* buffer, const char* delimiters, void* outArray, bool flag);

static inline void AddRef(long* flags)
{
    long old;
    do
    {
        old = *flags;
    } while (_InterlockedCompareExchange(flags, old | 0xe, old) != old);
}

void FUN_14292be40()
{
    BSFixedString* pBuffer = (BSFixedString*)DAT_146733978.data;
    if (pBuffer != nullptr)
    {
        uint32_t n = DAT_146733988;
        if (n != 0)
        {
            uint64_t iSize = n;
            do
            {
                pBuffer->~BSFixedString();
                ++pBuffer;
                --iSize;
            } while (iSize != 0);
        }
        DAT_146733978.Deallocate();
        DAT_146733988 = 0;
    }

    StreamPtr spstream;
    spstream.pPtr = nullptr;
    if (FUN_141b7d440(DAT_1438cbed8, &spstream, false, nullptr) == 0)
    {
        Stream* pPtr = spstream.pPtr;
        AddRef(&pPtr->uiFlags);

        if (pPtr->DoOpen() == 0)
        {
            uint32_t uiTotalSize = spstream.pPtr->uiTotalSize;
            if (uiTotalSize != 0)
            {
                uint64_t bytesread;
                unsigned sizePlusOne = uiTotalSize + 1;
                AutoScrapBuffer buff;
                FUN_141b0ecc0(&buff, sizePlusOne, 8);
                bytesread = 0;
                char* buffer = (char*)buff.pPtr;
                if ((spstream.pPtr->uiFlags & 1) == 0 &&
                    spstream.pPtr->DoRead(buffer, uiTotalSize, &bytesread) == 0 && bytesread == uiTotalSize)
                {
                    buffer[uiTotalSize] = 0;
                    _strlwr_s(buffer, sizePlusOne);
                    FUN_140172f50(buffer, DAT_142c6d3b8, &DAT_146733978, false);
                }
                FUN_141b0ed40(&buff);
            }
        }
    }

    if (spstream.pPtr != nullptr)
    {
        Stream* pPtr = spstream.pPtr;
        long flags = pPtr->uiFlags;
        long previous;
        long desired;
        do
        {
            previous = flags;
            desired = flags - 0x1000;
            flags = _InterlockedCompareExchange(&pPtr->uiFlags, desired, flags);
        } while (flags != previous);

        if ((desired & 0xfffff000) == 0)
            pPtr->dtr_StreamBase(1);
    }
}
}   // namespace f4m_14292be40

// @f4 0x14292bfd0
namespace f4m_14292bfd0 {
extern const char* DAT_1438cbee0[];
extern int (*DAT_142c18038)(const char*, const char*);

int FUN_14292bfd0(const char* name)
{
    int result = -1;
    const char* target = name;
    const char** table = DAT_1438cbee0;
    uint32_t index = 0;
    do
    {
        if (index >= 7)
            break;
        if (DAT_142c18038(table[index], target) == 0)
            result = (int)index;
        ++index;
    } while (result == -1);
    return result;
}
}   // namespace f4m_14292bfd0
