// src/f4staging/f4blk_142080000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14208a040
namespace f4m_14208a040 {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned int UInt32;

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    UInt32 RefCount;

    void AddRef() { RefCount++; }
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
};

class ASString {
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

    ASStringNode* pNode;
};

struct ASStringNodeHolder {
    ASStringNode* pNode;
};

namespace AS3 {
enum BuiltinType {
    AS3Builtin_empty_
};
} // namespace AS3

template <class BuiltinType, int BuiltinCount>
class ASStringBuiltinManagerT {
public:
    ASString CreateConstString(const char* pstr) const {
        return ASString(pStringManager->CreateConstStringNode(pstr, strlen(pstr), 0));
    }

    ASStringNodeHolder Builtins[BuiltinCount];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

// src: PC_PDB_2019 0x14208a040
template ASString ASStringBuiltinManagerT<AS3::BuiltinType, 65>::CreateConstString(const char* pstr) const;

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14208a040

// @f4 0x14208a080
namespace f4m_14208a080 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long flags) throw();
    ASString CreateConstString(const char* pstr) throw();
};

// src: PC_PDB_2019 0x14208a080
ASString ASStringManager::CreateConstString(const char* pstr) throw()
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}

} }
}   // namespace f4m_14208a080

// @f4 0x14208a340
namespace f4m_14208a340 {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

namespace Instances { namespace fl_events { class Event; } }

template <class T>
class SPtr
{
public:
    T* pObject;
};

namespace Classes { namespace fl_events {
class EventDispatcher
{
public:
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);
};
}}

struct ASVM
{
    char pad00[0x3a8];
    Classes::fl_events::EventDispatcher* EventDispatcherClass;     // 0x3a8
};

template <class T>
struct AutoPtr
{
    T* pObject;
    T* operator->() const { return pObject; }
};

class MovieRoot
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);

    char pad08[0x40 - 8];
    void* MemContext;       // 0x40
    AutoPtr<ASVM> pAVM;     // 0x48
};

// src: PC_PDB_2019 0x14208a340
SPtr<Instances::fl_events::Event> MovieRoot::CreateEventObject(const ASString& type, bool bubbles, bool cancelable)
{
    Slot4();
    return pAVM->EventDispatcherClass->CreateEventObject(type, bubbles, cancelable);
}

}}}
}   // namespace f4m_14208a340

// @f4 0x14208a3b0
namespace f4m_14208a3b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[72u];
    Object2* m48;
    ~Object() throw() {}
    void FUN_14208a3b0(void* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30;
    uint8_t pad38[0x1b0];
    Object4* m1e8;
    Object2& operator=(const Object2& rhs_) { m30 = rhs_.m30; m1e8 = rhs_.m1e8; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad38, rhs_.pad38, sizeof(pad38)); return *this; }
};

struct Object3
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
    virtual Object5* vf10(int, int, void*);
};

struct Object4
{
    int8_t pad0[0xc8];
    void* mc8;
};

struct Object5
{
    void* m0;
    uint8_t pad8[0x40];
    void* m48;
    void* m50;
};

struct Object6
{
    int32_t m0;
    Object6(const Object6& rhs_) { m0 = rhs_.m0; }
    Object6() {}
};

struct Object7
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
    virtual void* vf12(void*);
};

struct StackObj20
{
    unsigned int m0;
    char pad4[0x4];
    Object6* m8;
};

extern Object7* DAT_146577eb0;
extern unsigned char DAT_142eb3790[];
extern "C" void FUN_142078190(Object*, void*, void*);
void FUN_1420c6890(void*);
void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);
void* FUN_142166240(void*, void*);
void FUN_14219a1f0(void*, Object5*);

