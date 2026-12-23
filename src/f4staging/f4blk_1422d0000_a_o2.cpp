// src/f4staging/f4blk_1422d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422da0d0
namespace f4m_1422da0d0 {
struct SubObject_1422da0d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Source_1422da0d0 {
    uint8_t unk000[0x150];
    SubObject_1422da0d0* sub;   
    uint8_t unk158[0x48];
    void* field1a0;             
    void* field1a8;             
    void* field1b0;             
    void* field1b8;             
};

struct Dest_1422da0d0 {
    void* field00;              
    void* field08;              
    void* field10;              
    void* field18;              
};

void FUN_1422da0d0(Source_1422da0d0* source, Dest_1422da0d0* dest)
{
    source->sub->unk10();

    if (source->field1a0 != 0)
        dest->field00 = source->field1a0;
    if (source->field1a8 != 0)
        dest->field08 = source->field1a8;
    if (source->field1b0 != 0)
        dest->field10 = source->field1b0;
    if (source->field1b8 != 0)
        dest->field18 = source->field1b8;
}
}   // namespace f4m_1422da0d0

// @f4 0x1422da140
namespace f4m_1422da140 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};


void* FUN_1422da140(Object* apArg1)
{
    return apArg1->mb8;
}
}   // namespace f4m_1422da140

// @f4 0x1422da150
namespace f4m_1422da150 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da150()
{
    return false;
}
}   // namespace f4m_1422da150

// @f4 0x1422da160
namespace f4m_1422da160 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da160()
{
    return false;
}
}   // namespace f4m_1422da160

// @f4 0x1422da170
namespace f4m_1422da170 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da170()
{
    return false;
}
}   // namespace f4m_1422da170

// @f4 0x1422da180
namespace f4m_1422da180 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da180()
{
    return false;
}
}   // namespace f4m_1422da180

// @f4 0x1422da190
namespace f4m_1422da190 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da190()
{
    return false;
}
}   // namespace f4m_1422da190

// @f4 0x1422da1a0
namespace f4m_1422da1a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da1a0()
{
    return false;
}
}   // namespace f4m_1422da1a0

// @f4 0x1422da1b0
namespace f4m_1422da1b0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da1b0()
{
    return false;
}
}   // namespace f4m_1422da1b0

// @f4 0x1422da1c0
namespace f4m_1422da1c0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da1c0()
{
    return false;
}
}   // namespace f4m_1422da1c0

// @f4 0x1422da1d0
namespace f4m_1422da1d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da1d0()
{
    return false;
}
}   // namespace f4m_1422da1d0

// @f4 0x1422da1e0
namespace f4m_1422da1e0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422da1e0()
{
    return false;
}
}   // namespace f4m_1422da1e0

// @f4 0x1422da1f0
namespace f4m_1422da1f0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1422da1f0()
{
    return true;
}
}   // namespace f4m_1422da1f0

// @f4 0x1422da200
namespace f4m_1422da200 {
// src: PC_PDB_2019 0x1422da200
// A compare command needs its source image read for the blend stage when the
// image it samples is one of the two images taking part in the comparison.


namespace Scaleform { namespace Render {

class Image
{
public:
    virtual ~Image();
};

class DrawableImage : public Image
{
public:
    virtual ~DrawableImage();
};

// Smart pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* pObject;                          // 0x00
    operator T*() const { return pObject; }
};

class DICommand_SourceRectImpl
{
public:
    DrawableImage* pSource;              // 0x08
    DrawableImage* pImage;               // 0x10
    int            iRectLeft;            // 0x18
    int            iRectTop;             // 0x1c
    int            iRectRight;           // 0x20
    int            iRectBottom;          // 0x24
    int            iUnknown28;           // 0x28
    int            iUnknown2c;           // 0x2c
};

class DICommand_Compare : public DICommand_SourceRectImpl
{
public:
    virtual bool GetRequireSourceRead() const;

    Ptr<DrawableImage> pImageCompare1;   // 0x30
};

bool DICommand_Compare::GetRequireSourceRead() const
{
    return pImage == pSource || pImageCompare1 == pSource;
}

}} // namespace Scaleform::Render
}   // namespace f4m_1422da200

