// src/f4staging/f4blk_140370000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140379000
namespace f4m_140379000 {
void FUN_140379000(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x90) = value;
}
}   // namespace f4m_140379000

// @f4 0x140379010
namespace f4m_140379010 {
void FUN_140379010(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x94) = value;
}
}   // namespace f4m_140379010

// @f4 0x140379020
namespace f4m_140379020 {
void FUN_140379020(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x98) = value;
}
}   // namespace f4m_140379020

// @f4 0x140379030
namespace f4m_140379030 {
void FUN_140379030(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x9c) = value;
}
}   // namespace f4m_140379030

// @f4 0x140379040
namespace f4m_140379040 {
// Owner of a float at 0x2c; the class is not identified yet.
class Unknown140379040 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int unk28;
    float unk2c;

    float FUN_140379040() const;
};

// Returns the float stored at 0x2c.
float Unknown140379040::FUN_140379040() const
{
    return unk2c;
}
}   // namespace f4m_140379040

// @f4 0x140379050
namespace f4m_140379050 {
// Stand-in for the object whose length field this setter writes.
struct LengthOwner50
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint32_t unk28; // 28
    float length;   // 2C
};

void FUN_140379050(LengthOwner50* owner, float length)
{
    owner->length = length;
}
}   // namespace f4m_140379050

// @f4 0x140379060
namespace f4m_140379060 {
// Owner of a float at 0x30; the class is not identified yet.
class Unknown140379060 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float unk30;

    float FUN_140379060() const;
};

// Returns the float stored at 0x30.
float Unknown140379060::FUN_140379060() const
{
    return unk30;
}
}   // namespace f4m_140379060

// @f4 0x140379070
namespace f4m_140379070 {
struct Self140379070 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - field accessor at offset 0x30
void FUN_140379070(Self140379070* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379070

// @f4 0x140379080
namespace f4m_140379080 {
// Owner of a float at 0x7c; the class is not identified yet.
class Unknown140379080 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    int unk78;
    float unk7c;

    float FUN_140379080() const;
};

// Returns the float stored at 0x7c.
float Unknown140379080::FUN_140379080() const
{
    return unk7c;
}
}   // namespace f4m_140379080

// @f4 0x140379090
namespace f4m_140379090 {
struct Self140379090 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; int f078;
    float value;
};

// src: reasoned - field accessor at offset 0x7c
void FUN_140379090(Self140379090* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379090

// @f4 0x1403790a0
namespace f4m_1403790a0 {
float FUN_1403790a0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x80);
}
}   // namespace f4m_1403790a0

// @f4 0x1403790b0
namespace f4m_1403790b0 {
void FUN_1403790b0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x80) = value;
}
}   // namespace f4m_1403790b0

// @f4 0x1403790c0
namespace f4m_1403790c0 {
float FUN_1403790c0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}
}   // namespace f4m_1403790c0

// @f4 0x1403790d0
namespace f4m_1403790d0 {
void FUN_1403790d0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xa0) = value;
}
}   // namespace f4m_1403790d0

// @f4 0x1403790e0
namespace f4m_1403790e0 {
float FUN_1403790e0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}
}   // namespace f4m_1403790e0

// @f4 0x1403790f0
namespace f4m_1403790f0 {
void FUN_1403790f0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xa4) = value;
}
}   // namespace f4m_1403790f0

// @f4 0x140379100
namespace f4m_140379100 {
// Owner of a float at 0x44; the class is not identified yet.
class Unknown140379100 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    float unk44;

    float FUN_140379100() const;
};

// Returns the float stored at 0x44.
float Unknown140379100::FUN_140379100() const
{
    return unk44;
}
}   // namespace f4m_140379100

// @f4 0x140379110
namespace f4m_140379110 {
struct Self140379110 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; int f040;
    float value;
};

// src: reasoned - field accessor at offset 0x44
void FUN_140379110(Self140379110* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379110

// @f4 0x140379120
namespace f4m_140379120 {
struct Self140379120 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; int f068;
    float value;
};

// src: reasoned - field accessor at offset 0x6c
float FUN_140379120(Self140379120* self)
{
    return self->value;
}
}   // namespace f4m_140379120

