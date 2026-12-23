// src/f4staging/f4blk_142190000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142195000
namespace f4m_142195000 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char DAT_142ebc740[];
void FUN_14207b3a0(void*, void*);
void FUN_14217f890(void*, void*);

void FUN_142195000(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    FUN_14217f890(apArg2, DAT_142ebc740);
    FUN_14207b3a0(apArg1, apArg2);
}
}   // namespace f4m_142195000

// @f4 0x142195050
namespace f4m_142195050 {
struct Object_142195150;

class Object_142195050;

class Object_142195050
{
public:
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Owner_142195050
{
    uint8_t unk00[0x40];
    Object_142195050* object;   
};

extern uint8_t DAT_142ebd670;

void FUN_14217f890(void* arg, void* entry);
void FUN_14207b3a0(Object_142195150*, void*);

void FUN_142195050(Owner_142195050* self, void* arg)
{
    Object_142195050* object = self->object;
    if (object != 0)
        object->unkb8();

    uint8_t* entry = &DAT_142ebd670;
    for (int i = 0; i < 4; ++i)
    {
        FUN_14217f890(arg, entry);
        entry += 0x30;
    }

    FUN_14207b3a0(reinterpret_cast<Object_142195150*>(self), arg);
}
}   // namespace f4m_142195050

// @f4 0x1421950d0
namespace f4m_1421950d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class ClassTraits
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();      // 0xb8
};

namespace Classes { namespace fl { class Namespace; } }

class Object
{
protected:
    void AddDynamicFunc(const ThunkInfo& f);
    friend class Classes::fl::Namespace;
public:
    virtual void Dummy();
    char pad[0x40 - 8];
};

class Class
{
public:
    virtual void InitPrototype(Object& obj) const;
protected:
    void AddConstructor(Object& obj) const;
    char pad08[0x40 - 8];
    ClassTraits* pTraits;       // 0x40
    char pad48[0x50 - 0x48];
};

extern const ThunkInfo DAT_142ebe390[2];

namespace Classes { namespace fl {

class Namespace : public Class
{
public:
    virtual void InitPrototype(Object& obj) const;
};

} }

} } }

// src: PC_PDB_2019 0x1421950d0
void Scaleform::GFx::AS3::Classes::fl::Namespace::InitPrototype(Scaleform::GFx::AS3::Object& obj) const
{
    using namespace Scaleform::GFx::AS3;
    if (pTraits)
        pTraits->Slot23();
    for (int i = 0; i < 2; ++i)
        obj.AddDynamicFunc(DAT_142ebe390[i]);
    AddConstructor(obj);
}
}   // namespace f4m_1421950d0

// @f4 0x142195150
namespace f4m_142195150 {
struct Object_142195150;

struct Vtbl_142195150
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Object_142195150
{
    uint8_t unk00[0x40];
    Vtbl_142195150* unk40;   
};

extern uint8_t DAT_142ebd9c0;

void FUN_14217f890(void* arg, void* entry);
void FUN_14207b3a0(Object_142195150* self, void* arg);

void FUN_142195150(Object_142195150* self, void* arg)
{
    Vtbl_142195150* vtbl = self->unk40;
    if (vtbl != 0)
        vtbl->unkb8();

    uint8_t* entry = &DAT_142ebd9c0;
    for (int i = 0; i < 6; ++i)
    {
        FUN_14217f890(arg, entry);
        entry += 0x30;
    }

    FUN_14207b3a0(self, arg);
}
}   // namespace f4m_142195150

// @f4 0x1421951d0
namespace f4m_1421951d0 {
struct Object_142195150;

class Object_1421951d0
{
public:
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Owner_1421951d0
{
    uint8_t unk00[0x40];
    Object_1421951d0* object;   
};

extern uint8_t DAT_142ebdc10;

void FUN_14217f890(void* arg, void* entry);
void FUN_14207b3a0(Object_142195150*,void*);

void FUN_1421951d0(Owner_1421951d0* self, void* arg)
{
    Object_1421951d0* object = self->object;
    if (object != 0)
        object->unkb8();

    uint8_t* entry = &DAT_142ebdc10;
    for (int i = 0; i < 7; ++i)
    {
        FUN_14217f890(arg, entry);
        entry += 0x30;
    }

    FUN_14207b3a0((Object_142195150*)self, arg);
}
}   // namespace f4m_1421951d0

// @f4 0x142195250
namespace f4m_142195250 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char DAT_142ebd5e0[];
void FUN_14207b3a0(void*, void*);
void FUN_14217f890(void*, void*);

void FUN_142195250(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    FUN_14217f890(apArg2, DAT_142ebd5e0);
    FUN_14207b3a0(apArg1, apArg2);
}
}   // namespace f4m_142195250

