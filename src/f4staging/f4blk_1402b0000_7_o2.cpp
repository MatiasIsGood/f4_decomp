// src/f4staging/f4blk_1402b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"

// @f4 0x1402b7380
namespace f4m_1402b7380 {
// FUN_1402b7380: 351 bytes.
// src: PC_PDB_2019 0x1402b7380
// Original source file: Shared/TempEffects/BSDismember.cpp
// A collision-object filter: rejects effects of the wrong kind or with a different
// geometry match, clears the flag on a flagged link, and disables the segments
// that the geometry segment data reports as enabled.

struct Form_1402b7380
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual Form_1402b7380* getLinked();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void setFlag(bool enable);
    virtual void unk170();
    virtual int getKind();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual Form_1402b7380* getTarget();

    uint8_t unk08Pad[0x38];
    Form_1402b7380* match;
    Form_1402b7380* link;
    uint8_t unk50Pad[0xB8];
    uint8_t flag;
};

struct Source_1402b7380
{
    uint8_t unk00[0x94];
    int32_t id;
};

struct Context_1402b7380
{
    Form_1402b7380** form;
    Source_1402b7380* source;
    uint32_t* skipIndex;
};

struct Ref_1402b7380
{
    Form_1402b7380* object;
};

uint32_t FUN_141b9d810(void* target, int32_t id);
bool FUN_141b9d650(void* target, int32_t id, uint32_t index);
void FUN_141b9d510(void* target, int32_t id, uint32_t index, uint32_t flags);
void FUN_141b9ddb0(void* target);

int FUN_1402b7380(Context_1402b7380* context, Ref_1402b7380* ref)
{
    if (ref->object->getKind() != 3)
        return 1;

    if (ref->object->match != *context->form)
        return 1;

    Form_1402b7380* node = ref->object->link;
    if (node->flag & 1)
    {
        (*context->form)->setFlag(true);
        return 1;
    }

    if (Form_1402b7380* child = node->getLinked())
    {
        void* first = child->getTarget();
        void* second = (*context->form)->getTarget();
        uint32_t count = FUN_141b9d810(first, context->source->id);

        if (count != 0)
        {
            for (uint32_t i = 0; i < count; ++i)
            {
                if (*context->skipIndex == i || !FUN_141b9d650(first, context->source->id, i))
                    FUN_141b9d510(second, context->source->id, i, 0);
            }
        }
        else
        {
            if (!FUN_141b9d650(first, context->source->id, 0xff))
                FUN_141b9d510(second, context->source->id, 0xff, 0);
        }

        FUN_141b9ddb0(second);
    }
    return 1;
}
}   // namespace f4m_1402b7380

// @f4 0x1402b7500
namespace f4m_1402b7500 {
struct Vector3f // src: reasoned
{
    float x;
    float y;
    float z;
};

struct TransformBlock // src: reasoned
{
    uint32_t flags;
    Vector3f vec;

    void CopyFrom( const TransformBlock& rhs )
    {
        float    z = rhs.vec.z;
        float    y = rhs.vec.y;
        float    x = rhs.vec.x;
        uint32_t f = rhs.flags;
        flags      = f;
        vec.x      = x;
        vec.y      = y;
        vec.z      = z;
    }
};

struct SourceData // src: reasoned
{
    uint64_t       header[6];   // 0x00..0x2F
    TransformBlock block30;     // 0x30..0x3F
    TransformBlock block40;     // 0x40..0x4F
    uint32_t       value50;     // 0x50
    Vector3f       vec54;       // 0x54..0x5F
    uint32_t       word60;      // 0x60
    uint32_t       word64;      // 0x64
    uint32_t       word68;      // 0x68
    uint32_t       word6C;      // 0x6C
    uint64_t       extra[18];   // 0x70..0xFF
    void*          guardPtr100; // 0x100
};

struct TargetVftable // src: reasoned
{
    void*       slots[46];
    SourceData* ( *GetData )( void* self, void* outArg );
};

struct TargetObj // src: reasoned
{
    TargetVftable* vftable;
};

struct TargetContainer // src: reasoned
{
    TargetObj* obj;
};

struct TargetHolder // src: reasoned
{
    TargetContainer* container;
};

uint32_t CopySourceData( TargetHolder* holder, SourceData* dst ) // src: reasoned
{
    if ( dst->guardPtr100 == nullptr )
    {
        SourceData* src = holder->container->obj->vftable->GetData(
            holder->container->obj, &dst->header[2] );
        if ( src != nullptr )
        {
            dst->block30.CopyFrom( src->block30 );
            dst->block40.CopyFrom( src->block40 );
            uint32_t v50 = src->value50;
            float    x54 = src->vec54.x;
            float    y58 = src->vec54.y;
            float    z5c = src->vec54.z;
            dst->value50 = v50;
            dst->vec54.x = x54;
            dst->vec54.y = y58;
            dst->vec54.z = z5c;
            dst->word60  = src->word60;
            dst->word64  = src->word64;
            dst->word68  = src->word68;
            dst->word6C  = src->word6C;
        }
    }
    return 0;
}
}   // namespace f4m_1402b7500

