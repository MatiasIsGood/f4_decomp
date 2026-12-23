// src/f4staging/f4blk_142240000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142247010
namespace f4m_142247010 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcad0[];
void FUN_142166e80(void*);

void* FUN_142247010(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edcad0;
    return apArg1;
}
}   // namespace f4m_142247010

// @f4 0x142247040
namespace f4m_142247040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edca50[];
void FUN_142166ee0(void*);

void* FUN_142247040(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142edca50;
    return apArg1;
}
}   // namespace f4m_142247040

// @f4 0x142247070
namespace f4m_142247070 {
// src: PC_PDB_2019 0x142247070

namespace Scaleform { namespace GFx { namespace AS3 {

// The vtable the game's FrameLabel instances carry.
extern "C" const char DAT_142edc9b0[];

class Global;
class StringManager;

// A reference counted line of string data; ASString points at one.
class ASStringNode
{
public:
    void*    pVTable;    // 0x00
    void*    unk08;      // 0x08
    void*    unk10;      // 0x10
    unsigned RefCount;   // 0x18

    void AddRef() { ++RefCount; }
};

// The block the string manager keeps its shared strings in.
class StringStorage
{
public:
    char         unk00[0x40];   // 0x00
    ASStringNode EmptyNode;     // 0x40
};

// One counted pointer to string data.
class ASString
{
public:
    ASStringNode* pNode;        // 0x00

    ASString& operator=(ASStringNode* pnode)
    {
        pNode = pnode;
        pnode->AddRef();
        return *this;
    }
};

class StringManager
{
public:
    char              unk000[0x208];   // 0x000
    StringStorage*    pStorage;        // 0x208
};

class Global
{
public:
    void*          unk00;           // 0x00
    void*          unk08;           // 0x08
    StringManager* pStringManager;  // 0x10
};

// Common base of the instance-traits and class-traits objects.
class Traits
{
public:
    char     unk00[0x80];   // 0x00
    Global*  pGlobal;       // 0x80
};

namespace InstanceTraits
{
class Traits : public Scaleform::GFx::AS3::Traits
{
};
}

namespace Instances { namespace fl
{

// Base of every ActionScript instance: reference count, traits and the slots
// each generated class adds after it.
class Object
{
public:
    const void*                vfptr;     // 0x00
    void*                      unk08;     // 0x08
    void*                      unk10;     // 0x10
    void*                      unk18;     // 0x18
    unsigned                   RefCount;  // 0x20
    unsigned                   unk24;     // 0x24
    Scaleform::GFx::AS3::InstanceTraits::Traits* pTraits;   // 0x28
    void*                      unk30;     // 0x30
    void*                      unk38;     // 0x38

protected:
    Object(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}}

namespace Instances { namespace fl_display
{

class FrameLabel : public Scaleform::GFx::AS3::Instances::fl::Object
{
public:
    unsigned long  FrameNumber;   // 0x40
    ASString       FrameName;     // 0x48

protected:
    FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

FrameLabel::FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : Scaleform::GFx::AS3::Instances::fl::Object(t)
{
    FrameNumber = (unsigned long)-1;
    vfptr = DAT_142edc9b0;
    FrameName = &pTraits->pGlobal->pStringManager->pStorage->EmptyNode;
}

}}

} } }
}   // namespace f4m_142247070

// @f4 0x1422470d0
namespace f4m_1422470d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcb30[];
void FUN_142166e80(void*);

void* FUN_1422470d0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edcb30;
    return apArg1;
}
}   // namespace f4m_1422470d0

// @f4 0x142247100
namespace f4m_142247100 {
extern uint8_t DAT_142edcb90[];
extern void FUN_14205f840(void);

uint64_t * FUN_142247100(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edcb90);
  argument1[10] = (uint64_t)"linear";
  argument1[0xb] = (uint64_t)"radial";
  return argument1;
}
}   // namespace f4m_142247100

// @f4 0x142247140
namespace f4m_142247140 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcd90[];
void FUN_142166e80(void*);

void* FUN_142247140(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edcd90;
    return apArg1;
}
}   // namespace f4m_142247140

// @f4 0x142247170
namespace f4m_142247170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcd10[];
void FUN_142166ee0(void*);

void* FUN_142247170(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142edcd10;
    return apArg1;
}
}   // namespace f4m_142247170

