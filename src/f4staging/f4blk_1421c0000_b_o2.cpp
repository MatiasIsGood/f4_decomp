// src/f4staging/f4blk_1421c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>

// @f4 0x1421cb140
namespace f4m_1421cb140 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class SharedObject
{
public:
    void sizeGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::sizeGet() is not implemented"
void SharedObject::sizeGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::sizeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb140

// @f4 0x1421cb170
namespace f4m_1421cb170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb170()
{
}
}   // namespace f4m_1421cb170

// @f4 0x1421cb180
namespace f4m_1421cb180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb180()
{
}
}   // namespace f4m_1421cb180

// @f4 0x1421cb440
namespace f4m_1421cb440 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void uriGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::uriGet() is not implemented"
void NetConnection::uriGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::uriGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb440

// @f4 0x1421cb470
namespace f4m_1421cb470 {
struct RefCounted_1421cb470
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421cb470
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1421cb470* target;   
};

void FUN_1421aca00(RefCounted_1421cb470* object);

void FUN_1421cb470(Owner_1421cb470* owner, RefCounted_1421cb470** slot)
{
    RefCounted_1421cb470* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421cb470* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    *slot = incoming;
}
}   // namespace f4m_1421cb470

// @f4 0x1421cb4b0
namespace f4m_1421cb4b0 {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx { namespace AS3
{
    class Value;
} } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class Object
    {
    public:
        virtual ~Object();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };

    class URLRequest : public Object
    {
    public:
        void urlSet(Value const& result, ASString const& value);

        ASString Url;
    };

    // src: PC_PDB_2019 0x1421cb4b0
    void URLRequest::urlSet(Value const& result, ASString const& value)
    {
        Url = value;
    }
} } } } }
}   // namespace f4m_1421cb4b0

// @f4 0x1421cb4e0
namespace f4m_1421cb4e0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void useCacheGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::useCacheGet() is not implemented"
void URLRequest::useCacheGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::useCacheGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb4e0

// @f4 0x1421cb510
namespace f4m_1421cb510 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void useCacheSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::useCacheSet() is not implemented"
void URLRequest::useCacheSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::useCacheSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb510

// @f4 0x1421cb540
namespace f4m_1421cb540 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void userAgentGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::userAgentGet() is not implemented"
void URLRequest::userAgentGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::userAgentGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb540

// @f4 0x1421cb570
namespace f4m_1421cb570 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void userAgentSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::userAgentSet() is not implemented"
void URLRequest::userAgentSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::userAgentSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb570

// @f4 0x1421cb5a0
namespace f4m_1421cb5a0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class NetConnection
{
public:
    void usingTLSGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::usingTLSGet() is not implemented"
void NetConnection::usingTLSGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::usingTLSGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb5a0

// @f4 0x1421cb5d0
namespace f4m_1421cb5d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb5d0()
{
}
}   // namespace f4m_1421cb5d0

// @f4 0x1421cb5e0
namespace f4m_1421cb5e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb5e0()
{
}
}   // namespace f4m_1421cb5e0

// @f4 0x1421cb5f0
namespace f4m_1421cb5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb5f0()
{
}
}   // namespace f4m_1421cb5f0

// @f4 0x1421cb600
namespace f4m_1421cb600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb600()
{
}
}   // namespace f4m_1421cb600

// @f4 0x1421cb610
namespace f4m_1421cb610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb610()
{
}
}   // namespace f4m_1421cb610

// @f4 0x1421cb620
namespace f4m_1421cb620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb620()
{
}
}   // namespace f4m_1421cb620

// @f4 0x1421cb630
namespace f4m_1421cb630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb630()
{
}
}   // namespace f4m_1421cb630

// @f4 0x1421cb640
namespace f4m_1421cb640 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_net {

class Socket
{
public:
    void writeObject(const Value& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::writeObject() is not implemented"
void Socket::writeObject(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::writeObject() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cb640

// @f4 0x1421cb670
namespace f4m_1421cb670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb670()
{
}
}   // namespace f4m_1421cb670

// @f4 0x1421cb680
namespace f4m_1421cb680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb680()
{
}
}   // namespace f4m_1421cb680

// @f4 0x1421cb690
namespace f4m_1421cb690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb690()
{
}
}   // namespace f4m_1421cb690

// @f4 0x1421cb6a0
namespace f4m_1421cb6a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cb6a0()
{
}
}   // namespace f4m_1421cb6a0