void Object::FUN_14208a3b0(void* apArg2, void* apArg3, void* apArg4)
{
    
    Object5* result = (Object5*)(this->m48->m30->vf10(0 + 0x58, 0, apArg4));
    Object5* value5;
    if (result != 0)
    {
        FUN_142166240(result, this->m48->m1e8->mc8);
        result->m0 = DAT_142eb3790;
        (&result->m48)[0] = 0;
        if (apArg3 != 0)
        {
            FUN_14210ebf0(apArg3);
        }
        if (result->m48)
        {
            FUN_14210ec90(((result->m48)));
        }
        result->m48 = apArg3;
        result->m50 = apArg4;
        value5 = result;
    }
    else
    {
        value5 = 0;
    }
    union { StackObj20 tmp; unsigned char pad_1[32]; };
    tmp.m0 = 0;
    tmp.m8 = 0;
    FUN_14219a1f0(&tmp, value5);
    FUN_142078190(this, &tmp, apArg2);
    if (((int)(tmp.m0 & 0x1f)) > 9)
    {
        if ((((uint8_t)(tmp.m0 >> 9) & 1)) != 0)
        {
            Object6* p = tmp.m8;
            if (--p->m0 != 0)
            {
                return;
            } else {
              DAT_146577eb0->vf12(p);
            }
        }
        else
        {
            FUN_1420c6890(&tmp);
        }
    }
}
}   // namespace f4m_14208a3b0

// @f4 0x14208a4d0
namespace f4m_14208a4d0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void* Alloc(size_t size, const void* info);   // 50
    virtual void VUnk011();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
class NewOverrideBase {
public:
    void* operator new(size_t sz) { return DAT_146577eb0->Alloc(sz, 0); }
    void operator delete(void* p) { DAT_146577eb0->Free(p); }
};
template <class T>
struct ArrayLH {
    ArrayLH() : Data(0), Size(0), Capacity(0) {}
    T* Data;
    size_t Size;
    size_t Capacity;
};
namespace Render { namespace Text {
struct ImageSubstitutionElement;
class DocView {
public:
    struct ImageSubstitutor : public NewOverrideBase {
        ArrayLH<ImageSubstitutionElement> Elements;
    };
    ImageSubstitutor* CreateImageSubstitutor();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ImageSubstitutor* pImageSubstitutor;   // 30
};
}}
}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14208a4d0
DocView::ImageSubstitutor* DocView::CreateImageSubstitutor() {
    if (!pImageSubstitutor)
        pImageSubstitutor = new ImageSubstitutor;
    return pImageSubstitutor;
}
}   // namespace f4m_14208a4d0

// @f4 0x14208a530
namespace f4m_14208a530 {
struct Heap_14208a530
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Allocate(size_t size, uint32_t alignment);   // 0x50
};

extern Heap_14208a530* DAT_146577eb0;

namespace Scaleform { namespace Render { namespace Text {

class DocView
{
public:
    struct ImageSubstitutor
    {
        ImageSubstitutor() : pData(0), Size(0), Policy(0) {}
        static void* operator new(size_t size) { return DAT_146577eb0->Allocate(size, 0); }

        void* pData;
        uint64_t Size;
        uint64_t Policy;
    };

    char pad[0x30];
    ImageSubstitutor* pImageSubstitutor;
};

}}

namespace GFx {

class TextField
{
public:
    Render::Text::DocView::ImageSubstitutor* CreateImageSubstitutor();

    char pad[0xe0];
    Render::Text::DocView* pDocument;
};

// src: PC_PDB_2019 0x14208a530
Render::Text::DocView::ImageSubstitutor* TextField::CreateImageSubstitutor()
{
    Render::Text::DocView* pdoc = pDocument;
    if (!pdoc->pImageSubstitutor)
        pdoc->pImageSubstitutor = new Render::Text::DocView::ImageSubstitutor();
    return pdoc->pImageSubstitutor;
}

}}
}   // namespace f4m_14208a530

// @f4 0x14208a590
namespace f4m_14208a590 {
namespace Scaleform
{
namespace GFx
{

class CharacterDef;
class MovieDefImpl;
class MovieImpl;
class InteractiveObject;
class ASSupport;

// Arguments for creating a character instance inside a movie.
class CharacterCreateInfo
{
public:
    CharacterDef* pCharDef;      // 0x00
    MovieDefImpl* pBindDefImpl;  // 0x08
    void* pResource;             // 0x10
};

// Base of every display object; only the flag word this function updates is needed.
class DisplayObjectBase
{
public:
    unsigned char Unknown00[0x6a];  // 0x00
    unsigned short Flags;            // 0x6a
};

class DisplayObject : public DisplayObjectBase
{
};

class InteractiveObject : public DisplayObject
{
};

class Sprite : public InteractiveObject
{
};

// Interface the AS3 movie root uses to create engine side characters.
class ASSupport
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Sprite* CreateCharacterInstance(MovieImpl* pmovie, CharacterCreateInfo* ccinfo,
                                            InteractiveObject* parent, int* pid, int charId);
};

// The character definitions are named by an id inside the ACC.
enum CharacterDefId
{
    CharId_Sprite = 3
};

}  // namespace GFx
}  // namespace Scaleform