// @f4 0x1421952a0
namespace f4m_1421952a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char DAT_142ec1920[];
void FUN_1420b08a0(void*, void*);
void FUN_14217f890(void*, void*);

void FUN_1421952a0(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    FUN_1420b08a0(apArg1, apArg2);
    FUN_14217f890(apArg2, DAT_142ec1920);
}
}   // namespace f4m_1421952a0

// @f4 0x1421952f0
namespace f4m_1421952f0 {
struct Object_142195150;

class Handler_1421952f0 {
public:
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Object_1421952f0 {
    uint8_t unk00[0x40];                 
    Handler_1421952f0* handler;          
};

struct Descriptor_1421952f0 {
    void* name;                          
    uint32_t index;                      
};

struct Object2_1421952f0 {
    uint8_t unk00[0x30];                 
};

extern uint8_t DAT_142088660;
extern Object2_1421952f0 DAT_142ebcc00[2];

void FUN_1420b0680(Object_1421952f0* source, void* event, Descriptor_1421952f0 descriptor);
void FUN_14217f890(void*,void*);
void FUN_14207b3a0(Object_142195150*,void*);

void FUN_1421952f0(Object_1421952f0* source, void* event)
{
    Handler_1421952f0* handler = source->handler;
    if (handler != 0)
        handler->unkb8();

    Descriptor_1421952f0 descriptor = { &DAT_142088660, 0 };
    FUN_1420b0680(source, event, descriptor);

    for (uint32_t i = 0; i < 2; ++i)
        FUN_14217f890(event, (void*)(&DAT_142ebcc00[i]));

    return FUN_14207b3a0((Object_142195150*)source, event);
}
}   // namespace f4m_1421952f0

// @f4 0x1421953a0
namespace f4m_1421953a0 {
struct Object_142195150;

class Object_1421953a0;

class Object_1421953a0
{
public:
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Owner_1421953a0
{
    uint8_t unk00[0x40];
    Object_1421953a0* object;
};

extern uint8_t DAT_142ebcf20;

void FUN_1420b08a0(Owner_1421953a0* owner, void* arg);
void FUN_14217f890(void* arg, void* entry);
void FUN_14207b3a0(Object_142195150*,void*);

void FUN_1421953a0(Owner_1421953a0* owner, void* arg)
{
    Object_1421953a0* object = owner->object;
    if (object != 0)
        object->unkb8();

    FUN_1420b08a0(owner, arg);

    uint8_t* entry = &DAT_142ebcf20;
    for (int i = 0; i < 3; ++i)
    {
        FUN_14217f890(arg, entry);
        entry += 0x30;
    }

    FUN_14207b3a0((Object_142195150*)owner, arg);
}
}   // namespace f4m_1421953a0

// @f4 0x142195420
namespace f4m_142195420 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Classes
			{
				namespace fl
				{
					class XMLList;
				}
			}

			struct ThunkInfo
			{
				void* Method;
				const void* Name;
				const char* NamespaceName;
				uint64_t NamespaceKind;
				uint64_t MinArgNum;
				uint64_t MaxArgNum;
			};

			class Object
			{
				friend class Classes::fl::XMLList;

			protected:
				void AddDynamicFunc(const ThunkInfo& func);
			};

			class Class
			{
			public:
				virtual ~Class();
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
			virtual void V14();
			virtual void V15();
			virtual void V16();
			virtual void V17();
			virtual void V18();
			virtual void V19();
			virtual void V20();
			virtual void V21();
			virtual void V22();
				virtual void InitPrototype(Object& obj) const;

				Class* GetParentClass() const { return pParentClass; }
				void InitPrototypeFromVTableCheckType(Object& obj) const;

			protected:
				void AddConstructor(Object& obj) const;

			public:
				uint64_t unk08;
				uint64_t unk10;
				uint64_t unk18;
				uint64_t unk20;
				uint64_t unk28;
				uint64_t unk30;
				uint64_t unk38;
				Class* pParentClass;
			};

			namespace Classes
			{
				namespace fl
				{
					extern const ThunkInfo DAT_142ebe0f0[2];