// @f4 0x1422da220
namespace f4m_1422da220 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1422da220()
{
    return true;
}
}   // namespace f4m_1422da220

// @f4 0x1422da230
namespace f4m_1422da230 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1422da230()
{
    return true;
}
}   // namespace f4m_1422da230

// @f4 0x1422da240
namespace f4m_1422da240 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1422da240()
{
    return true;
}
}   // namespace f4m_1422da240

// @f4 0x1422da250
namespace f4m_1422da250 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};


bool FUN_1422da250(Object* apArg1)
{
    return (apArg1->m8 == apArg1->m10);
}
}   // namespace f4m_1422da250

// @f4 0x1422da260
namespace f4m_1422da260 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1422da260()
{
    return true;
}
}   // namespace f4m_1422da260

// @f4 0x1422da270
namespace f4m_1422da270 {
struct Obj_1422da270
{
    char pad[64];
    unsigned char f;
};

unsigned char FUN_1422da270(Obj_1422da270* p)
{
    return p->f;
}
}   // namespace f4m_1422da270

// @f4 0x1422da280
namespace f4m_1422da280 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1422da280();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1422da280()
{
    return form;
}
}   // namespace f4m_1422da280

// @f4 0x1422da290
namespace f4m_1422da290 {
namespace Scaleform { namespace Render {
class DICommand_Draw; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da290
template<> unsigned int DICommandImpl<DICommand_Draw,DICommand>::GetSize() const { return 24; }
} }
}   // namespace f4m_1422da290

// @f4 0x1422da2a0
namespace f4m_1422da2a0 {
namespace Scaleform { namespace Render {

struct DICommand_CreateTexture {};

struct DICommand
{
    virtual ~DICommand() {}
    virtual unsigned int GetSize() const = 0;
};

template <typename T, typename Base>
class DICommandImpl : public Base
{
public:
    // src: PC_PDB_2019 0x1422da2a0
    virtual unsigned int GetSize() const;
};

template <typename T, typename Base>
unsigned int DICommandImpl<T, Base>::GetSize() const
{
    return 16u;
}

template class DICommandImpl<DICommand_CreateTexture, DICommand>;

} }
}   // namespace f4m_1422da2a0