// @f4 0x140379130
namespace f4m_140379130 {
struct Self140379130 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; int f068;
    float value;
};

// src: reasoned - field accessor at offset 0x6c
void FUN_140379130(Self140379130* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379130

// @f4 0x140379140
namespace f4m_140379140 {
float FUN_140379140(const void* lightingTemplate)
{
    const char* data = static_cast<const char*>(lightingTemplate);
    const float* fogHighDensityScale = reinterpret_cast<const float*>(data + 0x8C);
    return *fogHighDensityScale;
}
}   // namespace f4m_140379140

// @f4 0x140379150
namespace f4m_140379150 {
void FUN_140379150(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x8c) = value;
}
}   // namespace f4m_140379150

// @f4 0x140379160
namespace f4m_140379160 {
struct Self140379160 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - field accessor at offset 0x40
float FUN_140379160(Self140379160* self)
{
    return self->value;
}
}   // namespace f4m_140379160

// @f4 0x140379170
namespace f4m_140379170 {
struct Self140379170 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - field accessor at offset 0x40
void FUN_140379170(Self140379170* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379170

// @f4 0x140379180
namespace f4m_140379180 {
struct Self140379180 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068;
    float value;
};

// src: reasoned - field accessor at offset 0x70
float FUN_140379180(Self140379180* self)
{
    return self->value;
}
}   // namespace f4m_140379180

// @f4 0x140379190
namespace f4m_140379190 {
struct Self140379190 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068;
    float value;
};

// src: reasoned - field accessor at offset 0x70
void FUN_140379190(Self140379190* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379190

// @f4 0x1403791a0
namespace f4m_1403791a0 {
struct Self1403791a0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; int f070;
    float value;
};

// src: reasoned - field accessor at offset 0x74
float FUN_1403791a0(Self1403791a0* self)
{
    return self->value;
}
}   // namespace f4m_1403791a0

// @f4 0x1403791b0
namespace f4m_1403791b0 {
struct Self1403791b0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; int f070;
    float value;
};

// src: reasoned - field accessor at offset 0x74
void FUN_1403791b0(Self1403791b0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_1403791b0

// @f4 0x1403791c0
namespace f4m_1403791c0 {
struct Object_1403791c0
{
    uint32_t FUN_1403791c0(int32_t index) const;

    uint8_t unk00[0xB8];
    uint32_t values[1]; // 0xB8
};

// Returns the value at the index.
uint32_t Object_1403791c0::FUN_1403791c0(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_1403791c0

// @f4 0x1403791e0
namespace f4m_1403791e0 {
float FUN_1403791e0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xd4);
}
}   // namespace f4m_1403791e0

// @f4 0x1403794c0
namespace f4m_1403794c0 {
class TESFile;
class BGSGodRays;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    char pad14[0xB0 - 0x14];
    union
    {
        uint32_t godRaysId;     // 0xB0
        BGSGodRays* godRays;
    };
    bool IsDeleted() const { return (flags >> 3) & 1; }
};

class BGSGodRays : public TESForm
{
};

TESForm* FUN_140152c90(uint32_t formId);
void FUN_140153d70(void* self, bool flag);

class BGSLightingTemplate : public TESForm
{
public:
    void FUN_1403794c0();

};

void BGSLightingTemplate::FUN_1403794c0()
{
    if (!IsDeleted())
    {
        uint32_t id = godRaysId;
        if (id)
        {
            AddCompileIndex(id, GetFile(-1));
            godRays = dynamic_cast<BGSGodRays*>(FUN_140152c90(id));
        }
        FUN_140153d70(this, true);
    }
}
}   // namespace f4m_1403794c0

// @f4 0x1403795a0
namespace f4m_1403795a0 {
class TESForm;
class BGSLightingTemplate;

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
ConcreteFormFactory<BGSLightingTemplate, 112>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(112, this);
}
}   // namespace f4m_1403795a0

// @f4 0x140379610
namespace f4m_140379610 {
struct Member28
{
	char data[0x20];
};

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned __int64 u1c;
	unsigned int u24;
	Member28 k28;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned int u54;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
	unsigned int u74;
	unsigned int u78;
	unsigned __int64 u7c;
	unsigned __int64 u84;
};
#pragma pack(pop)
void FUN_14018b4c0(void* apThis);

