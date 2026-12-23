// src/f4staging/f4blk_142220000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142229000
namespace f4m_142229000 {
extern double DAT_142eb4330;

struct Object_142229000 {
    uint8_t unk00[0x98]; 
    double value;        
};

void FUN_1422225d0(Object_142229000* self, double first, double second);

void FUN_142229000(Object_142229000* self, double first, double second)
{
    FUN_1422225d0(self, first, second);
    self->value = second * 20.0;
}
}   // namespace f4m_142229000

// @f4 0x142229040
namespace f4m_142229040 {
struct Record_142229040 { unsigned char unknown[0xa0]; double value; };

void FUN_142229040(const Record_142229040* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142229040

// @f4 0x142229060
namespace f4m_142229060 {
struct Record_142229060 { unsigned char unknown[0xa8]; double value; };

void FUN_142229060(const Record_142229060* self, double* result)
{
    *result = self->value * 0.05;
}
}   // namespace f4m_142229060

// @f4 0x142229080
namespace f4m_142229080 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_events {

class Event
{
public:
    void targetGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    fl::Object* target;
};

// src: STRING "target" (property getter of the ActionScript class flash.events.Event)
void Event::targetGet(SPtr<fl::Object>& result)
{
    result.SetPtr(target);
}

}
}
}
}
}
}   // namespace f4m_142229080

// @f4 0x142229090
namespace f4m_142229090 {
// src: PC_PDB_2019 0x142229090
namespace Scaleform { namespace GFx {
struct ASStringNode { int pad[6]; int RefCount; void ReleaseNode(); };
struct ASString { ASStringNode* pNode; };
namespace AS3 { namespace Instances { namespace fl_events {
struct Event { char b[96]; };
struct TextEvent : Event {
    char pad2[16];
    ASString Text;
    void textGet(ASString& result);
};
void TextEvent::textGet(ASString& result) {
    ASStringNode* n = Text.pNode;
    n->RefCount++;
    ASStringNode* old = result.pNode;
    if (--old->RefCount == 0) old->ReleaseNode();
    result.pNode = n;
}
}}}}}
}   // namespace f4m_142229090

// @f4 0x1422290d0
namespace f4m_1422290d0 {
struct RefCounted_14222d0b0;

struct RefCounted_1422290d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct Owner_1422290d0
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
    RefCounted_1422290d0* target;   
};
void FUN_1421aca00(RefCounted_14222d0b0*);

void FUN_1422290d0(Owner_1422290d0* owner, RefCounted_1422290d0** slot)
{
    RefCounted_1422290d0* incoming = owner->target;
    ++incoming->refCount;

    RefCounted_1422290d0* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00((RefCounted_14222d0b0*)previous);

    *slot = incoming;
}
}   // namespace f4m_1422290d0

// @f4 0x142229110
namespace f4m_142229110 {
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

void FUN_142229110(Scaleform::GFx::AS3::Instances::fl_net::URLRequest* object, const Scaleform::GFx::AS3::Value& value, const Scaleform::GFx::ASString& source)
{
    Scaleform::GFx::ASStringNode* node = source.node;
    ++node->refCount;
    Scaleform::GFx::ASStringNode* previous = object->stringNode;
    if (--previous->refCount == 0)
        previous->ReleaseNode();
    object->stringNode = node;
}
}   // namespace f4m_142229110

// @f4 0x142229140
namespace f4m_142229140 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    int32_t refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* node;
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

struct StatusEvent
{
    uint8_t unknown000[0x60];
    ASString Code;
    ASString Level;
};

}}}}}

void FUN_142229140(Scaleform::GFx::AS3::Instances::fl_events::StatusEvent* object, const Scaleform::GFx::AS3::Value& result, const Scaleform::GFx::ASString& value)
{
    Scaleform::GFx::ASStringNode* node = value.node;
    ++node->refCount;

    Scaleform::GFx::ASStringNode* previous = object->Code.node;
    --previous->refCount;
    if (previous->refCount == 0)
        previous->ReleaseNode();

    object->Code.node = node;
}
}   // namespace f4m_142229140

// @f4 0x142229170
namespace f4m_142229170 {
struct Record_142229170
{
    unsigned char unknown[0x78];
    unsigned __int64 value;
};

void FUN_142229170(const Record_142229170* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142229170

// @f4 0x142229180
namespace f4m_142229180 {
struct Record_142229180
{
    unsigned char unknown[0x98];
    unsigned __int64 value;
};

void FUN_142229180(const Record_142229180* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142229180

// @f4 0x142229190
namespace f4m_142229190 {
struct Record_142229190
{
    unsigned char unknown[0x78];
    double value;
};

void FUN_142229190(Record_142229190* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142229190

// @f4 0x1422291a0
namespace f4m_1422291a0 {
struct Source_1422291a0 { unsigned char unknown[0x10]; uint64_t value; };
struct Target_1422291a0 { unsigned char unknown[0x98]; uint64_t value; };

void FUN_1422291a0(Target_1422291a0* target, const Source_1422291a0* source)
{
    target->value = source->value;
}
}   // namespace f4m_1422291a0