// @f4 0x1422da2b0
namespace f4m_1422da2b0 {
namespace Scaleform {
namespace Render {

struct DICommand
{
    virtual unsigned int GetSize() const = 0;
};

struct DICommand_FloodFill : DICommand
{
};

template <typename T, typename Base>
struct DICommandImpl : Base
{
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da2b0
unsigned int DICommandImpl<DICommand_FloodFill, DICommand>::GetSize() const
{
    return 0x30;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da2b0

// @f4 0x1422da2c0
namespace f4m_1422da2c0 {
namespace Scaleform { namespace Render {
class DICommand_FillRect; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da2c0
template<> unsigned int DICommandImpl<DICommand_FillRect,DICommand>::GetSize() const { return 40; }
} }
}   // namespace f4m_1422da2c0

// @f4 0x1422da2d0
namespace f4m_1422da2d0 {
// Size in bytes of a DICommand_GetPixel32 command record.
unsigned int FUN_1422da2d0()
{
    return 0x20u;
}
}   // namespace f4m_1422da2d0

// @f4 0x1422da2e0
namespace f4m_1422da2e0 {
namespace Scaleform { namespace Render {
class DICommand_GetColorBoundsRect; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da2e0
template<> unsigned int DICommandImpl<DICommand_GetColorBoundsRect,DICommand>::GetSize() const { return 40; }
} }
}   // namespace f4m_1422da2e0

// @f4 0x1422da2f0
namespace f4m_1422da2f0 {
// FUN_1422da2f0: returns the fixed size of the command record.
// src: PC_PDB_2019 0x1422da2f0
unsigned int FUN_1422da2f0()
{
    return 0x20;
}
}   // namespace f4m_1422da2f0

// @f4 0x1422da300
namespace f4m_1422da300 {
unsigned int FUN_1422da300()
{
    return 0x30u;
}
}   // namespace f4m_1422da300

// @f4 0x1422da310
namespace f4m_1422da310 {
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise,
// Scaleform::Render::DICommand>::GetSize() const
// Returns the fixed command size (0x28 bytes).
// src: PC_PDB_2019 0x1422da310
unsigned int FUN_1422da310()
{
    return 40u;
}
}   // namespace f4m_1422da310

// @f4 0x1422da320
namespace f4m_1422da320 {
unsigned int FUN_1422da320()
{
    return 0x48u;
}
}   // namespace f4m_1422da320

// @f4 0x1422da330
namespace f4m_1422da330 {
// 6 bytes: mov eax, 0x28; ret. Returns the fixed command size.
unsigned int FUN_1422da330()
{
    return 40u;
}
}   // namespace f4m_1422da330

// @f4 0x1422da340
namespace f4m_1422da340 {
namespace Scaleform { namespace Render {
class DICommand_PerlinNoise; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da340
template<> unsigned int DICommandImpl<DICommand_PerlinNoise,DICommand>::GetSize() const { return 176; }
} }
}   // namespace f4m_1422da340

// @f4 0x1422da350
namespace f4m_1422da350 {
namespace Scaleform {
namespace Render {

struct DICommand {
    virtual ~DICommand();
};

struct DICommand_SetPixels : DICommand {
};

template <typename T, typename B>
class DICommandImpl : public B {
public:
    virtual unsigned int GetSize() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422da350
unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels,
                                              Scaleform::Render::DICommand>::GetSize() const
{
    return 0x48u;
}
}   // namespace f4m_1422da350

// @f4 0x1422da360
namespace f4m_1422da360 {
// src: PC_PDB_2019 0x1422da360
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>::GetSize() const
unsigned int FUN_1422da360()
{
    return 32u;
}
}   // namespace f4m_1422da360

// @f4 0x1422da370
namespace f4m_1422da370 {
namespace Scaleform { namespace Render {
class DICommand_ColorTransform;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da370
template<> unsigned int DICommand_SourceRectImpl<DICommand_ColorTransform>::GetSize() const { return 48; }
} }
}   // namespace f4m_1422da370

// @f4 0x1422da380
namespace f4m_1422da380 {
// Returns the size reported by the source-rectangle command.
unsigned int FUN_1422da380()
{
    return 0x38;
}
}   // namespace f4m_1422da380

// @f4 0x1422da390
namespace f4m_1422da390 {
namespace Scaleform {
namespace Render {

struct DICommand_CopyChannel {};

template <class Channel>
struct DICommand_SourceRectImpl {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da390
unsigned int DICommand_SourceRectImpl<DICommand_CopyChannel>::GetSize() const {
    return 0x50;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da390

// @f4 0x1422da3a0
namespace f4m_1422da3a0 {
// FUN_1422da3a0: returns the size of a DICommand_SourceRectImpl draw command.
// src: PC_PDB_2019 0x1422da3a0
unsigned int FUN_1422da3a0()
{
    return 0x38;
}
}   // namespace f4m_1422da3a0

// @f4 0x1422da3b0
namespace f4m_1422da3b0 {
namespace Scaleform { namespace Render {
class DICommand_Merge;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da3b0
template<> unsigned int DICommand_SourceRectImpl<DICommand_Merge>::GetSize() const { return 56; }
} }
}   // namespace f4m_1422da3b0

// @f4 0x1422da3c0
namespace f4m_1422da3c0 {
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::GetSize
// Returns the fixed byte size of this draw-image command (0x48).
// src: PC_PDB_2019 0x1422da3c0
unsigned int FUN_1422da3c0()
{
    return 0x48u;
}
}   // namespace f4m_1422da3c0

// @f4 0x1422da3d0
namespace f4m_1422da3d0 {
namespace Scaleform {
namespace Render {

struct DICommand_Scroll {
    uint8_t data[0x40];
};

template <typename T>
struct DICommand_SourceRectImpl {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da3d0
template <typename T>
unsigned int DICommand_SourceRectImpl<T>::GetSize() const {
    return sizeof(T);
}

template unsigned int DICommand_SourceRectImpl<DICommand_Scroll>::GetSize() const;

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1422da3d0

// @f4 0x1422da3e0
namespace f4m_1422da3e0 {
// src: PC_PDB_2019 0x1422da3e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::GetSize() const
// Virtual accessor returning the (constant) command size.
unsigned int FUN_1422da3e0()
{
    return 0x40;
}
}   // namespace f4m_1422da3e0

// @f4 0x1422da3f0
namespace f4m_1422da3f0 {
namespace Scaleform { namespace Render {
class DICommand_Threshold;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da3f0
template<> unsigned int DICommand_SourceRectImpl<DICommand_Threshold>::GetSize() const { return 56; }
} }
}   // namespace f4m_1422da3f0

// @f4 0x1422da400
namespace f4m_1422da400 {
namespace Scaleform {
namespace Render {

struct DICommand_Threshold {};

struct DICommand_SourceRect {
    unsigned char data[48];
};

template <class T>
struct DICommand_SourceRectImpl : DICommand_SourceRect {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da400
unsigned int DICommand_SourceRectImpl<DICommand_Threshold>::GetSize() const {
    return 72u;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da400

// @f4 0x1422da410
namespace f4m_1422da410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x3c];
    int m3c; // +0x3c
    int m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* FUN_1422da410(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m3c;
    apArg2->m4 = apArg1->m40;
    return apArg2;
}
}   // namespace f4m_1422da410

// @f4 0x1422da420
namespace f4m_1422da420 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422da420();
};

int BGSActionData::FUN_1422da420() {
    return 0;
}
}   // namespace f4m_1422da420

// @f4 0x1422da430
namespace f4m_1422da430 {
// src: PC_PDB_2019 0x1422da430
// Reports the source images of a drawable-image compare command: the image
// being compared and the image it is compared against, in that order.


namespace Scaleform { namespace Render {

class Image
{
public:
    virtual ~Image();
};

class DrawableImage : public Image
{
public:
    virtual ~DrawableImage();
};

// Smart pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* pObject;                          // 0x00
    operator T*() const { return pObject; }
};

// The source images of one command, filled in by GetSourceImages.
struct DISourceImages
{
    Image* pImages[2];                   // 0x00
};

class DICommand_SourceRectImpl
{
public:
    int    iCommand;                     // 0x08
    int    iFlags;                       // 0x0c
    Ptr<Image> pImage;                   // 0x10
    int    iRectLeft;                    // 0x18
    int    iRectTop;                     // 0x1c
    int    iRectRight;                   // 0x20
    int    iRectBottom;                  // 0x24
    int    iUnknown28;                   // 0x28
    int    iUnknown2c;                   // 0x2c
};

class DICommand_Compare : public DICommand_SourceRectImpl
{
public:
    virtual unsigned int GetSourceImages(DISourceImages* ps) const;

    Ptr<DrawableImage> pImageCompare1;   // 0x30
};

unsigned int DICommand_Compare::GetSourceImages(DISourceImages* ps) const
{
    ps->pImages[0] = pImage;
    ps->pImages[1] = pImageCompare1;
    return 2;
}

}} // namespace Scaleform::Render
}   // namespace f4m_1422da430

// @f4 0x1422da450
namespace f4m_1422da450 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


int FUN_1422da450(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    if (apArg1->m30 != 0)
    {
        apArg2->m8 = apArg1->m30;
        return 2;
    }
    return 1;
}
}   // namespace f4m_1422da450

// @f4 0x1422da470
namespace f4m_1422da470 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct Image;

struct DISourceImages
{
    Image* unknown000;
};

struct DICommand_HitTest
{
    uint8_t unknown000[0x10];
    Image* SecondImage;

    unsigned int FUN_1422da470(DISourceImages* ps) const;
};

unsigned int DICommand_HitTest::FUN_1422da470(DISourceImages* ps) const
{
    if (SecondImage != nullptr)
    {
        ps->unknown000 = SecondImage;
        return 1;
    }
    return 0;
}

}
}
}   // namespace f4m_1422da470

// @f4 0x1422da490
namespace f4m_1422da490 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


int FUN_1422da490(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    return 1;
}
}   // namespace f4m_1422da490

// @f4 0x1422da4a0
namespace f4m_1422da4a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


int FUN_1422da4a0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m10;
    return 1;
}
}   // namespace f4m_1422da4a0

// @f4 0x1422da4b0
namespace f4m_1422da4b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class Texture;
class TextureManager;

class Image
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual int unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual Texture* unknown0a8(TextureManager* manager);
};

class DrawableImage
{
public:
    uint8_t unknown000[0x10];
    Texture* texture;
    uint8_t unknown018[0x90];
    Image* image;
};

}
}

Scaleform::Render::Texture* FUN_1422da4b0(Scaleform::Render::DrawableImage* object, Scaleform::Render::TextureManager* manager)
{
    if (object->image != NULL && object->image->unknown018() != 0 && object->image->unknown018() != 7)
        return object->image->unknown0a8(manager);
    return object->texture;
}
}   // namespace f4m_1422da4b0

// @f4 0x1422da520
namespace f4m_1422da520 {
// Fixed result: always reports four.
int FUN_1422da520()
{
    return 4;
}
}   // namespace f4m_1422da520

// @f4 0x1422da530
namespace f4m_1422da530 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_1422da530()
{
    return 3;
}
}   // namespace f4m_1422da530

// @f4 0x1422da540
namespace f4m_1422da540 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_1422da540()
{
    return 8;
}
}   // namespace f4m_1422da540

// @f4 0x1422da550
namespace f4m_1422da550 {
// Returns the command type of a compare command.
int FUN_1422da550()
{
    return 9;
}
}   // namespace f4m_1422da550

// @f4 0x1422da560
namespace f4m_1422da560 {
// src: PC_PDB_2019 0x1422da560
// Scaleform::Render::DICommand_CreateTexture::GetType() const
// Returns the DICommandType constant for a texture-creation command.
unsigned int FUN_1422da560()
{
    return 6u;
}
}   // namespace f4m_1422da560

// @f4 0x1422da570
namespace f4m_1422da570 {
namespace Scaleform { namespace Render {
enum DICommandType { CopyPixels = 7 };
class DICommand_CopyPixels { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da570
DICommandType DICommand_CopyPixels::GetType() const { return CopyPixels; }
} }
}   // namespace f4m_1422da570

// @f4 0x1422da580
namespace f4m_1422da580 {
// FUN_1422da580: 6 bytes, original name
// Scaleform::Render::DICommand_FillRect::GetType (PC_PDB_2019 0x1422da580).
// Returns the DICommandType enum value for a filled-rectangle command.
int FUN_1422da580()
{
    return 2;
}
}   // namespace f4m_1422da580

// @f4 0x1422da590
namespace f4m_1422da590 {
// The command type ids used by the display-list command enum.
enum DICommandType {
    DICT_Draw = 5
};

// FUN_1422da590: return the command-type id for a draw command.
int FUN_1422da590()
{
    return DICT_Draw;
}
}   // namespace f4m_1422da590

// @f4 0x1422da5a0
namespace f4m_1422da5a0 {
// src: PC_PDB_2019 0x1422da5a0

namespace Scaleform {
namespace Render {

enum DICommandType {
    DICT_GetColorBoundsRect = 10
};

struct DICommand {
    virtual ~DICommand() {}
    virtual DICommandType GetType() const = 0;
};

struct DICommand_GetColorBoundsRect : DICommand {
    unsigned long Mask;
    unsigned long SearchColor;
    bool FindColor;
    void* Result;

