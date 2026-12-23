// src/f4staging/f4blk_1402e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1402e1060
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e1060 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSTransform;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSTransform, 7>* FUN_1402e1060(ConcreteFormFactory<BGSTransform, 7>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e1060
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e10d0
namespace f4m_1402e10d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140152030(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402e10d0(void* object, uint32_t flags)
{
    FUN_140152030(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402e10d0

// @f4 0x1402e1130
namespace f4m_1402e1130 {
class MemoryManager;
class BGSTransform;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTransform* FUN_1402e0990(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTransform, static_cast<ENUM_FORM_ID>(7)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSTransform* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSTransform* ConcreteFormFactory<BGSTransform, static_cast<ENUM_FORM_ID>(7)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x48;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1402e0990(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402e1130

// @f4 0x1402e1180
namespace f4m_1402e1180 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTransformFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x7);
}
}   // namespace f4m_1402e1180

// @f4 0x1402e1190
namespace f4m_1402e1190 {
struct Object_1402e1190
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_1402e1190(const Object_1402e1190* object)
{
    return object->value;
}
}   // namespace f4m_1402e1190

// @f4 0x1402e11a0
namespace f4m_1402e11a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSTransformFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402e11a0

// @f4 0x1402e11b0
namespace f4m_1402e11b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e11b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e11b0

// @f4 0x1402e11c0
namespace f4m_1402e11c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSTransform factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSTransformFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x70);
}
}   // namespace f4m_1402e11c0

// @f4 0x1402e11d0
namespace f4m_1402e11d0 {
// addr: 0x1402e11d0
// src: RTTI (BGSAddonNode constructor)

extern void FUN_140324310(void* object);
extern void FUN_140052c50(void* swap);
extern void* DAT_142c6e338[];
extern void* DAT_142c6e678[];

struct AddonNodeData_1402e11d0
{
    uint16_t masterParticleSystemCap;
    uint8_t flags;
    uint32_t lock;
};

struct BGSAddonNode_1402e11d0
{
    void* vtableTESBoundObject;         // 00
    uint8_t unk08[0x1a - 0x08];         // 08
    uint8_t formType;                   // 1a
    uint8_t unk1b[0x68 - 0x1b];         // 1b
    void* vtableModelMaterialSwap;      // 68
    uint8_t unk70[0xa8 - 0x70];         // 70
    int32_t index;                      // a8
    uint32_t padAC;                     // ac
    void* sound;                        // b0
    void* lightData;                    // b8
    AddonNodeData_1402e11d0 nodeData;   // c0
};

BGSAddonNode_1402e11d0* FUN_1402e11d0(BGSAddonNode_1402e11d0* self)
{
    FUN_140324310(self);
    FUN_140052c50(&self->vtableModelMaterialSwap);
    self->vtableTESBoundObject = DAT_142c6e338;
    self->index = -1;
    self->vtableModelMaterialSwap = DAT_142c6e678;
    memset(&self->nodeData, 0, sizeof(self->nodeData));
    self->sound = 0;
    self->lightData = 0;
    self->formType = 0x61;
    return self;
}
}   // namespace f4m_1402e11d0

// @f4 0x1402e1240
namespace f4m_1402e1240 {
extern "C" void* DAT_142c6e338;
extern "C" void* DAT_142c6e678;
extern "C" void* DAT_1458cf080;
extern "C" void FUN_1401129f0(void* a, void* b);
extern "C" void FUN_140052c90(void* self);
extern "C" void FUN_140324400(void* self);

struct BGSAddonNode_1402e1240 {
    void* vtable;
    uint64_t unk08[12];
    void* vtable68;
};

extern "C" void FUN_1402e1240(BGSAddonNode_1402e1240* self)
{
    self->vtable = &DAT_142c6e338;
    self->vtable68 = &DAT_142c6e678;
    void* p = DAT_1458cf080;
    if (p != nullptr) {
        FUN_1401129f0(p, self);
    }
    FUN_140052c90(&self->vtable68);
    FUN_140324400(self);
}
}   // namespace f4m_1402e1240

// @f4 0x1402e12a0
namespace f4m_1402e12a0 {
// Sets an addon node form's data to its defaults: no sound or light, no particle cap and no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESObjectLIGH;

struct ADDON_DATA
{
    uint16_t masterParticleCap;
    int8_t flags;
};

// src: RTTI (BGSAddonNode)
class BGSAddonNode
{
public:
    void FUN_1402e12a0();

    unsigned char unknown000[0xB0];
    BGSSoundDescriptorForm* sound;
    TESObjectLIGH* light;
    ADDON_DATA data;
};

void BGSAddonNode::FUN_1402e12a0()
{
    sound = 0;
    light = 0;
    data = ADDON_DATA();
}
}   // namespace f4m_1402e12a0

// @f4 0x1402e1640
namespace f4m_1402e1640 {
class TESFile;
class BGSSoundDescriptorForm;
class TESObjectLIGH;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formId);

    virtual ~TESForm();

    char pad08[0x10 - 0x08];
    uint32_t flags;                 // 0x10
    char pad14[0xb0 - 0x14];
};