// @f4 0x1402b75d0
namespace f4m_1402b75d0 {
extern "C" void* DAT_1458d5010;
extern "C" void FUN_141b9cd40(void* self);

extern "C" int FUN_1402b75d0(void* self, void* obj)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x10) == DAT_1458d5010) {
        return 2;
    }
    void** vtable = *reinterpret_cast<void***>(obj);
    void* r = reinterpret_cast<void*(*)(void*)>(vtable[0x40 / 8])(obj);
    if (r != nullptr) {
        void** vt2 = *reinterpret_cast<void***>(r);
        void* r2 = reinterpret_cast<void*(*)(void*)>(vt2[0x1d8 / 8])(r);
        if (r2 != nullptr) {
            FUN_141b9cd40(r2);
        }
    }
    return 0;
}
}   // namespace f4m_1402b75d0

// @f4 0x1402b7620
namespace f4m_1402b7620 {
// FUN_1402b7620: returns 2 when the object's name is the special name; otherwise refreshes the
// geometry of its 3D (slot 8, then slot 59) and returns 0.

struct GeometryData;

void FUN_141b9cd40(GeometryData* a_geometry);

class Loaded3D
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual GeometryData* GetGeometry();
};

extern void* DAT_1458d5010;

class NamedObject3D
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual Loaded3D* Get3D();

    unsigned int FUN_1402b7620();

    unsigned char pad08[0x8];
    void* name;
};

unsigned int NamedObject3D::FUN_1402b7620()
{
    if (name == DAT_1458d5010) {
        return 2;
    }
    Loaded3D* loaded = Get3D();
    if (loaded) {
        GeometryData* geometry = loaded->GetGeometry();
        if (geometry) {
            FUN_141b9cd40(geometry);
        }
    }
    return 0;
}
}   // namespace f4m_1402b7620

// @f4 0x1402b7690
namespace f4m_1402b7690 {
uint64_t FUN_141d7f710(uint64_t);

uint32_t FUN_1402b7690(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult1 = FUN_141d7f710(arg2);
        if (!(callResult1 == 0)) {
            const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x44);
            if (!((value2 & 0x1f00) != 0x100)) {
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint16_t value4 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x46);
                *reinterpret_cast<uint32_t*>(value3) = static_cast<uint32_t>(value4);
                *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x40) | 0x10000000);
                return 0;
            }
            *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x40) | 0x10000000);
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1402b7690

