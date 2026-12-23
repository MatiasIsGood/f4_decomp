// src/f4staging/f4blk_142920000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <algorithm>

// @f4 0x14292a150
namespace f4m_14292a150 {
// A small record whose string field is copied in from a caller-supplied source.
struct NameRecord {
    int count;        // +0x00
    int capacity;     // +0x04
    int flags;        // +0x08
    char name[0x20];  // +0x0c

    NameRecord* FUN_14292a150(const char* source);
};

NameRecord* NameRecord::FUN_14292a150(const char* source) {
    capacity = 0x2c;
    flags = 1;
    count = 1;
    name[0] = '\0';
    if (source)
        strcpy_s(name, sizeof(name), source);
    return this;
}
}   // namespace f4m_14292a150

// @f4 0x14292a210
namespace f4m_14292a210 {
struct Version_14292a210 {
    uint32_t major;  // 00
    uint32_t minor;  // 04
    uint32_t patch;  // 08
};

// Initializes to 1.12.2.
Version_14292a210* FUN_14292a210(Version_14292a210* version)
{
    version->minor = 12;
    version->patch = 2;
    version->major = 1;
    return version;
}
}   // namespace f4m_14292a210

// @f4 0x14292a230
namespace f4m_14292a230 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace f4m_14292a230

// @f4 0x14292a2a0
namespace f4m_14292a2a0 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords_14292a2a0(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace f4m_14292a2a0

// @f4 0x14292a330
namespace f4m_14292a330 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords_14292a330(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace f4m_14292a330

// @f4 0x14292a3a0
namespace f4m_14292a3a0 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords_14292a3a0(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace f4m_14292a3a0

// @f4 0x14292a430
namespace f4m_14292a430 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}
}   // namespace f4m_14292a430

// @f4 0x14292a4f0
namespace f4m_14292a4f0 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords_14292a4f0(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}
}   // namespace f4m_14292a4f0

// @f4 0x14292a5b0
namespace f4m_14292a5b0 {
// src: PC_PDB_2019 0x14292a5b0

inline void BSByteSwap(char* p)
{
    std::swap(p[0], p[3]);
    std::swap(p[1], p[2]);
}

class BSSystemMonitorMessage
{
public:
    unsigned int uiMessageType;      // 0x00
    unsigned int uiMessageSize;      // 0x04
    unsigned int uiMessageFlags;     // 0x08
};

class BSSystemMonitorMessageVRAMAllocation : public BSSystemMonitorMessage
{
public:
    enum OBJECT_TYPE
    {
        OBJECT_TYPE_NONE = 0
    };

protected:
    void DoEndianConvert();

    char          cObjectName[64];              // 0x0c
    OBJECT_TYPE   eObjectType;                  // 0x4c
    unsigned int  uiObjectEffectiveAddress;     // 0x50
    unsigned int  uiObjectOffsetAddress;        // 0x54
    unsigned int  uiObjectAlignment;            // 0x58
    unsigned int  uiObjectSize;                 // 0x5c
};

void BSSystemMonitorMessageVRAMAllocation::DoEndianConvert()
{
    BSByteSwap((char*)&uiMessageType);
    BSByteSwap((char*)&uiMessageSize);
    BSByteSwap((char*)&uiMessageFlags);
    BSByteSwap((char*)&eObjectType);
    BSByteSwap((char*)&uiObjectEffectiveAddress);
    BSByteSwap((char*)&uiObjectOffsetAddress);
    BSByteSwap((char*)&uiObjectAlignment);
    BSByteSwap((char*)&uiObjectSize);
}
}   // namespace f4m_14292a5b0

// @f4 0x14292a6d0
namespace f4m_14292a6d0 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf4Dwords_14292a6d0(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
}
}   // namespace f4m_14292a6d0

// @f4 0x14292a760
namespace f4m_14292a760 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf5Dwords_14292a760(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
}
}   // namespace f4m_14292a760

// @f4 0x14292a820
namespace f4m_14292a820 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf6Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
    std::swap(bytes[20], bytes[23]);
    std::swap(bytes[21], bytes[22]);
}
}   // namespace f4m_14292a820