// @f4 0x1422471a0
namespace f4m_1422471a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142edcc70[];
void FUN_142166f40(void*);

void* FUN_1422471a0(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142edcc70;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_1422471a0

// @f4 0x1422471d0
namespace f4m_1422471d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd2c0[];
void FUN_142166e80(void*);

void* FUN_1422471d0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edd2c0;
    return apArg1;
}
}   // namespace f4m_1422471d0

// @f4 0x142247200
namespace f4m_142247200 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd240[];
void FUN_142166ee0(void*);

void* FUN_142247200(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142edd240;
    return apArg1;
}
}   // namespace f4m_142247200

// @f4 0x142247230
namespace f4m_142247230 {
extern "C" char DAT_142edd1a0;
extern "C" char DAT_142ebe638;

struct ResultObject_142247230 {
    uint8_t unk00[0x18];             
    uint32_t refCount;               
};

struct TypeC_142247230 {
    uint8_t unk00[0x208];            
    void* unk208;                    
};

struct TypeB_142247230 {
    uint8_t unk00[0x10];             
    TypeC_142247230* unk10;          
};

struct TypeA_142247230 {
    uint8_t unk00[0x80];             
    TypeB_142247230* unk80;          
};

struct Object_142247230 {
    const void* vtable;              
    uint8_t unk08[0x28 - 0x08];      
    TypeA_142247230* unk28;          
    uint8_t unk30[0x40 - 0x30];      
    void* unk40;                     
    void* unk48;                     
    ResultObject_142247230* result;  
};

extern "C" void FUN_142166f40(void* object);
extern "C" ResultObject_142247230* FUN_1421abf60(void* arg, const char* name);

Object_142247230* FUN_142247230(Object_142247230* object)
{
    FUN_142166f40(object);
    object->vtable = &DAT_142edd1a0;
    object->unk40 = 0;
    object->unk48 = 0;

    void* arg = object->unk28->unk80->unk10->unk208;
    ResultObject_142247230* result = FUN_1421abf60(arg, &DAT_142ebe638);
    object->result = result;
    ++result->refCount;
    return object;
}
}   // namespace f4m_142247230

// @f4 0x142247290
namespace f4m_142247290 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcf40[];
void FUN_142166e80(void*);

void* FUN_142247290(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edcf40;
    return apArg1;
}
}   // namespace f4m_142247290

// @f4 0x1422472c0
namespace f4m_1422472c0 {
extern uint8_t DAT_142edcfa0[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422472c0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edcfa0);
  *(uint32_t *)(argument1 + 10) = 6;
  *(uint32_t *)((int64_t)argument1 + 0x54) = 3;
  *(uint32_t *)(argument1 + 0xb) = 2;
  *(uint64_t *)((int64_t)argument1 + 0x5c) = 1;
  *(uint32_t *)((int64_t)argument1 + 100) = 5;
  *(uint32_t *)(argument1 + 0xd) = 4;
  return argument1;
}
}   // namespace f4m_1422472c0

// @f4 0x142247310
namespace f4m_142247310 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd070[];
void FUN_142166e80(void*);

void* FUN_142247310(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edd070;
    return apArg1;
}
}   // namespace f4m_142247310

// @f4 0x142247340
namespace f4m_142247340 {
extern uint8_t DAT_142edd0d0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142247340(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edd0d0);
  argument1[10] = (uint64_t)"evenOdd";
  argument1[0xb] = (uint64_t)"nonZero";
  return argument1;
}
}   // namespace f4m_142247340

// @f4 0x142247380
namespace f4m_142247380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb900[];
void FUN_142166e80(void*);

void* FUN_142247380(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edb900;
    return apArg1;
}
}   // namespace f4m_142247380

// @f4 0x1422473b0
namespace f4m_1422473b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edcee0[];
void FUN_142166e80(void*);

void* FUN_1422473b0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edcee0;
    return apArg1;
}
}   // namespace f4m_1422473b0

// @f4 0x1422473e0
namespace f4m_1422473e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edce80[];
void FUN_142166e80(void*);

void* FUN_1422473e0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edce80;
    return apArg1;
}
}   // namespace f4m_1422473e0

