// src/f4staging/f4blk_142070000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14207d350
namespace f4m_14207d350 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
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
    virtual void* vf10(int, int, int);
};

void* FUN_142060620(void*, void*, void*, int);
void FUN_1420fbbd0(void*, void*);

void FUN_14207d350(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    void* result = apArg1->m10->m40->vf10(0 + 0x60, 0, apArg4);
    if (result != 0)
    {
        void* result2 = FUN_142060620(result, apArg2, apArg3, apArg4);
        if (result2 != 0)
        {
            FUN_1420fbbd0(apArg1->m10, result2);
        }
    }
}
}   // namespace f4m_14207d350

// @f4 0x14207da00
namespace f4m_14207da00 {
namespace Scaleform {
namespace GFx {

class Resource {
public:
    virtual ~Resource();
    char pad[0x18];
    void AddRef();
};

class ImageResource : public Resource {
public:
    class ImageDelegate {
    public:
        virtual ~ImageDelegate();
        virtual void AddRef();
    };
    ImageDelegate Delegate;
};

// src: PC_PDB_2019 0x14207da00
void ImageResource::ImageDelegate::AddRef() {
    reinterpret_cast<ImageResource*>(reinterpret_cast<char*>(this) - offsetof(ImageResource, Delegate))->AddRef();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14207da00

// @f4 0x14207da10
namespace f4m_14207da10 {
// src: PC_PDB_2019 0x14207da10
namespace Scaleform {
class RefCountNTSImpl {
public:
    void AddRef() const;
};
}

void Scaleform::RefCountNTSImpl::AddRef() const
{
    ++*reinterpret_cast<int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8);
}
}   // namespace f4m_14207da10

// @f4 0x14207da20
namespace f4m_14207da20 {
void FUN_14207da20(uint64_t *argument1)
{
  uint64_t value1;

  if (*argument1 != 0) {
    value1 = *argument1 & 0xfffffffffffffff8;
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  return;
}
}   // namespace f4m_14207da20

// @f4 0x14207da40
namespace f4m_14207da40 {
// src: PC_PDB_2019 0x14207da40

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class RefCountedGC
{
public:
    void AddRef() const { RefCount = (RefCount + 1) & 0x8FBFFFFF; }

protected:
    unsigned __int64 m_state[4];
    mutable unsigned int RefCount;
};

class StringNode
{
public:
    void AddRef() const { ++RefCount; }

protected:
    unsigned __int64 m_state[3];
    mutable int RefCount;
};

class WeakRefObject
{
public:
    void AddRef() const { ++m_refCount; }

    mutable int m_refCount;
};

class Value
{
private:
    void AddRef() const;

    unsigned long Flags;
    union
    {
        WeakRefObject* m_weakRef;
        unsigned __int64 m_weakBits;
    } Bonus;
    union
    {
        struct
        {
            void* m_first;
            void* m_second;
        } m_object;
        unsigned __int64 m_bits[2];
    } value;
};

void Value::AddRef() const
{
    unsigned long flags = Flags;
    int kind = (int)(flags & 0x1F);
    if (kind <= 9)
        return;
    bool weakRef = ((flags >> 9) & 1) != 0;
    if (weakRef)
    {
        Bonus.m_weakRef->AddRef();
        return;
    }
    switch (kind)
    {
    case 10:
        ((StringNode*)value.m_object.m_first)->AddRef();
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        if (value.m_object.m_first)
            ((RefCountedGC*)value.m_object.m_first)->AddRef();
        break;
    case 16:
    case 17:
        if (value.m_object.m_second)
            ((RefCountedGC*)value.m_object.m_second)->AddRef();
        break;
    }
}
}
}
}
}   // namespace f4m_14207da40

// @f4 0x14207daa0
namespace f4m_14207daa0 {
// src: PC_PDB_2019 0x14207daa0  void Scaleform::WeakPtrProxy::AddRef()
struct FUN_14207daa0
{
    int value;                // 0x00
    void inc();
};

void FUN_14207daa0::inc()
{
    ++value;
}
}   // namespace f4m_14207daa0

// @f4 0x14207dab0
namespace f4m_14207dab0 {
// src: PC_PDB_2019 0x14207dab0  void Scaleform::WeakPtrProxy::AddRef()
struct FUN_14207dab0
{
    int value;                // 0x00
    void inc();
};

void FUN_14207dab0::inc()
{
    ++value;
}
}   // namespace f4m_14207dab0

// @f4 0x14207dac0
namespace f4m_14207dac0 {
void FUN_14207dac0(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x18);
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  return;
}
}   // namespace f4m_14207dac0

// @f4 0x14207dae0
namespace f4m_14207dae0 {
// void Scaleform::GFx::AS3::Value::AddRefInternal() const
// src: PC_PDB_2019 0x14207dae0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    char pad[0x18];
    int RefCount;
    void AddRef() { ++RefCount; }
};

namespace AS3 {

class GASRefCountBase
{
public:
    char pad[0x20];
    unsigned int RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

class Value
{
public:
    enum KindType { kString = 10, kNamespace = 11, kObject = 15, kThunkClosure = 16, kVTableIndClosure = 17 };
    unsigned int Flags;
    void* Bonus;
    union { ASStringNode* VStr; GASRefCountBase* VObj; } _1;
    GASRefCountBase* _2;

    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    void AddRefInternal() const;
};

// src: PC_PDB_2019 0x14207dae0
void Value::AddRefInternal() const
{
    switch (GetKind())
    {
    case kString:
        _1.VStr->AddRef();
        break;
    case 11: case 12: case 13: case 14: case 15:
        if (_1.VObj)
            _1.VObj->AddRef();
        break;
    case kThunkClosure: case kVTableIndClosure:
        if (_2)
            _2->AddRef();
        break;
    default:
        break;
    }
}

}}}
}   // namespace f4m_14207dae0