void FUN_14226da00(Scaleform::GFx::Sprite* pthis, bool loadedSeparately);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class MovieRoot
{
public:
    // src: PC_PDB_2019 0x14208a590
    Scaleform::GFx::Sprite* CreateMovieClip(Scaleform::GFx::CharacterDef* pdef,
                                            Scaleform::GFx::MovieDefImpl* pdefImpl,
                                            Scaleform::GFx::InteractiveObject* parent, int* pid,
                                            bool loadedSeparately);

    Scaleform::GFx::MovieImpl* GetMovieImpl() const { return this->pMovieImpl; }
    Scaleform::GFx::ASSupport* GetASSupport() const { return this->pASSupport; }

private:
    unsigned char Unknown00[0x10];                  // 0x00
    Scaleform::GFx::MovieImpl* pMovieImpl;          // 0x10  src: PDB 1.10.155
    Scaleform::GFx::ASSupport* pASSupport;          // 0x18  src: PDB 1.10.155
};

Scaleform::GFx::Sprite* MovieRoot::CreateMovieClip(Scaleform::GFx::CharacterDef* pdef,
                                                   Scaleform::GFx::MovieDefImpl* pdefImpl,
                                                   Scaleform::GFx::InteractiveObject* parent,
                                                   int* pid, bool loadedSeparately)
{
    Scaleform::GFx::CharacterCreateInfo ccinfo;
    ccinfo.pCharDef = pdef;
    int id = *pid;
    ccinfo.pBindDefImpl = pdefImpl;
    ccinfo.pResource = 0;

    Scaleform::GFx::Sprite* pclip = GetASSupport()->CreateCharacterInstance(
        GetMovieImpl(), &ccinfo, parent, &id, Scaleform::GFx::CharId_Sprite);

    FUN_14226da00(pclip, loadedSeparately);
    pclip->Flags |= 0x800;
    return pclip;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14208a590

// @f4 0x14208a600
namespace f4m_14208a600 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf3() throw();
    virtual void vf0() throw();
    virtual void vf6() throw();
    virtual void vf5() throw();
    virtual void vf8();
    virtual void vf9() throw();
    virtual void vf7();
    virtual Object2* vf10(unsigned int, unsigned int, unsigned char);
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    uint32_t m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    uint8_t m30; // +0x30
    uint8_t pad31[0x7];
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
};

extern uint8_t DAT_142eb2000[];

Object2* FUN_14208a600(void* apArg1, Object* apArg2, void* apArg3, char apArg4)
{
    Object2* result = apArg2->vf10(0x58, 0, apArg4);
    Object2* ret;
    if (result)
    {
        result->m18 = 1;
        result->m20 = apArg3;
        result->m30 = apArg4;
        (&result->m38)[0] = 0;
        (&result->m0)[0] = DAT_142eb2000;
        result->m40 = 0;
        result->m48 = 0;
        result->m50 = 0;
        ret = result;
    }
    else
    {
        ret = 0;
    }
    return ret;
}
}   // namespace f4m_14208a600

// @f4 0x14208a670
namespace f4m_14208a670 {
struct RefTarget_1420813c0;

struct ResultObject_14208a670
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
    uint32_t counter;                    
};

struct InterfaceObject_14208a670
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
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual ResultObject_14208a670* unk1e0();
};

struct Level2_14208a670
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    InterfaceObject_14208a670* interfaceObject; 
};

struct Level1_14208a670
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    Level2_14208a670* level2;            
};

struct Self_14208a670
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    Level1_14208a670* level1;            
};
void FUN_1421aca00(RefTarget_1420813c0*);