Object* FUN_140379610(Object* apThis)
{
	FUN_14018b4c0(&apThis->k28);
	apThis->u1c = 0x3f800000;
	apThis->u18 = 0;
	apThis->u48 = 0;
	apThis->u54 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u84 = 0;
	apThis->u68 = 0;
	apThis->u24 = 0x3f800000;
	apThis->u4c = 0x3f800000;
	apThis->u58 = 0x79f;
	apThis->u60 = 0x461c4000;
	apThis->u7c = 0x3f800000;
	apThis->u6c = 0x3f800000;
	apThis->u70 = 0x3f800000;
	apThis->u74 = 0x3f800000;
	apThis->u78 = 0x3f800000;
	return apThis;
}
}   // namespace f4m_140379610

// @f4 0x1403796a0
namespace f4m_1403796a0 {
class TESForm;
class BGSLightingTemplate;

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
ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory()
{
    FUN_140151c30(112);
    FUN_140151af0(this);
}
}   // namespace f4m_1403796a0

// @f4 0x140379700
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140379700 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSLightingTemplate;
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

ConcreteFormFactory<BGSLightingTemplate, 112>* FUN_140379700(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140379700
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140379770
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140379770 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSLightingTemplate;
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

ConcreteFormFactory<BGSLightingTemplate, 112>* FUN_140379770(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140379770
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403797e0
namespace f4m_1403797e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140152030(void* object);

// src: RTTI (BGSLightingTemplate, vtable slot 0 is its scalar deleting destructor)
class BGSLightingTemplate
{
public:
	virtual ~BGSLightingTemplate() { FUN_140152030(this); }

	void* FUN_1403797e0(unsigned int flags);
};

void* BGSLightingTemplate::FUN_1403797e0(unsigned int flags)
{
	this->BGSLightingTemplate::~BGSLightingTemplate();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1403797e0

// @f4 0x140379840
namespace f4m_140379840 {
struct Result1;

struct Member20_Result1
{
	char data[0x90];
};

struct Memberb8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20_Result1 k20;
	unsigned __int64 ub0;
	Memberb8_Result1 kb8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c83078[];
void FUN_141b0f450(void*, void*);
void FUN_140151e30(Result1*);
void FUN_140379610(void*);
void FUN_14018b4c0(void*);

Result1* FUN_140379840()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0xd8, 0, false));
	if (r1)
	{
	FUN_140151e30(r1);
	r1->pVtable = DAT_142c83078;
	FUN_140379610(&r1->k20);
	FUN_14018b4c0(&r1->kb8);
	r1->u1a = 0x70;
	r1->ub0 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140379840

// @f4 0x1403798d0
namespace f4m_1403798d0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLightingTemplateFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x70);
}
}   // namespace f4m_1403798d0

// @f4 0x1403798e0
namespace f4m_1403798e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403798e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403798e0

// @f4 0x1403798f0
namespace f4m_1403798f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLightingTemplateFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_1403798f0

