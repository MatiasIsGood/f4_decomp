// src/f4staging/f4blk_142200000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142205070
namespace f4m_142205070 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned short m28; // +0x28
    unsigned char m2a; // +0x2a
};


Object* FUN_142205070(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m2a = 0;
    return apArg1;
}
}   // namespace f4m_142205070

// @f4 0x142205090
namespace f4m_142205090 {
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

void FUN_142205090(Object* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_142205090

// @f4 0x1422050b0
namespace f4m_1422050b0 {
void FUN_142205110();

void FUN_1422050b0(void)
{
    FUN_142205110();
    return;
}
}   // namespace f4m_1422050b0

// @f4 0x1422050c0
namespace f4m_1422050c0 {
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

void FUN_1422050c0(Object* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1422050c0

// @f4 0x1422050e0
namespace f4m_1422050e0 {
void FUN_142205110();

void FUN_1422050e0(void)
{
    FUN_142205110();
    return;
}
}   // namespace f4m_1422050e0

// @f4 0x1422050f0
namespace f4m_1422050f0 {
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

void FUN_1422050f0(Object* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_1422050f0

// @f4 0x142205110
namespace f4m_142205110 {
// src: PC_PDB_2019 0x142205110
class MemoryHeap {
public:
  virtual void VS0(); virtual void VS1(); virtual void VS2(); virtual void VS3(); virtual void VS4(); virtual void VS5();
  virtual void VS6(); virtual void VS7(); virtual void VS8(); virtual void VS9(); virtual void VS10(); virtual void VS11();
  virtual void Free(void* p);
};
extern MemoryHeap* DAT_146577eb0;
namespace Scaleform { struct RefCountNTSImpl { void Release() const; }; }
using Scaleform::RefCountNTSImpl;
struct DisplayEntry { RefCountNTSImpl* ptr; void* b; };
struct ArrayBase { DisplayEntry* Data; unsigned __int64 Size; };
void FUN_142205110(ArrayBase* self)
{
  unsigned __int64 n = self->Size;
  DisplayEntry* e = self->Data + (n - 1);
  while (n != 0) {
    RefCountNTSImpl* p = e->ptr;
    if (p) p->Release();
    e--;
    n--;
  }
  DAT_146577eb0->Free(self->Data);
}
}   // namespace f4m_142205110

// @f4 0x1422051c0
namespace f4m_1422051c0 {
struct CountedPtr_142207b40;
void FUN_14210ecb0(CountedPtr_142207b40*);

struct Counted_1422051c0
{
    uint64_t unk00;
    int refCount;   
};

struct Holder_1422051c0
{
    Counted_1422051c0* ptr;   
    uint32_t unk08;           
    uint32_t unk0c;           
};

void FUN_1422051c0(Holder_1422051c0* self, const Holder_1422051c0* rhs)
{
    Counted_1422051c0* incoming = rhs->ptr;
    Counted_1422051c0* previous = self->ptr;

    if (previous != nullptr)
        FUN_14210ecb0((CountedPtr_142207b40*)previous);

    self->ptr = incoming;
    if (incoming != nullptr)
        ++incoming->refCount;

    self->unk08 = rhs->unk08;
    self->unk0c = rhs->unk0c;
}
}   // namespace f4m_1422051c0

// @f4 0x142205260
namespace f4m_142205260 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_140003110(void*);
void FUN_14210ecb0(void*, int);

void* FUN_142205260(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        FUN_14210ecb0(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142205260

// @f4 0x1422052a0
namespace f4m_1422052a0 {
// Adding a display object at a depth: whatever already sits at that depth is unloaded when asked, the object
// takes its position, colour transform, matrix, ratio, clip depth, blend mode, filters and visibility from the
// placement info, and is inserted into the list.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;
typedef unsigned char UInt8;
typedef unsigned int UInt32;

namespace Render {

class Cxform
{
public:
    float M[2][4];
};

template <class T>
class Matrix2x4
{
public:
    T M[2][4];
};

class FilterSet;

}

namespace GFx {

class CharPosInfo
{
public:
    bool HasVisibility() const { return HasVisibilityFlag; }

    Render::Cxform ColorTransform;
    Render::Matrix2x4<float> Matrix_1;
    Render::FilterSet* pFilters;
    float Ratio;
    int Depth;
    void* unk50;
    void* unk58;
    UInt16 ClipDepth;
    UInt16 unk62Bits : 9;
    UInt16 HasVisibilityFlag : 1;
    UInt16 unk62Rest : 6;
    UInt8 BlendMode;
    UInt8 Visible;
};

class DisplayObjectBase
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void SetMatrix(const Render::Matrix2x4<float>& m);
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void SetBlendMode(UInt8 mode);
    virtual void vf11();
    virtual void SetRatio(float ratio);
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void SetFilters(Render::FilterSet* filters);
    virtual void vf39();
    virtual void SetVisibleFlag(bool visible);
    virtual void vf3B();
    virtual void vf3C();
    virtual void vf3D();
    virtual void vf3E();
    virtual void vf3F();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void OnEventLoad();

    void SetCxform(const Render::Cxform& cx);
    int GetDepth() const { return Depth; }
    void SetDepth(int depth) { Depth = depth; }
    void SetClipDepth(UInt16 depth) { ClipDepth = depth; }

    enum
    {
        Flag_A = 0x0010,
        Flag_B = 0x1000
    };

    unsigned char unk008[0x24];
    int Depth;
    unsigned char unk030[0x38];
    UInt16 ClipDepth;
    UInt16 Flags;
};

class DisplayList
{
public:
    enum
    {
        Flags_ReplaceIfDepthIsOccupied = 1
    };

    struct DisplayEntry
    {
        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

        DisplayObjectBase* pCharacter;
        void* unk08;
    };

    UPInt FindDisplayIndex(int depth) const;
    bool UnloadDisplayObjectAtIndex(DisplayObjectBase* powner, UPInt index);
    void AddEntryAtIndex(DisplayObjectBase* powner, UPInt index, DisplayObjectBase* ch);
    void AddDisplayObject(DisplayObjectBase* powner, const CharPosInfo& pos, DisplayObjectBase* ch, UInt32 addFlags);

    DisplayEntry* Data;
    UPInt Size;
    UPInt Capacity;
    void* pDepthToIndexMap;
    UPInt CachedIndex;
    UInt16 ModId;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x1422052a0
void DisplayList::AddDisplayObject(DisplayObjectBase* powner, const CharPosInfo& pos, DisplayObjectBase* ch, UInt32 addFlags)
{
    int depth = pos.Depth;
    UPInt size = Size;
    UPInt index = FindDisplayIndex(depth);
    CachedIndex = 0;
    if ((addFlags & Flags_ReplaceIfDepthIsOccupied) && index < size && Data[index].GetDisplayObject()->GetDepth() == depth)
    {
        UnloadDisplayObjectAtIndex(powner, index);
        index = FindDisplayIndex(depth);
    }

    ch->SetDepth(depth);
    ch->SetCxform(pos.ColorTransform);
    ch->SetMatrix(pos.Matrix_1);
    ch->SetRatio(pos.Ratio);
    ch->SetClipDepth(pos.ClipDepth);
    ch->SetBlendMode(pos.BlendMode);
    ch->SetFilters(pos.pFilters);
    if (pos.HasVisibility())
        ch->SetVisibleFlag(pos.Visible != 0);

    ModId++;
    AddEntryAtIndex(powner, index, ch);
    ch->Flags &= ~(DisplayObjectBase::Flag_A | DisplayObjectBase::Flag_B);
    ch->OnEventLoad();
}

}
}
}   // namespace f4m_1422052a0

// @f4 0x1422053e0
namespace f4m_1422053e0 {
typedef void (*Callback1V)(uint64_t);
extern void FUN_142205410(void);

void FUN_1422053e0(int64_t argument1,uint64_t argument2,uint64_t argument3,int64_t *argument4)
{
  *(short *)(argument1 + 0x28) = *(short *)(argument1 + 0x28) + 1;
  FUN_142205410();
  *(uint16_t *)((int64_t)argument4 + 0x6a) = *(uint16_t *)((int64_t)argument4 + 0x6a) & 0xefef;
                     ((Callback1V)(*(uint64_t *)(*argument4 + 0x248)))((uint64_t)(argument4));
  return;
}
}   // namespace f4m_1422053e0

// @f4 0x142205410
namespace f4m_142205410 {
struct StackObj20
{
    void* m0; // +0x0
    __int64 m8; // +0x8
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x28];
    unsigned short m28; // +0x28
    unsigned char m2a; // +0x2a
};

void FUN_14210ecb0(void*);
void FUN_1422064c0(Object2*, void*, void*, Object*);
void FUN_1422065a0(void*, void*, void*);

void FUN_142205410(Object2* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    StackObj20 tmp;
    tmp.m8 = -1;
    tmp.m0 = apArg4;
    if (apArg4 != 0)
    {
        ++apArg4->m8;
    }
    ++apArg1->m28;
    FUN_1422064c0(apArg1, apArg3, &tmp, apArg4);
    FUN_1422065a0(apArg1, apArg2, apArg3);
    if ((apArg1->m2a & 2) != 0)
    {
        apArg1->m2a = apArg1->m2a | 1;
    }
    if (apArg4 != 0)
    {
        FUN_14210ecb0(apArg4);
    }
}
}   // namespace f4m_142205410

// @f4 0x1422054c0
namespace f4m_1422054c0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace GFx
{

struct Object_1422054c0;
struct Object2_1422054c0;
struct DisplayList;
struct Object4_1422054c0;
struct Object5_1422054c0;

struct Object_1422054c0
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void* vf66(Object_1422054c0*);
    uint8_t pad8[0x18];
    Object2_1422054c0* m20; // +0x20
};

struct Object2_1422054c0
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct DisplayList
{
    void Clear(Object_1422054c0* owner);
    Object4_1422054c0* m0; // +0x0
    unsigned __int64 m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
    unsigned short m28; // +0x28
};

struct Object4_1422054c0
{
    Object5_1422054c0* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object5_1422054c0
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void* vf75();
    uint8_t pad8[0x30];
    void* m38; // +0x38
};

void* FUN_1420fbca0(void*, void*);
void* FUN_14210ecb0(void*);
void* FUN_1422070b0(void*, Object_1422054c0*, int);
void* FUN_142207a80(void*, void*, int);
void* FUN_142936d6e(void*, void*, unsigned __int64);

// src: PC_PDB_2019 0x1422054c0
void DisplayList::Clear(Object_1422054c0* owner)
{
    void* value = owner->m20->m10;
    void* result = owner->vf66(owner);
    FUN_1420fbca0(value, result);
    void* value12 = value;
    if (this->m8 != 0)
    {
        Object4_1422054c0* value4;
        do
        {
            ++this->m28;
            value4 = this->m0;
            this->m20 = 0;
            value4->m0->vf75();
            FUN_1422070b0(this, owner, 0);
            value4->m0->m38 = 0;
            if ((unsigned __int64)this->m8 == 1)
            {
                FUN_142207a80(this, this, 0);
            }
            else
            {
                if (this->m0->m0 != 0)
                {
                    FUN_14210ecb0(this->m0->m0);
                }
                FUN_142936d6e(this->m0, &this->m0->m10, (this->m8 - 1) << 4);
                --(*(__int64*)&this->m8);
            }
        } while ((*(void**)&this->m8) != 0);
        value12 = value4;
    }
    this->m20 = 0;
    FUN_142207a80(this, this, 0);
}
}
}
}   // namespace f4m_1422054c0

// @f4 0x1422055b0
namespace f4m_1422055b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    Object4* __restrict m0; // +0x0
    bool FUN_1422055b0(Object* apArg2);
};

struct Object4
{
    bool pad0[0x10];
    void* m10; // +0x10
};

void FUN_1421acab0(void*, Object*);

bool Object3::FUN_1422055b0(Object* apArg2)
{
    if (apArg2->m0->m10 == 0)
    {
        FUN_1421acab0((apArg2->m0), apArg2);
    }
    return (this->m0->m10 == apArg2->m0->m10);
}
}   // namespace f4m_1422055b0

// @f4 0x1422055f0
namespace f4m_1422055f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    Object4* __restrict m0; // +0x0
    bool FUN_1422055f0(Object* apArg2);
};