					class XMLList : public Class
					{
					private:
						virtual void InitPrototype(Object& obj) const;
					};

					// src: PC_PDB_2019 0x142195420
					void XMLList::InitPrototype(Object& obj) const
					{
						if (GetParentClass())
							GetParentClass()->InitPrototype(obj);
						InitPrototypeFromVTableCheckType(obj);
						for (size_t i = 0; i < sizeof(DAT_142ebe0f0) / sizeof(DAT_142ebe0f0[0]); ++i)
							obj.AddDynamicFunc(DAT_142ebe0f0[i]);
						AddConstructor(obj);
					}
				}
			}
		}
	}
}
}   // namespace f4m_142195420

// @f4 0x1421954a0
namespace f4m_1421954a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
};

extern unsigned char DAT_142ebc830[];
void FUN_14207b3a0(void*, void*);
void FUN_14217f890(void*, void*);

void FUN_1421954a0(Object* apArg1, void* apArg2)
{
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf23(apArg2);
    }
    void* cur = DAT_142ebc830;
    __int64 cur2 = 6;
    do
    {
        FUN_14217f890(apArg2, cur);
        cur = (uint8_t*)cur + 0x30;
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    FUN_14207b3a0(apArg1, apArg2);
}
}   // namespace f4m_1421954a0

// @f4 0x142195520
namespace f4m_142195520 {
struct Object_142195150;

struct Object_142195520;

struct Vtbl_142195520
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
};

struct Object_142195520
{
    uint8_t unk00[0x40];
    Vtbl_142195520* unk40;   
};

extern uint8_t DAT_142ebd8a0;

void FUN_14217f890(void* arg, void* entry);
void FUN_14207b3a0(Object_142195150*,void*);

void FUN_142195520(Object_142195520* self, void* arg)
{
    Vtbl_142195520* vtbl = self->unk40;
    if (vtbl != 0)
        vtbl->unkb8();

    uint8_t* entry = &DAT_142ebd8a0;
    for (int i = 0; i < 6; ++i)
    {
        FUN_14217f890(arg, entry);
        entry += 0x30;
    }

    FUN_14207b3a0((Object_142195150*)self, arg);
}
}   // namespace f4m_142195520

// @f4 0x1421956f0
namespace f4m_1421956f0 {
struct VirtualObject_1421956f0
{
    virtual void unk00() = 0;                                  
    virtual void unk08() = 0;                                  
    virtual void unk10() = 0;                                  
    virtual void unk18() = 0;                                  
    virtual void unk20() = 0;                                  
    virtual void unk28() = 0;                                  
    virtual void unk30() = 0;                                  
    virtual void unk38() = 0;                                  
    virtual void unk40() = 0;                                  
    virtual void unk48() = 0;                                  
    virtual void* unk50(uint32_t id, void* unused) = 0;        
};

struct SubObject_1421956f0
{
    uint8_t unk00[0x30];                                       
    VirtualObject_1421956f0* unk30;                            
    uint8_t unk38[0x70];                                       
    uint8_t flagA8;                                            
};

struct Target_1421956f0
{
    uint8_t unk00[0xc8];                                       
    Target_1421956f0* unkC8;                                   
};

struct Object_1421956f0
{
    uint8_t unk00[0x80];                                       
    SubObject_1421956f0* unk80;                                
    void* unk88;                                               
    void* unk90;                                               
    uint8_t unk98[0x30];                                       
    void* unkC8;                                               
    uint64_t unkD0;                                            
    uint64_t unkD8;                                            
};

Target_1421956f0* FUN_142194400(uint64_t first, uint64_t second);
void FUN_1420d1570(void** slot, Target_1421956f0* target);
Target_1421956f0* FUN_142167c90(void* source, uint64_t first, Target_1421956f0* current, uint64_t second);
void FUN_1420cfe40(Object_1421956f0* self, Target_1421956f0* value);
void FUN_14219b080(Object_1421956f0* self, bool* result);

bool* FUN_1421956f0(Object_1421956f0* self, bool* result)
{
    Target_1421956f0* target = FUN_142194400(self->unkD0, self->unkD8);
    if (self->unk80->flagA8 != 0) {
        *result = false;
        return result;
    }
    void** slot = &self->unk90;
    if (*slot == 0)
        FUN_1420d1570(slot, target);
    if (self->unkC8 != 0) {
        *result = true;
        return result;
    }
    Target_1421956f0* best = 0;
    Target_1421956f0* current = target;
    if (current != 0) {
        if (current->unkC8 == best) {
            void* context;
            FUN_1421956f0((Object_1421956f0*)current, (bool*)&context);
            if (self->unk80->flagA8 != 0) {
                *result = false;
                return result;
            }
        }
        current = current->unkC8;
    } else {
        current = best;
    }
    void* found = self->unk80->unk30->unk50(0xe8, 0);
    if (found != 0)
        best = FUN_142167c90(found, self->unkD0, current, self->unkD8);
    FUN_1420cfe40(self, best);
    if (self->unk80->flagA8 != 0) {
        *result = false;
    } else {
        FUN_14219b080(self, result);
    }
    return result;
}
}   // namespace f4m_1421956f0

