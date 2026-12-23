// src/f4staging/f4blk_142170000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142172040
namespace f4m_142172040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142172060(void*, Object*);

void* FUN_142172040(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142172060(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142172040

// @f4 0x142172460
namespace f4m_142172460 {
struct Context_142172460
{
    void** m_pVtable;
};

// addr: 0x142172460
// src: reasoned name
void FUN_142172460(Context_142172460* self, int* result)
{
    *result = -1;
    char found;
    int value;
    typedef char* (__fastcall* QueryFunc)(Context_142172460*, char*, int*);
    char* status = ((QueryFunc)(self->m_pVtable[38]))(self, &found, &value);
    if (*status != 0)
    {
        *result = value;
    }
}
}   // namespace f4m_142172460

// @f4 0x1421724a0
namespace f4m_1421724a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x28];
    Object4* m58;
    void* m60;
    void FUN_1421724a0(Object5* apArg2);
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    Object6* m0;
};

struct Object5
{
    uint32_t m0;
};

struct Object6
{
    virtual void vf3();
    virtual void vf1();
    virtual void vf0();
    virtual void vf4();
    virtual void vf2();
    virtual void vf5();
    virtual void vf8();
    virtual void vf6();
    virtual void vf7();
    virtual void vf10() throw();
    virtual void vf9();
    virtual void vf11();
    virtual void vf14();
    virtual void vf12();
    virtual void vf15();
    virtual void vf13() throw();
    virtual void vf16() throw();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf17();
    virtual void vf23();
    virtual void vf22();
    virtual void vf24();
    virtual void vf26();
    virtual void vf25();
    virtual void vf27();
    virtual void vf29();
    virtual void vf28();
    virtual void vf30();
    virtual void vf32();
    virtual void vf33();
    virtual void vf31();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual Object7* vf38(void*, void*);
};

struct Object7
{
    uint8_t m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* FUN_14205fb80(void*, int, void*);
extern "C" void FUN_1420d8800(void*, void*);
extern "C" void FUN_1421aca00(void*);

void Object::FUN_1421724a0(Object5* apArg2)
{
    StackObj20 tmp;
    unsigned int tmp2;
    uint8_t tmp3;
    if ((unsigned __int64)this->m60 != 1)
    {
        void* value = this->m28->m80;
        FUN_1420d8800(value, FUN_14205fb80(&tmp, 0x43e, value));
        Object3* node = tmp.m8;
        if (--node->m18 != 0)
        {
            return;
        }
        FUN_1421aca00(node);
        return;
    }
    Object6* value6 = this->m58->m0;
    apArg2->m0 = 0xffffffff;
    if (((Object7*)value6->vf38(&tmp3, &tmp2))->m0)
    {
        apArg2->m0 = tmp2;
    }
}
}   // namespace f4m_1421724a0

// @f4 0x142172520
namespace f4m_142172520 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142172540(void*, Object*);