struct Object4
{
    bool pad0[0x10];
    void* m10; // +0x10
};

void FUN_1421acab0(void*, Object*);

bool Object3::FUN_1422055f0(Object* apArg2)
{
    if (apArg2->m0->m10 == 0)
    {
        FUN_1421acab0((apArg2->m0), apArg2);
    }
    return (this->m0->m10 == apArg2->m0->m10);
}
}   // namespace f4m_1422055f0

// @f4 0x142205760
namespace f4m_142205760 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x142205760
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

        mutable int RefCount;
    };


    namespace GFx
    {
        class DisplayObjectBase : public RefCountNTSImpl
        {
        };

        namespace DisplayList
        {
            class DisplayEntry
            {
            public:
                ~DisplayEntry()
                {
                    if (pCharacter)
                        pCharacter->Release();
                }

                DisplayObjectBase* pCharacter;
                unsigned           TreeIndex;
                unsigned           MaskTreeIndex;
            };
        }
    }

    template void ConstructorMov<GFx::DisplayList::DisplayEntry >::DestructArray(GFx::DisplayList::DisplayEntry* p, UPInt count);
}
}   // namespace f4m_142205760

// @f4 0x1422057b0
namespace f4m_1422057b0 {
uint64_t FUN_1422057b0(uint64_t *argument1,int64_t argument2)
{
  uint64_t value1;
  int64_t *value2;

  value1 = 0;
  if (argument1[1] != 0) {
    value2 = (int64_t *)*argument1;
    do {
      if (*value2 == argument2) {
        return value1;
      }
      value1 = value1 + 1;
      value2 = value2 + 2;
    } while (value1 < (uint64_t)argument1[1]);
  }
  return 0xffffffffffffffff;
}
}   // namespace f4m_1422057b0

