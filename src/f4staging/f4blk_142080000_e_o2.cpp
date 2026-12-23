// src/f4staging/f4blk_142080000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14208e300
namespace f4m_14208e300 {
// Empty stub: returns immediately without touching any state.
void FUN_14208e300() {
}
}   // namespace f4m_14208e300

// @f4 0x14208e820
namespace f4m_14208e820 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t DAT_14657d410;

class ContextData_ImplMixin
{
public:
    virtual void unknown000(uint32_t);
};

void FUN_14208e820(ContextData_ImplMixin* object)
{
    ++DAT_14657d410;
    object->unknown000(0);
}
}   // namespace f4m_14208e820

// @f4 0x14208e830
namespace f4m_14208e830 {
struct RefCounted_142084670;
struct RefTarget_1420813c0;

struct RefCounted_14208e830
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
    uint32_t count18;    
    uint32_t unk1c;      
    uint32_t flags20;    
};
void FUN_1421aca00(RefTarget_1420813c0*);
void FUN_1420c6790(RefCounted_142084670*);
void FUN_142051de0(void* ptr);

void FUN_14208e830(int* header, uint8_t* base)
{
    int32_t tag = header[0];
    int64_t offset = (int64_t)tag >> 15;
    int32_t kind = ((int32_t)((uint32_t)tag << 17) >> 27) - 2;
    uint8_t* slot = offset + base;

    switch (kind)
    {
    case 0:
        FUN_142051de0(slot);
        break;

    case 1:
    {
        uint64_t* value = (uint64_t*)slot;
        uint64_t raw = *value;
        if (raw != 0)
        {
            uint64_t masked = raw & 0xfffffffffffffff9ULL;
            if (masked & 1)
            {
                uint32_t low = *(uint32_t*)slot;
                *value = (uint64_t)(low & 6) - 1 + masked;
            }
            else
            {
                uint32_t flags = ((RefCounted_14208e830*)masked)->flags20;
                if ((flags & 0x3fffff) != 0)
                {
                    ((RefCounted_14208e830*)masked)->flags20 = flags - 1;
                    FUN_1420c6790((RefCounted_142084670*)((void*)masked));
                }
            }
        }
        break;
    }

    case 7:
    {
        RefCounted_14208e830* object = *(RefCounted_14208e830**)slot;
        if (object != 0 && --object->count18 == 0)
            FUN_1421aca00((RefTarget_1420813c0*)object);
        break;
    }
    }
}
}   // namespace f4m_14208e830

// @f4 0x14208e8b0
namespace f4m_14208e8b0 {
struct FlagObject_14208e8b0
{
    uint64_t unk00;
    uint32_t flags;     
};

void FUN_140a01cd0();

void FUN_14208e8b0(FlagObject_14208e8b0* object)
{
    uint32_t flags = object->flags;
    if ((uint8_t)(flags >> 6) & 1) {
        FUN_140a01cd0();
        object->flags = 0;
    } else {
        object->flags = 0;
    }
}
}   // namespace f4m_14208e8b0

// @f4 0x14208e980
namespace f4m_14208e980 {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
};

extern Object* DAT_146577eb0;

void FUN_14208e980(Object2* apArg1)
{
    DAT_146577eb0->vf12(apArg1->m20);
    DAT_146577eb0->vf12(apArg1->m8);
}
}   // namespace f4m_14208e980

// @f4 0x14208e9c0
namespace f4m_14208e9c0 {
struct RefCounted
{
    uint8_t unknown000[0x18];
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    uint8_t unknown008[0x8];
    uint8_t unknown010;
};

void FUN_14206dde0(void* object);
void FUN_1421aca00(RefCounted* object);

void FUN_14208e9c0(Object* object)
{
    FUN_14206dde0(&object->unknown010);
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && --refCounted->refCount == 0)
        FUN_1421aca00(refCounted);
}
}   // namespace f4m_14208e9c0

// @f4 0x14208e9f0
namespace f4m_14208e9f0 {
struct RefCounted
{
    uint8_t unknown000[0x18];
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    uint8_t unknown008[0x8];
    uint8_t unknown010;
};

void FUN_14206dde0(void* object);
void FUN_1421aca00(RefCounted* object);

void FUN_14208e9f0(Object* object)
{
    FUN_14206dde0(&object->unknown010);
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && --refCounted->refCount == 0)
        FUN_1421aca00(refCounted);
}
}   // namespace f4m_14208e9f0

// @f4 0x14208ec10
namespace f4m_14208ec10 {
class HandleManager_142068630;
struct SharedHandle_1420836f0;

struct RefCounted_14208ec10
{
    int32_t refCount;
};

struct ItemHolder_14208ec10
{
    uint32_t flags;
    uint32_t unk04;
    RefCounted_14208ec10* item;
    void* unk10;
    void* unk18;
};

struct ScrapItemManager_14208ec10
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
    virtual void unk60(void* owner) = 0;
};

extern HandleManager_142068630* DAT_146577eb0;
void FUN_1420c6890(SharedHandle_1420836f0*);