void* FUN_142172520(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142172540(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142172520

// @f4 0x142172540
namespace f4m_142172540 {
// src: PC_PDB_2019 0x142172540

namespace Scaleform { namespace GFx { namespace AS3 {

class Global;

// The XMLList instance vtable.
extern "C" const char DAT_142ec25a0[];

// Base of the class-traits and instance-traits objects.
class Traits
{
public:
    void* Alloc() const;

    void*     unk00;
    void*     unk08;
    void*     unk10;
    void*     unk18;
    void*     unk20;
    void*     unk28;
    void*     unk30;
    void*     unk38;
    void*     unk40;
    void*     unk48;
    void*     unk50;
    void*     unk58;
    void*     unk60;
    unsigned  unk68;
    unsigned  unk6C;
    void*     unk70;
    void*     unk78;
    Global*   pGlobal;      // 0x80
};

namespace InstanceTraits
{
class Traits : public Scaleform::GFx::AS3::Traits
{
};
}

namespace ClassTraits { namespace fl
{
class XMLList
{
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
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    Scaleform::GFx::AS3::InstanceTraits::Traits* pInstanceTraits;   // 0xC8
};
}}

// The XML object that backs the ActionScript XML support.
class XMLSupport
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual ClassTraits::fl::XMLList* GetXMLListClass();   // 0x60
};

class Global
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    XMLSupport* pXMLSupport;    // 0x38
};

template <class T> class SPtr;

// Reference-counted base of every ActionScript instance.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;                     // 0x00
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

private:
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

// ActionScript object base of every instance.
class Instance : public RefCountBaseGC<328>
{
public:
    InstanceTraits::Traits* pTraits;       // 0x28
    void* unk30;                           // 0x30
    void* unk38;                           // 0x38

    explicit Instance(InstanceTraits::Traits& t) throw();
};

template <class T>
class SPtr
{
public:
    T* pObject;

    SPtr& operator=(T* pobj)
    {
        if (pobj != pObject)
        {
            T* pold = pObject;
            if (pold)
            {
                if ((uintptr_t)pold & 1)
                    pObject = (T*)((uintptr_t)pold - 1);
                else if (pold->RefCount & 0x3fffff)
                {
                    pold->RefCount = pold->RefCount - 1;
                    pold->ReleaseInternal();
                }
            }
            pObject = pobj;
        }
        return *this;
    }
};

namespace Instances { namespace fl
{

class XMLList : public Scaleform::GFx::AS3::Instance
{
public:
    void* unk40;    // 0x40
    void* unk48;    // 0x48
    void* unk50;    // 0x50
    void* unk58;    // 0x58
    void* unk60;    // 0x60
    void* unk68;    // 0x68

    explicit XMLList(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
        : Scaleform::GFx::AS3::Instance(t)
    {
        vfptr = DAT_142ec25a0;
        unk40 = 0;
        unk48 = 0;
        unk50 = 0;
        unk58 = 0;
        unk60 = 0;
        unk68 = 0;
    }
};

class XML
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void vC8();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void BuildChildren(XMLList* plist, bool bFirst, bool bDeep);   // 0x120

private:
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    void* unk18;                           // 0x18
    unsigned RefCount;                     // 0x20
    unsigned unk24;                        // 0x24

public:
    InstanceTraits::Traits* pTraits;       // 0x28

    void AS3children(Scaleform::GFx::AS3::SPtr<XMLList>& result);
};

void XML::AS3children(Scaleform::GFx::AS3::SPtr<XMLList>& result)
{
    InstanceTraits::Traits* listTraits =
        pTraits->pGlobal->pXMLSupport->GetXMLListClass()->pInstanceTraits;

    XMLList* plist = (XMLList*)listTraits->Alloc();
    plist = plist ? new (plist) XMLList(*listTraits) : NULL;

    result = plist;

    BuildChildren(plist, false, false);
}

}}

} } }
}   // namespace f4m_142172540

// @f4 0x142172880
namespace f4m_142172880 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1421728a0(void*, Object*);