// @f4 0x1422057e0
namespace f4m_1422057e0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}

    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

extern MemoryHeap* DAT_146577eb0;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    ArrayData() : Data(0), Size(0) { Policy.Capacity = 0; }

    void Resize(UPInt newSize);
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Alg {

template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
        {
            first = middle;
            first++;
            len = len - half - 1;
        }
        else
            len = half;
    }
    return (UPInt)first;
}

template <class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

} // namespace Alg

namespace GFx {

class DisplayObjectBase
{
public:
    int GetDepth() const { return Depth; }

    unsigned char unk00[0x2C];
    int Depth;
};

class DisplayList
{
public:
    struct DisplayEntry
    {
        static int DepthLess(const DisplayEntry& e, int depth) { return e.GetCharacter()->GetDepth() < depth; }

        DisplayObjectBase* GetCharacter() const { return pCharacter; }
        int GetDepth() const { return GetCharacter()->GetDepth(); }

        DisplayObjectBase* pCharacter;
        void* unk08;
    };

    struct DepthToIndexMapElem
    {
        static int Less(const DepthToIndexMapElem& e, int depth) { return e.Depth < depth; }

        int Depth;
        unsigned Index;
    };

    struct DepthToIndexContainer
    {
        struct ArrayHolder
        {
            ArrayData<DepthToIndexMapElem, AllocatorLH<DepthToIndexMapElem, 2>, ArrayDefaultPolicy> Data;
        } Array;