// @f4 0x1402b76f0
namespace f4m_1402b76f0 {
extern "C" void* FUN_141d7f710(void* self);

struct FUN_1402b76f0_Struct {
    uint32_t* unk00;
};

extern "C" int32_t FUN_1402b76f0(FUN_1402b76f0_Struct* self, void* param)
{
    if (param != nullptr) {
        void* result = FUN_141d7f710(param);
        if (result != nullptr) {
            uint32_t* ptr = self->unk00;
            uint16_t value = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(result) + 0x46);
            if (value != *ptr) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x40) &= 0xEFFFFFFF;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1402b76f0

// @f4 0x1402b7750
namespace f4m_1402b7750 {
struct Candidate {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
    uint32_t kind;
};

struct Filter {
    uint32_t* wanted;
    uint32_t* source;
};

extern void* DAT_1458e2a00;
extern void* DAT_145ac64f0;
Candidate* FUN_141b97a10(void* object, void* type);
void FUN_140d58c80(void* manager, uint32_t* id, void* object, uint32_t flag);

int32_t FUN_1402b7750(Filter* self, void* object)
{
    if (object) {
        Candidate* c = FUN_141b97a10(object, &DAT_1458e2a00);
        if (c) {
            uint32_t wanted = *self->wanted;
            if (c->id == wanted || wanted == (uint32_t)-1) {
                switch (c->kind) {
                case 1:
                case 3: {
                    uint32_t id = *self->source;
                    FUN_140d58c80(DAT_145ac64f0, &id, object, 0);
                    break;
                }
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1402b7750

// @f4 0x1402b7830
namespace f4m_1402b7830 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402b7830(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402b7830

// @f4 0x1402b78b0
namespace f4m_1402b78b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402b78b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402b78b0

// @f4 0x1402b7940
namespace f4m_1402b7940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402b7940(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402b7940

// @f4 0x1402b7990
namespace f4m_1402b7990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402b7990(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402b7990

// @f4 0x1402b7a10
namespace f4m_1402b7a10 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402b7a10(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402b7a10

// @f4 0x1402b7a30
namespace f4m_1402b7a30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402b7a30(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402b7a30

// @f4 0x1402b7ae0
namespace f4m_1402b7ae0 {
class TESForm;
class FormEntryArray;

struct FormEntry1402b7ae0 {
    TESForm* form;
};

struct FormTypeCollector1402b7ae0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1402b7ae0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402b7ae0(FormTypeCollector1402b7ae0* collector, const FormEntry1402b7ae0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1402b7ae0

// @f4 0x1402b7b20
namespace f4m_1402b7b20 {
void FUN_1400115b0(void* apArg1);

int FUN_1402b7b20(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1402b7b20

// @f4 0x1402b7b40
namespace f4m_1402b7b40 {
class MemoryManager;
namespace BSDismember {
class BSShaderDismembermentExtraData;
}

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismember::BSShaderDismembermentExtraData* FUN_14283a3c0(void* storage, unsigned flags);

// src: RTTI identifies the constructed type.
BSDismember::BSShaderDismembermentExtraData* FUN_1402b7b40()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x38;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14283a3c0(storage, 0);
    }
    return nullptr;
}
}   // namespace f4m_1402b7b40

// @f4 0x1402b7ba0
namespace f4m_1402b7ba0 {
class MemoryManager;
namespace BSDismember {
class BSShaderDismembermentExtraData;
}

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismember::BSShaderDismembermentExtraData* FUN_14283a3c0(void* storage, unsigned flags);

// src: RTTI identifies the constructed type.
BSDismember::BSShaderDismembermentExtraData* FUN_1402b7ba0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x38;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14283a3c0(storage, 0);
    }
    return nullptr;
}
}   // namespace f4m_1402b7ba0

// @f4 0x1402b7c10
namespace f4m_1402b7c10 {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* FUN_1402bbec0(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* FUN_1402b7c10()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x198;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1402bbec0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402b7c10

// @f4 0x1402b7c70
namespace f4m_1402b7c70 {
class MemoryManager;
class BSDismembermentExtraData;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSDismembermentExtraData* FUN_1402bbec0(void* storage);

// src: RTTI identifies the constructed type.
BSDismembermentExtraData* FUN_1402b7c70()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x198;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1402bbec0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402b7c70

// @f4 0x1402b7d00
namespace f4m_1402b7d00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1402b7d00(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1402b7d00

// @f4 0x1402b7d50
namespace f4m_1402b7d50 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1402b7d50(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1402b7d50

// @f4 0x1402b7dc0
namespace f4m_1402b7dc0 {
extern "C" void* FUN_1402c00f0(void* self);

struct Cls_1402b7dc0 {
    uint8_t unk00[0x30];
    uint32_t count;
};

struct RefCounted_1402b7dc0 {
    void* unk00;
    volatile long refCount;
};

extern "C" uint32_t FUN_1402b7dc0(Cls_1402b7dc0* self, RefCounted_1402b7dc0* item)
{
    RefCounted_1402b7dc0** slot = static_cast<RefCounted_1402b7dc0**>(FUN_1402c00f0(self));
    if (slot != nullptr) {
        *slot = item;
        if (item != nullptr) {
            _InterlockedIncrement(&item->refCount);
        }
    }
    return self->count - 1;
}
}   // namespace f4m_1402b7dc0

// @f4 0x1402b7e10
namespace f4m_1402b7e10 {
extern void FUN_1402b7ee0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1402b7e10(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_1402b7ee0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 8) = 0;
}
}   // namespace f4m_1402b7e10

// @f4 0x1402b7e70
namespace f4m_1402b7e70 {
extern void FUN_1402b7fe0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1402b7e70(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_1402b7fe0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1402b7e70

// @f4 0x1402b7ee0
namespace f4m_1402b7ee0 {

// src: PC_PDB_2019 0x1402b7ee0

struct Node;
struct NoOpFunctor {};

struct Pool {
    uint8_t pad0[0x0C];
    uint32_t used_bytes_0x0c;
    uint8_t pad10[0x08];
    Node* free_head_0x18;

    void FUN_1402b7ee0(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

struct Node {
    NiRefObject* entries_0x00[6];
    Node* children_0x30[7];
    uint32_t count_0x68;
};

void FUN_141b138c0(Pool* pool, Node* node);

void Pool::FUN_1402b7ee0(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory) {
    Node* node = *appNode;
    if (node != nullptr) {
        unsigned int count = node->count_0x68;
        if (count != 0) {
            Node** cursor = node->children_0x30;
            long long offset = (long long)(char*)node - (long long)(char*)cursor;
            do {
                FUN_1402b7ee0(cursor, arFunctor, abFreeMemory);
                NiRefObject* object = *(NiRefObject**)((char*)cursor + offset);
                if (object != nullptr) {
                    object->DecRefCount();
                }
                ++cursor;
            } while (--count != 0);
            FUN_1402b7ee0(cursor, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            FUN_141b138c0(this, node);
            used_bytes_0x0c -= 6;
            *appNode = nullptr;
            return;
        }
        node->children_0x30[0] = free_head_0x18;
        node->count_0x68 = 0;
        free_head_0x18 = node;
        *appNode = nullptr;
        return;
    }
    *appNode = nullptr;
}
}   // namespace f4m_1402b7ee0

// @f4 0x1402b7fe0
namespace f4m_1402b7fe0 {
// FUN_1402b7fe0: empties a subtree of a block-based map: for a node with keys, every child subtree is emptied first
// (each key's string destroyed after its child), then the last child; the node is then given back
// (FUN_141b138c0, counting 6 units less) or, when not releasing, put on the spare chain; the link to it is cleared.
// The map and its nodes are private stand-ins in own words (a spare node's first child link holds the next spare);
// BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    const void* data;
};

struct MapNode
{
    BSFixedString keys[6];
    MapNode* children[7];
    uint32_t count;
    uint8_t unknown06c[0x4];
};

struct BlockMap
{
    void FUN_1402b7fe0(MapNode*& link, uint32_t* scratch, bool release);
    void FUN_141b138c0(MapNode* node);   // gives a node back

    uint8_t unknown000[0xc];
    int32_t units;
    MapNode* root;
    MapNode* spare;
};

void BlockMap::FUN_1402b7fe0(MapNode*& link, uint32_t* scratch, bool release)
{
    MapNode* node = link;
    if (node)
    {
        uint32_t count = node->count;
        if (count)
        {
            MapNode** child = node->children;
            BSFixedString* key = node->keys;
            do
            {
                FUN_1402b7fe0(*child, scratch, release);
                key->~BSFixedString();
                ++child;
                ++key;
            } while (--count);
            FUN_1402b7fe0(*child, scratch, release);
        }
        if (release)
        {
            FUN_141b138c0(node);
            units -= 6;
        }
        else
        {
            node->children[0] = spare;
            node->count = 0;
            spare = node;
        }
    }
    link = 0;
}
}   // namespace f4m_1402b7fe0
