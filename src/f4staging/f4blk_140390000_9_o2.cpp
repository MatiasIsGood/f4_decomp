// src/f4staging/f4blk_140390000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x140399050
namespace f4m_140399050 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140399050(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140399050

// @f4 0x140399070
namespace f4m_140399070 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140399070(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140399070

// @f4 0x1403990c0
namespace f4m_1403990c0 {
class TESForm;
class TESClimate;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESClimate, 58>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(58, this);
}
}   // namespace f4m_1403990c0

// @f4 0x140399140
namespace f4m_140399140 {
void FUN_1403994b0(void*, int, int);

void FUN_140399140(void* apArg1)
{
    FUN_1403994b0(apArg1, 0, 0);
}
}   // namespace f4m_140399140

// @f4 0x140399150
namespace f4m_140399150 {
class TESForm;
class TESClimate;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESClimate, 58>::~ConcreteFormFactory()
{
    FUN_140151c30(58);
    FUN_140151af0(this);
}
}   // namespace f4m_140399150

// @f4 0x1403991b0
namespace f4m_1403991b0 {
// Manager object and its lock/state field shared with the allocator used below.
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1403994b0(void* object, void* context, void* callback);
void FUN_141b0f450(void* manager, uint32_t* state);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Releases an object: clears it, then, when the release flag is set, returns the
// memory to the shared manager allocator and surfaces the object pointer.
void* FUN_1403991b0(void* object, int flags)
{
    FUN_1403994b0(object, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403991b0

// @f4 0x140399210
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140399210 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESClimate;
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

ConcreteFormFactory<TESClimate, 58>* FUN_140399210(ConcreteFormFactory<TESClimate, 58>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESClimate, 58>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140399210
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140399280
namespace f4m_140399280 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c85268[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESClimate; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESClimate(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c85268;
    FUN_140151c30(58);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140399280

// @f4 0x1403992f0
namespace f4m_1403992f0 {
struct TESClimate;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140398910(TESClimate* climate);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

TESClimate* FUN_1403992f0(TESClimate* climate, uint32_t deleteFlags)
{
    FUN_140398910(climate);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, climate, false);
    }
    return climate;
}
}   // namespace f4m_1403992f0

// @f4 0x140399350
namespace f4m_140399350 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140399350(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140399350

// @f4 0x1403993f0
namespace f4m_1403993f0 {
class MemoryManager;
class TESClimate;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESClimate* FUN_140398880(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESClimate, static_cast<ENUM_FORM_ID>(58)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESClimate* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESClimate* ConcreteFormFactory<TESClimate, static_cast<ENUM_FORM_ID>(58)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x88;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140398880(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403993f0

// @f4 0x140399450
namespace f4m_140399450 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESClimate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESClimateFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3a);
}
}   // namespace f4m_140399450

// @f4 0x140399460
namespace f4m_140399460 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140399460(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140399460

// @f4 0x140399470
namespace f4m_140399470 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESClimate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESClimateFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_140399470

// @f4 0x140399480
namespace f4m_140399480 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140399480(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140399480

// @f4 0x140399490
namespace f4m_140399490 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESClimate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESClimateFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x38);
}
}   // namespace f4m_140399490

// @f4 0x1403994a0
namespace f4m_1403994a0 {
struct Object_1403994a0
{
    void FUN_1403994a0();

    uint8_t unk00[0x394];
    uint32_t flags; // 0x394
};

// Sets flag 0x7e00.
void Object_1403994a0::FUN_1403994a0()
{
    flags |= 0x7e00;
}
}   // namespace f4m_1403994a0

// @f4 0x1403994b0
namespace f4m_1403994b0 {
struct MemoryManager;
struct ChainNode;

typedef void (*NodeVisitor)(ChainNode* node, void* context);

// A singly linked chain node: only the link at offset 8 is used here.
struct ChainNode
{
    ChainNode* head;
    ChainNode* next;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t flags);

inline void FreeNode(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

void FUN_1403994b0(ChainNode* chain, NodeVisitor visitor, void* context);

// Walks the chain from its first link, passing each link to the visitor (or destroying it when there is none).
void FUN_1403994b0(ChainNode* chain, NodeVisitor visitor, void* context)
{
    if (chain->next)
    {
        do
        {
            ChainNode* following = chain->next->next;
            chain->next->next = 0;
            if (visitor)
            {
                visitor(chain->next, context);
            }
            else
            {
                ChainNode* node = chain->next;
                if (node)
                {
                    FUN_1403994b0(node, 0, 0);
                    FreeNode(node);
                }
            }
            chain->next = following;
        } while (chain->next);
    }
    chain->head = 0;
}
}   // namespace f4m_1403994b0

// @f4 0x1403995e0
namespace f4m_1403995e0 {
// addr: 0x1403995e0
// src: PC_PDB_2019 0x1403995e0
// src: RTTI class TESImageSpace (TESImageSpace constructor; member names follow the image space data layout)

extern void FUN_140151e30(void* self);   // TESForm constructor
extern void FUN_14284c680(void* self);   // ImageSpaceBaseData constructor
extern void FUN_140169080(void* self);   // TESTexture constructor
extern void* DAT_142c85348[];            // TESImageSpace vftable

struct NiColor_1403995e0
{
    float r;
    float g;
    float b;
};

struct ImageSpaceHDR_1403995e0
{
    float eyeAdaptSpeed;
    float bloomBlurRadius;
    float bloomThreshold;
    float bloomScale;
    float receiveBloomThreshold;
    float white;
    float sunlightScale;
    float skyScale;
    float eyeAdaptStrength;
};

struct ImageSpaceCinematic_1403995e0
{
    float saturation;
    float brightness;
    float contrast;
};

struct ImageSpaceTint_1403995e0
{
    float amount;
    NiColor_1403995e0 color;
};

struct ImageSpaceDepthOfField_1403995e0
{
    float strength;
    float distance;
    float range;
    float vignetteRadius;
    float vignetteStrength;
    uint32_t mode;
};

struct ImageSpaceBaseData_1403995e0
{
    ImageSpaceHDR_1403995e0 hdr;
    ImageSpaceCinematic_1403995e0 cinematic;
    ImageSpaceTint_1403995e0 tint;
    ImageSpaceDepthOfField_1403995e0 dof;
};

struct TESImageSpace_1403995e0
{
    void** vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x05];
    ImageSpaceBaseData_1403995e0 data;   // 20
    uint8_t lutTexture[0x10];            // 78 TESTexture
    void* spLutTexture;                  // 88 NiPointer<NiTexture>
};

TESImageSpace_1403995e0* FUN_1403995e0(TESImageSpace_1403995e0* self)
{
    FUN_140151e30(self);
    self->vtable = DAT_142c85348;
    FUN_14284c680(&self->data);
    FUN_140169080(self->lutTexture);
    self->spLutTexture = 0;
    self->formType = 0x5c;
    NiColor_1403995e0* tintColor = &self->data.tint.color;
    tintColor->r = 0.0f;
    tintColor->g = 0.0f;
    tintColor->b = 0.0f;
    self->data.hdr.eyeAdaptSpeed = 3.0f;
    self->data.hdr.bloomBlurRadius = 7.0f;
    self->data.hdr.bloomThreshold = 0.6f;
    self->data.hdr.bloomScale = 0.5f;
    self->data.hdr.receiveBloomThreshold = 0.15f;
    self->data.hdr.white = 0.15f;
    self->data.hdr.skyScale = 1.5f;
    self->data.hdr.sunlightScale = 1.8f;
    self->data.hdr.eyeAdaptStrength = 3.0f;
    self->data.cinematic.saturation = 0.9f;
    self->data.cinematic.brightness = 1.5f;
    self->data.cinematic.contrast = 1.1f;
    self->data.tint.amount = 0.0f;
    self->data.dof.strength = 0.0f;
    self->data.dof.distance = 0.0f;
    self->data.dof.range = 0.0f;
    self->data.dof.vignetteStrength = 0.0f;
    self->data.dof.mode = 0;
    return self;
}
}   // namespace f4m_1403995e0

// @f4 0x1403996a0
namespace f4m_1403996a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    unsigned char m78; // +0x78
    uint8_t pad79[0xf];
    Object2* m88; // +0x88
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142c85348[];
void FUN_140152030(void*);
void FUN_140152220(void*);
void FUN_1401690c0(void*);

void FUN_1403996a0(Object* apArg1)
{
    apArg1->m0 = DAT_142c85348;
    if (apArg1->m88 != 0)
    {
        Object2* value = apArg1->m88;
        apArg1->m88 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    FUN_140152220(apArg1);
    if (apArg1->m88 != 0)
    {
        Object2* value4 = apArg1->m88;
        if (_InterlockedDecrement((long*)&apArg1->m88->m8) == 0)
        {
            value4->vf1();
        }
    }
    FUN_1401690c0(&apArg1->m78);
    FUN_140152030(apArg1);
}
}   // namespace f4m_1403996a0

// @f4 0x140399b20
namespace f4m_140399b20 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void FUN_140399b20(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace f4m_140399b20

// @f4 0x140399b90
namespace f4m_140399b90 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void FUN_140399b90(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace f4m_140399b90

// @f4 0x140399c00
namespace f4m_140399c00 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void FUN_140399c00(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace f4m_140399c00

// @f4 0x140399c70
namespace f4m_140399c70 {
// src: PC_PDB_2019 0x140399c70 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142c5a490[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
bool FUN_140044040(uint8_t*, uint8_t*, uint64_t);
uint32_t FUN_141b42170(uint8_t*);
uint8_t* FUN_14006e150(uint8_t*, uint8_t*);
uint8_t* FUN_141b41fe0(uint8_t*);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141b41ca0(uint8_t*);
void FUN_141b41d40(uint8_t*, uint8_t*);

uint8_t* FUN_140399c70(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t v0;
    uint32_t r0;
    uint8_t* r1;
    uint64_t t2;
    r0 = FUN_141b42170((self + 0x80));
    if ((r0 == 0)) {
        FUN_141b41ca0(a1);
        return a1;
    } else {
        *(uint64_t*)((uint8_t*)l18) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l18 + 0x8) = 0;
        FUN_140044040(((uint8_t*)l18), DAT_142c5a490, (uint64_t)0);
        r1 = FUN_141b41fe0((self + 0x80));
        FUN_14006e150(((uint8_t*)l18), r1);
        t2 = *(uint64_t*)((uint8_t*)l18);
        FUN_141b41d40(a1, (uint8_t*)((t2 != (uint64_t)0) ? t2 : (uint64_t)DAT_142c4bb83));
        if ((t2 != (uint64_t)0)) {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t2, false);
            v0 = t2;
        } else {
            v0 = (uint64_t)0;
        }
        return a1;
    }
}
}   // namespace f4m_140399c70

// @f4 0x140399d40
namespace f4m_140399d40 {
extern "C" void* FUN_140399c70(void* self, void* out);
extern "C" void FUN_141b41fc0(void* self, void* p);
extern "C" void FUN_141b41e60(void* out);

struct Local140399d40 { void* a; };

struct Self140399d40 {
    void* f00; void* f08; void* f10; void* f18; float f20;
};

Self140399d40* FUN_140399d40(Self140399d40* self, Self140399d40* out)
{
    Local140399d40 local;
    void* p = FUN_140399c70(self, &local);
    FUN_141b41fc0(out, p);
    FUN_141b41e60(&local);
    out->f20 = 1.0f;
    *(long long*)((char*)out + 0x24) = 0;
    *(int*)((char*)out + 0x2c) = 0;
    return out;
}
}   // namespace f4m_140399d40

// @f4 0x140399d90
namespace f4m_140399d90 {
class TESForm;
class TESImageSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpace, 92>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(92, this);
}
}   // namespace f4m_140399d90

// @f4 0x140399e00
namespace f4m_140399e00 {
class TESForm;
class TESImageSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory()
{
    FUN_140151c30(92);
    FUN_140151af0(this);
}
}   // namespace f4m_140399e00

// @f4 0x140399e60
namespace f4m_140399e60 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for TESImageSpace (form type 0x5c).
struct TESImageSpaceFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c855a8; // ConcreteFormFactory<TESImageSpace, 92> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(TESImageSpaceFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESImageSpace,92> (scalar deleting destructor)
TESImageSpaceFormFactory* TESImageSpaceFormFactory_DeletingDestructor(TESImageSpaceFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c855a8;
    FUN_140151c30(0x5c);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140399e60

// @f4 0x140399ed0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140399ed0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESImageSpace;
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

ConcreteFormFactory<TESImageSpace, 92>* FUN_140399ed0(ConcreteFormFactory<TESImageSpace, 92>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140399ed0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140399f40
namespace f4m_140399f40 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1403996a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140399f40(void* object, uint32_t flags)
{
    FUN_1403996a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140399f40

// @f4 0x140399fa0
namespace f4m_140399fa0 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void* FUN_141b0efd0(Cache* cache, int size, int a3, int a4);
void FUN_1403995e0(void* entry);

// Allocates a 0xC0-byte cache entry and hands it to the initializer.
void FUN_140399fa0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* entry = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, 0);
    if (entry)
        FUN_1403995e0(entry);
}
}   // namespace f4m_140399fa0

// @f4 0x140399ff0
namespace f4m_140399ff0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESImageSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5c);
}
}   // namespace f4m_140399ff0