// @f4 0x140379900
namespace f4m_140379900 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140379900(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140379900

// @f4 0x140379910
namespace f4m_140379910 {
class LightingTemplateFormFactory
{
public:
    unsigned int FUN_140379910() const;
};

// The factory's registered object type for BGSLightingTemplate.
unsigned int LightingTemplateFormFactory::FUN_140379910() const
{
    return 87;
}
}   // namespace f4m_140379910

// @f4 0x140379920
namespace f4m_140379920 {
// Indexed read of a 32-bit element from a contiguous array; the index is signed.
int FUN_140379920(const int* elements, int index)
{
    return elements[index];
}
}   // namespace f4m_140379920

// @f4 0x140379930
namespace f4m_140379930 {
struct Self140379930 {
    void* f000; void* f008; void* f010; int f018;
    float value;
};

// src: reasoned - field accessor at offset 0x1c
float FUN_140379930(Self140379930* self)
{
    return self->value;
}
}   // namespace f4m_140379930

// @f4 0x140379940
namespace f4m_140379940 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140379940(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140379940

// @f4 0x140379960
namespace f4m_140379960 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140379960(void **item);
};

bool HolderStub::FUN_140379960(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140379960

// @f4 0x1403799a0
namespace f4m_1403799a0 {
extern const char DAT_1436e8c70[];

// BSReadWriteLock::BSReadWriteLock  // src: PC_PDB_2019 0x141b10910
struct BSReadWriteLock_FUN_141b10910 : BSSpinLock
{
    BSReadWriteLock_FUN_141b10910() throw();
};

struct LoadedReferenceMap
{
    LoadedReferenceMap() throw();

    BSReadWriteLock_FUN_141b10910 Lock;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t pad10;
    uint32_t uiCount;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    const char* pFree;
    uint64_t pad28;
    void* pAllocator;
};

// src: PC_PDB_2019 0x1403799a0
LoadedReferenceMap::LoadedReferenceMap() throw()
{
    uiCount = 0;
    uiCapacity = 0;
    uiFreeCount = 0;
    pFree = DAT_1436e8c70;
    pAllocator = 0;
}
}   // namespace f4m_1403799a0

// @f4 0x1403799e0
namespace f4m_1403799e0 {
extern "C" void FUN_14037ce50(void* self, void* a);
extern "C" void FUN_14037c3f0(void* self);

struct Cls_1403799e0 {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20[0x10];
    void* unk30;
};

extern "C" void FUN_1403799e0(Cls_1403799e0* self)
{
    void* rbx = self->unk30;
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 0x10;
    if (rbx != nullptr) {
        uint32_t edi = *reinterpret_cast<uint32_t*>(rsi + 4);
        if (edi != 0) {
            uint64_t rbp = 0;
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    FUN_14037ce50(rbx, reinterpret_cast<uint8_t*>(rbx) + 4);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
    } else {
        *reinterpret_cast<uint32_t*>(rsi + 4) = 0;
    }
    uint32_t eax = *reinterpret_cast<uint32_t*>(rsi + 4);
    *reinterpret_cast<uint32_t*>(rsi + 8) = eax;
    *reinterpret_cast<uint32_t*>(rsi + 0xc) = eax;
    FUN_14037c3f0(rsi);
}
}   // namespace f4m_1403799e0

// @f4 0x140379c30
namespace f4m_140379c30 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_14000a8a0(void* out, void* obj);
extern "C" uint32_t DAT_1438cce04;

struct Cls_140379c30 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34[4];
    uint8_t unk38[8];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    float unk4c;
};

extern "C" Cls_140379c30* FUN_140379c30(Cls_140379c30* self, uint32_t a, void* r8, void* r9, float f)
{
    self->unk00 = a;
    uint64_t zero = 0;
    self->unk08 = zero;
    (&self->unk10)[0] = 0;
    self->unk14 = 0;
    self->unk18 = 0xff7fffff;
    self->unk20 = zero;
    self->unk28 = zero;
    self->unk30 = 0;
    FUN_141b10d00(&self->unk38[0]);
    self->unk40 = *reinterpret_cast<uint32_t*>(r9);
    self->unk44 = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(r9) + 4);
    (&self->unk48)[0] = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(r9) + 8);
    self->unk4c = f;
    uint32_t eax;
    if (r8 != nullptr && (*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(r8) + 0x28) & 0x3ffU) == 0) {
        eax = DAT_1438cce04;
    } else {
        uint32_t out;
        FUN_14000a8a0(&out, r8);
        eax = out;
    }
    (&self->unk10)[0] = eax;
    return self;
}
}   // namespace f4m_140379c30