// @f4 0x14292a900
namespace f4m_14292a900 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf7Dwords(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
    std::swap(bytes[12], bytes[15]);
    std::swap(bytes[13], bytes[14]);
    std::swap(bytes[16], bytes[19]);
    std::swap(bytes[17], bytes[18]);
    std::swap(bytes[20], bytes[23]);
    std::swap(bytes[21], bytes[22]);
    std::swap(bytes[24], bytes[27]);
    std::swap(bytes[25], bytes[26]);
}
}   // namespace f4m_14292a900

// @f4 0x14292aa00
namespace f4m_14292aa00 {
namespace endian_record {
struct Record {
    uint32_t prefix[3];
    uint8_t payload[256];
    uint32_t trailingWord;
    uint64_t trailingValues[4];
};

template<class T>
void ReverseBytes(T& field) {
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&field);
    for (unsigned i = 0; i < sizeof(T) / 2; ++i) {
        std::swap(bytes[i], bytes[sizeof(T) - 1 - i]);
    }
}
}

// src: reasoned from reversing each 32- and 64-bit field around the byte payload.
void SwapRecordEndianness(endian_record::Record* record) {
    using endian_record::ReverseBytes;
    ReverseBytes(record->prefix[0]);
    ReverseBytes(record->prefix[1]);
    ReverseBytes(record->prefix[2]);
    ReverseBytes(record->trailingWord);
    ReverseBytes(record->trailingValues[0]);
    ReverseBytes(record->trailingValues[1]);
    ReverseBytes(record->trailingValues[2]);
    ReverseBytes(record->trailingValues[3]);
}
}   // namespace f4m_14292aa00

// @f4 0x14292ac90
namespace f4m_14292ac90 {
// src: REASONED reverses the byte order of each selected 32-bit word in place.
void ReverseByteOrderOf3Dwords_14292ac90(uint8_t* bytes) {
    std::swap(bytes[0], bytes[3]);
    std::swap(bytes[1], bytes[2]);
    std::swap(bytes[4], bytes[7]);
    std::swap(bytes[5], bytes[6]);
    std::swap(bytes[8], bytes[11]);
    std::swap(bytes[9], bytes[10]);
}
}   // namespace f4m_14292ac90

// @f4 0x14292ad00
namespace f4m_14292ad00 {
static inline void SwapBytes_14292ad00(uint8_t* a, uint8_t* b)
{
    uint8_t temp = *a;
    *a = *b;
    *b = temp;
}

void FUN_14292ad00(uint8_t* data)
{
    SwapBytes_14292ad00(&data[0], &data[3]);
    SwapBytes_14292ad00(&data[1], &data[2]);
    SwapBytes_14292ad00(&data[4], &data[7]);
    SwapBytes_14292ad00(&data[5], &data[6]);
    SwapBytes_14292ad00(&data[8], &data[11]);
    SwapBytes_14292ad00(&data[9], &data[10]);
    SwapBytes_14292ad00(&data[16], &data[19]);
    SwapBytes_14292ad00(&data[17], &data[18]);
    SwapBytes_14292ad00(&data[24], &data[27]);
    SwapBytes_14292ad00(&data[25], &data[26]);
    SwapBytes_14292ad00(&data[32], &data[35]);
    SwapBytes_14292ad00(&data[33], &data[34]);
}
}   // namespace f4m_14292ad00

