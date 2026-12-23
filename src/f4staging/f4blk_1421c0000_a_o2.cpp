// src/f4staging/f4blk_1421c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1421ca000
namespace f4m_1421ca000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421ca000()
{
}
}   // namespace f4m_1421ca000

// @f4 0x1421ca010
namespace f4m_1421ca010 {
struct RefCounted_1421cb470;

struct SubObject_1421ca010 {
    uint8_t unk00[0x80];                       
    void* worker;                              
};

struct Context_1421ca010 {
    uint8_t unk00[0x28];                       
    SubObject_1421ca010* subObject;            
    uint8_t unk30[0x28];                       
    uint32_t flags;                            
};

struct RefCounted_1421ca010 {
    uint8_t unk00[0x18];                       
    uint32_t refCount;                         
};

struct Local_1421ca010 {
    uint64_t unk00;                            
    RefCounted_1421ca010* refCounted;          
};

void* FUN_14205fb80(Local_1421ca010* local, uint32_t id, void* worker);
void FUN_1420d83e0(void* worker, void* result);
void FUN_1421aca00(RefCounted_1421cb470*);

void FUN_1421ca010(Context_1421ca010* context, void* unused, const char*** nameHolder)
{
    const char* name = **nameHolder;

    if (strcmp(name, "bigEndian") == 0) {
        context->flags &= ~0x18u;
    } else if (strcmp(name, "littleEndian") == 0) {
        context->flags &= ~0x10u;
        context->flags |= 8u;
    } else {
        void* worker = context->subObject->worker;
        Local_1421ca010 local;
        void* result = FUN_14205fb80(&local, 0x5e4, worker);
        FUN_1420d83e0(worker, result);
        RefCounted_1421ca010* ref = local.refCounted;
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421cb470*)ref);
    }
}
}   // namespace f4m_1421ca010

// @f4 0x1421ca210
namespace f4m_1421ca210 {
// Empty stub: returns immediately without touching any state.
void FUN_1421ca210() {
}
}   // namespace f4m_1421ca210

// @f4 0x1421ca220
namespace f4m_1421ca220 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void FUN_1421ca220(Object* apArg1)
{
    apArg1->m28->m80->m20->vf1(2, "The method URLRequest::followRedirectsGet() is not implemented\012");
}
}   // namespace f4m_1421ca220

// @f4 0x1421ca250
namespace f4m_1421ca250 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void FUN_1421ca250(Object* apArg1)
{
    apArg1->m28->m80->m20->vf1(2, "The method URLRequest::followRedirectsSet() is not implemented\012");
}
}   // namespace f4m_1421ca250

// @f4 0x1421ca280
namespace f4m_1421ca280 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x20];
    Object4* m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};


void FUN_1421ca280(Object* apArg1)
{
    apArg1->m28->m80->m20->vf1(2, "The method instance::SharedObject::fpsSet() is not implemented\012");
}
}   // namespace f4m_1421ca280

// @f4 0x1421ca710
namespace f4m_1421ca710 {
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
namespace fl_net { class SharedObject; }
}