// @f4 0x14207db20
namespace f4m_14207db20 {
void FUN_14207db20(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x10);
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  return;
}
}   // namespace f4m_14207db20

// @f4 0x14207db40
namespace f4m_14207db40 {
namespace Scaleform { namespace GFx {

class ASStringManager;

// Interned string node of the GFx string manager.
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pLower;
    unsigned int     RefCount;
    unsigned int     HashFlags;
    unsigned int     Size;
};

namespace AS3 {

class Value
{
public:
    union Extra
    {
        void* pObj;
    };
    union VU
    {
        ASStringNode* VS;
        void*         VObj;
    };

    void AddRefString() const;

    unsigned long Flags;
    Extra         Bonus;
    VU            value;
};

// src: PC_PDB_2019 0x14207db40
// Takes another reference on the string node this value holds.
void Value::AddRefString() const
{
    value.VS->RefCount++;
}

} } }
}   // namespace f4m_14207db40

// @f4 0x14207db50
namespace f4m_14207db50 {
// src: PC_PDB_2019 0x14207db50

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
private:
    struct Extra {
        unsigned long RefCount;
    };

    union VU {
        unsigned long long u64[2];
        double d;
    };

    void AddRefWeakRef() const;

    unsigned long Flags; // +0
    Extra* Bonus;        // +8
    VU value;            // +16
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14207db50
void Scaleform::GFx::AS3::Value::AddRefWeakRef() const {
    // A weak reference keeps the extra block alive by bumping its refcount.
    ++Bonus->RefCount;
}
}   // namespace f4m_14207db50

// @f4 0x14207db60
namespace f4m_14207db60 {
struct Flagged_14207db60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;   
};

void FUN_14207db60(Flagged_14207db60* object)
{
    uint32_t flags = object->flags;
    flags = (flags + 1) & 0x8fbfffff;
    object->flags = flags;
}
}   // namespace f4m_14207db60

// @f4 0x14207dbd0
namespace f4m_14207dbd0 {
namespace Scaleform
{
	namespace GFx
	{
		class DisplayObjContainer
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
			virtual void Unk1B();
			virtual void Unk1C();
			virtual void Unk1D();
			virtual void Unk1E();
			virtual void Unk1F();
			virtual void Unk20();
			virtual void Unk21();
			virtual void Unk22();
			virtual void Unk23();
			virtual void Unk24();
			virtual void Unk25();
			virtual void Unk26();
			virtual void Unk27();
			virtual void Unk28();
			virtual void Unk29();
			virtual void Unk2A();
			virtual void Unk2B();
			virtual void Unk2C();
			virtual void Unk2D();
			virtual void Unk2E();
			virtual void Unk2F();
			virtual void Unk30();
			virtual void Unk31();
			virtual void Unk32();
			virtual void Unk33();
			virtual void Unk34();
			virtual void Unk35();
			virtual void Unk36();
			virtual void Unk37();
			virtual void Unk38();
			virtual void Unk39();
			virtual void Unk3A();
			virtual void Unk3B();
			virtual void Unk3C();
			virtual void Unk3D();
			virtual void Unk3E();
			virtual void Unk3F();
			virtual void Unk40();
			virtual void Unk41();
			virtual void Unk42();
			virtual void Unk43();
			virtual void Unk44();
			virtual void Unk45();
			virtual void Unk46();
			virtual void Unk47();
			virtual void Unk48();
			virtual void Unk49();
			virtual void Unk4A();
			virtual void Unk4B();
			virtual void Unk4C();
			virtual void Unk4D();
			virtual void Unk4E();
			virtual void Unk4F();
			virtual void Unk50();
			virtual void Unk51();
			virtual void Unk52();
			virtual void Unk53();
			virtual void Unk54();
			virtual void Unk55();
			virtual void Unk56();
			virtual void Unk57();
			virtual void Unk58();
			virtual void Unk59();
			virtual void Unk5A();
			virtual void Unk5B();
			virtual void Unk5C();
			virtual void Unk5D();
			virtual void Unk5E();
			virtual void Unk5F();
			virtual void Unk60();
			virtual void Unk61();
			virtual void Unk62();
			virtual void Unk63();
			virtual void Unk64();
			virtual void Unk65();
			virtual void Unk66();
			virtual int CheckAdvanceStatus(bool playingNow);  // 338

			void FUN_1422040a0();  // InteractiveObject::SetOptimizedPlayList-related helper
			void FUN_142203f40();  // InteractiveObject::AddToOptimizedPlayList

			bool IsLoaded() const { return ((Flags >> 21) & 1) != 0; }
			bool IsUnloading() const { return ((Flags >> 22) & 1) != 0; }
			void SetUnloading() { Flags |= 0x400000; }

			uint8_t unk08[0x30];
			void* pPlayNext;   // 38
			uint8_t unk40[0x78];
			uint32_t Flags;    // B8
		};

		namespace AS3
		{
			class MovieRoot
			{
			public:
				void AddScriptableMovieClip(DisplayObjContainer* pspr);
			};

			// src: PC_PDB_2019 0x14207dbd0
			void MovieRoot::AddScriptableMovieClip(DisplayObjContainer* pspr)
			{
				if (!pspr->pPlayNext) {
					pspr->FUN_1422040a0();
					const int status = pspr->CheckAdvanceStatus(pspr->IsLoaded() && !pspr->IsUnloading());
					if (status != -1) {
						if (status == 1)
							pspr->FUN_142203f40();
					} else {
						pspr->SetUnloading();
					}
				}
			}
		}
	}
}
}   // namespace f4m_14207dbd0