// @f4 0x140379cd0
namespace f4m_140379cd0 {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class TESForm {
public:
    void* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A 32-bit handle to a reference.  src: modding community (ObjectRefHandle)
class ObjectRefHandle {
public:
    ObjectRefHandle() : handle(0) {}
    uint32_t handle;
};

extern ObjectRefHandle DAT_1438cce04;

ObjectRefHandle FUN_14000a8a0(TESObjectREFR* ref);
void FUN_141b10d00(BSTArrayBase* base);

// Returns the handle of ref, or the invalid handle when ref has no handle yet.
inline ObjectRefHandle GetHandle(TESObjectREFR* ref) {
    if (ref && (ref->m_uiRefCount & 0x3FF) == 0) {
        return DAT_1438cce04;
    }
    return FUN_14000a8a0(ref);
}

// A BSScrapArray: the allocator first, then the element count.
struct BSScrapArray {
    BSScrapArray() { allocator.heap = 0; allocator.data = 0; allocator.capacity = 0; FUN_141b10d00(&base); }
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A form with a target reference, a position and a radius.  src: reasoned name (the fields it holds)
struct FormTarget {
    FormTarget(TESForm* form, TESObjectREFR* ref, const NiPoint3& position, float radius);
    uint32_t formType;
    TESForm* form;
    ObjectRefHandle target;
    uint32_t unk14;
    float distance;
    BSScrapArray items;
    NiPoint3 position;
    float radius;
};

FormTarget::FormTarget(TESForm* form, TESObjectREFR* ref, const NiPoint3& position, float radius)
    : formType(form->formType), form(form), unk14(0), distance(-3.402823466e+38F), position(position), radius(radius) {
    target = GetHandle(ref);
}
}   // namespace f4m_140379cd0

// @f4 0x140379db0
namespace f4m_140379db0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0;
    void* m8;
    uint8_t pad4[0x4];
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
};

extern "C" uint8_t FUN_1401a63e0(void*);
extern "C" int FUN_14037bba0(void*, void*);

static inline void Help_1(StackObj20& tmp2, Object*& apArg1, unsigned char& bnullInstanceData, Object2*& apArg2)
{
    (&tmp2.m8)[0] = apArg1;
    tmp2.m0 = &bnullInstanceData;
    tmp2.m10 = apArg2;
}

int FUN_140379db0(Object* apArg1, Object2* apArg2)
{
    unsigned char bnullInstanceData;
    StackObj20 tmp2;
    unsigned char result = FUN_1401a63e0(apArg2);
    if (result != 0)
    {
        void* pObject = apArg1->m8;
        Object3* pItem = apArg2->m0;
        uint32_t matches = false;
        if (pObject != 0)
        {
            matches = pItem == pObject;
        }
        else
        {
            auto t1 = pItem->m1a;
            matches = t1 == ((&apArg1->m0)[0]);
        }
        if ((uint8_t)matches)
        {
            bnullInstanceData = 0;
            Help_1(tmp2, apArg1, bnullInstanceData, apArg2);
            FUN_14037bba0(apArg2, &tmp2);
        }
    }
    return 1;
}
}   // namespace f4m_140379db0

// @f4 0x140379e30
namespace f4m_140379e30 {
// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end mark of the collection's maps (0xDEADBEEF).  src: reasoned
extern uint32_t DAT_1436e8c70;
// A hash map of loaded references with its own lock.  src: PC_PDB_2019 (class name); layout src: reasoned
struct LoadedReferenceMap {
    BSReadWriteLock lock;
    BSTHashMap<&DAT_1436e8c70> map;
};

// The references loaded around the player, by kind.  src: PC_PDB_2019 (class name and layout)
class BGSLoadedReferenceCollection {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLoadedReferenceCollection();

    LoadedReferenceMap ItemsMap;                // +000
    LoadedReferenceMap WeaponsMap;              // +038
    LoadedReferenceMap AmmoMap;                 // +070
    LoadedReferenceMap ContainersMap;           // +0A8
    LoadedReferenceMap ActorsMap;               // +0E0
    LoadedReferenceMap AttractionMap;           // +118
    LoadedReferenceMap TeleportDoorMap;         // +150
    LoadedReferenceMap FurnitureMap;            // +188
    LoadedReferenceMap IdleMarkerMap;           // +1C0
    LoadedReferenceMap MovableStaticsMap;       // +1F8
    LoadedReferenceMap HeadtrackTargetsMap;     // +230
    LoadedReferenceMap PoweredItemsMap;         // +268
    LoadedReferenceMap DestructibleObjectsMap;  // +2A0
};

// Builds the collection with thirteen empty maps.
// src: PC_PDB_2019 0x140379e30
BGSLoadedReferenceCollection::BGSLoadedReferenceCollection()
{
}
}   // namespace f4m_140379e30