// @f4 0x1421cb6b0
namespace f4m_1421cb6b0 {
namespace Scaleform {

class LogMessageId
{
public:
    int Id;
    LogMessageId() : Id(0) {}
    LogMessageId(LogMessageId const& other) : Id(other.Id) {}
};

class Log
{
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, char const* fmt, char* args);
    static void DefaultLogMessageVarg(LogMessageId id, char const* fmt, char* args);
};

void LogDebugMessage(LogMessageId id, char const* fmt, ...);

} // namespace Scaleform

extern "C" Scaleform::Log* FUN_1421afab0();

// src: PC_PDB_2019 0x1421cb6b0
void Scaleform::LogDebugMessage(LogMessageId id, char const* fmt, ...)
{
    Scaleform::Log* log = FUN_1421afab0();
    char* args;
    __va_start(&args, fmt);
    if (log)
        log->LogMessageVarg(id, fmt, args);
    else
        Scaleform::Log::DefaultLogMessageVarg(id, fmt, args);
}
}   // namespace f4m_1421cb6b0

// @f4 0x1421cb720
namespace f4m_1421cb720 {
extern uint8_t DAT_142ec9510[];
extern uint8_t DAT_14657eae0[];

uint64_t * FUN_1421cb720(uint64_t *argument1,int argument2)
{
  *(int *)(argument1 + 1) = argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ec9510);
  *(uint64_t **)(DAT_14657eae0 + (int64_t)argument2 * 8) = argument1;
  return argument1;
}
}   // namespace f4m_1421cb720

// @f4 0x1421cb740
namespace f4m_1421cb740 {
void FUN_142326510(void*);

void* FUN_1421cb740(void* apArg1)
{
    FUN_142326510(apArg1);
    return apArg1;
}
}   // namespace f4m_1421cb740

// @f4 0x1421cb760
namespace f4m_1421cb760 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1421cbe90(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t * FUN_1421cb760(uint64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;

  *argument1 = 0;
  argument1[1] = 0;
  value1 = *argument2;
  if (value1 != 0) {
    if ((value1 & 1) != 0) {
      ((Callback3V)(*(uint64_t *)(*(int64_t *)(value1 & 0xfffffffffffffffe) + 8)))((uint64_t)((int64_t *)(value1 & 0xfffffffffffffffe)), (uint64_t)(argument2[1]), (uint64_t)(1));
      *argument1 = *argument2;
      argument1[1] = argument2[1];
      return argument1;
    }
    value1 = FUN_1421cbe90((uint64_t)(argument1), (uint64_t)(argument2[1] + 4), (uint64_t)(value1 >> 1), (uint64_t)(0));
    argument1[1] = value1;
    *argument1 = *argument2;
  }
  return argument1;
}
}   // namespace f4m_1421cb760