uint64_t** FUN_14208a670(Self_14208a670* self, uint64_t** out)
{
    Level1_14208a670* level1 = self->level1;
    InterfaceObject_14208a670* interfaceObject = level1->level2->interfaceObject;
    ResultObject_14208a670* result = interfaceObject->unk1e0();
    bool reachedZero = (++result->counter == 0);
    uint64_t* slot = &result->unk40;
    *out = slot;
    if (reachedZero)
        FUN_1421aca00((RefTarget_1420813c0*)slot);
    return out;
}
}   // namespace f4m_14208a670

// @f4 0x14208a9f0
namespace f4m_14208a9f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_142086510(void*, void*, void*, void*, int, void*, unsigned char);
void* FUN_142093ff0(void*, int);

void* FUN_14208a9f0(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, void* apArg7)
{
    unsigned char result = FUN_142086510(apArg1, apArg3, apArg4, apArg5, apArg6, apArg7, 0);
    if (apArg1->ma8 != 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    if (result != 0)
    {
        FUN_142093ff0(apArg1, 1);
    }
    apArg2->m0 = (apArg1->ma8 == 0);
    return apArg2;
}
}   // namespace f4m_14208a9f0

// @f4 0x14208aa80
namespace f4m_14208aa80 {
struct Object_14208aa80 {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50(uint32_t size, uint32_t align);
};

struct Owner_14208aa80 {
    uint8_t unk00[0x10];
    struct Inner_14208aa80* inner;
};

struct Inner_14208aa80 {
    uint8_t unk00[0x40];
    Object_14208aa80* allocator;
};

struct Target_14208aa80 {
    uint8_t unk00[0x38];
    void* unk38;
};

extern const char DAT_142eaff70;

void FUN_14208aa80(Owner_14208aa80* owner, Target_14208aa80* target)
{
    Object_14208aa80* allocator = owner->inner->allocator;
    void* block = allocator->unk50(0x10, 0);
    if (block != 0) {
        *(void**)((uint8_t*)block + 8) = target;
        *(const char**)block = &DAT_142eaff70;
        target->unk38 = block;
    } else {
        target->unk38 = 0;
    }
}
}   // namespace f4m_14208aa80

// @f4 0x14208aad0
namespace f4m_14208aad0 {
namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class MovieRoot;
        }
    }

    // src: PC_PDB_2019 (class and member names)
    class RefCountVImpl {
    public:
        void AddRef();
    };

    namespace GFx {
        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class ASStringNode {
        public:
            uint8_t pad00[0x18];
            unsigned int RefCount;  // 18
        };

        // src: PC_PDB_2019 (class and member names, layout)
        class Value {
        public:
            enum ValueType {
                VT_String = 6,
                VT_StringW = 7,
                VT_Object = 8,
                VT_Array = 9,
                VT_DisplayObject = 10,
                VT_Closure = 11,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8F
            };

            class ObjectInterface;

            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

            ObjectInterface* pObjectInterface;  // 00
            unsigned int Type;                  // 08
            void* pData;                        // 10
            unsigned __int64 DataAux;           // 18

        protected:
            void ReleaseManagedValue();

            friend class AS3::MovieRoot;
        };

        class Value::ObjectInterface {
        public:
            void* pVtableOrPad;
            void* pMovieRoot;
        };

        namespace AS3 {
            // src: PC_PDB_2019 (class name).  Reasoned layout: the traits kind at +0x78, flags at +0x70.
            class Traits {
            public:
                enum { Traits_Array = 7, Traits_DisplayObjectFirst = 0x11, Traits_DisplayObjectCount = 0xC };
                enum { kFlagBit_Interface = 5 };

                bool IsDisplayObjectTraits() const
                {
                    return static_cast<unsigned int>(TraitsType - Traits_DisplayObjectFirst) < Traits_DisplayObjectCount &&
                           (static_cast<uint8_t>(~(Flags >> kFlagBit_Interface)) & 1);
                }

                uint8_t pad00[0x70];
                uint8_t Flags;          // 70
                uint8_t pad71[0x78 - 0x71];
                int TraitsType;         // 78
            };

            // src: PC_PDB_2019 (class name).  Reasoned layout: the traits at +0x28, the GC reference count at +0x20.
            class Object {
            public:
                void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

                uint8_t pad00[0x20];
                unsigned int RefCount;  // 20
                uint8_t pad24[0x28 - 0x24];
                Traits* pTraits;        // 28
            };

            // Adds the reference a GFx::Value of the given type holds on its data.
            inline void AddValueRef(unsigned int auiType, void* apData)
            {
                switch (static_cast<int>(auiType & Value::VTC_TypeMask)) {
                case Value::VT_String:
                    ++reinterpret_cast<ASStringNode*>(apData)->RefCount;
                    break;
                case Value::VT_StringW:
                    reinterpret_cast<RefCountVImpl*>(reinterpret_cast<char*>(apData) - 0x18)->AddRef();
                    break;
                case Value::VT_Object:
                case Value::VT_Array:
                case Value::VT_DisplayObject:
                    reinterpret_cast<Object*>(apData)->AddRef();
                    break;
                case Value::VT_Closure:
                    reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(apData) & ~static_cast<unsigned __int64>(2))->AddRef();
                    break;
                }
            }

            // src: PC_PDB_2019 (class and member names)
            class MovieRoot {
            public:
                bool CreateObjectValue(Value* pval, Value::ObjectInterface* pobjifc, void* pdata, bool isdobj);
            };

            // src: PC_PDB_2019 0x14208aad0
            bool MovieRoot::CreateObjectValue(Value* pval, Value::ObjectInterface* pobjifc, void* pdata, bool isdobj)
            {
                Object* pobj = reinterpret_cast<Object*>(pdata);
                const Traits& tr = *pobj->pTraits;
                unsigned int type = Value::VT_Object;
                if (tr.IsDisplayObjectTraits())
                    type = Value::VT_DisplayObject;
                else if (tr.TraitsType == Traits::Traits_Array)
                    type = Value::VT_Array;

                if (pval->IsManagedValue())
                    pval->ReleaseManagedValue();
                type |= Value::VTC_ManagedBit;
                pval->pData = pdata;
                pval->pObjectInterface = pobjifc;
                pval->Type = type;
                AddValueRef(type, pdata);
                return true;
            }
        }
    }
}
}   // namespace f4m_14208aad0

