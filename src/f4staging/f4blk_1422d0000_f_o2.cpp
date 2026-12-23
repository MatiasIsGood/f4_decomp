// src/f4staging/f4blk_1422d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422df030
namespace f4m_1422df030 {
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        uintptr_t Size;     // 0x00
        int32_t RefCount;   // 0x08
        char Data[1];       // 0x0c
    };

    static uint64_t BernsteinHashFunctionCIS(const void* data, uint64_t size, uint64_t seed);

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(uintptr_t)3); }
    const char* ToCStr() const { return GetData()->Data; }
    uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }

    uintptr_t pData;
};

namespace GFx {

class Font
{
public:
    virtual void Slot0();
    virtual const char* GetName() const;        // 0x08

    char pad08[0x14];
    uint32_t FontFlags;                         // 0x1c
};

class FontHandle
{
public:
    char pad00[0x18];
    uint32_t Style;                             // 0x18
    char pad1c[4];
    String Name;                                // 0x20
    char pad28[8];
    Font* pFont;                                // 0x30
};

class FontManager
{
public:
    struct NodePtrHashOp
    {
        uint64_t operator()(const FontHandle* pnode) const;
    };
};

// src: PC_PDB_2019 0x1422df030
uint64_t FontManager::NodePtrHashOp::operator()(const FontHandle* pnode) const
{
    const char* name = pnode->Name.GetSize() == 0 ? pnode->pFont->GetName() : pnode->Name.ToCStr();
    uint32_t style = pnode->Style;
    uint32_t fontFlags = pnode->pFont->FontFlags;
    uint32_t combined = (style | fontFlags) & 3;
    uint64_t hash = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
    return hash ^ ((combined | fontFlags) & 3);
}

}}
}   // namespace f4m_1422df030

// @f4 0x1422df0b0
namespace f4m_1422df0b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_140003110(void*);
void FUN_142128e20(void*, int);

void* FUN_1422df0b0(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        FUN_142128e20(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422df0b0

// @f4 0x1422df0f0
namespace f4m_1422df0f0 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1422df0f0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422df0f0

// @f4 0x1422df130
namespace f4m_1422df130 {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1422de870(void*, int);

void* FUN_1422df130(void* apArg1, int apArg2)
{
    FUN_1422de870(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422df130

// @f4 0x1422df170
namespace f4m_1422df170 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ee7c28[];
void FUN_14210ead0(Object*, int);

void* FUN_1422df170(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee7c28;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422df170

// @f4 0x1422df1c0
namespace f4m_1422df1c0 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t DAT_146577eb0;
extern void FUN_142122f90(uint64_t, uint64_t);
extern void FUN_142123710(uint64_t);
extern void FUN_142124340(uint64_t, uint64_t, uint64_t);
extern void FUN_1422df580(uint64_t, uint64_t);
extern uint64_t FUN_1422e16d0(uint64_t);

void FUN_1422df1c0(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint32_t argument7)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    FUN_142122f90((uint64_t)(buffer38), (uint64_t)(DAT_146577eb0));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument5), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    value1 = FUN_1422e16d0((uint64_t)(argument7));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)DAT_142c4bb83;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    FUN_1422df580((uint64_t)(argument1), (uint64_t)(value2));
    FUN_142123710((uint64_t)(buffer38));
  }
  return;
}
}   // namespace f4m_1422df1c0

// @f4 0x1422df2c0
namespace f4m_1422df2c0 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t DAT_146577eb0;
extern void FUN_142122f90(uint64_t, uint64_t);
extern void FUN_142123710(uint64_t);
extern void FUN_142124340(uint64_t, uint64_t, uint64_t);
extern void FUN_1422df580(uint64_t, uint64_t);

void FUN_1422df2c0(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t *value1;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    FUN_142122f90((uint64_t)(buffer38), (uint64_t)(DAT_146577eb0));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = (uint8_t *)DAT_142c4bb83;
    if (buffer38[0] != (uint8_t *)0x0) {
      value1 = buffer38[0];
    }
    FUN_1422df580((uint64_t)(argument1), (uint64_t)(value1));
    FUN_142123710((uint64_t)(buffer38));
  }
  return;
}
}   // namespace f4m_1422df2c0

// @f4 0x1422df370
namespace f4m_1422df370 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t DAT_146577eb0;
extern void FUN_142122f90(uint64_t, uint64_t);
extern void FUN_142123710(uint64_t);
extern void FUN_142124340(uint64_t, uint64_t, uint64_t);
extern void FUN_1422df580(uint64_t, uint64_t);
extern uint64_t FUN_1422e16d0(uint64_t);