// @f4 0x14292ade0
namespace f4m_14292ade0 {
struct ByteSwapTarget_14292ade0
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
    uint8_t unk14;   
    uint8_t unk15;   
    uint8_t unk16;   
    uint8_t unk17;   
    uint8_t unk18;   
    uint8_t unk19;   
    uint8_t unk1A;   
    uint8_t unk1B;   
    uint8_t unk1C;   
    uint8_t unk1D;   
    uint8_t unk1E;   
    uint8_t unk1F;   
    uint8_t unk20;   
    uint8_t unk21;   
    uint8_t unk22;   
    uint8_t unk23;   
    uint8_t unk24;   
    uint8_t unk25;   
    uint8_t unk26;   
    uint8_t unk27;   
    uint8_t unk28;   
    uint8_t unk29;   
    uint8_t unk2A;   
    uint8_t unk2B;   
    uint8_t unk2C;   
    uint8_t unk2D;   
    uint8_t unk2E;   
    uint8_t unk2F;   
    uint8_t unk30;   
    uint8_t unk31;   
    uint8_t unk32;   
    uint8_t unk33;   
    uint8_t unk34;   
    uint8_t unk35;   
    uint8_t unk36;   
    uint8_t unk37;   
    uint8_t unk38;   
    uint8_t unk39;   
    uint8_t unk3A;   
    uint8_t unk3B;   
    uint8_t unk3C;   
    uint8_t unk3D;   
    uint8_t unk3E;   
    uint8_t unk3F;   
    uint8_t unk40;   
    uint8_t unk41;   
    uint8_t unk42;   
    uint8_t unk43;   
    uint8_t unk44;   
    uint8_t unk45;   
    uint8_t unk46;   
    uint8_t unk47;   
    uint8_t unk48;   
    uint8_t unk49;   
    uint8_t unk4A;   
    uint8_t unk4B;   
    uint8_t unk4C;   
    uint8_t unk4D;   
    uint8_t unk4E;   
    uint8_t unk4F;   
    uint8_t unk50;   
    uint8_t unk51;   
    uint8_t unk52;   
    uint8_t unk53;   
};

static inline void SwapBytes_14292ade0(uint8_t& a, uint8_t& b)
{
    uint8_t temp = a;
    a = b;
    b = temp;
}

void FUN_14292ade0(ByteSwapTarget_14292ade0* target)
{
    SwapBytes_14292ade0(target->unk00, target->unk03);
    SwapBytes_14292ade0(target->unk01, target->unk02);
    SwapBytes_14292ade0(target->unk04, target->unk07);
    SwapBytes_14292ade0(target->unk05, target->unk06);
    SwapBytes_14292ade0(target->unk08, target->unk0B);
    SwapBytes_14292ade0(target->unk09, target->unk0A);
    SwapBytes_14292ade0(target->unk4C, target->unk4F);
    SwapBytes_14292ade0(target->unk4D, target->unk4E);
    SwapBytes_14292ade0(target->unk50, target->unk53);
    SwapBytes_14292ade0(target->unk51, target->unk52);
}
}   // namespace f4m_14292ade0

// @f4 0x14292aea0
namespace f4m_14292aea0 {
// Byte-swapped file header: three dwords at the start and one at +0x10c.  src: reasoned layout (swap offsets)
struct SwappedHeader14292aea0 {
    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint8_t unk0C[0x100];
    uint8_t count[4];
};

inline void SwapBytes(uint8_t& first, uint8_t& second)
{
    uint8_t temp = first;
    first = second;
    second = temp;
}

inline void SwapDword(uint8_t* bytes)
{
    SwapBytes(bytes[0], bytes[3]);
    SwapBytes(bytes[1], bytes[2]);
}

// src: reasoned name (reverses the byte order of the header's four dword fields in place)
void SwappedHeader_SwapByteOrder_14292aea0(SwappedHeader14292aea0* header)
{
    SwapDword(header->magic);
    SwapDword(header->version);
    SwapDword(header->size);
    SwapDword(header->count);
}
}   // namespace f4m_14292aea0

// @f4 0x14292af50
namespace f4m_14292af50 {
// Byte-swapped file header: three dwords at the start and one at +0x10c.  src: reasoned layout (swap offsets)
struct SwappedHeader14292af50 {
    uint8_t magic[4];
    uint8_t version[4];
    uint8_t size[4];
    uint8_t unk0C[0x100];
    uint8_t count[4];
};

inline void SwapBytes_14292af50(uint8_t& first, uint8_t& second)
{
    uint8_t temp = first;
    first = second;
    second = temp;
}

inline void SwapDword_14292af50(uint8_t* bytes)
{
    SwapBytes_14292af50(bytes[0], bytes[3]);
    SwapBytes_14292af50(bytes[1], bytes[2]);
}

// src: reasoned name (reverses the byte order of the header's four dword fields in place)
void SwappedHeader_SwapByteOrder_14292af50(SwappedHeader14292af50* header)
{
    SwapDword_14292af50(header->magic);
    SwapDword_14292af50(header->version);
    SwapDword_14292af50(header->size);
    SwapDword_14292af50(header->count);
}
}   // namespace f4m_14292af50