void FUN_14208ec10(ItemHolder_14208ec10* holder)
{
    uint32_t flags = holder->flags;
    int32_t low = (int32_t)(flags & 0x1f);
    if (low <= 9)
        return;

    if (((uint8_t)(flags >> 9) & 1) != 0)
    {
        RefCounted_14208ec10* item = holder->item;
        if (--item->refCount == 0)
            (*reinterpret_cast<ScrapItemManager_14208ec10**>(&DAT_146577eb0))->unk60(item);

        holder->item = 0;
        holder->flags &= 0xfffffde0;
        holder->unk10 = 0;
        holder->unk18 = 0;
    }
    else
    {
        return FUN_1420c6890(reinterpret_cast<SharedHandle_1420836f0*>(holder));
    }
}
}   // namespace f4m_14208ec10

// @f4 0x14208ecc0
namespace f4m_14208ecc0 {
namespace Scaleform {

class RefCountVImpl {
public:
    void Release();
};

namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount; // +0x20

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

struct SlotInfo_14208ecc0 {
    void* f00; // +0x00
    union {
        unsigned int Bits;
        struct {
            unsigned int b0 : 6;
            unsigned int IsRef : 1;
        };
    }; // +0x08
    unsigned int pad0c;
    unsigned __int64 PtrVal; // +0x10
    void* f18; // +0x18

    bool IsRefFlag() const { return ((Bits >> 6) & 1) != 0; }

    __forceinline ~SlotInfo_14208ecc0() {
        unsigned int b = Bits;
        if (IsRefFlag()) {
            unsigned __int64 ptr = PtrVal;
            switch (static_cast<int>(b & 0x8F)) {
            case 6: {
                ASStringNode* p = reinterpret_cast<ASStringNode*>(ptr);
                if (--p->RefCount == 0)
                    p->ReleaseNode();
                break;
            }
            case 7: {
                RefCountVImpl* p = reinterpret_cast<RefCountVImpl*>(ptr - 0x18);
                p->Release();
                break;
            }
            case 8:
            case 9:
            case 10: {
                const RefCountBaseGC<328>* p = reinterpret_cast<const RefCountBaseGC<328>*>(ptr);
                p->Release();
                break;
            }
            case 11: {
                const RefCountBaseGC<328>* p = reinterpret_cast<const RefCountBaseGC<328>*>(ptr & ~static_cast<unsigned __int64>(2));
                p->Release();
                break;
            }
            default:
                break;
            }
            f00 = 0;
        }
        Bits = 0;
    }
};

void DestructArray_14208ecc0(SlotInfo_14208ecc0* p, unsigned __int64 count) {
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p) {
        p->~SlotInfo_14208ecc0();
    }
}

}
}
}
}   // namespace f4m_14208ecc0

// @f4 0x14208edd0
namespace f4m_14208edd0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208edd0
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

        class ButtonRecord;

        namespace Button
        {
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord*    Record;
            };
        }
    }

    template void ConstructorMov<GFx::Button::CharToRec >::DestructArray(GFx::Button::CharToRec* p, UPInt count);
}
}   // namespace f4m_14208edd0

// @f4 0x14208ee20
namespace f4m_14208ee20 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208ee20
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

    namespace Render { namespace Text
    {
        class ImageDesc : public RefCountNTSImpl
        {
        };

        namespace DocView { namespace ImageSubstitutor
        {
            struct Element
            {
                wchar_t         SubString[20];
                Ptr<ImageDesc>  pImageDesc;
                uint8_t         SubStringLen;
            };
        } }
    } }

    template void ConstructorMov<Render::Text::DocView::ImageSubstitutor::Element>::DestructArray(Render::Text::DocView::ImageSubstitutor::Element* p, UPInt count);
}
}   // namespace f4m_14208ee20

// @f4 0x14208ee70
namespace f4m_14208ee70 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208ee70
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

    void FUN_14210ec90(void* object);

    namespace Render
    {
        class ComplexFill
        {
        public:
            // RefCountImpl::Release, not yet named in the shared symbol map.
            void Release() { FUN_14210ec90(this); }
        };

        struct FillStyleType
        {
            unsigned long     Color;
            Ptr<ComplexFill>  pFill;
        };
    }

    template void ConstructorMov<Render::FillStyleType>::DestructArray(Render::FillStyleType* p, UPInt count);
}
}   // namespace f4m_14208ee70

// @f4 0x14208eec0
namespace f4m_14208eec0 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14208eec0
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
        class InteractiveObject : public RefCountNTSImpl
        {
        };

        namespace MovieImpl
        {
            struct LevelInfo
            {
                int                     Level;
                Ptr<InteractiveObject>  pSprite;
            };
        }
    }

    template void ConstructorMov<GFx::MovieImpl::LevelInfo>::DestructArray(GFx::MovieImpl::LevelInfo* p, UPInt count);
}
}   // namespace f4m_14208eec0

// @f4 0x14208ef10
namespace f4m_14208ef10 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_14208ef10(int64_t argument1,int64_t argument2)
{
  uint64_t *value1;

  if (argument2 != 0) {
    value1 = (uint64_t *)(argument1 + -0x30 + argument2 * 0x38);
    do {
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value1[3]));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*value1));
      value1 = value1 + -7;
      argument2 = argument2 + -1;
    } while (argument2 != 0);
  }
  return;
}
}   // namespace f4m_14208ef10