// @f4 0x142195840
namespace f4m_142195840 {
namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        T* pV;
        explicit Pickable(T* p) : pV(p) {}
    };

    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            class SlotInfo;
            class Class;
            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VMAppDomain;

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    uint64_t unk00[0x19];
                    void* pITraits;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class VM
            {
            public:
                uint64_t unk00[0x10];
                VM* pVM;

                VMAppDomain& GetFrameAppDomain() const;
                const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        uint64_t unk00[4];
                        mutable uint32_t RefCount;
                        uint32_t unk24;
                        int64_t Kind : 4;
                        uint64_t IsInterface : 1;

                        enum NamespaceKind
                        {
                            NS_Public = 0
                        };

                        NamespaceKind GetKind() const
                        {
                            return static_cast<NamespaceKind>(Kind);
                        }

                        void AddRef() const
                        {
                            RefCount = (RefCount + 1) & 0x8fbfffffu;
                        }
                    };

                    class GlobalObject
                    {
                    public:
                        virtual ~GlobalObject();
                        uint64_t unk08[4];
                        VM* pTraits;
                    };

                    class GlobalObjectCPP : public GlobalObject
                    {
                    public:
                        const SlotInfo& AddFixedSlot(Class& cl, Pickable<const Namespace> ns, uint64_t& index);
                        virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Namespace& ns, uint64_t& index);
                    };
                }
            }
        }
    }
}

extern Scaleform::GFx::AS3::Class& FUN_1420a3b70(void* apTraits);

// src: PC_PDB_2019 0x142195840
const Scaleform::GFx::AS3::SlotInfo* Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::InitializeOnDemand(
    const Scaleform::GFx::AS3::SlotInfo* si,
    const Scaleform::GFx::ASString& name,
    const Scaleform::GFx::AS3::Instances::fl::Namespace& ns,
    uint64_t& index)
{
    if (si != nullptr || ns.GetKind() != Namespace::NS_Public)
        return si;
    VM* vm = pTraits->pVM;
    const ClassTraits::Traits* ct = vm->Resolve2ClassTraits(name, ns, vm->GetFrameAppDomain());
    if (ct != nullptr)
    {
        Class& cl = FUN_1420a3b70(ct->pITraits);
        ns.AddRef();
        si = &AddFixedSlot(cl, Pickable<const Namespace>(&ns), index);
    }
    return si;
}
}   // namespace f4m_142195840

// @f4 0x142195900
namespace f4m_142195900 {
typedef void (*Callback0V)(void);
extern void FUN_142093ff0(uint64_t, uint64_t);

int64_t FUN_142195900(int64_t *argument1,int64_t argument2)
{
  if ((argument2 != 0) && ((char)argument1[8] == '\0')) {
    ((Callback0V)(*(uint64_t *)(*argument1 + 0xa0)))();
    if (*(char *)(*(int64_t *)(argument1[5] + 0x80) + 0xa8) == '\0') {
      FUN_142093ff0((uint64_t)(*(int64_t *)(argument1[5] + 0x80)), (uint64_t)(1));
    }
  }
  return argument2;
}
}   // namespace f4m_142195900