// @f4 0x1421cb800
namespace f4m_1421cb800 {
void FUN_140003110(void *object);

extern void *DAT_142ec9510;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1421cb800(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ec9510;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1421cb800

// @f4 0x1421cb850
namespace f4m_1421cb850 {
namespace Scaleform { namespace Render {
class State {};
class StateBag {
public:
    const State& GetAt(unsigned long long index) const;
    void* m_storage;
    State* m_states;
};
} }

const Scaleform::Render::State& Scaleform::Render::StateBag::GetAt(unsigned long long index) const {
    if (*(const unsigned char*)this & 1) return *(const State*)this;
    return *(State*)((char*)m_states + 4 + (index << 4));
}
}   // namespace f4m_1421cb850

// @f4 0x1421cb870
namespace f4m_1421cb870 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421cb870();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421cb870()
{
    return form;
}
}   // namespace f4m_1421cb870

// @f4 0x1421cb880
namespace f4m_1421cb880 {
namespace Scaleform {
namespace Render {

enum StateType : int {};

class StateData {
public:
    uint64_t value0;
    uint64_t value1;
};

class State : public StateData {};

class StateBag : public StateData {
public:
    // src: PC_PDB_2019 0x1421cb880
    State const* GetState(StateType type) const;
};

}
}

extern uint64_t DAT_14657eae0[];

// src: PC_PDB_2019 0x1421cb880
Scaleform::Render::State const* Scaleform::Render::StateBag::GetState(Scaleform::Render::StateType type) const
{
    uint64_t tag = value0;
    if (!tag)
        return nullptr;

    uint64_t iface = DAT_14657eae0[(int64_t)type];
    uint64_t index = 0;
    if (tag & 1) {
        if ((tag & ~1ULL) == iface)
            index = (uint64_t)this;
        return (State const*)index;
    }

    State const* states = (State const*)(value1 + 4);
    uint64_t count = tag >> 1;
    if (count) {
        do {
            if (states[index].value0 == iface)
                return states + index;
            ++index;
        } while (index < count);
    }
    return nullptr;
}
}   // namespace f4m_1421cb880

// @f4 0x1421cb8e0
namespace f4m_1421cb8e0 {
struct Obj_1421cb8e0
{
    char pad[4];
    char f;
    void* FUN_1421cb8e0();
};

void* Obj_1421cb8e0::FUN_1421cb8e0()
{
    return &f;
}
}   // namespace f4m_1421cb8e0

// @f4 0x1421cb8f0
namespace f4m_1421cb8f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct HeapObject
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010(uint64_t value, uint32_t flag) = 0;
};

struct Entry
{
    HeapObject* object;
    uint64_t value;
};

struct StateData
{
    long refCount;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(StateData* data) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421cb8f0(StateData* object, uint64_t count)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        Entry* entry = (Entry*)(&object->refCount + 1);
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                HeapObject* heapObject = entry->object;
                heapObject->unknown010(entry->value, 1);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        DAT_146577eb0->unknown060(object);
    }
}
}   // namespace f4m_1421cb8f0

// @f4 0x1421cb960
namespace f4m_1421cb960 {
// src: PC_PDB_2019 0x1421cb960
// void Scaleform::Render::StateBag::ReleaseNodes() const (Scaleform/Render/Render_StateBag.cpp): drops the node
// references of every state in the bag (a tagged single state, or an array of states).

namespace Scaleform
{
    typedef size_t UPInt;

namespace Render
{
    // src: Scaleform (Render_States.h, reduced)
    class StateData
    {
    public:
        enum RefChangeType
        {
            Ref_All,
            Ref_Count,
            Ref_Node
        };

        class Interface
        {
        public:
            virtual ~Interface();
            virtual void AddRef(void* data, RefChangeType refType) = 0;
            virtual void Release(void* data, RefChangeType refType) = 0;
        };

        // src: Scaleform (one state: its interface and data)
        struct State
        {
            Interface* pInterface;
            void* pData;
        };

    protected:
        UPInt Value;    // 00: Interface* | 1 for a single state, otherwise the state count << 1
        void* pData;    // 08: the single state's data, or the bag's ArrayData
    };

#pragma pack(push, 4)
    // src: Scaleform (StateBag array block: a reference count followed by the states)
    struct StateBagArrayData
    {
        int RefCount;
        StateData::State States[1];
    };
#pragma pack(pop)

    // src: PC_PDB_2019
    class StateBag : public StateData
    {
    public:
        void ReleaseNodes() const;

    private:
        bool isSingleState() const { return (Value & 1) != 0; }
        Interface* getSingleInterface() const { return (Interface*)(Value & ~(UPInt)1); }
        UPInt getArraySize() const { return Value >> 1; }
        StateBagArrayData* getArrayData() const { return (StateBagArrayData*)pData; }
    };

    void StateBag::ReleaseNodes() const
    {
        if (!Value)
            return;
        if (isSingleState()) {
            getSingleInterface()->Release(pData, Ref_Node);
            return;
        }
        StateBagArrayData* pArray = getArrayData();
        UPInt count = getArraySize();
        for (const State* p = pArray->States; count; count--, p++)
            p->pInterface->Release(p->pData, Ref_Node);
    }
}
}
}   // namespace f4m_1421cb960

// @f4 0x1421cb9e0
namespace f4m_1421cb9e0 {
// src: PC_PDB_2019 0x1421cb9e0 (function name; parameter names type)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;

