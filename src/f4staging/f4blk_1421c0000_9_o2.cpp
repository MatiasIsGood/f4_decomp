// src/f4staging/f4blk_1421c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421c9540
namespace f4m_1421c9540 {
namespace Scaleform { namespace GFx { class ASString; namespace AS3 {
class Value;
namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    void addEventListener(const Value&, const ASString&, const Value&, bool, long, bool);
};
}}
}}}

void FUN_1421c9540(Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher* self, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& type, const Scaleform::GFx::AS3::Value& listener, bool capture, long priority, bool weak)
{
    self->addEventListener(result, type, listener, capture, priority, weak);
}
}   // namespace f4m_1421c9540

// @f4 0x1421c9560
namespace f4m_1421c9560 {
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

class NetConnection
{
public:
    void addHeader(const Value& result, const ASString&, bool, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::addHeader() is not implemented"
void NetConnection::addHeader(const Value&, const ASString&, bool, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::addHeader() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9560

// @f4 0x1421c9590
namespace f4m_1421c9590 {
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
    void authenticateGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::authenticateGet() is not implemented"
void URLRequest::authenticateGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::authenticateGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9590

// @f4 0x1421c95c0
namespace f4m_1421c95c0 {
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
    void authenticateSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::authenticateSet() is not implemented"
void URLRequest::authenticateSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::authenticateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c95c0

// @f4 0x1421c95f0
namespace f4m_1421c95f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421c95f0()
{
}
}   // namespace f4m_1421c95f0

// @f4 0x1421c9600
namespace f4m_1421c9600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421c9600()
{
}
}   // namespace f4m_1421c9600

// @f4 0x1421c9610
namespace f4m_1421c9610 {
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
    void cacheResponseGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::cacheResponseGet() is not implemented"
void URLRequest::cacheResponseGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::cacheResponseGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9610

// @f4 0x1421c9640
namespace f4m_1421c9640 {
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
    void cacheResponseSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::cacheResponseSet() is not implemented"
void URLRequest::cacheResponseSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::cacheResponseSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9640

// @f4 0x1421c9670
namespace f4m_1421c9670 {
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

class NetConnection
{
public:
    void call(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::call() is not implemented"
void NetConnection::call(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::call() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9670

// @f4 0x1421c96a0
namespace f4m_1421c96a0 {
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

class SharedObject
{
public:
    void clear(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clear() is not implemented"
void SharedObject::clear(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clear() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c96a0

// @f4 0x1421c96d0
namespace f4m_1421c96d0 {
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

template <class T> class SPtr;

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
namespace fl { class Object; }
namespace fl_net {

class NetConnection
{
public:
    void clientGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::clientGet() is not implemented"
void NetConnection::clientGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::clientGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c96d0

// @f4 0x1421c9700
namespace f4m_1421c9700 {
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

template <class T> class SPtr;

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
namespace fl { class Object; }
namespace fl_net {

class SharedObject
{
public:
    void clientGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clientGet() is not implemented"
void SharedObject::clientGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clientGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9700

// @f4 0x1421c9730
namespace f4m_1421c9730 {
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

class NetConnection
{
public:
    void clientSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::clientSet() is not implemented"
void NetConnection::clientSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::clientSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9730

// @f4 0x1421c9760
namespace f4m_1421c9760 {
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

class SharedObject
{
public:
    void clientSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::clientSet() is not implemented"
void SharedObject::clientSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::clientSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9760

// @f4 0x1421c9790
namespace f4m_1421c9790 {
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

class NetConnection
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::close() is not implemented"
void NetConnection::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9790

// @f4 0x1421c97c0
namespace f4m_1421c97c0 {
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

class SharedObject
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::close() is not implemented"
void SharedObject::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c97c0

// @f4 0x1421c97f0
namespace f4m_1421c97f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421c97f0()
{
}
}   // namespace f4m_1421c97f0

// @f4 0x1421c9800
namespace f4m_1421c9800 {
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

class URLLoader
{
public:
    void close(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLLoader::close() is not implemented"
void URLLoader::close(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLLoader::close() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9800

// @f4 0x1421c9830
namespace f4m_1421c9830 {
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

class NetConnection
{
public:
    void connect(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connect() is not implemented"
void NetConnection::connect(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connect() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9830

// @f4 0x1421c9860
namespace f4m_1421c9860 {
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
namespace fl_net { class NetConnection; }
namespace fl_net {

class SharedObject
{
public:
    void connect(const Value& result, fl_net::NetConnection*, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::connect() is not implemented"
void SharedObject::connect(const Value&, fl_net::NetConnection*, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::connect() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9860

// @f4 0x1421c98a0
namespace f4m_1421c98a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421c98a0()
{
}
}   // namespace f4m_1421c98a0

// @f4 0x1421c98b0
namespace f4m_1421c98b0 {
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
    void connectedGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connectedGet() is not implemented"
void NetConnection::connectedGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connectedGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c98b0

// @f4 0x1421c98e0
namespace f4m_1421c98e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421c98e0()
{
}
}   // namespace f4m_1421c98e0

// @f4 0x1421c98f0
namespace f4m_1421c98f0 {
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
    void connectedProxyTypeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::connectedProxyTypeGet() is not implemented"
void NetConnection::connectedProxyTypeGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::connectedProxyTypeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c98f0

// @f4 0x1421c9920
namespace f4m_1421c9920 {
struct RefCounted_1421c9920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421c9920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    RefCounted_1421c9920* target;   
};

void FUN_1421aca00(RefCounted_1421c9920* object);

void FUN_1421c9920(Owner_1421c9920* owner, RefCounted_1421c9920** slot)
{
    RefCounted_1421c9920* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421c9920* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    *slot = incoming;
}
}   // namespace f4m_1421c9920

// @f4 0x1421c9960
namespace f4m_1421c9960 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {
struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};
}}

namespace Scaleform { namespace GFx {
struct ASString
{
    ASStringNode* node;
};
}}

namespace Scaleform { namespace GFx { namespace AS3 {
struct Value
{
};
}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
struct URLRequest
{
    uint8_t unknown000[0x70];
    Scaleform::GFx::ASStringNode* stringNode;
};
}}}}}

void FUN_1421c9960(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& value, const Scaleform::GFx::ASString& source)
{
    Scaleform::GFx::ASStringNode* node = source.node;
    ++node->refCount;
    Scaleform::GFx::ASStringNode* previous = object->stringNode;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->stringNode = node;
}
}   // namespace f4m_1421c9960

// @f4 0x1421c9990
namespace f4m_1421c9990 {
struct RefCounted_1421c9990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_1421c9990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    RefCounted_1421c9990* ptr;  
};

void FUN_1420c6790(RefCounted_1421c9990* object);

void FUN_1421c9990(Holder_1421c9990* holder, RefCounted_1421c9990** target)
{
    RefCounted_1421c9990* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_1421c9990* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_1421c9990* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_1421c9990*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            FUN_1420c6790(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_1421c9990

// @f4 0x1421c9a10
namespace f4m_1421c9a10 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void dataGet(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    Value data;
};

// src: STRING "data" (property getter of the ActionScript class flash.net.URLRequest)
void URLRequest::dataGet(Value& result)
{
    result.Assign(data);
}

}
}
}
}
}
}   // namespace f4m_1421c9a10

// @f4 0x1421c9a20
namespace f4m_1421c9a20 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    void dataSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40;
    Value data;
};

// src: STRING "data" (property setter of the ActionScript class flash.net.URLRequest)
void URLRequest::dataSet(const Value&, const Value& value)
{
    data.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1421c9a20

// @f4 0x1421c9f40
namespace f4m_1421c9f40 {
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

class NetConnection
{
public:
    void defaultObjectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::defaultObjectEncodingSet() is not implemented"
void NetConnection::defaultObjectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::defaultObjectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9f40

// @f4 0x1421c9f70
namespace f4m_1421c9f70 {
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

class SharedObject
{
public:
    void defaultObjectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::defaultObjectEncodingSet() is not implemented"
void SharedObject::defaultObjectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::defaultObjectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9f70

// @f4 0x1421c9fa0
namespace f4m_1421c9fa0 {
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
    void digestGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::digestGet() is not implemented"
void URLRequest::digestGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::digestGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9fa0

// @f4 0x1421c9fd0
namespace f4m_1421c9fd0 {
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
    void digestSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::digestSet() is not implemented"
void URLRequest::digestSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::digestSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421c9fd0
