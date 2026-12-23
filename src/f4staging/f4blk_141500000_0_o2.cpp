// src/f4staging/f4blk_141500000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141500280
namespace f4m_141500280 {
struct Part;
int FUN_1415005a0(Part* part);

// An object with an optional part at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Part* part;

    int FUN_141500280();
};

// Hands the part on when there is one.
int Owner::FUN_141500280()
{
    if (part)
        return FUN_1415005a0(part);
    return 0;
}
}   // namespace f4m_141500280

// @f4 0x1415002a0
namespace f4m_1415002a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* FUN_1415002a0(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_1415002a0

// @f4 0x1415002b0
namespace f4m_1415002b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* FUN_1415002b0(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_1415002b0

// @f4 0x1415002c0
#pragma push_macro("HK_CLASS_ZERO_DEFAULT")
namespace f4m_1415002c0 {
// src: Havok SDK (hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

#define HK_CLASS_ZERO_DEFAULT -2

extern const char DAT_142dbc660[];   // hkClass zero-default storage

class hkClassEnum;
class hkCustomAttributes;

// src: PC_PDB_2019 (hkClassMember, 40 bytes)
class hkClassMember
{
public:
    const char* m_name;                    // 00
    const class hkClass* m_class;          // 08
    const hkClassEnum* m_enum;             // 10
    unsigned char m_type;                  // 18
    unsigned char m_subtype;               // 19
    short m_cArraySize;                    // 1a
    unsigned short m_flags;                // 1c
    unsigned short m_offset;               // 1e
    const hkCustomAttributes* m_attributes;   // 20
};

// src: PC_PDB_2019 (hkClass, 80 bytes)
class hkClass
{
public:
    int getNumMembers() const;
    hkResult retrieveMember(int memberIndex, const void*& defaultOut, const hkClassMember*& memberOut) const;

    const char* m_name;                       // 00
    const hkClass* m_parent;                  // 08
    int m_objectSize;                         // 10
    int m_numImplementedInterfaces;           // 14
    const hkClassEnum* m_declaredEnums;       // 18
    int m_numDeclaredEnums;                   // 20
    const hkClassMember* m_declaredMembers;   // 28
    int m_numDeclaredMembers;                 // 30
    const void* m_defaults;                   // 38
    const hkCustomAttributes* m_attributes;   // 40
    unsigned int m_flags;                     // 48
    int m_describedVersion;                   // 4c
};

static inline const void* getDefaultPtr(const void* defaults, int offset)
{
    if (offset == HK_CLASS_ZERO_DEFAULT)
        return DAT_142dbc660;
    return static_cast<const char*>(defaults) + offset;
}

// src: PC_PDB_2019 0x1415002c0
hkResult hkClass::retrieveMember(int memberIndex, const void*& defaultOut, const hkClassMember*& memberOut) const
{
    int localIndex = memberIndex - getNumMembers();
    const hkClass* c = this;
    while (c)
    {
        localIndex += c->m_numDeclaredMembers;
        if (localIndex >= 0)
        {
            if (c->m_defaults)
            {
                int defaultOffset = static_cast<const int*>(c->m_defaults)[localIndex];
                if (defaultOffset >= 0 || defaultOffset == HK_CLASS_ZERO_DEFAULT)
                {
                    defaultOut = getDefaultPtr(c->m_defaults, defaultOffset);
                    memberOut = &c->m_declaredMembers[localIndex];
                    return HK_SUCCESS;
                }
            }
            return HK_FAILURE;
        }
        c = c->m_parent;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1415002c0
#pragma pop_macro("HK_CLASS_ZERO_DEFAULT")

// @f4 0x1415003e0
namespace f4m_1415003e0 {
struct ScriptReference;

struct ScriptDispatcher
{
    virtual ~ScriptDispatcher();
    virtual void Reset();
    virtual void Resolve(ScriptReference* reference, uint32_t index);
};

struct ThreadScriptState
{
    uint64_t executionState[11];
    ScriptDispatcher* dispatcher;
};

struct ScriptReference
{
    void* type;
    uint16_t flags;
    uint16_t index;
};

extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);

void FUN_1415003e0(ScriptReference* reference, uintptr_t fallbackIndex)
{
    const uint16_t index = reference->index;
    if (index != UINT16_MAX)
        fallbackIndex = index;

    ThreadScriptState* thread = static_cast<ThreadScriptState*>(TlsGetValue(DAT_145b02960));
    thread->dispatcher->Resolve(reference, static_cast<uint32_t>(fallbackIndex));
}
}   // namespace f4m_1415003e0

// @f4 0x141500450
namespace f4m_141500450 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkCrcStreamWriterUnsignedInt3988292384; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkCrcStreamWriterUnsignedInt3988292384(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141500450

// @f4 0x1415004b0
namespace f4m_1415004b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1415004b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1415004b0

// @f4 0x1415005a0
namespace f4m_1415005a0 {
struct Entry_1415005a0 {
    uint64_t key;        
    uint64_t unk08;      
    uint64_t unk10;      
};

struct EntryArray_1415005a0 {
    Entry_1415005a0* items; 
    int32_t count;          
};

int FUN_141654840(uint64_t key, void* context);

Entry_1415005a0* FUN_1415005a0(EntryArray_1415005a0* array, void* context)
{
    int index = 0;
    if (array->count > 0)
    {
        do
        {
            uint64_t itemOffset = (uint64_t)index * sizeof(Entry_1415005a0);
            char* itemBase = (char*)array->items;
            if (FUN_141654840(*(uint64_t*)(itemBase + itemOffset), context) == 0)
                return (Entry_1415005a0*)((char*)&array->items[index] + 8);
            ++index;
        } while (index < array->count);
    }
    return 0;
}
}   // namespace f4m_1415005a0

// @f4 0x141500680
namespace f4m_141500680 {
// src: reasoned layout: a tagged value (kind 0x18 holds a 32-bit value)
struct Tagged_141500680 {
    unsigned int kind;   // 00
    unsigned int unk04;  // 04
    void* unk08;         // 08
    int value;           // 10
    unsigned int unk14;  // 14
    void* extra;         // 18
};

// src: reasoned; sets kind 0x18 with a 32-bit value and the extra pointer. Name unknown.
void FUN_141500680(Tagged_141500680* tagged, int value, void* extra)
{
    tagged->kind = 0x18;
    tagged->value = value;
    tagged->extra = extra;
}
}   // namespace f4m_141500680

// @f4 0x141500690
namespace f4m_141500690 {
// src: reasoned layout: a tagged value (kind 0x14 holds a 64-bit value)
struct Tagged_141500690 {
    unsigned int kind;   // 00
    unsigned int unk04;  // 04
    void* unk08;         // 08
    void* value;         // 10
    void* extra;         // 18
};

// src: reasoned; sets kind 0x14 with a pointer-sized value and the extra pointer. Name unknown.
void FUN_141500690(Tagged_141500690* tagged, void* value, void* extra)
{
    tagged->kind = 0x14;
    tagged->value = value;
    tagged->extra = extra;
}
}   // namespace f4m_141500690

// @f4 0x1415006a0
namespace f4m_1415006a0 {
// Havok 2014 class-member support types (hkClass.obj).

enum hkResultEnum  // src: PDB 1.10.155
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult  // src: PDB 1.10.155
{
    hkResultEnum m_enum;
};

// Storage large enough for the widest class member type (16 ints = 64 bytes).
union hkTypedUnionStorage  // src: PDB 1.10.155
{
    bool m_bool;
    char m_char;
    int m_int32;
    unsigned int m_uint32;
    __int64 m_int64;
    unsigned __int64 m_uint64;
    float m_float;
    float m_float4[4];
    float m_float12[12];
    float m_float16[16];
    int m_maxSize[16];
};

struct hkTypedUnion  // src: PDB 1.10.155
{
    hkResult* setSimple(hkResult* result, const void* orig, int type);

    int m_type;
    __declspec(align(16)) hkTypedUnionStorage m_elem;
};

struct hkClassMemberTypeProperties  // src: PDB 1.10.155
{
    unsigned char m_type;
    char m_pad[7];
    const char* m_name;
    __int16 m_size;
    __int16 m_align;
};

hkClassMemberTypeProperties* FUN_1417c5180(int type);  // hkClassMember::getClassMemberTypeProperties  // src: PDB 1.10.155
void* FUN_1416550a0(void* dst, const void* src, int size);  // hkString::memCpy  // src: PDB 1.10.155

// hkTypedUnion::setSimple
hkResult* hkTypedUnion::setSimple(hkResult* result, const void* orig, int type)
{
    const hkClassMemberTypeProperties* properties = FUN_1417c5180(type);

    if (properties->m_size <= 0x40u)
    {
        m_type = type;
        FUN_1416550a0(&m_elem, orig, properties->m_size);
        result->m_enum = HK_SUCCESS;
    }
    else
    {
        result->m_enum = HK_FAILURE;
    }
    return result;
}
}   // namespace f4m_1415006a0

// @f4 0x1415007d0
namespace f4m_1415007d0 {
// src: reasoned; the global at 0x145b02b90 is an object whose vtable slots 4 and 5 hand out defaults
class DefaultProvider_145b02b90 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04();
    virtual void* Slot05();
};

extern DefaultProvider_145b02b90* DAT_145b02b90;

// src: reasoned layout: an optional pointer at +8
struct Holder_1415007d0 {
    void* unk00;  // 00
    void* value;  // 08
};

// src: reasoned; the +8 pointer, or the global provider's slot 5 default when it is null. Name unknown.
void* FUN_1415007d0(const Holder_1415007d0* holder)
{
    void* value = holder->value;
    if (!value) {
        return DAT_145b02b90->Slot05();
    }
    return value;
}
}   // namespace f4m_1415007d0

// @f4 0x1415007f0
namespace f4m_1415007f0 {
// src: reasoned; the global at 0x145b02b90 is an object whose vtable slots 4 and 5 hand out defaults
class DefaultProvider_145b02b90 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04();
    virtual void* Slot05();
};

extern DefaultProvider_145b02b90* DAT_145b02b90;

// src: reasoned layout: an optional pointer at +0x10
struct Holder_1415007f0 {
    void* unk00;  // 00
    void* unk08;  // 08
    void* value;  // 10
};

// src: reasoned; the +0x10 pointer, or the global provider's slot 4 default when it is null. Name unknown.
void* FUN_1415007f0(const Holder_1415007f0* holder)
{
    void* value = holder->value;
    if (!value) {
        return DAT_145b02b90->Slot04();
    }
    return value;
}
}   // namespace f4m_1415007f0

// @f4 0x141500bd0
namespace f4m_141500bd0 {
struct QueryParams {
    float values[6];
};

struct NavTarget;
struct NavGuard {
    uint8_t unk00[0x10];
    NavTarget* target;
    uint64_t unk18;
};

struct NavOwner;
NavGuard* FUN_1417c9470(NavGuard* guard, NavOwner* owner);
void FUN_1417c96a0(NavGuard* guard);
void* FUN_141500810(NavTarget* target, void* request, QueryParams params);

struct NavOwner {
    void* FUN_141500bd0(void* request, const QueryParams& params);
};

// Runs the query on the guarded navmesh target.
void* NavOwner::FUN_141500bd0(void* request, const QueryParams& params) {
    NavGuard guard;
    void* result = FUN_141500810(FUN_1417c9470(&guard, this)->target, request, params);
    FUN_1417c96a0(&guard);
    return result;
}
}   // namespace f4m_141500bd0

// @f4 0x141500c30
namespace f4m_141500c30 {
// FUN_141500c30
//
// Reads a staged block if it was cooked by this build, and reads the source
// through a stream if it was not.  A block counts as cooked when it carries this
// build's two tags, its tag matches the tag data and its version string is the
// Havok version this executable was built with; the staged read is then taken
// directly out of the block.  Anything else - including a staged read that finds
// nothing - opens the source as a stream and reads it from there.

// The block this reads: cooked data, tagged so a mismatched build is not read.
struct StagedBlock
{
    uint32_t magic00;     // 0x00  this build's block tag
    uint32_t magic04;     // 0x04  this build's block version tag
    uint8_t gap08[8];     // 0x08
    uint32_t tag10;       // 0x10  compared against the tag data
    uint8_t gap14[0x14];  // 0x14
    char version28[0x10]; // 0x28  compared against the Havok version
};

// The header prepared for a block read.
struct StagedHeader
{
    uint32_t magic00;     // 0x00
    uint32_t magic04;     // 0x04
    uint8_t gap08[0x20];  // 0x08
    uint8_t flag28;       // 0x28
    uint8_t gap2C[0xC];   // 0x2C
    uint32_t field38;     // 0x38
    uint8_t gap3C[4];     // 0x3C
};

// Where the source is read from, as it arrives: its head is read as one
// sixteen-byte vector, and one callee reads the second word of that vector as the
// source's own device, when the source brings one.
struct StreamSource
{
    float values00[4]; // 0x00
    double value10;    // 0x10
};

// The reader's copy of the source: the same contents, on a sixteen-byte boundary.
struct __declspec(align(16)) OpenedSource
{
    __m128 unit00;   // 0x00
    double value10;  // 0x10
};

// The stream itself: it answers through its own table and reads through a device.
// It sits on a sixteen-byte boundary in the frame.
struct __declspec(align(16)) Stream
{
    void* table00;    // 0x00
    uint32_t state08; // 0x08
    void* device10;   // 0x10  what the read goes through
    uint32_t gap18;   // 0x18
};

const uint32_t kBlockMagic = 0x57e0e057;   // a block cooked by this build
const uint32_t kBlockTag = 0x10c0c010;     // the matching version tag

// The four tag bytes a cooked block's tag is compared against.
extern const char DAT_143830bfc;

// Fills and compares memory.  Both are reached through their own wrappers, so the
// sizes are 32-bit.
void FUN_1416550c0(void* destination, int fill, uint32_t size);
int FUN_141655100(const void* left, const void* right, uint32_t size);

// Zero if the two strings hold the same characters.
int FUN_141654840(const char* left, const char* right);

// The Havok version this executable was built with.
const char* FUN_1417f9e30();

// The source's own stream device, or the one the running context supplies.
void* FUN_1415007d0(StreamSource* source);

// Takes the staged entry for a block out of the block itself.
void* FUN_141501ea0(void* entry, StagedBlock* block, void* device);

// Reads an index of a cooked block out of it.
void* FUN_14174a0e0(StagedBlock* block, int index, int flag);

// Opens a stream over a block, and closes it again.  Opening hands back the
// stream the read goes through; the source is not passed to it, only read from.
Stream* FUN_1417c9510(Stream* stream, StagedBlock* block, int index);
void FUN_1417c96a0(Stream* stream);

// Reads a stream, working out from it which format it holds.
void* FUN_141500810(void* device, void* format, const OpenedSource* source);

void* FUN_141500c30(StagedBlock* block, int index, void* format, StreamSource* source)
{
    StagedHeader header;

    FUN_1416550c0(&header, -1, sizeof(header));
    header.magic00 = kBlockMagic;
    header.magic04 = kBlockTag;
    header.flag28 = 0;
    header.field38 = 0;

    if (block->magic00 == kBlockMagic && block->magic04 == kBlockTag &&
        FUN_141655100(&block->tag10, &DAT_143830bfc, sizeof(block->tag10)) == 0 &&
        FUN_141654840(block->version28, FUN_1417f9e30()) == 0) {
        void* staged;
        void* entry = FUN_141501ea0(&staged, block, FUN_1415007d0(source));
        if (*(const uint8_t*)entry != 0) {
            return FUN_14174a0e0(block, index, 0);
        }
    }

    OpenedSource opened;
    opened.unit00 = _mm_loadu_ps(source->values00);
    opened.value10 = source->value10;

    Stream stream;

    Stream* reading = FUN_1417c9510(&stream, block, index);
    void* read = FUN_141500810(reading->device10, format, &opened);
    FUN_1417c96a0(&stream);

    return read;
}
}   // namespace f4m_141500c30

// @f4 0x141500d60
namespace f4m_141500d60 {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual hkBool isOk() const;
};

class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkObjectResource;

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl();
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkUint32 m_count;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() {
        hkDataObjectImpl* p = m_impl;
        if (p) {
            p->m_externalCount--;
            if (--p->m_count == 0) {
                delete p;
            }
        }
    }
};

struct hkDataWorldDict {
    hkUint8 m_pad[0x118];
    hkDataWorldDict();
    virtual ~hkDataWorldDict();
    virtual void v1();
    virtual void v2();
    virtual hkDataObject getContents() const;
};

namespace hkDataObjectUtil {
    hkObjectResource* toObjectWithRegistry(const hkDataObject& obj, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, unsigned int flags);
}

namespace hkString {
    int strCmp(const char* a, const char* b);
}

struct hkLayoutRules {
    hkUint8 m_bytesInPointer;
    hkUint8 m_littleEndian;
    hkUint8 m_reusePaddingOptimization;
    hkUint8 m_emptyBaseClassOptimization;
};

namespace hkSerializeUtil {
    struct ErrorDetails {
        int id;
        int m_pad;
        hkStringPtr defaultMessage;
        inline void raise(int errId, const char* msg) {
            if (id == 0) {
                id = errId;
                defaultMessage = msg;
            }
        }
    };
    struct FormatDetails {
        int m_formatType;
        int m_formatVersion;
        hkStringPtr m_version;
        hkLayoutRules m_layoutRules;
        hkUint32 m_pad14;
        hkArray<hkUint16> m_extra;
    };
    void detectFormat(hkStreamReader* sr, FormatDetails& detailsOut, ErrorDetails* errorOut);
}

struct LoadOptions24 {
    hkUint8 m_flags;
    hkUint8 m_pad[0x17];
};

struct VersionHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual hkObjectResource* load(hkStreamReader* sr, const hkSerializeUtil::FormatDetails* details, hkSerializeUtil::ErrorDetails* errorOut);
};

#pragma warning(disable: 4190)
extern "C" const hkClassNameRegistry* FUN_1415007d0(const LoadOptions24* opts);
extern "C" const hkTypeInfoRegistry* FUN_1415007f0(const LoadOptions24* opts);
extern "C" hkResult FUN_1415021b0(hkStreamReader* sr, hkDataWorldDict* world, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* reg);
extern "C" hkResult FUN_141502390(hkStreamReader* sr, hkDataWorldDict* world, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* reg);
extern "C" hkObjectResource* FUN_141502a60(hkStreamReader* sr, const hkSerializeUtil::FormatDetails* details, hkSerializeUtil::ErrorDetails* err, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, LoadOptions24 opts);

extern "C" hkLayoutRules DAT_143830bfc;
extern "C" int DAT_142dc9b40;
extern "C" VersionHandler* DAT_145b07088;

extern "C" hkObjectResource* FUN_141500d60(hkStreamReader* sr, hkSerializeUtil::ErrorDetails* errorOut, const LoadOptions24* options) {
    if (!sr) {
        if (errorOut) {
            errorOut->raise(1, "Stream pointer is null");
        }
        return 0;
    }
    if (!sr->isOk()) {
        if (errorOut) {
            errorOut->raise(1, "Stream is not ok");
        }
        return 0;
    }

    const hkClassNameRegistry* classReg = FUN_1415007d0(options);
    const hkTypeInfoRegistry* typeReg = FUN_1415007f0(options);

    hkSerializeUtil::FormatDetails details;
    hkSerializeUtil::detectFormat(sr, details, errorOut);

    switch (details.m_formatType) {
    case 2:
        if (details.m_layoutRules.m_bytesInPointer == DAT_143830bfc.m_bytesInPointer &&
            details.m_layoutRules.m_littleEndian == DAT_143830bfc.m_littleEndian &&
            details.m_layoutRules.m_reusePaddingOptimization == DAT_143830bfc.m_reusePaddingOptimization &&
            details.m_layoutRules.m_emptyBaseClassOptimization == DAT_143830bfc.m_emptyBaseClassOptimization &&
            details.m_version.cString() != 0 &&
            hkString::strCmp(details.m_version.cString(), "hk_2014.1.0-r1") == 0 &&
            details.m_formatVersion == DAT_142dc9b40) {
            return FUN_141502a60(sr, &details, errorOut, classReg, typeReg, *options);
        } else if (options->m_flags & 1) {
            if (errorOut) {
                errorOut->raise(4, "Packfile required versioning but versioning not supported in this context.");
            }
            return 0;
        } else {
            return DAT_145b07088->load(sr, &details, errorOut);
        }
    case 3:
        return DAT_145b07088->load(sr, &details, errorOut);
    case 4: {
        hkDataWorldDict world;
        if (FUN_1415021b0(sr, &world, errorOut, classReg) == HK_SUCCESS) {
            return hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg, 1);
        }
        return 0;
    }
    case 5: {
        hkDataWorldDict world;
        if (FUN_141502390(sr, &world, errorOut, classReg) == HK_SUCCESS) {
            return hkDataObjectUtil::toObjectWithRegistry(world.getContents(), classReg, typeReg, 1);
        }
        return 0;
    }
    default:
        if (errorOut) {
            errorOut->raise(2, "Unable to detect format from stream");
        }
        return 0;
    }
}
}   // namespace f4m_141500d60