        void SetElement(UPInt index, int depth, unsigned arrayIndex);
    };

    ArrayData<DisplayEntry, AllocatorLH<DisplayEntry, 2>, ArrayDefaultPolicy> DisplayObjectArray;
    DepthToIndexContainer* DepthToIndexMap;
    void* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;
};

} // namespace GFx
} // namespace Scaleform

extern "C" unsigned __int64 FUN_1422057e0(Scaleform::GFx::DisplayList* self, int depth)
{
    using namespace Scaleform;
    using namespace Scaleform::GFx;
    typedef Scaleform::GFx::DisplayList::DisplayEntry DisplayEntry;
    typedef Scaleform::GFx::DisplayList::DepthToIndexMapElem DepthToIndexMapElem;
    typedef Scaleform::GFx::DisplayList::DepthToIndexContainer DepthToIndexContainer;

    if ((self->Flags & 1) != 0)
    {
        SPInt rv = -1;
        if (self->DisplayObjectArray.GetSize() > 10)
        {
            UPInt reqdCapacity = 0;
            if (!self->DepthToIndexMap)
            {
                AllocInfo allocInfo(322);
                DepthToIndexContainer* map = (DepthToIndexContainer*)DAT_146577eb0->AllocAutoHeap(
                    self, sizeof(DepthToIndexContainer), &allocInfo);
                if (map)
                {
                    map->Array.Data.Data = 0;
                    map->Array.Data.Size = 0;
                    map->Array.Data.Policy.Capacity = 0;
                }
                else
                    map = 0;
                self->DepthToIndexMap = map;
            }
            for (UPInt i = 0, n = self->DisplayObjectArray.GetSize(); i < n; ++i)
            {
                const DisplayEntry& de = self->DisplayObjectArray[i];
                if (rv == -1 && de.GetDepth() >= depth)
                    rv = (SPInt)i;
                if (de.GetDepth() != -1)
                {
                    self->DepthToIndexMap->SetElement(reqdCapacity, de.GetDepth(), unsigned(i));
                    ++reqdCapacity;
                }
            }
            self->DepthToIndexMap->Array.Data.Resize(reqdCapacity);
        }
        else
        {
            if (self->DepthToIndexMap)
                self->DepthToIndexMap->Array.Data.Resize(0);
        }
        self->Flags &= ~1;
        if (rv != -1)
            return (UPInt)rv;
    }

    UPInt rv;
    if (!(self->Flags & 2))
    {
        rv = Alg::LowerBound(self->DisplayObjectArray, depth, &DisplayEntry::DepthLess);
    }
    else
    {
        if (self->DepthToIndexMap && self->DisplayObjectArray.GetSize() > 10)
        {
            UPInt i = Alg::LowerBound(self->DepthToIndexMap->Array.Data, depth, &DepthToIndexMapElem::Less);
            if (i == self->DepthToIndexMap->Array.Data.Size)
                return self->DisplayObjectArray.GetSize();
            rv = self->DepthToIndexMap->Array.Data[i].Index;
        }
        else
        {
            UPInt n;
            n = rv = self->DisplayObjectArray.GetSize();
            for (UPInt i = 0; i < n; ++i)
            {
                const DisplayEntry& de = self->DisplayObjectArray[i];
                if (de.GetDepth() >= depth)
                {
                    rv = i;
                    break;
                }
            }
        }
    }
    return rv;
}
}   // namespace f4m_1422057e0