void FUN_1422df370(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8, uint32_t argument9)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    FUN_142122f90((uint64_t)(buffer38), (uint64_t)(DAT_146577eb0));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = FUN_1422e16d0((uint64_t)(argument5));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument7), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument8), (uint64_t)(0xffffffffffffffff));
    value1 = FUN_1422e16d0((uint64_t)(argument9));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)DAT_142c4bb83;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    FUN_1422df580((uint64_t)(argument1), (uint64_t)(value2));
    FUN_142123710((uint64_t)(buffer38));
  }
  return;
}
}   // namespace f4m_1422df370

// @f4 0x1422df4a0
namespace f4m_1422df4a0 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t DAT_146577eb0;
extern void FUN_142122f90(uint64_t, uint64_t);
extern void FUN_142123710(uint64_t);
extern void FUN_142124340(uint64_t, uint64_t, uint64_t);
extern void FUN_1422df580(uint64_t, uint64_t);
extern uint64_t FUN_1422e16d0(uint64_t);

void FUN_1422df4a0(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,uint64_t argument6)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    FUN_142122f90((uint64_t)(buffer38), (uint64_t)(DAT_146577eb0));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = FUN_1422e16d0((uint64_t)(argument5));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    FUN_142124340((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)DAT_142c4bb83;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    FUN_1422df580((uint64_t)(argument1), (uint64_t)(value2));
    FUN_142123710((uint64_t)(buffer38));
  }
  return;
}
}   // namespace f4m_1422df4a0

// @f4 0x1422dff50
namespace f4m_1422dff50 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef uint32_t UInt32;

class String {
public:
    static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
};

namespace GFx {

class FontManager {
public:
    // A font's name and style, the key of the font cache.
    struct FontKey {
        // The style bits of the font flags that take part in the key.
        enum { FF_Style_Mask = 3 };

        static UPInt CalcHashCode(const char* pname, UPInt namelen, unsigned int fontFlags);

        const char* pFontName;
        unsigned int FontStyle;
    };
};

// The hash of a font key: the case-insensitive hash of the name mixed with the style bits.  src: PC_PDB_2019 0x1422dff50
UPInt FontManager::FontKey::CalcHashCode(const char* pname, UPInt namelen, unsigned int fontFlags)
{
    UPInt hash = String::BernsteinHashFunctionCIS(pname, namelen);
    return hash ^ (fontFlags & FF_Style_Mask);
}

}
}
}   // namespace f4m_1422dff50

// @f4 0x1422dff80
namespace f4m_1422dff80 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1422e1bc0(Container* object, void* context, uint64_t size);

void FUN_1422dff80(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1422e1bc0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1422e1bc0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1422dff80

// @f4 0x1422dffd0
namespace f4m_1422dffd0 {
void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);

namespace Scaleform
{
namespace GFx
{

class FontLib;
class FontMap;
class FontProvider;
class Translator;

template <class T>
class Ptr_2dffd0
{
public:
    T* pObject;

    Ptr_2dffd0& operator=(T* p)
    {
        if (p != nullptr)
            FUN_14210ebf0(p);
        if (pObject != nullptr)
            FUN_14210ec90(pObject);
        pObject = p;
        return *this;
    }

    bool operator!=(T* p) const
    {
        return pObject != p;
    }
};

class FontManagerStates
{
public:
    uint8_t pad00[0x18];
    Ptr_2dffd0<FontLib> pFontLib;
    Ptr_2dffd0<FontMap> pFontMap;
    Ptr_2dffd0<FontProvider> pFontProvider;
    Ptr_2dffd0<Translator> pTranslator;
    void* pDelegate;

    unsigned char CheckStateChange(FontLib* pfontLib, FontMap* pfontMap, FontProvider* pfontProvider, Translator* ptranslator);
};

// src: PC_PDB_2019 0x1422dffd0
unsigned char FontManagerStates::CheckStateChange(FontLib* pfontLib, FontMap* pfontMap, FontProvider* pfontProvider, Translator* ptranslator)
{
    unsigned char changed = 0;

    if (pFontLib != pfontLib)
    {
        changed = 1;
        pFontLib = pfontLib;
    }
    if (pFontMap != pfontMap)
    {
        changed |= 2;
        pFontMap = pfontMap;
    }
    if (pFontProvider != pfontProvider)
    {
        changed |= 4;
        pFontProvider = pfontProvider;
    }
    if (pTranslator != ptranslator)
    {
        changed |= 8;
        pTranslator = ptranslator;
    }
    return changed;
}

}
}
}   // namespace f4m_1422dffd0