// @f4 0x142247410
namespace f4m_142247410 {
// src: PC_PDB_2019 0x142247410
// Scaleform::GFx::ImageResource::ImageResource(Render::ImageBase* pimage, Resource::ResourceUse use)
// (Scaleform/GFx/GFx_ImageResource.cpp): an image resource whose delegate image forwards to the wrapped image;
// an image source is kept as the source, a plain image as the image.

extern const void* const DAT_142eafc20[];   // Scaleform::GFx::Resource vtable
extern const void* const DAT_142eb02b0[];   // Scaleform::GFx::ImageResource vtable
extern const void* const DAT_142eb01e0[];   // Scaleform::GFx::ImageResource::ImageDelegate vtable

namespace Scaleform
{
    // src: Scaleform SDK (AtomicInt: a volatile value)
    template <class T>
    class AtomicInt
    {
    public:
        // Reads the previous value (kept for its volatile access), then stores the new one.
        void Store_Release(T val)
        {
            T old = Value;
            old = Value;
            Value = val;
        }

        volatile T Value;
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Stores the pointer, then reads it back.
        void Store_Release(T* val)
        {
            Value = val;
            T* check = Value;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

namespace Render
{
    // src: Scaleform SDK (Render::ImageBase)
    class ImageBase : public RefCountImplCore
    {
    public:
        enum ImageType
        {
            Type_Image = 0
        };

        virtual int GetFormat() const;
        virtual int GetFormatNoConv() const;
        virtual ImageType GetImageType() const;
    };

    class Texture;

    // src: Scaleform SDK (Render::Image, reduced)
    class Image : public ImageBase
    {
    public:
        Image() : pUpdateSync(0), pInverseMatrix(0), pMatrix(0) {}
        virtual ~Image();

        AtomicPtr<Texture> pTexture;   // 10
        void* pUpdateSync;          // 18
        void* pInverseMatrix;       // 20
        void* pMatrix;              // 28
    };

    class ImageSource;
}

namespace GFx
{
    // src: Scaleform SDK (ResourceKey)
    class ResourceKey
    {
    public:
        ResourceKey();

        void* pKeyInterface;   // 00
        void* hKeyData;        // 08
    };

    // src: Scaleform SDK (Resource: ref count and owning library)
    class Resource
    {
    public:
        enum ResourceUse
        {
            Use_None = 0,
            Use_Bitmap = 1
        };

        // The derived class passes its vtable: the base one is in place while the count is set.
        Resource(const void* const* pvtable)
        {
            vfptr = DAT_142eafc20;
            RefCount.Store_Release(1);
            pLib = 0;
            vfptr = pvtable;
        }

        const void* const* vfptr;   // 00
        AtomicInt<int> RefCount;    // 08
        void* pLib;                 // 10
    };

    // src: Scaleform SDK (ImageResource)
    class ImageResource : public Resource
    {
    public:
        // src: Scaleform SDK (ImageResource::ImageDelegate)
        class ImageDelegate : public Render::Image
        {
        public:
            ImageDelegate()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142eb01e0;
            }
        };

        ImageResource(Render::ImageBase* pimage, ResourceUse use) throw();

        void SetImage(Render::Image* pimage);
        void SetImageSource(Render::ImageSource* pimage);

        Render::ImageBase* pImage;   // 18
        ImageDelegate Delegate;      // 20
        ResourceKey Key;             // 50
        ResourceUse UseType;         // 60
    };

    ImageResource::ImageResource(Render::ImageBase* pimage, ResourceUse use) throw()
        : Resource(DAT_142eb02b0), pImage(0), UseType(use)
    {
        if (pimage) {
            if (pimage->GetImageType() != Render::ImageBase::Type_Image)
                SetImageSource((Render::ImageSource*)pimage);
            else
                SetImage((Render::Image*)pimage);
        }
    }
}
}
}   // namespace f4m_142247410

// @f4 0x1422474f0
namespace f4m_1422474f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb890[];
void FUN_142216d90(void*);

void* FUN_1422474f0(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142edb890;
    apArg1->m78 = 0x12;
    return apArg1;
}
}   // namespace f4m_1422474f0

// @f4 0x142247520
namespace f4m_142247520 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb810[];
void FUN_142216df0(void*);

void* FUN_142247520(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edb810;
    apArg1->m78 = 0x12;
    return apArg1;
}
}   // namespace f4m_142247520