// @f4 0x14208aba0
namespace f4m_14208aba0 {
namespace Scaleform
{
namespace GFx
{

class Value;

class ObjectInterfaceBase
{
public:
	virtual ~ObjectInterfaceBase();
};

namespace AS3
{
class MovieRoot;
}

class Value
{
public:
	class ObjectInterface : public ObjectInterfaceBase
	{
	public:
		bool CreateObjectValue(Value* pval, void* pdata, bool isdobj);

	private:
		void* m_pMovieRootHolder;
	};
};

bool FUN_14208aad0(void* self, Value* pval, Value::ObjectInterface* piface, void* pdata, bool isdobj);

namespace AS3
{
class MovieRoot
{
public:
	bool CreateObjectValue(Value* pval, Value::ObjectInterface* piface, void* pdata, bool isdobj);
};
}

// src: PC_PDB_2019 0x14208aba0
bool Value::ObjectInterface::CreateObjectValue(Value* pval, void* pdata, bool isdobj)
{
	AS3::MovieRoot* pmovieRoot = *reinterpret_cast<AS3::MovieRoot* const*>(reinterpret_cast<const char*>(m_pMovieRootHolder) + 0x18);
	return FUN_14208aad0(pmovieRoot, pval, this, pdata, isdobj);
}

}
}
}   // namespace f4m_14208aba0

// @f4 0x14208abd0
namespace f4m_14208abd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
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
    virtual Object3* vf10(int, int);
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    int m98; // +0x98
};