    namespace Render
    {
        // src: PDB 1.10.155 (enum StateType)
        enum StateType
        {
            State_None = 0,
            State_BlendMode = 1,
            State_Scale9 = 2,
            State_Filter = 3,
            State_MaskNode = 4,
            State_ViewMatrix3D = 5,
            State_ProjectionMatrix3D = 6,
            State_UserData = 7,
            State_OrigScale9Parent = 8,
            State_Internal_MaskOwner = 9,
            State_OrigNodeBounds = 10,
            State_Type_Count = 11
        };

        class State;

        // src: PDB 1.10.155 (class StateData: the interface and the data of one state, or the size and the array of a bag)
        class StateData
        {
            friend class State;
            friend class StateBag;

        public:
            // src: PDB 1.10.155 (class StateData::Interface: AddRef and Release are virtual slots 1 and 2)
            class Interface
            {
                StateType Type;
            public:
                virtual ~Interface();

                static Interface* FromStateType(StateType type);

                enum RefBehaviour
                {
                    Ref_All,
                    Ref_NoTreeNode,
                    Ref_ReleaseTreeNodeOnly
                };
                virtual void AddRef(void*, RefBehaviour) = 0;
                virtual void Release(void*, RefBehaviour) = 0;
            };

        protected:
            // src: PDB 1.10.155 (struct StateData::ArrayData: the states follow the count)
            struct ArrayData
            {
                volatile int RefCount;

                void AddRef();
                void Release(UPInt count);
                State* GetStates();
            };

            union
            {
                Interface* pInterface;
                UPInt ArraySize;
            };
            union
            {
                void* pData;
                UPInt DataValue;
                ArrayData* pArray;
            };

            Interface* getInterface() const { return (Interface*)(ArraySize & ~(UPInt)1); }
            Interface* getInterface_Unsafe() const { return pInterface; }

            void initSingleItem(Interface* i, void* data) { ArraySize = ((UPInt)i) | 1; pData = data; }
            void initArrayItem(Interface* i, void* data) { pInterface = i; pData = data; }
            void initArray(ArrayData* arr, UPInt size) { ArraySize = size << 1; pArray = arr; }

            bool isEmpty() const { return ArraySize == 0; }
            bool isSingleItem() const { return (ArraySize & 1) != 0; }
            UPInt getArraySize() const { return ArraySize >> 1; }
        };

        // src: PDB 1.10.155 (class State: an interface and its data)
        class State : public StateData
        {
        public:
            void* GetData() const { return pData; }
        };

        // src: PDB 1.10.155 (class StateBag: the states attached to a tree node)
        class StateBag : private StateData
        {
        public:
            bool RemoveState(StateType type);

        protected:
            ArrayData* allocData(State* pnodes, UPInt count, UPInt extra = 0);
            ArrayData* allocData2(State* source1, UPInt count1, State* source2, UPInt count2);
            static void copyArrayAddRef(State* d, State* s, UPInt count);
        };

        // The library's table of the registered state interfaces has no name in the shared map.
        extern StateData::Interface* DAT_14657eae0[State_Type_Count];

        // src: PDB 1.10.155 (function name)
        // @f4-second-body 0x1421cb840
        StateData::Interface* StateData::Interface::FromStateType(StateType type)
        {
            return DAT_14657eae0[type];
        }

        // src: PDB 1.10.155 (function name)
        // @f4-second-body 0x1421cb8e0
        inline State* StateData::ArrayData::GetStates()
        {
            return (State*)(this + 1);
        }

        // src: PDB 1.10.155 (function name, parameter names)
        // @f4-second-body 0x1421cbff0
        void StateBag::copyArrayAddRef(State* d, State* s, UPInt count)
        {
            for (; count; count--, s++, d++)
            {
                Interface* owner = s->getInterface_Unsafe();
                d->initArrayItem(owner, s->pData);
                owner->AddRef(s->pData, Interface::Ref_NoTreeNode);
            }
        }

        // src: PDB 1.10.155 (function name, parameter names)
        // @f4-second-body 0x1421cbdf0
        StateBag::ArrayData* StateBag::allocData2(State* source1, UPInt count1, State* source2, UPInt count2)
        {
            ArrayData* block = allocData(source1, count1, count2);
            if (!block)
                return 0;
            copyArrayAddRef(block->GetStates() + count1, source2, count2);
            return block;
        }