// @f4 0x142247550
namespace f4m_142247550 {
extern uint8_t DAT_142edb760[];
extern void FUN_142246ed0(void);

uint64_t * FUN_142247550(uint64_t *argument1)
{
  FUN_142246ed0();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edb760);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace f4m_142247550

// @f4 0x142247580
namespace f4m_142247580 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd340[];
void FUN_142166e80(void*);

void* FUN_142247580(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edd340;
    return apArg1;
}
}   // namespace f4m_142247580

// @f4 0x1422475b0
namespace f4m_1422475b0 {
extern uint8_t DAT_142ebe630[];
extern uint8_t DAT_142edd3a0[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422475b0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edd3a0);
  argument1[10] = (uint64_t)"linearRGB";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142ebe630);
  return argument1;
}
}   // namespace f4m_1422475b0

// @f4 0x1422475f0
namespace f4m_1422475f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd470[];
void FUN_142166e80(void*);

void* FUN_1422475f0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edd470;
    return apArg1;
}
}   // namespace f4m_1422475f0

// @f4 0x142247620
namespace f4m_142247620 {
extern uint8_t DAT_142edd4d0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142247620(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edd4d0);
  argument1[10] = (uint64_t)"bevel";
  argument1[0xb] = (uint64_t)"miter";
  argument1[0xc] = (uint64_t)"round";
  return argument1;
}
}   // namespace f4m_142247620

// @f4 0x142247670
namespace f4m_142247670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edd5a0[];
void FUN_142166e80(void*);

void* FUN_142247670(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edd5a0;
    return apArg1;
}
}   // namespace f4m_142247670

// @f4 0x1422476a0
namespace f4m_1422476a0 {
extern uint8_t DAT_142c9c200[];
extern uint8_t DAT_142edd600[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422476a0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edd600);
  argument1[10] = (uint64_t)"horizontal";
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142c9c200);
  argument1[0xc] = (uint64_t)"normal";
  argument1[0xd] = (uint64_t)"vertical";
  return argument1;
}
}   // namespace f4m_1422476a0

// @f4 0x1422476f0
namespace f4m_1422476f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edc120[];
void FUN_142216d90(void*);

void* FUN_1422476f0(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142edc120;
    apArg1->m78 = 0x1c;
    return apArg1;
}
}   // namespace f4m_1422476f0

// @f4 0x142247720
namespace f4m_142247720 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edc0a0[];
void FUN_142216df0(void*);

void* FUN_142247720(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edc0a0;
    apArg1->m78 = 0x1c;
    return apArg1;
}
}   // namespace f4m_142247720

// @f4 0x142247750
namespace f4m_142247750 {
struct ConstructedObject;
void FUN_142246ed0(ConstructedObject*);

extern const char DAT_142edbff0;

struct Object_142247750;

struct VtableSlot_142247750 {
    const void* value;
};

struct Object_142247750 {
    const void* vtable;
    uint8_t unk08[0x70 - 0x08];
    uint64_t unk70;
    uint64_t unk78;
};

Object_142247750* FUN_142247750(Object_142247750* object)
{
    FUN_142246ed0((ConstructedObject*)object);
    uint64_t zero = 0;
    const void** vtableSlot = &object->vtable;
    object->unk70 = zero;
    *vtableSlot = &DAT_142edbff0;
    object->unk78 = zero;
    return object;
}
}   // namespace f4m_142247750

// @f4 0x142247780
namespace f4m_142247780 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc500[];
void FUN_142216d90(void*);

void* FUN_142247780(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142edc500;
    return apArg1;
}
}   // namespace f4m_142247780

// @f4 0x1422477b0
namespace f4m_1422477b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc560[];
void FUN_14205f840(void*);

void* FUN_1422477b0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142edc560;
    return apArg1;
}
}   // namespace f4m_1422477b0

// @f4 0x1422477e0
namespace f4m_1422477e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc480[];
void FUN_142216df0(void*);

void* FUN_1422477e0(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edc480;
    return apArg1;
}
}   // namespace f4m_1422477e0