namespace Classes {
namespace fl_net {

class SharedObject
{
public:
    void getRemote(SPtr<Instances::fl_net::SharedObject>& result, const ASString&, const ASString&, const Value&, bool);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::SharedObject::getRemote() is not implemented"
void SharedObject::getRemote(SPtr<Instances::fl_net::SharedObject>&, const ASString&, const ASString&, const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::SharedObject::getRemote() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca710

// @f4 0x1421ca870
namespace f4m_1421ca870 {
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

class Socket
{
public:
    void localAddressGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::localAddressGet() is not implemented"
void Socket::localAddressGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::localAddressGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca870

// @f4 0x1421ca8a0
namespace f4m_1421ca8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421ca8a0()
{
}
}   // namespace f4m_1421ca8a0

// @f4 0x1421ca8b0
namespace f4m_1421ca8b0 {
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
    void manageCookiesGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::manageCookiesGet() is not implemented"
void URLRequest::manageCookiesGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::manageCookiesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca8b0

// @f4 0x1421ca8e0
namespace f4m_1421ca8e0 {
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
    void manageCookiesSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method URLRequest::manageCookiesSet() is not implemented"
void URLRequest::manageCookiesSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method URLRequest::manageCookiesSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca8e0

// @f4 0x1421ca980
namespace f4m_1421ca980 {
struct RefCounted_1421ca980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1421ca980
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
    RefCounted_1421ca980* target;   
};

void FUN_1421aca00(RefCounted_1421ca980* object);

void FUN_1421ca980(Owner_1421ca980* owner, RefCounted_1421ca980** slot)
{
    RefCounted_1421ca980* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1421ca980* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    *slot = incoming;
}
}   // namespace f4m_1421ca980

// @f4 0x1421ca9c0
namespace f4m_1421ca9c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* node;
};

namespace AS3 {

class Value
{
};

namespace Instances {
namespace fl_net {

class URLRequest
{
public:
    uint8_t unknown000[0x68];
    ASStringNode* node;
};

}
}
}
}
}

void FUN_1421ca9c0(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& value, const Scaleform::GFx::ASString& text)
{
    Scaleform::GFx::ASStringNode* replacement = text.node;
    ++replacement->refCount;
    Scaleform::GFx::ASStringNode* previous = object->node;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->node = replacement;
}
}   // namespace f4m_1421ca9c0

// @f4 0x1421ca9f0
namespace f4m_1421ca9f0 {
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

class NetConnection
{
public:
    void objectEncodingGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::objectEncodingGet() is not implemented"
void NetConnection::objectEncodingGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::objectEncodingGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421ca9f0

// @f4 0x1421caa20
namespace f4m_1421caa20 {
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
    void objectEncodingGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::objectEncodingGet() is not implemented"
void SharedObject::objectEncodingGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::objectEncodingGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caa20

// @f4 0x1421caa50
namespace f4m_1421caa50 {
struct Record_1421caa50 { unsigned char unknown[0x58]; int value : 3; };

void FUN_1421caa50(const Record_1421caa50* self, int* result)
{
    *result = self->value;
}
}   // namespace f4m_1421caa50

// @f4 0x1421caa60
namespace f4m_1421caa60 {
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
    void objectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::objectEncodingSet() is not implemented"
void NetConnection::objectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::objectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caa60

// @f4 0x1421caa90
namespace f4m_1421caa90 {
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
    void objectEncodingSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::objectEncodingSet() is not implemented"
void SharedObject::objectEncodingSet(const Value&, UInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::objectEncodingSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caa90

// @f4 0x1421caac0
namespace f4m_1421caac0 {
struct Record_1421caac0 { unsigned char unknown[0x58]; unsigned value : 3; };

void FUN_1421caac0(Record_1421caac0* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace f4m_1421caac0

// @f4 0x1421caad0
namespace f4m_1421caad0 {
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
    void proxyTypeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::proxyTypeGet() is not implemented"
void NetConnection::proxyTypeGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::proxyTypeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caad0

// @f4 0x1421cab00
namespace f4m_1421cab00 {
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
    void proxyTypeSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::NetConnection::proxyTypeSet() is not implemented"
void NetConnection::proxyTypeSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::NetConnection::proxyTypeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cab00

// @f4 0x1421cab30
namespace f4m_1421cab30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cab30()
{
}
}   // namespace f4m_1421cab30

// @f4 0x1421cab40
namespace f4m_1421cab40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cab40()
{
}
}   // namespace f4m_1421cab40

// @f4 0x1421cab50
namespace f4m_1421cab50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cab50()
{
}
}   // namespace f4m_1421cab50

// @f4 0x1421cab60
namespace f4m_1421cab60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cab60()
{
}
}   // namespace f4m_1421cab60

// @f4 0x1421cab70
namespace f4m_1421cab70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cab70()
{
}
}   // namespace f4m_1421cab70

// @f4 0x1421cab80
namespace f4m_1421cab80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cab80()
{
}
}   // namespace f4m_1421cab80

// @f4 0x1421cab90
namespace f4m_1421cab90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cab90()
{
}
}   // namespace f4m_1421cab90

// @f4 0x1421caba0
namespace f4m_1421caba0 {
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
    void readObject(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::readObject() is not implemented"
void Socket::readObject(Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::readObject() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421caba0

// @f4 0x1421cabd0
namespace f4m_1421cabd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cabd0()
{
}
}   // namespace f4m_1421cabd0

// @f4 0x1421cabe0
namespace f4m_1421cabe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cabe0()
{
}
}   // namespace f4m_1421cabe0

// @f4 0x1421cabf0
namespace f4m_1421cabf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cabf0()
{
}
}   // namespace f4m_1421cabf0

// @f4 0x1421cac00
namespace f4m_1421cac00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cac00()
{
}
}   // namespace f4m_1421cac00

// @f4 0x1421cac10
namespace f4m_1421cac10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cac10()
{
}
}   // namespace f4m_1421cac10

// @f4 0x1421cac20
namespace f4m_1421cac20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cac20()
{
}
}   // namespace f4m_1421cac20

// @f4 0x1421cac30
namespace f4m_1421cac30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421cac30()
{
}
}   // namespace f4m_1421cac30

// @f4 0x1421cac40
namespace f4m_1421cac40 {
namespace Scaleform {
typedef long SInt32;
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

class Socket
{
public:
    void remotePortGet(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Socket::remotePortGet() is not implemented"
void Socket::remotePortGet(SInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Socket::remotePortGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cac40

// @f4 0x1421cac70
namespace f4m_1421cac70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1421cac90(void*, Object*);

void* FUN_1421cac70(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1421cac90(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1421cac70

// @f4 0x1421cac90
namespace f4m_1421cac90 {
struct Array
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint32_t RefCount;
};

struct SPtr
{
    Array* pObject;
};

struct URLRequest
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint64_t base20;
    uint64_t base28;
    uint64_t base30;
    uint64_t base38;
    uint64_t base40;
    uint64_t base48;
    uint64_t base50;
    uint64_t base58;
    uint64_t base60;
    uint64_t base68;
    uint64_t base70;
    SPtr Headers;
};

void FUN_1420c6790(void*);

void FUN_1421cac90(URLRequest* apArg1, SPtr& apArg2)
{
    SPtr* source = &apArg1->Headers;
    if (source == &apArg2)
        return;

    Array* sourceObject = source->pObject;
    if (sourceObject != 0)
        sourceObject->RefCount = (sourceObject->RefCount + 1) & 0x8fbfffff;

    Array* resultObject = apArg2.pObject;
    if (resultObject != 0)
    {
        if (((uintptr_t)resultObject & 1) != 0)
            apArg2.pObject = (Array*)((uintptr_t)resultObject - 1);
        else if ((resultObject->RefCount & 0x3fffff) != 0)
        {
            resultObject->RefCount = resultObject->RefCount - 1;
            FUN_1420c6790(resultObject);
        }
    }

    apArg2.pObject = source->pObject;
}
}   // namespace f4m_1421cac90

// @f4 0x1421cad10
namespace f4m_1421cad10 {
extern unsigned char DAT_142ec9080[];
unsigned char FUN_1420b49a0(__int64, __int64, __int64, __int64);
void FUN_1420c6790(__int64);
__int64 FUN_142181040(__int64, __int64);

void FUN_1421cad10(__int64 obj, __int64 unused, __int64 obj2)
{
    __int64 index;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr2;
    unsigned int value5;
    if (obj2 != 0) {
        index = 0;
        if ((unsigned __int64)*(__int64*)((char*)obj2 + 0x40) > (unsigned __int64)index) {
            do {
                ptr = *(__int64*)((char*)obj + 0x28);
                value = index;
                value2 = *(__int64*)((char*)*(__int64*)((char*)ptr + 0x80) + 0x1a0);
                value3 = FUN_142181040(obj2 + 64, value);
                value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
                if (FUN_1420b49a0(value4, value3, (__int64)DAT_142ec9080, value2) == 0) goto done2;
                index = index + 1;
            } while ((unsigned __int64)index < (unsigned __int64)*(__int64*)((char*)obj2 + 0x40));
        }
    }
    if (obj2 != *(__int64*)((char*)obj + 0x78)) {
        if (obj2 != 0) {
            *(int*)((char*)obj2 + 0x20) = ((unsigned int)*(int*)((char*)obj2 + 0x20) + 1) & -1883242497;
        }
        ptr2 = *(__int64*)((char*)obj + 0x78);
        if (ptr2 != 0) {
            if (((unsigned char)ptr2 & 1) != 0) {
                *(__int64*)((char*)obj + 0x78) = ptr2 + -1;
                goto done;
            }
            value5 = *(int*)((char*)ptr2 + 0x20);
            if ((value5 & 4194303) != 0) {
                *(int*)((char*)ptr2 + 0x20) = value5 - 1;
                FUN_1420c6790(ptr2);
            }
        }
        done:
        *(__int64*)((char*)obj + 0x78) = obj2;
    }
    done2:
    return;
}
}   // namespace f4m_1421cad10

// @f4 0x1421cadf0
namespace f4m_1421cadf0 {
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
    void send(Value& result, unsigned int, const Value*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::send() is not implemented"
void SharedObject::send(Value&, unsigned int, const Value*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::send() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cadf0

// @f4 0x1421cae20
namespace f4m_1421cae20 {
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

class SharedObject
{
public:
    void setDirty(const Value& result, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::setDirty() is not implemented"
void SharedObject::setDirty(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::setDirty() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cae20

// @f4 0x1421cae50
namespace f4m_1421cae50 {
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

class SharedObject
{
public:
    void setProperty(const Value& result, const ASString&, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::SharedObject::setProperty() is not implemented"
void SharedObject::setProperty(const Value&, const ASString&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::SharedObject::setProperty() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421cae50

// @f4 0x1421cae80
namespace f4m_1421cae80 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            DAT_146577eb0->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Object {};
}}}}

typedef GFx::AS3::Instances::fl::Object* ObjPtr;
typedef HashNode<ObjPtr, ObjPtr, IdentityHash<ObjPtr> > ValT;
typedef HashsetNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<ObjPtr, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421cae80
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { DAT_146577eb0->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421cae80