// @f4 0x142195960
namespace f4m_142195960 {
// src: PC_PDB_2019 0x142195960 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& val);

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, PushBack, InsertAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const T& val) { Data.PushBack(val); }
        void InsertAt(unsigned __int64 index, const T& val);

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data_in, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(data_in);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    // src: PDB 1.10.155 (members, NodeRef with its members, constructors, GetHash and conversion, NodeHashF, NodeAltHashF,
    // constructors, the assignment from a NodeRef)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeRef
        {
            NodeRef(const Key& f, const Item& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            unsigned __int64 GetHash() const { return Hashing()(*pFirst); }
            operator const Key&() const { return *pFirst; }

            const Key* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& other) : First(*other.pFirst), Second(*other.pSecond) {}
        HashNode(const HashNode& other) : First(other.First), Second(other.Second) {}

        void operator=(const NodeRef& other)
        {
            First = *other.pFirst;
            Second = *other.pSecond;
        }

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, constructors, IsEmpty, GetCachedHash, SetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        HashsetCachedNodeEntry(const typename Node::NodeRef& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedNodeEntry(const HashsetCachedNodeEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, IsEmpty, Set and its parameters, E, findIndexCore, add, CheckExpand)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }

        template <class Ref>
        void Set(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            __int64 index = -1;

            if (pTable != 0)
            {
                index = findIndexCore(key, hashValue & pTable->SizeMask);
            }

            if (index >= 0)
            {
                // the key is there already: it takes the new value
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
    };

    // src: PDB 1.10.155 (base, member, Set)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetDH : public HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>::Set(pHeap, key);
        }

        void* pHeap;
    };

    // src: PDB 1.10.155 (member, Set, IsEmpty)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class Container>
    class Hash
    {
    public:
        void Set(const Key& key, const Item& value)
        {
            typename Node::NodeRef entry(key, value);
            mHash.Set(entry);
        }
        bool IsEmpty() const { return mHash.IsEmpty(); }

        Container mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class Key, class Item, class Hashing, int Id>
    class HashDH
        : public Hash<Key, Item, Hashing, AllocatorDH<Key, Id>, HashNode<Key, Item, Hashing>,
                      HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF>,
                      HashSetDH<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF,
                                typename HashNode<Key, Item, Hashing>::NodeAltHashF, Id,
                                HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (layout, copy constructor, Assign, assignment)
            class Value
            {
            public:
                Value(const Value& other);

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (members, Insert, GetValueHLowInd, GetValueHHighInd, MoveHashRight)
                class SparseArray
                {
                public:
                    unsigned __int64 GetValueHLowInd() const { return ValueHLowInd; }
                    unsigned __int64 GetValueHHighInd() const { return ValueHHighInd; }

                    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    uint8_t unknown018[0x20];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
                    HashDH<unsigned __int64, Value, FixedSizeHash<unsigned __int64>, 2> ValueH;

                private:
                    void MoveHashRight(unsigned __int64 first_ind, unsigned __int64 offset);
                };

                void SparseArray::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
                {
                    if (pos < ValueA.GetSize())
                    {
                        // inside the dense part: insert there and shift the hash's indices
                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueA.InsertAt(pos + i, argv[i]);
                        }

                        if (GetValueHLowInd() > 0)
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd += argc;
                            ValueHHighInd += argc;
                        }
                    }
                    else if (pos == ValueA.GetSize())
                    {
                        // right after the dense part: append
                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueA.PushBack(argv[i]);
                        }

                        if (!ValueH.IsEmpty())
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd += argc;
                            ValueHHighInd += argc;
                        }
                    }
                    else
                    {
                        // beyond the dense part: the values go into the hash
                        if (pos < GetValueHLowInd())
                        {
                            MoveHashRight(GetValueHLowInd(), argc);

                            ValueHLowInd = pos;
                            ValueHHighInd += argc;
                        }
                        else if (pos <= GetValueHHighInd())
                        {
                            MoveHashRight(pos, argc);

                            ValueHHighInd += argc;
                        }
                        else
                        {
                            ValueHHighInd = pos + argc - 1;
                        }

                        for (unsigned int i = 0; i < argc; ++i)
                        {
                            ValueH.Set(pos + i, argv[i]);
                        }
                    }

                    Length += argc;
                }
            }
        }
    }
}
}   // namespace f4m_142195960

// @f4 0x142195ac0
namespace f4m_142195ac0 {
struct Tag_142195ac0 {};

struct Element_142195ac0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint32_t refCount;              
    uint32_t unk24;                 
};

struct Object_142195ac0
{
    Element_142195ac0** data;       
    uint64_t count;                 
};

void FUN_1420cbbf0(Object_142195ac0* array, Object_142195ac0* other, uint64_t newCount);
void* FUN_142936d6e(void* dest, const void* src, size_t bytes);