// @f4 0x142247810
namespace f4m_142247810 {
extern const char DAT_142edc3e0;

void FUN_142216e20();

void* FUN_1420a6360(void* arg);

struct Object_142247810
{
    const char* vtable;                 
    char unk08[0x20];                   
    void* unk28;                        
    char unk30[0x28];                   
    void* unk58;                        
    void* unk60;                        
    void* unk68;                        
    void* unk70;                        
};

struct Nested_142247810
{
    char unk00[0x20];                   
    uint32_t flags;                     
};

Object_142247810* FUN_142247810(Object_142247810* self)
{
    FUN_142216e20();

    self->vtable = &DAT_142edc3e0;
    self->unk58 = 0;
    self->unk60 = 0;
    self->unk68 = 0;

    void* ptr = *(void**)((char*)self->unk28 + 0x80);
    Nested_142247810* nested = (Nested_142247810*)FUN_1420a6360(ptr);
    self->unk70 = nested;

    if (nested != 0) {
        uint32_t flags = nested->flags;
        ++flags;
        flags &= 0x8fbfffff;
        nested->flags = flags;
    }

    return self;
}
}   // namespace f4m_142247810

// @f4 0x142247870
namespace f4m_142247870 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddb60[];
void FUN_142216d90(void*);

void* FUN_142247870(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142eddb60;
    apArg1->m78 = 0x14;
    return apArg1;
}
}   // namespace f4m_142247870

// @f4 0x1422478a0
namespace f4m_1422478a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddae0[];
void FUN_142216df0(void*);

void* FUN_1422478a0(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142eddae0;
    apArg1->m78 = 0x14;
    return apArg1;
}
}   // namespace f4m_1422478a0

// @f4 0x1422478d0
namespace f4m_1422478d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edda30[];
void FUN_142246ed0(void*);

void* FUN_1422478d0(Object* apArg1)
{
    FUN_142246ed0(apArg1);
    apArg1->m0 = DAT_142edda30;
    return apArg1;
}
}   // namespace f4m_1422478d0

// @f4 0x142247900
namespace f4m_142247900 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddea0[];
void FUN_142216d90(void*);

void* FUN_142247900(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142eddea0;
    apArg1->m78 = 0x1a;
    return apArg1;
}
}   // namespace f4m_142247900

// @f4 0x142247930
namespace f4m_142247930 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edde20[];
void FUN_142216df0(void*);

void* FUN_142247930(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edde20;
    apArg1->m78 = 0x1a;
    return apArg1;
}
}   // namespace f4m_142247930

// @f4 0x142247960
namespace f4m_142247960 {
struct Object;

struct Object
{
    void* m0; // +0x0
    bool pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
};

extern unsigned char DAT_142eddd60[];
void FUN_142246ed0(void*);

void* FUN_142247960(Object* apArg1)
{
    FUN_142246ed0(apArg1);
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    (&apArg1->m0)[0] = DAT_142eddd60;
    (&apArg1->m80)[0] = 0;
    (&apArg1->m88)[0] = 0;
    return apArg1;
}
}   // namespace f4m_142247960

// @f4 0x1422479a0
namespace f4m_1422479a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ede0a0[];
void FUN_142166e80(void*);

void* FUN_1422479a0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ede0a0;
    return apArg1;
}
}   // namespace f4m_1422479a0

// @f4 0x1422479d0
namespace f4m_1422479d0 {
extern uint8_t DAT_142ca0dd4[];
extern uint8_t DAT_142edb8f8[];
extern uint8_t DAT_142ede100[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422479d0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ede100);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142edb8f8);
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142ca0dd4);
  argument1[0xc] = (uint64_t)"never";
  return argument1;
}
}   // namespace f4m_1422479d0

// @f4 0x142247a20
namespace f4m_142247a20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edf260[];
void FUN_142166e80(void*);

void* FUN_142247a20(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edf260;
    return apArg1;
}
}   // namespace f4m_142247a20

// @f4 0x142247a50
namespace f4m_142247a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
};

extern unsigned char DAT_142edf2c0[];
void FUN_14205f840(void*);

void* FUN_142247a50(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142edf2c0;
    apArg1->m50 = 1;
    apArg1->m54 = 2;
    apArg1->m58 = 3;
    apArg1->m5c = 4;
    apArg1->m60 = 5;
    apArg1->m64 = 6;
    apArg1->m68 = 7;
    apArg1->m6c = 8;
    apArg1->m70 = 9;
    return apArg1;
}
}   // namespace f4m_142247a50

// @f4 0x142247ab0
namespace f4m_142247ab0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ede020[];
void FUN_142166e80(void*);