        // src: PC_PDB_2019 0x1421cb9e0
        bool StateBag::RemoveState(StateType type)
        {
            if (isEmpty())
                return false;

            Interface* iface = Interface::FromStateType(type);

            if (isSingleItem())
            {
                if (getInterface() == iface)
                {
                    iface->Release(pData, Interface::Ref_All);
                    pInterface = 0;
                    pData = 0;
                    return true;
                }
                return false;
            }

            UPInt total = getArraySize();
            State* items = pArray->GetStates();
            UPInt index;

            for (index = 0; index < total; index++)
                if (items[index].pInterface == iface)
                    break;
            if (index == total)
                return false;

            ArrayData* oldArray = pArray;
            State* removed = oldArray->GetStates() + index;

            if (total == 2)
            {
                State* survivor = oldArray->GetStates() + (index ^ 1);
                initSingleItem(survivor->getInterface_Unsafe(), survivor->GetData());
                survivor->getInterface_Unsafe()->AddRef(survivor->GetData(), Interface::Ref_NoTreeNode);
            }
            else
            {
                ArrayData* rebuilt = allocData2(oldArray->GetStates(), index,
                                                 oldArray->GetStates() + index + 1, total - index - 1);
                if (!rebuilt)
                    return false;
                initArray(rebuilt, total - 1);
            }

            removed->getInterface_Unsafe()->Release(removed->GetData(), Interface::Ref_ReleaseTreeNodeOnly);
            oldArray->Release(total);
            return true;
        }
    }
}
}   // namespace f4m_1421cb9e0

// @f4 0x1421cbb90
namespace f4m_1421cbb90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StateBag.cpp, StateBag::SetStateVoid
// src: PC_PDB_2019 0x1421cbb90

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void* v0c(); virtual void* v0d();
    virtual void* AllocAutoHeap(void* owner, size_t size, void* info);
};
extern IMemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace Render {

typedef size_t UPInt;

class State;

class StateData
{
public:
    class Interface
    {
        int Type;
    public:
        virtual ~Interface() {}
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
        virtual void AddRef(void*, RefBehaviour) = 0;
        virtual void Release(void*, RefBehaviour) = 0;
    };

protected:
    struct ArrayData
    {
        int RefCount;

        void  FUN_1421cb8f0(UPInt count);
        inline void Release(UPInt count) { FUN_1421cb8f0(count); }
        inline State* GetStates();
    };

    union {
        Interface* pInterface;
        UPInt      ArraySize;
    };
    union {
        void*      pData;
        UPInt      DataValue;
        ArrayData* pArray;
    };

    Interface* getInterface() const { return (Interface*)(ArraySize & ~(UPInt)1); }

    void initSingleItem(Interface* i, void* data) { ArraySize = ((UPInt)i) | 1; pData = data; }
    void initArrayItem(Interface* i, void* data) { pInterface = i; pData = data; }
    void initArray(ArrayData* arr, UPInt size) { ArraySize = size << 1; pArray = arr; }

    bool  isEmpty() const { return ArraySize == 0; }
    bool  isSingleItem() const { return (ArraySize & 1) != 0; }
    UPInt getArraySize() const { return ArraySize >> 1; }
};

class State : public StateData
{
public:
    friend class StateBag;
};

inline State* StateData::ArrayData::GetStates()
{
    return (State*)(this + 1);
}

class StateBag : private StateData
{
public:
    void SetStateVoid(Interface* pi, void* data);

protected:
    ArrayData* allocData(State* source, UPInt count, UPInt extra = 0);
    static void copyArrayAddRef(State* d, State* s, UPInt count);
};

StateBag::ArrayData* StateBag::allocData(State* source, UPInt count, UPInt extra)
{
    UPInt size = sizeof(ArrayData) + sizeof(State) * (count + extra);
    ArrayData* data = (ArrayData*)DAT_146577eb0->AllocAutoHeap(this, size, 0);
    if (!data) return 0;

    data->RefCount = 1;
    copyArrayAddRef(data->GetStates(), source, count);
    return data;
}

void StateBag::copyArrayAddRef(State* d, State* s, UPInt count)
{
    for (; count; count--, s++, d++)
    {
        Interface* pi = s->pInterface;
        d->initArrayItem(pi, s->pData);
        pi->AddRef(s->pData, Interface::Ref_NoTreeNode);
    }
}

void StateBag::SetStateVoid(Interface* pi, void* data)
{
    if (isEmpty())
    {
        initSingleItem(pi, data);
        pi->AddRef(data, Interface::Ref_All);
        return;
    }

    if (isSingleItem())
    {
        if (getInterface() == pi)
        {
            pi->AddRef(data, Interface::Ref_All);
            pi->Release(pData, Interface::Ref_All);
            pData = data;
            return;
        }

        ArrayData* arr = allocData(0, 0, 2);
        if (!arr) return;
        arr->GetStates()[0].initArrayItem(getInterface(), pData);
        arr->GetStates()[1].initArrayItem(pi, data);
        pi->AddRef(data, Interface::Ref_All);
        initArray(arr, 2);
        return;
    }

    UPInt  count = getArraySize();
    State* states = pArray->GetStates();

    for (UPInt i = 0; i < count; i++)
    {
        if (states[i].pInterface == pi)
        {
            pi->AddRef(data, Interface::Ref_All);
            pi->Release(states[i].pData, Interface::Ref_All);
            states[i].pData = data;
            return;
        }
    }

    ArrayData* arr = allocData(states, count, 1);
    if (!arr) return;

    arr->GetStates()[count].initArrayItem(pi, data);
    pi->AddRef(data, Interface::Ref_All);
    pArray->Release(count);
    initArray(arr, count + 1);
}

}}
}   // namespace f4m_1421cbb90