class BGSSoundDescriptorForm : public TESForm
{
};

class TESObjectLIGH : public TESForm
{
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t formId);
}

void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

// src: RTTI (class name), virtual function slot 22
class BGSAddonNode : public TESForm
{
public:
    virtual void InitItemImpl();

    bool IsInitialized() const { return (flags >> 3) & 1; }

    union
    {
        uint32_t soundId;                   // 0xb0
        BGSSoundDescriptorForm* pSound;
    };
    union
    {
        uint32_t lightId;                   // 0xb8
        TESObjectLIGH* pLight;
    };
};

// src: PC_PDB_2019 0x1402e1640
void BGSAddonNode::InitItemImpl()
{
    if (IsInitialized())
        return;
    uint32_t uitemp = soundId;
    if (uitemp)
    {
        AddCompileIndex(uitemp, GetFile(-1));
        pSound = BGSAudio::GetSoundDescriptor(uitemp);
    }
    uitemp = lightId;
    if (uitemp)
    {
        AddCompileIndex(uitemp, GetFile(-1));
        pLight = dynamic_cast<TESObjectLIGH*>(GetFormByNumericID(uitemp));
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace f4m_1402e1640

// @f4 0x1402e1760
namespace f4m_1402e1760 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_141cadef0();
void FUN_1402e1f30();
void FUN_1402e3060(unsigned __int64, void*);

void FUN_1402e1760(unsigned __int64 auiArg0)
{
	Result0* r0 = FUN_141cadef0();
	Result0* v0 = r0;
	if (v0)
	{
	if (((unsigned char)(v0->u18 >> 4) & 1))
	{
	unsigned int v1 = v0->u18 >> 4;
	FUN_1402e3060(auiArg0, FUN_1402e1f30);
	return;
	}
	}
}
}   // namespace f4m_1402e1760

// @f4 0x1402e1990
namespace f4m_1402e1990 {
// The object constructed here.  src: reasoned name
struct Object {
    void*    vtable;    // +0x00
    uint8_t  pad008[0x10];
    uint32_t field18;   // +0x18
    uint8_t  field1c;   // +0x1c
    uint8_t  field1d;   // +0x1d
    uint16_t pad1e;
};

// The base-class constructor and the derived initialiser.  src: reasoned name
extern "C" void FUN_141b96610(Object* self, void* arg);
extern "C" void FUN_1402e2020(Object* self, void* a2, void* a3);

// The derived vtable and the base-class argument.  src: reasoned name
extern "C" char DAT_142c6e6d8[];
extern "C" void* DAT_1458e2e88;

// Constructs the object and initialises it from the two arguments.
// src: reasoned name
Object* FUN_1402e1990(Object* self, void* a2, void* a3)
{
    FUN_141b96610(self, DAT_1458e2e88);

    void*& vt = self->vtable;
    vt = DAT_142c6e6d8;
    self->field18 = 0xffffffff;
    self->field1c = 0;
    self->field1d = 0;

    FUN_1402e2020(self, a2, a3);
    return self;
}
}   // namespace f4m_1402e1990

// @f4 0x1402e1a00
namespace f4m_1402e1a00 {
extern void* DAT_142c6e6d8[];
void FUN_1402e2320(void* apThis);
void FUN_141b96670(void* apThis);

void FUN_1402e1a00(void** apThis)
{
	*apThis = DAT_142c6e6d8;
	FUN_1402e2320(apThis);
	FUN_141b96670(apThis);
}
}   // namespace f4m_1402e1a00

// @f4 0x1402e1a30
namespace f4m_1402e1a30 {
extern const char DAT_142c6e908[];
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1458e2e88;

void* FUN_141b0efd0(void*, uint32_t, int, int);
void FUN_141b0f450(void*, void*);
void* FUN_141b41d40(void*, const char*);

void FUN_1402e1a30()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 8, 0, 0);
    if (result != 0) {
        DAT_1458e2e88 = FUN_141b41d40(result, DAT_142c6e908);
        return;
    }
    DAT_1458e2e88 = 0;
}
}   // namespace f4m_1402e1a30

// @f4 0x1402e1aa0
namespace f4m_1402e1aa0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1458e2e88;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void FUN_1402e1aa0()
{
    void* value = DAT_1458e2e88;
    if (value != 0) {
        FUN_141b41e60(value);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
    DAT_1458e2e88 = 0;
}
}   // namespace f4m_1402e1aa0