void* FUN_142247ab0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ede020;
    return apArg1;
}
}   // namespace f4m_142247ab0

// @f4 0x142247ae0
namespace f4m_142247ae0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eddfa0[];
void FUN_142166ee0(void*);

void* FUN_142247ae0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142eddfa0;
    return apArg1;
}
}   // namespace f4m_142247ae0

// @f4 0x142247b10
namespace f4m_142247b10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142eddf00[];
void FUN_142166f40(void*);

void* FUN_142247b10(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142eddf00;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_142247b10

// @f4 0x142247b40
namespace f4m_142247b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edf3f0[];
void FUN_142166e80(void*);

void* FUN_142247b40(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edf3f0;
    return apArg1;
}
}   // namespace f4m_142247b40

// @f4 0x142247b70
namespace f4m_142247b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edf390[];
void FUN_142166e80(void*);

void* FUN_142247b70(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edf390;
    return apArg1;
}
}   // namespace f4m_142247b70

// @f4 0x142247ba0
namespace f4m_142247ba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ede320[];
void FUN_142216d90(void*);

void* FUN_142247ba0(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ede320;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace f4m_142247ba0

// @f4 0x142247bd0
namespace f4m_142247bd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ede2a0[];
void FUN_142216df0(void*);

void* FUN_142247bd0(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142ede2a0;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace f4m_142247bd0

// @f4 0x142247c00
namespace f4m_142247c00 {
extern uint8_t DAT_142ede1f0[];
extern void FUN_142246ed0(void);

uint64_t * FUN_142247c00(uint64_t *argument1)
{
  FUN_142246ed0();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ede1f0);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace f4m_142247c00

// @f4 0x142247c30
namespace f4m_142247c30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ede4b0[];
void FUN_142216d90(void*);

void* FUN_142247c30(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ede4b0;
    apArg1->m78 = 0x17;
    return apArg1;
}
}   // namespace f4m_142247c30

// @f4 0x142247c60
namespace f4m_142247c60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ede430[];
void FUN_142216df0(void*);

void* FUN_142247c60(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142ede430;
    apArg1->m78 = 0x17;
    return apArg1;
}
}   // namespace f4m_142247c60

// @f4 0x142247c90
namespace f4m_142247c90 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    char pad8[0x68];
    void* m70; // +0x70
    void* __restrict m78; // +0x78
    void* __restrict m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
};

extern bool DAT_142ede380[];
void FUN_142246ed0(void*);

void* FUN_142247c90(Object* apArg1)
{
    FUN_142246ed0(apArg1);
    apArg1->m70 = 0;
    (&apArg1->m0)[0] = DAT_142ede380;
    apArg1->m78 = 0;
    (&apArg1->m80)[0] = 0;
    apArg1->m88 = 0;
    (&apArg1->m90)[0] = 0;
    return apArg1;
}
}   // namespace f4m_142247c90

// @f4 0x142247cd0
namespace f4m_142247cd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ede5b0[];
void FUN_142166e80(void*);

void* FUN_142247cd0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ede5b0;
    return apArg1;
}
}   // namespace f4m_142247cd0

// @f4 0x142247d00
namespace f4m_142247d00 {
extern uint8_t DAT_142dd2024[];
extern uint8_t DAT_142ede610[];
extern void FUN_14205f840(void);

uint64_t * FUN_142247d00(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ede610);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142dd2024);
  argument1[0xb] = (uint64_t)"reflect";
  argument1[0xc] = (uint64_t)"repeat";
  return argument1;
}
}   // namespace f4m_142247d00

// @f4 0x142247d50
namespace f4m_142247d50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddd00[];
void FUN_142216d90(void*);

void* FUN_142247d50(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142eddd00;
    apArg1->m78 = 0x19;
    return apArg1;
}
}   // namespace f4m_142247d50

// @f4 0x142247d80
namespace f4m_142247d80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142eddc80[];
void FUN_142216df0(void*);

void* FUN_142247d80(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142eddc80;
    apArg1->m78 = 0x19;
    return apArg1;
}
}   // namespace f4m_142247d80