void* FUN_142172880(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1421728a0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142172880

// @f4 0x1421728a0
namespace f4m_1421728a0 {
extern const unsigned char DAT_142ec25a0[];

extern "C" {
void FUN_142060270(__int64, __int64);   // Instance::Instance
__int64 FUN_142080150(__int64);         // Traits::Alloc
void FUN_1420c6790(__int64);            // RefCountBaseGC<328>::ReleaseInternal
void FUN_1420d1a30(__int64, __int64);   // SPtr<Namespace>::SetPtr
void FUN_1420d1b30(__int64, __int64);   // SPtr<Object>::SetPtr
void FUN_1421aca00(__int64);            // ASStringNode::ReleaseNode
}

// src: PDB 1.10.155 Scaleform::GFx::ASStringNode
struct ASStringNode {
    const char* pData;          // 0x00
    void* pManager;             // 0x08
    ASStringNode* pLower;       // 0x10
    unsigned int RefCount;      // 0x18
    unsigned int HashFlags;     // 0x1C
    unsigned int Size;          // 0x20
};

struct ASString {
    ASStringNode* pNode;        // 0x00
};

template <class T>
struct SPtr {
    T* pObject;                 // 0x00
};

struct Namespace;
struct Object;
struct XMLList;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
// The vtable pointer occupies offset 0; 36 virtual slots precede GetChildren (slot 0x120).
struct XMLBase {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    unsigned char pad0[0x18];   // 0x08
    unsigned int RefCount;      // 0x20
    SPtr<void> pTraits;         // 0x28
};

struct XML : XMLBase {
    virtual void GetChildren(XMLList* list, int kind, const ASString* name); // slot 0x120
};

struct Namespace {};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::Object
struct Object : XMLBase {
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits {
    unsigned char pad0[0x80];   // 0x00
    void* pVM;                  // 0x80
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::XMLSupport
struct ClassTraitsResult {
    unsigned char pad0[0xc8];   // 0x00
    SPtr<Traits> ITraits;       // 0xc8
};
struct XMLSupport {
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual ClassTraitsResult* GetClassTraitsXMLList(); // slot 0x60
};

// src: PDB 1.10.155 Scaleform::GFx::ASStringManager
struct StringManagerRefObj {
    unsigned char pad0[0x208];  // 0x00
    void* pStringManager;       // 0x208
};
struct StringManager {
    unsigned char pad0[0x68];      // 0x00
    ASStringNode NullStringNode;   // 0x68
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM {
    unsigned char pad0[0x10];                 // 0x00
    StringManagerRefObj* StringManagerRef;    // 0x10
    unsigned char pad1[0x20];                 // 0x18
    void* XMLSupport_;                        // 0x38
    unsigned char pad2[0x168];                // 0x40
    SPtr<Namespace> PublicNamespace;          // 0x1a8
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XMLList
struct XMLList {
    void** __vftable;                     // 0x00
    unsigned char pad0[0x18];             // 0x08
    unsigned int RefCount;                // 0x20
    unsigned char pad1[0x1c];             // 0x24
    SPtr<Object> TargetObject;            // 0x40
    ASStringNode* TargetProperty;         // 0x48
    SPtr<Namespace> TargetNamespace;      // 0x50
    void* ListData;                       // 0x58
    size_t ListSize;                      // 0x60
    size_t ListCapacity;                  // 0x68
};

__forceinline ASString CreateNullString(VM* pVM)
{
    ASString s;
    s.pNode = &((StringManager*)pVM->StringManagerRef->pStringManager)->NullStringNode;
    ++s.pNode->RefCount;
    return s;
}

// Scaleform::GFx::AS3::Instances::fl::XML::AS3comments  // src: PC_PDB_2019 0x1421728a0
void FUN_1421728a0(XML* thisPtr, SPtr<XMLList>& result)
{
    Traits* ownTraits = (Traits*)thisPtr->pTraits.pObject;
    VM* pVM = (VM*)ownTraits->pVM;
    Namespace* pObject = pVM->PublicNamespace.pObject;
    ASString nullString = CreateNullString(pVM);
    ASStringNode* pNullStringNode = nullString.pNode;

    XMLSupport* xmlSupport = (XMLSupport*)((VM*)((Traits*)thisPtr->pTraits.pObject)->pVM)->XMLSupport_;
    Traits* traits = xmlSupport->GetClassTraitsXMLList()->ITraits.pObject;
    XMLList* list = (XMLList*)FUN_142080150((__int64)traits);
    if (list != nullptr)
    {
        FUN_142060270((__int64)list, (__int64)traits);
        list->__vftable = (void**)DAT_142ec25a0;
        list->TargetObject.pObject = nullptr;
        list->TargetProperty = nullptr;
        list->TargetNamespace.pObject = nullptr;
        list->ListData = nullptr;
        list->ListSize = 0;
        list->ListCapacity = 0;
    }
    else
    {
        list = nullptr;
    }

    FUN_1420d1b30((__int64)&list->TargetObject, (__int64)thisPtr);

    ASStringNode* oldProperty = list->TargetProperty;
    if (oldProperty != nullptr)
    {
        if (--oldProperty->RefCount == 0)
            FUN_1421aca00((__int64)oldProperty);
    }

    list->TargetProperty = pNullStringNode;
    ++pNullStringNode->RefCount;
    FUN_1420d1a30((__int64)&list->TargetNamespace, (__int64)pObject);
    if (--pNullStringNode->RefCount == 0)
        FUN_1421aca00((__int64)pNullStringNode);

    XMLList* oldResult = result.pObject;
    if (list != oldResult)
    {
        if (oldResult != nullptr)
        {
            if (((unsigned char)(__int64)oldResult & 1) != 0)
            {
                result.pObject = (XMLList*)((char*)oldResult - 1);
            }
            else
            {
                unsigned int refCount = oldResult->RefCount;
                if ((refCount & 0x3fffff) != 0)
                {
                    oldResult->RefCount = refCount - 1;
                    FUN_1420c6790((__int64)oldResult);
                }
            }
        }
        result.pObject = list;
    }

    thisPtr->GetChildren(list, 3, nullptr);
}
}   // namespace f4m_1421728a0

// @f4 0x142172b90
namespace f4m_142172b90 {
__int64 FUN_142080150(__int64);
__int64 FUN_1420ae7f0(__int64, __int64);
void FUN_1420be0d0(__int64, __int64);
__int64 FUN_142164f00(__int64, __int64);
void FUN_1421805e0(__int64, __int64, int, __int64);
void FUN_142180930(__int64, int, __int64);
void FUN_142180dd0(__int64, __int64);

void FUN_142172b90(__int64 obj, __int64 value, int value2, __int64 obj2)
{
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 ptr;
    __int64 ptr2;
    value3 = *(__int64*)((char*)obj + 0x28);
    value4 = FUN_142080150(value3);
    if (value4 != 0) {
        value5 = FUN_142164f00(value4, value3);
    } else {
        value5 = 0;
    }
    FUN_1420be0d0(value, value5);
    if (value5 != obj) {
        FUN_142180dd0(value5 + 64, obj + 64);
    }
    value6 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x80);
    ptr = FUN_1420ae7f0(value6, obj2);
    if ((unsigned int)value2 == 1) {
        if (*(int*)((char*)ptr + 0x78) == 7) {
            if (((unsigned char)(unsigned int)value2 & (unsigned char)~(unsigned char)((unsigned char)(unsigned int)*(unsigned char*)((char*)ptr + 0x70) >> 5)) != 0) {
                ptr2 = *(__int64*)((char*)obj2 + 0x10);
                FUN_1421805e0(value5 + 64, ptr2 + 64, 0, *(__int64*)((char*)ptr2 + 0x40));
                goto done;
            }
        }
    }
    FUN_142180930(value5 + 64, (unsigned int)value2, obj2);
    done:
    return;
}
}   // namespace f4m_142172b90

// @f4 0x142172d60
namespace f4m_142172d60 {
struct Data_142172d60
{
    uint32_t kind;                    
    uint32_t unk04;                   
    uint64_t unk08;                   
    void* target;                     
};

struct Obj_142172d60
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
    virtual void unk50() = 0;         
    virtual void unk58() = 0;         
    virtual void unk60() = 0;         
    virtual void unk68() = 0;         
    virtual void unk70() = 0;         
    virtual void unk78() = 0;         
    virtual void unk80() = 0;         
    virtual void unk88() = 0;         
    virtual void unk90() = 0;         
    virtual void unk98() = 0;         
    virtual void unka0() = 0;         
    virtual void unka8() = 0;         
    virtual void unkb0() = 0;         
    virtual void unkb8() = 0;         
    virtual void unkc0() = 0;         
    virtual void unkc8() = 0;         
    virtual void unkd0() = 0;         
    virtual int unkd8(void* arg) = 0; 
};

bool FUN_1420b5fe0(void* arg);

void FUN_142172d60(Obj_142172d60* obj, bool* out, Data_142172d60* data)
{
    *out = false;
    switch (data->kind & 0x1f)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        if (FUN_1420b5fe0(data->target))
            *out = obj->unkd8(data->target) == 1;
        break;
    }
}
}   // namespace f4m_142172d60

// @f4 0x142172dc0
namespace f4m_142172dc0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Object;
			bool IsXMLObject(Object* obj);

			enum Boolean3 { undefined3, true3, false3 };

			class Value
			{
			public:
				enum KindType { kObject = 12, kClass, kFunction, kThunkFunction };
				KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
				bool IsObject() const
				{
					switch (GetKind()) {
					case kObject:
					case kClass:
					case kFunction:
					case kThunkFunction:
						return true;
					default:
						break;
					}
					return false;
				}
				Object* GetObject() const { return value.VObj; }
				unsigned Flags;
				void* Bonus;
				union { Object* VObj; } value;  // 10
			};

			namespace Instances
			{
				namespace fl
				{
					class XML
					{
					public:
						virtual void Unk00();
						virtual void Unk01();
						virtual void Unk02();
						virtual void Unk03();
						virtual void Unk04();
						virtual void Unk05();
						virtual void Unk06();
						virtual void Unk07();
						virtual void Unk08();
						virtual void Unk09();
						virtual void Unk0A();
						virtual void Unk0B();
						virtual void Unk0C();
						virtual void Unk0D();
						virtual void Unk0E();
						virtual void Unk0F();
						virtual void Unk10();
						virtual void Unk11();
						virtual void Unk12();
						virtual void Unk13();
						virtual void Unk14();
						virtual void Unk15();
						virtual void Unk16();
						virtual void Unk17();
						virtual void Unk18();
						virtual void Unk19();
						virtual void Unk1A();
						virtual Boolean3 EqualsXML(const XML& other) const;  // D8
					};

					class XMLList
					{
					public:
						void AS3contains(bool& result, const Value& value);
						uint8_t unk00[0x58];
						XML** pListData;    // 58
						size_t ListSize;    // 60
					};

					// src: PC_PDB_2019 0x142172dc0
					void XMLList::AS3contains(bool& result, const Value& value)
					{
						result = false;
						if (value.IsObject() && IsXMLObject(value.GetObject())) {
							const XML& other = *reinterpret_cast<XML*>(value.GetObject());
							const size_t size = ListSize;
							for (size_t i = 0; i < size && !result; ++i) {
								if (pListData[i]->EqualsXML(other) == true3)
									result = true;
							}
						}
					}
				}
			}
		}
	}
}
}   // namespace f4m_142172dc0