// @f4 0x1421cbdf0
namespace f4m_1421cbdf0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StateBag.cpp, StateBag::allocData2 (copyArrayAddRef inlined)
// src: PC_PDB_2019 0x1421cbdf0
namespace Scaleform { namespace Render {

typedef size_t UPInt;

class State;

class StateData
{
    friend class State;
    friend class StateBag;
public:
    class Interface
    {
    public:
        virtual ~Interface() {}
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
        virtual void     AddRef(void*, RefBehaviour) = 0;
        virtual void     Release(void*, RefBehaviour) = 0;
    };
protected:
    struct ArrayData
    {
        int RefCount;

        inline State* GetStates();
    };

    union {
        Interface* pInterface;
        UPInt      ArraySize;
    };
    union {
        void*      pData;
        UPInt      DataValue;
        ArrayData* pArray;
    };

    Interface* getInterface_Unsafe() const { return pInterface; }
    void       initArrayItem(Interface* i, void* data) { pInterface = i; pData = data; }
};

class State : public StateData
{
};

inline State* StateData::ArrayData::GetStates()
{
    return (State*)(this + 1);
}

class StateBag : private StateData
{
public:
protected:
    ArrayData*  allocData(State* pnodes, UPInt count, UPInt extra = 0);
    ArrayData*  allocData2(State* source1, UPInt count1, State* source2, UPInt count2);
    static void copyArrayAddRef(State* d, State* s, UPInt count);
};

inline void StateBag::copyArrayAddRef(State* d, State* s, UPInt count)
{
    for (; count; count--, s++, d++)
    {
        Interface *pi = s->getInterface_Unsafe();
        d->initArrayItem(pi, s->pData);
        pi->AddRef(s->pData, Interface::Ref_NoTreeNode);
    }
}

StateBag::ArrayData* StateBag::allocData2(State* source1, UPInt count1,
                                          State* source2, UPInt count2)
{
    ArrayData*  data = allocData(source1, count1, count2);
    if (!data) return 0;
    copyArrayAddRef(data->GetStates() + count1, source2, count2);
    return data;
}

}}
}   // namespace f4m_1421cbdf0

// @f4 0x1421cbe90
namespace f4m_1421cbe90 {
// src: PC_PDB_2019 0x1421cbe90
//
// StateBag::allocData reserves a reference-counted block for a state array, takes one reference
// on every source state it copies into it and hands the block back to the caller.

namespace Scaleform
{
namespace Render
{

class State;

// Lifetime interface of one state type: the state data itself carries no virtual table, so its
// references are counted through the interface the state stores beside it.
class StateInterface
{
public:
    virtual void Unused00();
    virtual void AddRef(void* data, int behaviour);
    virtual void Release(void* data, int behaviour);
};

class StateData
{
public:
    // Block that holds the reference count followed by the state items.
    struct ArrayData
    {
        volatile int RefCount;  // 0x00