// @f4 0x142205ce0
namespace f4m_142205ce0 {
namespace Scaleform {

struct RefCountNTSImpl
{
    virtual ~RefCountNTSImpl();
    void Release() const throw();
    int RefCount;                       // 0x08
    void AddRef() { ++RefCount; }
};

namespace GFx {

class ResourceId
{
public:
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    bool operator==(const ResourceId& other) const { return Id == other.Id; }
    unsigned long Id;
};

class DisplayObjectBase : public RefCountNTSImpl
{
public:
    char pad10[0x28 - 0x10];
    ResourceId Id;                      // 0x28
    int Depth;                          // 0x2c
};

struct DisplayEntry
{
    DisplayObjectBase* pCharacter;
    void* pOther;
};

class DisplayList
{
public:
    DisplayObjectBase* GetCharacterAtDepth(int depth, ResourceId id, unsigned __int64* pindex) const;
    unsigned __int64 FindDisplayIndex(int depth) const;

    DisplayEntry* Data;                 // 0x00
    unsigned __int64 Size;              // 0x08
    unsigned __int64 Policy;
};

// src: PC_PDB_2019 0x142205ce0
DisplayObjectBase* DisplayList::GetCharacterAtDepth(int depth, ResourceId id, unsigned __int64* pindex) const
{
    unsigned __int64 i = FindDisplayIndex(depth);
    unsigned __int64 n = Size;
    if (i < n && Data[i].pCharacter->Depth == depth && i != (unsigned __int64)-1)
    {
        for (; i < n; i++)
        {
            DisplayObjectBase* ch = Data[i].pCharacter;
            if (ch)
                ch->AddRef();
            if (ch->Depth == depth && ch->Id == id)
            {
                if (pindex)
                    *pindex = i;
                ch->Release();
                return ch;
            }
            ch->Release();
        }
    }
    return 0;
}

}}
}   // namespace f4m_142205ce0

// @f4 0x142205de0
namespace f4m_142205de0 {
struct Object_142205de0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t key;
};