// @f4 0x142247db0
namespace f4m_142247db0 {
struct ConstructedObject;
void FUN_142246ed0(ConstructedObject*);

extern const char DAT_142eddbc0;

struct Object_142247db0;

struct VtableSlot_142247db0 {
    const void* value;
};

struct Object_142247db0 {
    const void* vtable;
    uint8_t unk08[0x70 - 0x08];
    uint64_t unk70;
    uint64_t unk78;
};

Object_142247db0* FUN_142247db0(Object_142247db0* object)
{
    FUN_142246ed0((ConstructedObject*)object);
    uint64_t zero = 0;
    const void** vtableSlot = &object->vtable;
    object->unk70 = zero;
    *vtableSlot = &DAT_142eddbc0;
    object->unk78 = zero;
    return object;
}
}   // namespace f4m_142247db0

// @f4 0x142247de0
namespace f4m_142247de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edc2b0[];
void FUN_142216d90(void*);

void* FUN_142247de0(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142edc2b0;
    apArg1->m78 = 0x1b;
    return apArg1;
}
}   // namespace f4m_142247de0

// @f4 0x142247e10
namespace f4m_142247e10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc310[];
void FUN_14205f840(void*);

void* FUN_142247e10(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142edc310;
    return apArg1;
}
}   // namespace f4m_142247e10

// @f4 0x142247e40
namespace f4m_142247e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edc230[];
void FUN_142216df0(void*);

void* FUN_142247e40(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edc230;
    apArg1->m78 = 0x1b;
    return apArg1;
}
}   // namespace f4m_142247e40

// @f4 0x142247e70
namespace f4m_142247e70 {
// src: PC_PDB_2019 0x142247e70
// Constructs the AS3 Stage object over the given instance traits.

extern void* DAT_142edc180;
void FUN_142246ed0(void* self, void* traits);

struct Stage
{
    void* vtable;
    char between[0x68];
    unsigned __int64 field70;
};

Stage* FUN_142247e70(Stage* self, void* traits)
{
    FUN_142246ed0(self, traits);
    void* vtable = &DAT_142edc180;
    unsigned __int64* field = &self->field70;
    *field = 0;
    self->vtable = vtable;
    return self;
}
}   // namespace f4m_142247e70

// @f4 0x142247ea0
namespace f4m_142247ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eded60[];
void FUN_142166e80(void*);

void* FUN_142247ea0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142eded60;
    return apArg1;
}
}   // namespace f4m_142247ea0

// @f4 0x142247ed0
namespace f4m_142247ed0 {
extern uint8_t DAT_142c5f424[];
extern uint8_t DAT_142c5f428[];
extern uint8_t DAT_142c5f438[];
extern uint8_t DAT_142c5f44c[];
extern uint8_t DAT_142ede818[];
extern uint8_t DAT_142ededc0[];
extern uint8_t DAT_142edee88[];
extern uint8_t DAT_142edee8c[];
extern uint8_t DAT_142edee90[];
extern void FUN_14205f840(void);

uint64_t * FUN_142247ed0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ededc0);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c5f438);
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142edee88);
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142edee8c);
  argument1[0xd] = reinterpret_cast<uint64_t>(DAT_142c5f424);
  argument1[0xe] = reinterpret_cast<uint64_t>(DAT_142c5f428);
  argument1[0xf] = reinterpret_cast<uint64_t>(DAT_142c5f44c);
  argument1[0x10] = reinterpret_cast<uint64_t>(DAT_142edee90);
  argument1[0x11] = reinterpret_cast<uint64_t>(DAT_142ede818);
  return argument1;
}
}   // namespace f4m_142247ed0

// @f4 0x142247f50
namespace f4m_142247f50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edeea0[];
void FUN_142166e80(void*);

void* FUN_142247f50(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edeea0;
    return apArg1;
}
}   // namespace f4m_142247f50

// @f4 0x142247f80
namespace f4m_142247f80 {
extern uint8_t DAT_142edef00[];
extern void FUN_14205f840(void);

uint64_t * FUN_142247f80(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edef00);
  argument1[10] = (uint64_t)"fullScreen";
  argument1[0xb] = (uint64_t)"fullScreenInteractive";
  argument1[0xc] = (uint64_t)"normal";
  return argument1;
}
}   // namespace f4m_142247f80

// @f4 0x142247fd0
namespace f4m_142247fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edefe0[];
void FUN_142166e80(void*);

void* FUN_142247fd0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edefe0;
    return apArg1;
}
}   // namespace f4m_142247fd0