    virtual DICommandType GetType() const;
};

DICommandType DICommand_GetColorBoundsRect::GetType() const
{
    return DICT_GetColorBoundsRect;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da5a0

// @f4 0x1422da5b0
namespace f4m_1422da5b0 {
// FUN_1422da5b0: virtual getter returning the FloodFill command type constant.
// src: PC_PDB_2019 0x1422da5b0
int FUN_1422da5b0()
{
    return 0xb;
}
}   // namespace f4m_1422da5b0

// @f4 0x1422da5c0
namespace f4m_1422da5c0 {
namespace Scaleform { namespace Render {
enum DICommandType { GetPixels = 12 };
class DICommand_GetPixels { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da5c0
DICommandType DICommand_GetPixels::GetType() const { return GetPixels; }
} }
}   // namespace f4m_1422da5c0

// @f4 0x1422da5d0
namespace f4m_1422da5d0 {
namespace Scaleform { namespace Render {
enum DICommandType { GetPixel32 = 13 };
class DICommand_GetPixel32 { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da5d0
DICommandType DICommand_GetPixel32::GetType() const { return GetPixel32; }
} }
}   // namespace f4m_1422da5d0

// @f4 0x1422da5e0
namespace f4m_1422da5e0 {
// Returns the DICommandType value 14 (DICommand_HitTest's command type).
int FUN_1422da5e0()
{
    return 14;
}
}   // namespace f4m_1422da5e0

// @f4 0x1422da5f0
namespace f4m_1422da5f0 {
// Scaleform::Render::DICommand_Histogram::GetType
// Returns the Histogram command type (DICommandType value 15).
// src: PC_PDB_2019 0x1422da5f0
int FUN_1422da5f0()
{
    return 15;
}
}   // namespace f4m_1422da5f0

// @f4 0x1422da600
namespace f4m_1422da600 {
// Scaleform::Render::DICommand_Noise::GetType returns the DICommandType
// constant for the noise draw command (value 0x10).
int FUN_1422da600()
{
    return 0x10;
}
}   // namespace f4m_1422da600

// @f4 0x1422da610
namespace f4m_1422da610 {
// src: PC_PDB_2019 0x1422da610
// Scaleform::Render::DICommand_Merge::GetType
enum DICommandType {
    DICT_Merge = 0x11
};

DICommandType FUN_1422da610()
{
    return DICT_Merge;
}
}   // namespace f4m_1422da610

// @f4 0x1422da620
namespace f4m_1422da620 {
// src: PC_PDB_2019 0x1422da620
// Scaleform::Render::DICommand_PerlinNoise::GetType
enum DICommandType {
    DICT_PerlinNoise = 0x12
};

DICommandType FUN_1422da620()
{
    return DICT_PerlinNoise;
}
}   // namespace f4m_1422da620

// @f4 0x1422da630
namespace f4m_1422da630 {
namespace Scaleform { namespace Render {
enum DICommandType { PaletteMap = 19 };
class DICommand_PaletteMap { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da630
DICommandType DICommand_PaletteMap::GetType() const { return PaletteMap; }
} }
}   // namespace f4m_1422da630

// @f4 0x1422da640
namespace f4m_1422da640 {
// src: PC_PDB_2019 0x1422da640

namespace Scaleform
{
namespace Render
{

enum class DICommandType
{
    Scroll = 0x14,
};

class DICommand_Scroll
{
public:
    virtual DICommandType GetType() const;
};

} // namespace Render
} // namespace Scaleform

Scaleform::Render::DICommandType Scaleform::Render::DICommand_Scroll::GetType() const
{
    return Scaleform::Render::DICommandType::Scroll;
}
}   // namespace f4m_1422da640

// @f4 0x1422da650
namespace f4m_1422da650 {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICT_PixelDissolve = 0x15
};

struct DICommand_PixelDissolve {
    virtual DICommandType GetType() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422da650
Scaleform::Render::DICommandType Scaleform::Render::DICommand_PixelDissolve::GetType() const
{
    return DICT_PixelDissolve;
}
}   // namespace f4m_1422da650

// @f4 0x1422da660
namespace f4m_1422da660 {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICommandType_SetPixels = 0x18
};

class DICommand_SetPixels {
public:
    virtual DICommandType GetType() const;
};

// src: PC_PDB_2019 0x1422da660
DICommandType DICommand_SetPixels::GetType() const
{
    return DICommandType_SetPixels;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da660

// @f4 0x1422da670
namespace f4m_1422da670 {
namespace Scaleform { namespace Render {
enum DICommandType { SetPixel32 = 22 };
class DICommand_SetPixel32 { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da670
DICommandType DICommand_SetPixel32::GetType() const { return SetPixel32; }
} }
}   // namespace f4m_1422da670

// @f4 0x1422da680
namespace f4m_1422da680 {
namespace Scaleform { namespace Render {
enum DICommandType { Threshold = 23 };
class DICommand_Threshold { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da680
DICommandType DICommand_Threshold::GetType() const { return Threshold; }
} }
}   // namespace f4m_1422da680

// @f4 0x1422da690
namespace f4m_1422da690 {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICommandType_Threshold = 0x19
};

class DICommand_Threshold {
public:
    virtual DICommandType FUN_1422da690() const;
};

// src: PC_PDB_2019 0x1422da690
DICommandType DICommand_Threshold::FUN_1422da690() const
{
    return DICommandType_Threshold;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422da690

// @f4 0x1422da6a0
namespace f4m_1422da6a0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422da6a0();
};

int BGSActionData::FUN_1422da6a0() {
    return 0;
}
}   // namespace f4m_1422da6a0

// @f4 0x1422daf20
namespace f4m_1422daf20 {
struct Context_1422daf20;

struct ContextVtable_1422daf20
{
    void* unk00;                                          
    void* unk08;                                          
    void* unk10;                                          
    uint8_t (*unk18)(Context_1422daf20* context);         
};

struct AllocBlock_1422daf20
{
    uint8_t unk00[0x70];                                  
    uint8_t unk70;                                        
};

struct InnerC_1422daf20
{
    uint8_t unk00[0x93];                                  
    uint8_t flag;                                         
};

struct InnerB_1422daf20
{
    uint8_t unk00[0x148];                                 
    InnerC_1422daf20* innerC;                             
};

struct MainObj_1422daf20
{
    virtual void unk00();                                 
    virtual void unk08();                                 
    virtual void unk10();                                 
    virtual void unk18();                                 
    uint8_t unk20[0x48];                                  
    AllocBlock_1422daf20* allocator;                      
    uint8_t unk58[0x58];                                  
    InnerB_1422daf20* inner;                              
};

struct Context_1422daf20
{
    const ContextVtable_1422daf20* header;                
    MainObj_1422daf20* obj;                               
    uint32_t a2;                                          
    uint32_t a3;                                          
    uint32_t a4;                                          
    uint32_t a5;                                          
    uint8_t a6;                                           
};

extern uint8_t DAT_142ee6ad0;
extern "C" const ContextVtable_1422daf20 DAT_142ee7690;

extern bool FUN_1423f5a40(Context_1422daf20* context, MainObj_1422daf20* obj);
void* FUN_1423f5ec0(void*,uint32_t,void*);
void FUN_1423f4fe0(void*);

void FUN_1422daf20(MainObj_1422daf20* obj, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint8_t a6)
{
    Context_1422daf20 context;
    context.header = reinterpret_cast<const ContextVtable_1422daf20*>(&DAT_142ee6ad0);
    if (obj != 0)
        obj->unk08();
    context.obj = obj;
    context.a5 = a5;
    context.header = &DAT_142ee7690;
    context.a6 = a6;
    context.a2 = a2;
    context.a3 = a3;
    context.a4 = a4;

    InnerB_1422daf20* inner = obj->inner;
    if (inner != 0 && inner->innerC != 0)
        inner->innerC->flag = 1;

    if (!FUN_1423f5a40(&context, obj))
    {
        AllocBlock_1422daf20* alloc = obj->allocator;
        Context_1422daf20* entry = (Context_1422daf20*)FUN_1423f5ec0((void*)alloc, 0x28, (void*)&alloc->unk70);
        if (entry != 0)
        {
            entry->header = reinterpret_cast<const ContextVtable_1422daf20*>(&DAT_142ee6ad0);
            if (context.obj != 0)
                context.obj->unk08();
            entry->obj = context.obj;
            entry->header = &DAT_142ee7690;
            entry->a2 = context.a2;
            entry->a3 = context.a3;
            entry->a4 = context.a4;
            entry->a5 = context.a5;
            entry->a6 = context.a6;
        }
        uint8_t flags = context.header->unk18(&context);
        if ((flags & 0x10) != 0)
            FUN_1423f4fe0((void*)obj->allocator);
    }

    MainObj_1422daf20* toRelease = context.obj;
    context.header = reinterpret_cast<const ContextVtable_1422daf20*>(&DAT_142ee6ad0);
    if (toRelease != 0)
        toRelease->unk10();
}
}   // namespace f4m_1422daf20