struct Table_142205de0
{
    Object_142205de0** entries;
    uint64_t count;
};

uint64_t FUN_1422057e0(Table_142205de0* table);

uint64_t FUN_142205de0(Table_142205de0* table, uint32_t key)
{
    uint64_t index = FUN_1422057e0(table);
    if (index < table->count)
    {
        Object_142205de0* entry = table->entries[index * 2];
        if (entry->key == key)
            return index;
    }
    return (uint64_t)-1;
}
}   // namespace f4m_142205de0

// @f4 0x142205e20
namespace f4m_142205e20 {
namespace Scaleform
{
namespace GFx
{

class DisplayObjectBase
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int Depth;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint16_t ClipDepth;
    uint16_t Flags;

    int GetDepth() const { return Depth; }
    bool IsMarkedForRemove() const { return (Flags & 0x40) != 0; }
};

class DisplayList
{
public:
    struct DisplayEntry
    {
        DisplayObjectBase* pObject;
        uint64_t unk08;
    };

    struct DisplayEntryArray
    {
        DisplayEntry* Data;
        size_t Size;
        size_t Capacity;
    };

    size_t FindDisplayIndex(int depth) const;

    size_t GetDisplayIndex(int depth) const
    {
        size_t index = FindDisplayIndex(depth);
        if (index >= DisplayObjectArray.Size || DisplayObjectArray.Data[index].pObject->GetDepth() != depth)
            return (size_t)-1;
        return index;
    }

    DisplayObjectBase* GetDisplayObjectAtDepth(int depth, bool* pisMarkedForRemove) const;

    DisplayEntryArray DisplayObjectArray;
};

// src: PC_PDB_2019 0x142205e20
DisplayObjectBase* DisplayList::GetDisplayObjectAtDepth(int depth, bool* pisMarkedForRemove) const
{
    size_t index = GetDisplayIndex(depth);
    if (index != (size_t)-1)
    {
        DisplayObjectBase* ch = DisplayObjectArray.Data[index].pObject;
        if (ch->GetDepth() == depth)
        {
            if (pisMarkedForRemove)
                *pisMarkedForRemove = ch->IsMarkedForRemove();
            return ch;
        }
    }
    return 0;
}

}
}
}   // namespace f4m_142205e20

// @f4 0x142205ea0
namespace f4m_142205ea0 {
// src: PC_PDB_2019 0x142205ea0
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    char pad[0x2c];
    int Depth;               // +0x2c
    char pad30[0x3a];
    union
    {
        unsigned short Flags;            // +0x6a
        volatile unsigned char FlagsLo;
    };
    int GetDepth() const { return Depth; }
    bool IsMarkedForRemove() const { unsigned char f = FlagsLo >> 6; return f & 1; }
    void ClearMarkForRemove() { Flags &= ~0x40; }
};

class DisplayList
{
public:
    struct DisplayEntry
    {
        DisplayObjectBase* pCharacter;
        void* pData;
        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
    };
    DisplayEntry* pEntries;
    unsigned __int64 EntryCount;

    unsigned __int64 FindDisplayIndex(int depth) const;
    unsigned __int64 GetDisplayIndex(int depth) const
    {
        unsigned __int64 index = FindDisplayIndex(depth);
        if (index < EntryCount && pEntries[index].GetDisplayObject()->GetDepth() == depth)
            return index;
        return ~0ull;
    }
    DisplayObjectBase* GetDisplayObjectAtDepthAndUnmark(DisplayObjectBase* owner, int depth);
private:
    void InsertIntoRenderTree(DisplayObjectBase* owner, unsigned __int64 index);
};

DisplayObjectBase* DisplayList::GetDisplayObjectAtDepthAndUnmark(DisplayObjectBase* owner, int depth)
{
    unsigned __int64 index = GetDisplayIndex(depth);
    if (index != ~0ull)
    {
        DisplayObjectBase* ch = pEntries[index].GetDisplayObject();
        if (ch->GetDepth() == depth)
        {
            if (ch->IsMarkedForRemove())
            {
                InsertIntoRenderTree(owner, index);
                pEntries[index].GetDisplayObject()->ClearMarkForRemove();
            }
            return ch;
        }
    }
    return 0;
}

} }
}   // namespace f4m_142205ea0