struct Object4
{
    uint8_t pad0[0x48];
    Object5* m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

struct Object6
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eaff20[];
void* FUN_142061c50(Object3*, int);
unsigned char FUN_1420893d0(void*);
void* FUN_142141270(Object*, Object3*);
void* FUN_142141350(void*);

void* FUN_14208abd0(Object4* apArg1, Object6* apArg2, Object* apArg3)
{
    Object3* result = (Object3*)(apArg3->m0->vf10(0xa0, 0));
    if (result != 0)
    {
        FUN_142061c50(result, 0 + 3);
        result->m0 = DAT_142eaff20;
        (&result->m90)[0] = 0;
        result->m98 = 0;
    }
    void* result3 = FUN_142141270(apArg3, result);
    if (apArg1->m48 != 0)
    {
        void* value4 = apArg1->m48;
        if (--apArg1->m48->m8 == 0)
        {
            FUN_142141350(value4);
        }
    }
    apArg1->m48 = (Object5*)result3;
    unsigned char result5 = FUN_1420893d0(apArg1);
    if (result5 == 0)
    {
        if (apArg1->m48 != 0)
        {
            void* value7 = apArg1->m48;
            if (--apArg1->m48->m8 == 0)
            {
                FUN_142141350(value7);
            }
        }
        apArg1->m48 = 0;
        apArg2->m0 = 0;
    }
    else
    {
        if (apArg1->m48 != 0)
        {
            ++apArg1->m48->m8;
        }
        apArg2->m0 = apArg1->m48;
    }
    return apArg2;
}
}   // namespace f4m_14208abd0

// @f4 0x14208acc0
namespace f4m_14208acc0 {
typedef uint64_t (*Callback0R)(void);
extern void FUN_1421e3600(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14208acc0(int64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  uint64_t value2;

  value1 = argument1[0x19];
  value2 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x210)))();
  FUN_1421e3600((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value2));
  return argument2;
}
}   // namespace f4m_14208acc0

// @f4 0x14208ad10
namespace f4m_14208ad10 {
namespace Scaleform {
namespace GFx {

class TimelineDef;
class MovieDefImpl;
class InteractiveObject;
class DisplayObjectBase;
class Resource;
class MovieImpl;

class CharacterDef {
public:
    enum CharacterDefType {
        CharacterDefType_9 = 9
    };
};

struct CharacterCreateInfo {
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;

    CharacterCreateInfo(CharacterDef* pdef, MovieDefImpl* pdefImpl, Resource* pres = 0)
        : pCharDef(pdef), pBindDefImpl(pdefImpl), pResource(pres) {}
};

class ResourceId {
public:
    unsigned int Id;

    ResourceId() : Id(0) {}
    ResourceId(unsigned int id) : Id(id) {}
    ResourceId(const ResourceId& o) : Id(o.Id) {}
};

class Sprite {
public:
    void SetLoadedSeparately(bool loadedSeparately);
};

class AS3Support {
public:
    virtual ~AS3Support();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual DisplayObjectBase* CreateCharacterInstance(
        MovieImpl* pMovie,
        CharacterCreateInfo const& ccinfo,
        InteractiveObject* parent,
        ResourceId id,
        CharacterDef::CharacterDefType type);
};

class ASMovieRootBase {
public:
    virtual ~ASMovieRootBase();
    int RefCount;
    int pad0C;
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    AS3Support* pASSupport;
    AS3Support* GetAS3Support() const { return pASSupport; }
};

namespace AS3 {

class MovieRoot : public ASMovieRootBase {
public:
    // src: PC_PDB_2019 0x14208ad10
    Sprite* CreateSprite(
        TimelineDef* pdef,
        MovieDefImpl* pdefImpl,
        InteractiveObject* parent,
        ResourceId id,
        bool loadedSeparately);
};

Sprite* MovieRoot::CreateSprite(
    TimelineDef* pdef,
    MovieDefImpl* pdefImpl,
    InteractiveObject* parent,
    ResourceId id,
    bool loadedSeparately)
{
    CharacterCreateInfo ccinfo((CharacterDef*)pdef, pdefImpl, 0);
    Sprite* psprite = (Sprite*)GetAS3Support()->CreateCharacterInstance(
        GetMovieImpl(),
        ccinfo,
        parent,
        id,
        CharacterDef::CharacterDefType_9);
    psprite->SetLoadedSeparately(loadedSeparately);
    return psprite;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14208ad10

// @f4 0x14208afd0
namespace f4m_14208afd0 {
extern uint64_t FUN_1421ac390(uint64_t, uint64_t, uint64_t);

int64_t * FUN_14208afd0(int64_t argument1,int64_t *argument2,uint64_t *argument3)
{
  int64_t value1;

  value1 = FUN_1421ac390((uint64_t)(*(uint64_t *)(argument1 + 0x208)), (uint64_t)((int64_t)(*argument3 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument3 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_14208afd0