// @f4 0x142172e60
namespace f4m_142172e60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf8();
    virtual void vf7() throw();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13() throw();
    virtual void vf14();
    virtual void vf15();
    virtual void vf17();
    virtual void vf16();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf22();
    virtual void vf21();
    virtual void vf23();
    virtual void vf24();
    virtual void vf26();
    virtual void vf25();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual Object3* vf35(void*, uint32_t);
    void FUN_142172e60(Object2* __restrict apArg2);
};

struct Object2
{
    union
    {
        Object4* __restrict m0; // +0x0
        Object4* volatile vm0; // +0x0
    };
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    int8_t pad0[0x20];
    int32_t m20; // +0x20
};

void* FUN_1420c6790(void*);

void Object::FUN_142172e60(Object2* apArg2)
{
    __int64 tmp;
    Object3* result;
    result = (Object3*)(this->vf35(&tmp, 0));
    void* value10;
    value10 = (&result->m0)[0];
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value9 = (&result->m0)[0];
        if (apArg2->m0)
        {
            if (0 != (((unsigned __int64)apArg2->m0) & 1))
            {
                auto t1 = (int8_t*)apArg2->m0;
                apArg2->vm0 = (Object4*)(t1 - 0x1);
                apArg2->m0 = (Object4*)value9;
                return;
            }
            void* value8 = result->m0;
            if ((apArg2->m0->m20 & 0x3fffff) != 0)
            {
                void* __restrict value5 = apArg2->m0;
                void* value6 = result->m0;
                (&apArg2->m0->m20)[0] = ((&apArg2->m0->m20)[0]) - 1;
                FUN_1420c6790(value5);
                value8 = value6;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object4*)value9;
        value10 = value9;
    }
}
}   // namespace f4m_142172e60

// @f4 0x142172ed0
namespace f4m_142172ed0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
    void* vtable;
    void* pPrev;
    void* pNext;
    void* pRCCNext;
    uint32_t RefCount;

    void FUN_1420c6790() const;
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        FUN_1420c6790();
    }
};

template <typename T>
class Pickable
{
public:
    T* pV;
};

template <typename T>
class SPtr
{
public:
    T* pObject;

    SPtr& SetPtr(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((char*)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
        return *this;
    }

    SPtr& operator=(Pickable<T> other)
    {
        return SetPtr(other.pV);
    }
};

namespace Instances {
namespace fl {

class XML;

class XMLList : public RefCountBaseGC<328>
{
public:
    Pickable<XMLList> FUN_142184bd0(XML* parent);
    void AS3copy(SPtr<XMLList>& result);
};

// src: PC_PDB_2019 0x142172ed0
void XMLList::AS3copy(SPtr<XMLList>& result)
{
    result = FUN_142184bd0(0);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142172ed0