// @f4 0x1402e1e70
namespace f4m_1402e1e70 {
// addr: 0x1402e1e70
// src: reasoned from disassembly; PC_PDB_2019 0x1402e1e70

struct AddonLoopingSoundEntry_1402e1e70
{
    int refCount;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
    bool playing;
};

struct AddonLoopEntry_1402e1e70
{
    uint64_t key;
    AddonLoopingSoundEntry_1402e1e70* value;
    AddonLoopEntry_1402e1e70* next;
};

struct Iterator_1402e1e70
{
    AddonLoopEntry_1402e1e70* cur;
    AddonLoopEntry_1402e1e70* end;

    Iterator_1402e1e70(AddonLoopEntry_1402e1e70* c, AddonLoopEntry_1402e1e70* e) : cur(c), end(e) {}
    bool operator!=(const Iterator_1402e1e70& rhs) const { return cur != rhs.cur; }
    Iterator_1402e1e70& operator++()
    {
        do
        {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }
    AddonLoopEntry_1402e1e70* operator->() const { return cur; }
};

struct AddonLoopTable_1402e1e70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    AddonLoopEntry_1402e1e70* sentinel;
    uint32_t unk18;
    uint32_t unk1C;
    AddonLoopEntry_1402e1e70* data;

    static bool IsSlotUnused(const AddonLoopEntry_1402e1e70* cur, const AddonLoopEntry_1402e1e70* end)
    {
        return cur < end && cur->next == 0;
    }

    Iterator_1402e1e70 Begin() const
    {
        AddonLoopEntry_1402e1e70* c = 0;
        AddonLoopEntry_1402e1e70* e = 0;
        if (data)
        {
            e = &data[capacity];
            c = data;
            while (IsSlotUnused(c, e))
                ++c;
        }
        return Iterator_1402e1e70(c, e);
    }

    Iterator_1402e1e70 End() const
    {
        return Iterator_1402e1e70(data ? &data[capacity] : 0, 0);
    }
};

extern AddonLoopTable_1402e1e70 DAT_1436e12f8;
extern BSSpinLock DAT_1458e2e90;

struct BGSAddonNodeSoundHandleExtra_1402e1e70
{
    static void FUN_1402e1e70();
};

void BGSAddonNodeSoundHandleExtra_1402e1e70::FUN_1402e1e70()
{
    DAT_1458e2e90.Lock();
    Iterator_1402e1e70 it = DAT_1436e12f8.Begin();
    Iterator_1402e1e70 last = DAT_1436e12f8.End();
    for (; it != last; ++it)
    {
        it->value->playing = false;
    }
    DAT_1458e2e90.Unlock();
}
}   // namespace f4m_1402e1e70

// @f4 0x1402e1f30
namespace f4m_1402e1f30 {
struct RuntimeType
{
    const char* name;
    const RuntimeType* base;
};

struct SceneObject
{
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    virtual const RuntimeType* GetRuntimeType() const = 0;

    uint8_t sceneState[0x13c];
    uint32_t groupIndex;
};

struct ObjectGroup
{
    uint8_t groupState[0xc2];
    uint8_t flags;
};

struct GroupRegistry;
extern const RuntimeType DAT_145fff100;
extern GroupRegistry* DAT_1458cf080;
ObjectGroup* FUN_1401128c0(GroupRegistry* registry, uint32_t index);
void FUN_1402e17a0(ObjectGroup* group, SceneObject* object);

const RuntimeType* FUN_1402e1f30(SceneObject* object)
{
    if (object)
    {
        const RuntimeType* type = object->GetRuntimeType();
        if (type)
        {
            do
            {
                if (type == &DAT_145fff100)
                {
                    ObjectGroup* group = FUN_1401128c0(DAT_1458cf080, object->groupIndex);
                    if (group && (group->flags & 1))
                    {
                        FUN_1402e17a0(group, object);
                    }
                    return 0;
                }
                type = type->base;
            } while (type);
            return type;
        }
    }
    return 0;
}
}   // namespace f4m_1402e1f30

// @f4 0x1402e1fa0
namespace f4m_1402e1fa0 {
struct Object_1402e1fa0
{
    char pad00[0x20];
    char member[1];             // 0x20
};

struct Manager_1402e1fa0
{
    char unknown[1];
};

struct Context_1402e1fa0
{
    char unknown[1];
};

Manager_1402e1fa0* FUN_141ac9a70();
void FUN_141aca5d0(Manager_1402e1fa0* manager, Context_1402e1fa0* context, void* member, float value, int flags, void* extra);
void FUN_141ac8720(Context_1402e1fa0* context, void* other);
bool FUN_141ac8040(Context_1402e1fa0* context);

bool FUN_1402e1fa0(Context_1402e1fa0* context, Object_1402e1fa0* object, float value, void* other)
{
    FUN_141aca5d0(FUN_141ac9a70(), context, object ? object->member : 0, value, 0x10, 0);
    FUN_141ac8720(context, other);
    return FUN_141ac8040(context);
}
}   // namespace f4m_1402e1fa0