void FUN_142195ac0(Object_142195ac0* array, uint64_t index, Element_142195ac0** value, Tag_142195ac0)
{
    uint64_t count = array->count;
    uint64_t newCount = count + 1;

    FUN_1420cbbf0(array, array, newCount);

    if (newCount > count)
    {
        uint64_t remaining = newCount - count;
        Element_142195ac0** slot = &array->data[count];
        while (remaining)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }

    uint64_t newSize = array->count;
    if (index < newSize - 1)
    {
        FUN_142936d6e(&array->data[index + 1], &array->data[index],
                (newSize - index - 1) * sizeof(Element_142195ac0*));
    }

    Element_142195ac0** target = &array->data[index];
    if (target)
    {
        Element_142195ac0* element = *value;
        *target = element;
        if (element)
            element->refCount = (element->refCount + 1) & 0x8fbfffffu;
    }
}
}   // namespace f4m_142195ac0

// @f4 0x142195c80
namespace f4m_142195c80 {
// src: PC_PDB_2019 0x142195c80
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value { uint64_t Flags; uint64_t Bonus; uint64_t value[2]; };

struct CheckResult {
    bool Result;
    CheckResult() : Result(false) {}
};

namespace Instances { namespace fl {

struct XML {
    int unk00[20];
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
};

CheckResult XML::InsertChildAfter(const Value& child1, const Value& child2) {
    CheckResult r;
    return r;
}

} } } } }
}   // namespace f4m_142195c80

// @f4 0x142195c90
#pragma push_macro("S")
namespace f4m_142195c90 {
// src: PC_PDB_2019 0x142195c90
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Object;

class Value {
public:
    enum KindType { kUndefined = 0, kString = 10, kObject = 12, kClass = 13, kFunction = 14, kNamespace = 15 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsObjectStrict() const { const KindType k = GetKind(); return k >= kObject && k <= kNamespace; }
    bool IsNull() const { return (IsObjectStrict() || GetKind() == kString) && value.pObj == 0; }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    unsigned long Flags;
    void* Bonus;
    union VU { Object* pObj; void* p; } value;
    void* pExtra;
};

template <class T> class SPtr { public: T* pObject; T* GetPtr() const { return pObject; } };

namespace Instances { namespace fl {
class Namespace; class XMLAttr; class XML;

template <class T> struct ArrayLHStub { T* Data; unsigned __int64 Size; unsigned __int64 Policy; };

class XML {
public:
#define S(n) virtual void VirtualSlot##n();
    S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
    S(20) S(21) S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29) S(30) S(31) S(32) S(33) S(34) S(35) S(36) S(37) S(38)
#undef S
    virtual CheckResult InsertChildAt(unsigned __int64 pos, const Value& child);
    void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20;
    void* pUnknown28; void* pUnknown30; void* pUnknown38; void* pUnknown40; void* pUnknown48;
};

class XMLElement : public XML {
public:
    virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
    XML* ToXML(const Value& v) const;
    bool FindChild(XML* ch, unsigned int& ind) const {
        const unsigned __int64 n = Children.Size;
        for (unsigned __int64 i = 0; i < n; ++i) {
            if (Children.Data[i].GetPtr() == ch) { ind = static_cast<unsigned int>(i); return true; }
        }
        return false;
    }
    SPtr<Namespace> Ns;
    ArrayLHStub<SPtr<Namespace> > Namespaces;
    ArrayLHStub<SPtr<XMLAttr> > Attrs;
    ArrayLHStub<SPtr<XML> > Children;
};

CheckResult XMLElement::InsertChildAfter(const Value& child1, const Value& child2)
{
    bool result = false;
    if (child1.IsNullOrUndefined()) {
        result = InsertChildAt(0, child2);
    } else if (XML* ch1 = ToXML(child1)) {
        unsigned int ind;
        if (FindChild(ch1, ind))
            result = InsertChildAt(ind + 1, child2);
    }
    return result;
}
}}}}}
}   // namespace f4m_142195c90
#pragma pop_macro("S")

// @f4 0x142195d60
namespace f4m_142195d60 {
// src: PC_PDB_2019 0x142195d60
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
    unsigned long Flags;
};

class CheckResult {
public:
    bool Result;
};

namespace Instances {
namespace fl {

class XML {
public:
    virtual CheckResult InsertChildAt(unsigned __int64 pos, Value const& child);
};

CheckResult XML::InsertChildAt(unsigned __int64 pos, Value const& child) {
    CheckResult r;
    r.Result = false;
    return r;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142195d60
