// src/f4staging/f4blk_141360000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141365090
namespace f4m_141365090 {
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

void* FUN_141365090(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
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
}   // namespace f4m_141365090

// @f4 0x141365170
namespace f4m_141365170 {
struct Context
{
    uint32_t field_00;
    uint32_t field_04;
};

extern void* FUN_14038ad70();
extern uint32_t FUN_1407ed300(void* source, uint32_t seed, int value);

struct Entry
{
    uint32_t id;

    Entry(Context* context, const char* bytes)
    {
        uint32_t seed = context->field_04;
        int value = (bytes[1] << 8) + bytes[0];
        id = FUN_1407ed300(FUN_14038ad70(), seed, value);
    }
};

struct Result
{
    Entry first;
    Entry second;
    uint64_t field_08;
    Context* context;
    void* extra;
    uint32_t kind;

    Result(Context* inContext, void* inExtra, const char* low, const char* high);
};

// Builds a result record from two 16-bit little-endian values read from signed bytes.
Result::Result(Context* inContext, void* inExtra, const char* low, const char* high)
    : first(inContext, low),
      second(inContext, high),
      context(inContext),
      extra(inExtra),
      kind(2)
{
}
}   // namespace f4m_141365170

// @f4 0x141365280
namespace f4m_141365280 {
// The object whose id the four channels are resolved against.
struct ChannelSource_141365280
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365280;
struct ChannelOwner_141365280;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141365280
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141365280
    {
        void Set(ChannelSource_141365280* newSource, ChannelOwner_141365280* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141365280* source; // 0x18
        ChannelOwner_141365280* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};

ChannelTable_141365280* FUN_14038ad70();
int32_t FUN_1407ed300(ChannelTable_141365280* table, uint32_t id, int32_t tag);

// Packs a two-character channel tag.
static inline int32_t PackTag_141365280(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141365280(uint32_t id, const char* tag)
{
    return FUN_1407ed300(FUN_14038ad70(), id, PackTag_141365280(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141365280* FUN_141365280(ChannelSet_141365280* self, ChannelSource_141365280* source,
                                    ChannelOwner_141365280* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141365280(source->id, tag0);
    self->channels[1] = ResolveChannel_141365280(source->id, tag1);
    self->channels[2] = ResolveChannel_141365280(source->id, tag2);
    self->channels[3] = ResolveChannel_141365280(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141365280

// @f4 0x1413653e0
namespace f4m_1413653e0 {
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

extern "C" Cls_1413653e0* FUN_1413653e0(Cls_1413653e0* self, void* a2, void* a3, uint8_t* a4, uint8_t* a5, uint8_t* a6)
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
}   // namespace f4m_1413653e0

// @f4 0x141365510
namespace f4m_141365510 {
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
struct CodePair {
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

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace f4m_141365510

// @f4 0x141365620
namespace f4m_141365620 {
struct ChannelTable_141365280;

struct BytePair_141365620
{
    int8_t low;                       
    int8_t high;                      
};

struct Source_141365620
{
    uint32_t unk00;                   
    uint32_t code;                    
};

struct Result_141365620
{
    int32_t first;                    
    int32_t second;                   
    uint64_t unk08;                   
    Source_141365620* source;         
    void* extra;                      
    int32_t count;                    
};
ChannelTable_141365280* FUN_14038ad70();
int32_t FUN_1407ed300(ChannelTable_141365280*, uint32_t, int32_t);

static inline int ReadPair_141365620(const BytePair_141365620* pair)
{
    const int high = pair->high;
    const int low = pair->low;
    return (high << 8) + low;
}

Result_141365620* FUN_141365620(Result_141365620* result, Source_141365620* source, void* extra, const BytePair_141365620* firstPair, const BytePair_141365620* secondPair)
{
    uint32_t code = source->code;
    const int firstValue = ReadPair_141365620(firstPair);
    result->first = FUN_1407ed300(reinterpret_cast<ChannelTable_141365280*>(reinterpret_cast<void*>(FUN_14038ad70())), code, firstValue);

    code = source->code;
    const int secondValue = (secondPair->high << 8) + secondPair->low;
    (&result->second)[0] = FUN_1407ed300(reinterpret_cast<ChannelTable_141365280*>(reinterpret_cast<void*>(FUN_14038ad70())), code, secondValue);

    result->source = source;
    result->extra = extra;
    result->count = 2;
    return result;
}
}   // namespace f4m_141365620

// @f4 0x141365750
namespace f4m_141365750 {
extern "C" void* FUN_14038ad70();
extern "C" uint32_t FUN_1407ed300(void* self, uint32_t a, uint32_t b);

struct Src_141365750 {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst_141365750 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src_141365750* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst_141365750* FUN_141365750(Dst_141365750* self, Src_141365750* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = FUN_14038ad70();
    self->unk00 = FUN_1407ed300(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = FUN_14038ad70();
    self->unk04 = FUN_1407ed300(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = FUN_14038ad70();
    self->unk08 = FUN_1407ed300(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = FUN_14038ad70();
    self->unk0c = FUN_1407ed300(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = FUN_14038ad70();
    (&self->unk10)[0] = FUN_1407ed300(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace f4m_141365750

// @f4 0x1413658d0
namespace f4m_1413658d0 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_1413658d0
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_1413658d0;
struct ChannelOwner_1413658d0;

// Holds four resolved channels, their source and owner.
struct ChannelSet_1413658d0
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_1413658d0
    {
        void Set(ChannelSource_1413658d0* newSource, ChannelOwner_1413658d0* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_1413658d0* source; // 0x18
        ChannelOwner_1413658d0* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* FUN_14038ad70();
int32_t FUN_1407ed300(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_1413658d0(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_1413658d0(uint32_t id, const char* tag)
{
    return FUN_1407ed300((ChannelTable_141365280*)(FUN_14038ad70()), id, PackTag_1413658d0(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_1413658d0* FUN_1413658d0(ChannelSet_1413658d0* self, ChannelSource_1413658d0* source,
                                    ChannelOwner_1413658d0* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_1413658d0(source->id, tag0);
    self->channels[1] = ResolveChannel_1413658d0(source->id, tag1);
    self->channels[2] = ResolveChannel_1413658d0(source->id, tag2);
    self->channels[3] = ResolveChannel_1413658d0(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_1413658d0

// @f4 0x141365a30
namespace f4m_141365a30 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_141365a30
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365a30;
struct ChannelOwner_141365a30;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141365a30
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141365a30
    {
        void Set(ChannelSource_141365a30* newSource, ChannelOwner_141365a30* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141365a30* source; // 0x18
        ChannelOwner_141365a30* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* FUN_14038ad70();
int32_t FUN_1407ed300(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_141365a30(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141365a30(uint32_t id, const char* tag)
{
    return FUN_1407ed300((ChannelTable_141365280*)(FUN_14038ad70()), id, PackTag_141365a30(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141365a30* FUN_141365a30(ChannelSet_141365a30* self, ChannelSource_141365a30* source,
                                    ChannelOwner_141365a30* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141365a30(source->id, tag0);
    self->channels[1] = ResolveChannel_141365a30(source->id, tag1);
    self->channels[2] = ResolveChannel_141365a30(source->id, tag2);
    self->channels[3] = ResolveChannel_141365a30(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141365a30

// @f4 0x141365b90
namespace f4m_141365b90 {
class BGSStoryEvent {
public:
	unsigned int uiID;
	unsigned int uiIndex;
	unsigned __int64 MemberArray[6];
};

class BGSStoryEventManager {
public:
	unsigned int GetEventMemberIndex(unsigned int auiEventIndex, unsigned int auiMemberName) const;
};

template <class T>
class BSTSingletonImplicit {
public:
	static T& QInstance();
};

namespace BSScript {
	class IVirtualMachine;
}

// Converts one story event member (named by a two-character code) to a script argument.
struct StoryEventArgConverter_141365b90 {
	StoryEventArgConverter_141365b90(const BGSStoryEvent& aEvent, const char* asName)
	{
		unsigned int uiEventIndex = aEvent.uiIndex;
		unsigned int uiName = (asName[1] << 8) + asName[0];
		uiMemberIndex = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(uiEventIndex, uiName);
	}
	unsigned int uiMemberIndex;
};

// GameScript::`anonymous namespace'::StoryEventArguments<Ref, Ref, Location, Empty, Empty, Empty>
class StoryEventArguments_FUN_141365b90 {
public:
	StoryEventArguments_FUN_141365b90(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name, const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name, const char* asArg6Name);

	StoryEventArgConverter_141365b90 Arg1;
	StoryEventArgConverter_141365b90 Arg2;
	StoryEventArgConverter_141365b90 Arg3;
	const BGSStoryEvent* pEvent;
	BSScript::IVirtualMachine* pVM;
	unsigned int uiArgCount;
};

// src: PC_PDB_2019 0x141365b90
StoryEventArguments_FUN_141365b90::StoryEventArguments_FUN_141365b90(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name, const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name, const char* asArg6Name)
	: Arg1(aEvent, asArg1Name), Arg2(aEvent, asArg2Name), Arg3(aEvent, asArg3Name), pEvent(&aEvent), pVM(&arVM), uiArgCount(3)
{
}
}   // namespace f4m_141365b90

// @f4 0x141365cc0
namespace f4m_141365cc0 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource_141365cc0
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365cc0;
struct ChannelOwner_141365cc0;

// Holds four resolved channels, their source and owner.
struct ChannelSet_141365cc0
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding_141365cc0
    {
        void Set(ChannelSource_141365cc0* newSource, ChannelOwner_141365cc0* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource_141365cc0* source; // 0x18
        ChannelOwner_141365cc0* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* FUN_14038ad70();
int32_t FUN_1407ed300(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag_141365cc0(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel_141365cc0(uint32_t id, const char* tag)
{
    return FUN_1407ed300((ChannelTable_141365280*)(FUN_14038ad70()), id, PackTag_141365cc0(tag));
}

// Resolves the four tagged channels of source.
ChannelSet_141365cc0* FUN_141365cc0(ChannelSet_141365cc0* self, ChannelSource_141365cc0* source,
                                    ChannelOwner_141365cc0* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel_141365cc0(source->id, tag0);
    self->channels[1] = ResolveChannel_141365cc0(source->id, tag1);
    self->channels[2] = ResolveChannel_141365cc0(source->id, tag2);
    self->channels[3] = ResolveChannel_141365cc0(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace f4m_141365cc0

// @f4 0x141365e40
namespace f4m_141365e40 {
extern "C" void* FUN_14038ad70();
extern "C" uint32_t FUN_1407ed300(void* self, uint32_t a, uint32_t b);

struct Src_141365750 {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst_141365750 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src_141365750* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst_141365750* FUN_141365e40(Dst_141365750* self, Src_141365750* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = FUN_14038ad70();
    self->unk00 = FUN_1407ed300(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = FUN_14038ad70();
    self->unk04 = FUN_1407ed300(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = FUN_14038ad70();
    self->unk08 = FUN_1407ed300(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = FUN_14038ad70();
    self->unk0c = FUN_1407ed300(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = FUN_14038ad70();
    (&self->unk10)[0] = FUN_1407ed300(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace f4m_141365e40

// @f4 0x141365fe0
namespace f4m_141365fe0 {
extern "C" void* FUN_14038ad70();
extern "C" uint32_t FUN_1407ed300(void* self, uint32_t a, uint32_t b);

struct Src_141365750 {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst_141365750 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src_141365750* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst_141365750* FUN_141365fe0(Dst_141365750* self, Src_141365750* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = FUN_14038ad70();
    self->unk00 = FUN_1407ed300(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = FUN_14038ad70();
    self->unk04 = FUN_1407ed300(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = FUN_14038ad70();
    self->unk08 = FUN_1407ed300(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = FUN_14038ad70();
    self->unk0c = FUN_1407ed300(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = FUN_14038ad70();
    (&self->unk10)[0] = FUN_1407ed300(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace f4m_141365fe0
