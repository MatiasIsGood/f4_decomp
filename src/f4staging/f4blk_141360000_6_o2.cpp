// src/f4staging/f4blk_141360000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141366160
namespace f4m_141366160 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_141366160
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141366160;
struct ChannelOwner_141366160;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141366160
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141366160
    {
        void Set(ChannelSource_141366160* newSource, ChannelOwner_141366160* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141366160* source; // 0x18
        ChannelOwner_141366160* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* FUN_14038ad70();
int32_t FUN_1407ed300(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_141366160(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141366160(uint32_t id, const char* tag)
{
    return FUN_1407ed300((ChannelTable_141365280*)(FUN_14038ad70()), id, PackTag_141366160(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141366160* FUN_141366160(ChannelSet_141366160* self, ChannelSource_141366160* source,
                                    ChannelOwner_141366160* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141366160(source->id, tag0);
    self->channels[1] = ResolveChannel_141366160(source->id, tag1);
    self->channels[2] = ResolveChannel_141366160(source->id, tag2);
    self->channels[3] = ResolveChannel_141366160(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141366160

// @f4 0x1413662c0
namespace f4m_1413662c0 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_1413662c0
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_1413662c0;
struct ChannelOwner_1413662c0;

// Holds four resolved channels, their source and owner.
struct ChannelSet_1413662c0
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_1413662c0
    {
        void Set(ChannelSource_1413662c0* newSource, ChannelOwner_1413662c0* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_1413662c0* source; // 0x18
        ChannelOwner_1413662c0* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* FUN_14038ad70();
int32_t FUN_1407ed300(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_1413662c0(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_1413662c0(uint32_t id, const char* tag)
{
    return FUN_1407ed300((ChannelTable_141365280*)(FUN_14038ad70()), id, PackTag_1413662c0(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_1413662c0* FUN_1413662c0(ChannelSet_1413662c0* self, ChannelSource_1413662c0* source,
                                    ChannelOwner_1413662c0* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_1413662c0(source->id, tag0);
    self->channels[1] = ResolveChannel_1413662c0(source->id, tag1);
    self->channels[2] = ResolveChannel_1413662c0(source->id, tag2);
    self->channels[3] = ResolveChannel_1413662c0(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_1413662c0

// @f4 0x141366420
namespace f4m_141366420 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t FUN_1407ed300(uint32_t group, int code);
};
CodeTable* FUN_14038ad70();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair141366420 {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return FUN_14038ad70()->FUN_1407ed300(group, value);
    }

    CodePair141366420(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair141366420::CodePair141366420(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_141366420

// @f4 0x141366510
namespace f4m_141366510 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};

struct Object2
{
    char pad0[0x4];
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* FUN_14038ad70(void*, Object2*, void*, Object*);
int FUN_1407ed300(void*, int, int);

void* FUN_141366510(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->m4;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = FUN_14038ad70(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = FUN_1407ed300(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace f4m_141366510

// @f4 0x1413665f0
namespace f4m_1413665f0 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t FUN_1407ed300(uint32_t group, int code);
};
CodeTable* FUN_14038ad70();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair1413665f0 {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return FUN_14038ad70()->FUN_1407ed300(group, value);
    }

    CodePair1413665f0(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair1413665f0::CodePair1413665f0(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_1413665f0

// @f4 0x141366700
namespace f4m_141366700 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_141366700
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141366700;
struct ChannelOwner_141366700;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141366700
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141366700
    {
        void Set(ChannelSource_141366700* newSource, ChannelOwner_141366700* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141366700* source; // 0x18
        ChannelOwner_141366700* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* FUN_14038ad70();
int32_t FUN_1407ed300(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_141366700(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141366700(uint32_t id, const char* tag)
{
    return FUN_1407ed300((ChannelTable_141365280*)(FUN_14038ad70()), id, PackTag_141366700(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141366700* FUN_141366700(ChannelSet_141366700* self, ChannelSource_141366700* source,
                                    ChannelOwner_141366700* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141366700(source->id, tag0);
    self->channels[1] = ResolveChannel_141366700(source->id, tag1);
    self->channels[2] = ResolveChannel_141366700(source->id, tag2);
    self->channels[3] = ResolveChannel_141366700(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141366700

// @f4 0x141366860
namespace f4m_141366860 {
extern "C" void* FUN_14038ad70();
extern "C" int FUN_1407ed300(void* self, int a, int b);

struct Cls_1413653e0 {
    int i00;
    int i04;
    int i08;
    uint32_t pad0c;
    void* p10;
    void* p18;
    int i20;
};

extern "C" Cls_1413653e0* FUN_141366860(Cls_1413653e0* self, void* a2, void* a3, uint8_t* a4, uint8_t* a5, uint8_t* a6)
{
    int ebx = (int)(int8_t)a4[1];
    int eax = (int)(int8_t)a4[0];
    int edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (ebx << 8) + eax;
    void* rax = FUN_14038ad70();
    self->i00 = FUN_1407ed300(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a5[1];
    eax = (int)(int8_t)a5[0];
    ebx = (ebx << 8) + eax;
    rax = FUN_14038ad70();
    self->i04 = FUN_1407ed300(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a6[1];
    eax = (int)(int8_t)a6[0];
    ebx = (ebx << 8) + eax;
    rax = FUN_14038ad70();
    self->i08 = FUN_1407ed300(rax, edi, ebx);

    (&self->p10)[0] = a2;
    self->p18 = a3;
    self->i20 = 3;
    return self;
}
}   // namespace f4m_141366860

// @f4 0x141366990
namespace f4m_141366990 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t FUN_1407ed300(uint32_t group, int code);
};
CodeTable* FUN_14038ad70();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair141366990 {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return FUN_14038ad70()->FUN_1407ed300(group, value);
    }

    CodePair141366990(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair141366990::CodePair141366990(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_141366990

// @f4 0x141366aa0
namespace f4m_141366aa0 {
struct Source_141366aa0 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Result_141366aa0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Source_141366aa0* source;
    void* unk18;
    uint32_t unk20;
};

void* FUN_14038ad70();
int FUN_1407ed300(void* context, uint32_t index, int value);

static inline int Lookup_141366aa0(const uint8_t* pair, uint32_t index)
{
    int value = (int8_t)pair[1];
    value <<= 8;
    value += (int8_t)pair[0];
    return FUN_1407ed300(FUN_14038ad70(), index, value);
}

// src: PC_PDB_2019 0x141366aa0
Result_141366aa0* FUN_141366aa0(Result_141366aa0* result, Source_141366aa0* source, void* arg, const uint8_t* pair0, const uint8_t* pair1, const uint8_t* pair2)
{
    result->unk00 = Lookup_141366aa0(pair0, source->unk04);
    result->unk04 = Lookup_141366aa0(pair1, source->unk04);
    (&result->unk08)[0] = Lookup_141366aa0(pair2, source->unk04);
    result->source = source;
    result->unk18 = arg;
    result->unk20 = 3;
    return result;
}
}   // namespace f4m_141366aa0

// @f4 0x141366bd0
namespace f4m_141366bd0 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t FUN_1407ed300(uint32_t group, int code);
};
CodeTable* FUN_14038ad70();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair141366bd0 {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return FUN_14038ad70()->FUN_1407ed300(group, value);
    }

    CodePair141366bd0(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair141366bd0::CodePair141366bd0(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_141366bd0

// @f4 0x141366cc0
namespace f4m_141366cc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};

struct Object2
{
    char pad0[0x4];
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* FUN_14038ad70(void*, Object2*, void*, Object*);
int FUN_1407ed300(void*, int, int);

void* FUN_141366cc0(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->m4;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = FUN_14038ad70(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = FUN_1407ed300(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace f4m_141366cc0