        State* GetStates()
        {
            return (State*)(this + 1);
        }
    };

    union
    {
        StateInterface* pInterface;  // 0x00
        unsigned __int64 ArraySize;
    };
    union
    {
        void* pData;  // 0x08
        unsigned __int64 DataValue;
        ArrayData* pArray;
    };

    StateInterface* getInterface_Unsafe() const
    {
        return pInterface;
    }

    void initArrayItem(StateInterface* i, void* data)
    {
        pInterface = i;
        pData = data;
    }
};

class State : public StateData
{
};

class StateBag : private StateData
{
protected:
    ArrayData* allocData(State* source, unsigned __int64 count, unsigned __int64 extra = 0);

    static void copyArrayAddRef(State* d, State* s, unsigned __int64 count)
    {
        for (; count; count--, s++, d++)
        {
            StateInterface* pi = s->getInterface_Unsafe();
            d->initArrayItem(pi, s->pData);
            pi->AddRef(s->pData, 1);
        }
    }
};

// The global memory router; only the allocation slot this function reaches is described.
class MemoryRouter
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void* Alloc(const void* owner, unsigned __int64 size, const int* alignment);
};

extern "C" MemoryRouter* DAT_146577eb0;

StateData::ArrayData* StateBag::allocData(State* source, unsigned __int64 count, unsigned __int64 extra)
{
    unsigned __int64 size = sizeof(ArrayData) + sizeof(State) * (count + extra);
    ArrayData* data = (ArrayData*)DAT_146577eb0->Alloc(this, size, 0);
    if (!data)
        return 0;

    // Must be AddRefed!
    data->RefCount = 1;

    copyArrayAddRef(data->GetStates(), source, count);
    return data;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1421cbe90

// @f4 0x1421cbf50
namespace f4m_1421cbf50 {
// src: PC_PDB_2019 0x1421cbf50

namespace Scaleform {
namespace Render {

struct StateData {
    struct Interface {
        virtual ~Interface() {}
        virtual void AddRef(void* data, int refType) = 0;
        virtual void Release(void* data, int refType) = 0;
    };

    struct ArrayData {
        volatile long refCount;

        void Release(size_t count);
    };

protected:
    void assignBag(const StateData& src);

    void addRefBag() const {
        if (typeAndInterface) {
            if (typeAndInterface & 1) {
                reinterpret_cast<Interface*>(typeAndInterface & ~uintptr_t(1))->AddRef(data, 1);
            } else {
                _InterlockedExchangeAdd(&arrayData->refCount, 1);
            }
        }
    }

    void releaseBag() {
        if (typeAndInterface) {
            if (typeAndInterface & 1) {
                reinterpret_cast<Interface*>(typeAndInterface & ~uintptr_t(1))->Release(data, 1);
            } else {
                arrayData->Release(typeAndInterface >> 1);
            }
            typeAndInterface = 0;
            data = 0;
        }
    }

    uintptr_t typeAndInterface;
    union {
        void* data;
        ArrayData* arrayData;
    };
};

void StateData::assignBag(const StateData& src) {
    src.addRefBag();
    releaseBag();
    typeAndInterface = src.typeAndInterface;
    data = src.data;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cbf50

// @f4 0x1421cbff0
namespace f4m_1421cbff0 {
struct PairObject_1421cbff0
{
    virtual void unk00();
    virtual void unk08(void* other, int flags) = 0;
};

struct SrcPair_1421cbff0
{
    PairObject_1421cbff0* first;   
    void* second;                  
};

struct DestPair_1421cbff0
{
    PairObject_1421cbff0* first;   
    void* second;                  
};

void FUN_1421cbff0(DestPair_1421cbff0* dest, SrcPair_1421cbff0* src, uint64_t count)
{
    for (; count; --count)
    {
        PairObject_1421cbff0* first = src->first;
        void* second = src->second;
        dest->first = first;
        dest->second = second;
        first->unk08(src->second, 1);
        ++src;
        ++dest;
    }
}
}   // namespace f4m_1421cbff0
