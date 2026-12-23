// src/f4staging/f4blk_141360000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141364bf0
namespace f4m_141364bf0 {
extern char DAT_142d919d0;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141364bf0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d919d0;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364bf0

// @f4 0x141364c30
namespace f4m_141364c30 {
extern char DAT_142d919b8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141364c30(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d919b8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364c30

// @f4 0x141364c70
namespace f4m_141364c70 {
extern char DAT_142d91a08;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141364c70(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91a08;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364c70

// @f4 0x141364cb0
namespace f4m_141364cb0 {
extern char DAT_142d91a50;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141364cb0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91a50;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364cb0

// @f4 0x141364cf0
namespace f4m_141364cf0 {
extern char DAT_142d919e8;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141364cf0(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d919e8;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364cf0

// @f4 0x141364d30
namespace f4m_141364d30 {
extern char DAT_142d91a20;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141364d30(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91a20;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364d30

// @f4 0x141364d70
namespace f4m_141364d70 {
extern char DAT_142d91a38;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141364d70(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91a38;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141364d70

// @f4 0x141364e00
namespace f4m_141364e00 {
struct IndexTable;

IndexTable* FUN_14038ad70();
int FUN_1407ed300(IndexTable* table, uint32_t index, int value);

struct Source
{
    uint32_t unk00;
    uint32_t index;
};

struct Result
{
    int value;
    uint32_t unk04;
    uint64_t unk08;
    Source* source;
    void* context;
    uint32_t valid;
};

Result* FUN_141364e00(Result* out, Source* source, void* context, const int8_t* bytes)
{
    uint32_t index = source->index;
    int key = (bytes[1] << 8) + bytes[0];
    int& slot = out->value;
    slot = FUN_1407ed300(FUN_14038ad70(), index, key);
    out->source = source;
    out->context = context;
    out->valid = 1;
    return out;
}
}   // namespace f4m_141364e00

// @f4 0x141364f00
namespace f4m_141364f00 {
// src: PC_PDB_2019 0x141364f00
class BGSStoryEvent
{
public:
    unsigned int uiID;
    unsigned int uiIndex;
    uint64_t MemberArray[6];
};

namespace BSScript
{
class IVirtualMachine;
}

// src: PC_PDB_2019 0x1407ed300
class BGSStoryEventManager
{
public:
    unsigned int GetEventMemberIndex(unsigned int eventIndex, unsigned int memberID) const;
};

// src: PC_PDB_2019 0x14038ad70
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace GameScript
{
namespace
{
// src: reasoned from the two-character member ID and event index lookup
inline unsigned int FindStoryEventMemberIndex(unsigned int eventIndex, const char* name)
{
    return BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(
        eventIndex, name[1] * 256 + name[0]);
}

// src: reasoned from the shared member-index state of the argument converters
class StoryEventArgConverter
{
public:
    StoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : memberIndex(FindStoryEventMemberIndex(event.uiIndex, name))
    {
    }

private:
    unsigned int memberIndex;
};

// src: PC_PDB_2019 0x141364f00
class KeywordStoryEventArgConverter : public StoryEventArgConverter
{
public:
    KeywordStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class LocationStoryEventArgConverter : public StoryEventArgConverter
{
public:
    LocationStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class RefStoryEventArgConverter : public StoryEventArgConverter
{
public:
    RefStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class UIntStoryEventArgConverter : public StoryEventArgConverter
{
public:
    UIntStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

// src: PC_PDB_2019 0x141364f00
template <class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6>
class StoryEventArguments
{
public:
    StoryEventArguments(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM,
                        const char* asArg1Name, const char* asArg2Name, const char* asArg3Name,
                        const char* asArg4Name, const char* asArg5Name, const char* asArg6Name);

private:
    // src: reasoned from the six member lookups and the saved event and VM
    Arg1 arg1;
    Arg2 arg2;
    Arg3 arg3;
    Arg4 arg4;
    Arg5 arg5;
    Arg6 arg6;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    unsigned int argCount;
};

template <>
StoryEventArguments<KeywordStoryEventArgConverter, LocationStoryEventArgConverter,
                    RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter,
                    UIntStoryEventArgConverter>::StoryEventArguments(
    const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name,
    const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name,
    const char* asArg6Name)
    : arg1(aEvent, asArg1Name),
      arg2(aEvent, asArg2Name),
      arg3(aEvent, asArg3Name),
      arg4(aEvent, asArg4Name),
      arg5(aEvent, asArg5Name),
      arg6(aEvent, asArg6Name),
      event(aEvent), vm(arVM), argCount(6)
{
}
}
}
}   // namespace f4m_141364f00
