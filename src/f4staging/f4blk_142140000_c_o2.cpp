// src/f4staging/f4blk_142140000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x14214c440
namespace f4m_14214c440 {
namespace Scaleform {

struct ID3D11DeviceContextLike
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
    virtual void vf28(void* query);
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
    long RefCount;
};

namespace Render {

class RenderSync
{
public:
    virtual ~RenderSync();
    virtual bool EndFrame();

    char pad08[0xa8 - 0x8];
};

namespace D3D1x {

struct FenceWrapper : RefCountVImpl
{
    char pad10[0x20 - 0x10];
    ID3D11DeviceContextLike* pContext;      // 0x20
    void* pQuery;                           // 0x28
};

void FUN_14210ec90(RefCountVImpl* object) throw();

class RenderSync : public Render::RenderSync
{
public:
    virtual bool EndFrame();

    FenceWrapper* pNextEndFrameFence;       // 0xa8
    void* pDevice;                          // 0xb0
    void* pDeviceContext;                   // 0xb8
};

// src: PC_PDB_2019 0x14214c440
bool RenderSync::EndFrame()
{
    if (pDevice && pDeviceContext)
    {
        if (!Render::RenderSync::EndFrame())
            return false;
        if (pNextEndFrameFence)
            pNextEndFrameFence->pContext->vf28(pNextEndFrameFence->pQuery);
        if (pNextEndFrameFence)
            FUN_14210ec90(pNextEndFrameFence);
        pNextEndFrameFence = 0;
    }
    return true;
}

} } }
}   // namespace f4m_14214c440

// @f4 0x14214c4b0
namespace f4m_14214c4b0 {
extern uint64_t FUN_142332e50(void);
extern void FUN_14233b330(uint64_t);

uint8_t FUN_14214c4b0(int64_t argument1)
{
  char value1;

  value1 = (char)FUN_142332e50();
  if (value1 == '\0') {
    return 0;
  }
  FUN_14233b330((uint64_t)(argument1 + 0x358));
  return 1;
}
}   // namespace f4m_14214c4b0

// @f4 0x14214c4e0
namespace f4m_14214c4e0 {
struct ID3D11View {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct ID3D11RenderTargetView : ID3D11View {};
struct ID3D11DepthStencilView : ID3D11View {};

namespace Scaleform {

template <class C>
class Ptr {
public:
    Ptr& operator=(C* p)
    {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

class HAL {
public:
    virtual ~HAL();
    virtual bool EndScene();
    char pad_8[0x350];
};

namespace D3D1x {

class ShaderManager {
public:
    void EndScene();
    char pad_0[0x38698 - 0x358];
};

class HAL : public Render::HAL {
public:
    virtual bool EndScene();
    ShaderManager SManager;
    Ptr<ID3D11RenderTargetView> pRenderTargetView;
    Ptr<ID3D11DepthStencilView> pDepthStencilView;
};

// src: PC_PDB_2019 0x14214c4e0
bool HAL::EndScene()
{
    if (Render::HAL::EndScene()) {
        SManager.EndScene();
        pRenderTargetView = 0;
        pDepthStencilView = 0;
        return true;
    }
    return false;
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214c4e0

// @f4 0x14214c5a0
namespace f4m_14214c5a0 {
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        void* vptr;
        volatile int RefCount;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class Accessor>
    class List
    {
    public:
        void PushFront(T* node)
        {
            node->pPrev = Root.pPrev;
            node->pNext = reinterpret_cast<T*>(reinterpret_cast<char*>(&Root) - sizeof(RefCountVImpl));
            Root.pPrev->pNext = node;
            Root.pPrev = node;
        }

        ListNode<T> Root;
    };

    namespace Render
    {
        class FenceWrapper : public RefCountVImpl, public ListNode<FenceWrapper>
        {
        };

        class FenceWrapperList
        {
        public:
            void Free(FenceWrapper* query);

            uint64_t m_pad;
            List<FenceWrapper, FenceWrapper> WrapperList;
            unsigned int ReservePoolSize;
        };
    }
}

extern void FUN_14210ec90(Scaleform::RefCountVImpl* obj);

// src: PC_PDB_2019 0x14214c5a0
void Scaleform::Render::FenceWrapperList::Free(Scaleform::Render::FenceWrapper* query)
{
    if (query)
    {
        FUN_14210ec90(query);
        if (query->RefCount == 1)
        {
            WrapperList.PushFront(query);
        }
    }
}
}   // namespace f4m_14214c5a0

// @f4 0x14214c640
namespace f4m_14214c640 {
// FUN_14214c640: returns its third 32-bit argument.
int FUN_14214c640(int a, int b, int c)
{
    return c;
}
}   // namespace f4m_14214c640

// @f4 0x14214c650
namespace f4m_14214c650 {
// src: RTTI — MonitorAPO lives in an anonymous namespace in the game's type info.
namespace {

class MonitorAPO {
public:
    virtual int FUN_14214c650(int value);
};

}

// Hands back the value it was given.
int MonitorAPO::FUN_14214c650(int value)
{
    return value;
}
}   // namespace f4m_14214c650

// @f4 0x14214c660
namespace f4m_14214c660 {
namespace Scaleform {
namespace Render {
enum BlendMode {
    Blend_None,
    Blend_Normal,
    Blend_Layer,
    Blend_Multiply,
    Blend_Screen,
    Blend_Lighten,
    Blend_Darken,
    Blend_Difference,
    Blend_Add,
    Blend_Subtract,
    Blend_Invert,
    Blend_Alpha,
    Blend_Erase,
    Blend_Overlay,
    Blend_HardLight,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid
};

namespace D3D1x {
class HAL {
public:
    enum ColorWriteMode { Write_All, Write_None, Write_Count };
    static unsigned GetBlendType(BlendMode blendMode, ColorWriteMode writeMode, bool sourceAc);
};

// src: PC_PDB_2019 0x14214c660
unsigned HAL::GetBlendType(BlendMode blendMode, ColorWriteMode writeMode, bool sourceAc) {
    unsigned base = 0;
    if (writeMode == Write_None) {
        base = Blend_Count * 2;
        blendMode = Blend_None;
    } else if (sourceAc) {
        base += Blend_Count;
    }
    return base + static_cast<unsigned>(blendMode);
}
}
}
}
}   // namespace f4m_14214c660

// @f4 0x14214c680
namespace f4m_14214c680 {
// FUN_14214c680: returns the byte value stored at the given address.
unsigned char FUN_14214c680(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_14214c680

// @f4 0x14214c690
namespace f4m_14214c690 {
struct Obj_14214c690
{
    char pad[40];
    char f;
    void* FUN_14214c690();
};

void* Obj_14214c690::FUN_14214c690()
{
    return &f;
}
}   // namespace f4m_14214c690

// @f4 0x14214c6a0
namespace f4m_14214c6a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};


void* FUN_14214c6a0(Object* apArg1)
{
    return apArg1->mb8;
}
}   // namespace f4m_14214c6a0

// @f4 0x14214c6b0
namespace f4m_14214c6b0 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_14214c6b0();
};

// FUN_14214c6b0: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_14214c6b0()
{
    return this->unk20;
}
}   // namespace f4m_14214c6b0

// @f4 0x14214c6c0
namespace f4m_14214c6c0 {
namespace Scaleform {
namespace Render {

class CacheablePrimitive {
public:
    enum CacheState {
        CacheState_NotCached,
        CacheState_Cached,
        CacheState_CacheInvalid
    };

    CacheState GetCacheState() const;

private:
    __int64 RefCountBaseData;   // Scaleform::RefCountBase<CacheablePrimitive,67> at offset 0
    __int64 RefCountBasePad;    // remainder of the reference-counted base
    __int64 QueueItemInterface; // Scaleform::Render::RenderQueueItem::Interface at offset 16
    CacheState Caching;         // offset 24
};

// src: PC_PDB_2019 0x14214c6c0
CacheablePrimitive::CacheState CacheablePrimitive::GetCacheState() const {
    return Caching;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214c6c0

// @f4 0x14214c6d0
namespace f4m_14214c6d0 {
// src: PC_PDB_2019 0x14214c6d0
struct ArrayConstPolicy
{
    unsigned __int64 Capacity; // offset 0
};

unsigned __int64 FUN_14214c6d0(const ArrayConstPolicy *thisPtr)
{
    return thisPtr->Capacity;
}
}   // namespace f4m_14214c6d0

// @f4 0x14214c6e0
namespace f4m_14214c6e0 {
// FUN_14214c6e0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_14214c6e0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_14214c6e0

// @f4 0x14214c6f0
namespace f4m_14214c6f0 {
// FUN_14214c6f0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_14214c6f0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_14214c6f0

// @f4 0x14214c700
namespace f4m_14214c700 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_14214c700(void* apArg1, Object2* apArg2, void* apArg3, Object* apArg4)
{
    apArg2->m0 = apArg4->m0;
    return apArg2;
}
}   // namespace f4m_14214c700

// @f4 0x14214c710
namespace f4m_14214c710 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_14214c710(void* apArg1, Object2* apArg2, Object* apArg3)
{
    apArg2->m0 = apArg3->m0;
    return apArg2;
}
}   // namespace f4m_14214c710

// @f4 0x14214c720
namespace f4m_14214c720 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_14214c720(void* apArg1, Object2* apArg2, void* apArg3, Object* apArg4)
{
    apArg2->m0 = apArg4->m0;
    return apArg2;
}
}   // namespace f4m_14214c720

// @f4 0x14214c730
namespace f4m_14214c730 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_14214c730(void* apArg1, Object2* apArg2, Object* apArg3)
{
    apArg2->m0 = apArg3->m0;
    return apArg2;
}
}   // namespace f4m_14214c730

// @f4 0x14214c740
namespace f4m_14214c740 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14214c740(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14214c740

// @f4 0x14214c750
namespace f4m_14214c750 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14214c750(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14214c750

// @f4 0x14214c760
namespace f4m_14214c760 {
struct Object;

struct Object
{
    uint8_t pad0[0x1150];
    unsigned char m1150; // +0x1150
};


void* FUN_14214c760(Object* apArg1)
{
    return &apArg1->m1150;
}
}   // namespace f4m_14214c760

// @f4 0x14214c770
namespace f4m_14214c770 {
namespace Scaleform {

typedef unsigned char UByte;

namespace Render {

class Cxform {
public:
	float M[2][4];
	float Unused[4][4];
};

} // namespace Render
} // namespace Scaleform

// The identity color transform, and the per-format table of element offsets in 16-byte units.
extern const Scaleform::Render::Cxform DAT_14386c780;
extern const Scaleform::UByte DAT_143872fd0[16][5];

namespace Scaleform {
namespace Render {

// Bit view of the packed format byte: bit 0 says the matrix carries a color transform.
struct FormatFlags
{
	unsigned bHasCxform : 1;
	unsigned bRest : 31;
};

class MatrixPoolImpl {
public:
	enum { Has_Cxform = 0x1, Has_Mask = 0xF };
	enum ElementId { Element_Cxform };

	struct EntryHandle;

	struct DataHeader {
		EntryHandle* pHandle;
		unsigned int RefCount;
		unsigned short DataPageOffset;
		UByte Unit;
		UByte Format;
	};

	struct EntryHandle { DataHeader* pHeader; };

	class HMatrix {
	public:
		const Cxform& GetCxform() const;
		EntryHandle* pHandle;
	};
};

// src: PC_PDB_2019 0x14214c770
const Cxform& MatrixPoolImpl::HMatrix::GetCxform() const {
	DataHeader* pheader = pHandle->pHeader;
	const FormatFlags* flags = (const FormatFlags*)((const char*)pheader + 0xf);
	if (!flags->bHasCxform)
		return DAT_14386c780;
	return *reinterpret_cast<const Cxform*>(reinterpret_cast<const UByte*>(pheader + 1) +
									(DAT_143872fd0[(pheader->Format & Has_Mask)][Element_Cxform] << 4));
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214c770

// @f4 0x14214c7b0
namespace f4m_14214c7b0 {
// src: PC_PDB_2019 0x14214c7b0
// Scaleform::Render::ProfileViews::GetCxform
// Returns a color transform unchanged. The compiled form consumes two argument
// slots and hands the second transform back to the caller.

namespace Scaleform
{
namespace Render
{
    struct __declspec(align(16)) Cxform
    {
        float m_quad[8];   // 0x00, sixteen floats
    };

    class ProfileViews
    {
    public:
        virtual Cxform GetCxform(Cxform const& cx, Cxform const& cxValue) const;
    };
}
}

Scaleform::Render::Cxform Scaleform::Render::ProfileViews::GetCxform(Scaleform::Render::Cxform const& cx, Scaleform::Render::Cxform const& cxValue) const
{
    return cxValue;
}
}   // namespace f4m_14214c7b0

// @f4 0x14214c7d0
namespace f4m_14214c7d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct Cxform {
    __m128 data[2];
};

class ProfileViews {
public:
    Cxform FUN_14214c7d0(const Cxform& cx) const;
};

Cxform ProfileViews::FUN_14214c7d0(const Cxform& cx) const
{
    return cx;
}

}
}
}   // namespace f4m_14214c7d0

// @f4 0x14214c7f0
namespace f4m_14214c7f0 {
extern uint8_t DAT_143872fd0[];

int64_t FUN_14214c7f0(int64_t argument1)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(DAT_143872fd0)[(uint64_t)(*(uint8_t *)(argument1 + 0xf) & 0xf) * 5] << 4) +
         0x10 + argument1;
}
}   // namespace f4m_14214c7f0

// @f4 0x14214c820
namespace f4m_14214c820 {
extern const uint8_t DAT_143872fd0[16][5];  // per-format element offsets, in 16-byte units

namespace Scaleform
{
	namespace Render
	{
		class Cxform;

		namespace MatrixPoolImpl
		{
			struct DataHeader
			{
				uint8_t unk00[0xF];
				uint8_t Format;  // 0F
			};

			class EntryHandle
			{
			public:
				Cxform* GetCxformPtr();
				DataHeader* pHeader;
			};

			// src: PC_PDB_2019 0x14214c820
			Cxform* EntryHandle::GetCxformPtr()
			{
				DataHeader* header = pHeader;
				const int offset = DAT_143872fd0[header->Format & 0xF][0] * 16;
				return reinterpret_cast<Cxform*>(reinterpret_cast<uint8_t*>(header) + (offset + sizeof(DataHeader)));
			}
		}
	}
}
}   // namespace f4m_14214c820

// @f4 0x14214c850
namespace f4m_14214c850 {
extern uint8_t DAT_143872fd0[];

int64_t FUN_14214c850(int64_t argument1,int argument2)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(DAT_143872fd0)
                           [(uint64_t)(*(uint8_t *)(argument1 + 0xf) & 0xf) * 5 + (int64_t)argument2] <<
              4) + 0x10 + argument1;
}
}   // namespace f4m_14214c850

// @f4 0x14214c880
namespace f4m_14214c880 {
struct Obj_14214c880
{
    char pad[16];
    char f;
    void* FUN_14214c880();
};

void* Obj_14214c880::FUN_14214c880()
{
    return &f;
}
}   // namespace f4m_14214c880

// @f4 0x14214c890
namespace f4m_14214c890 {
namespace Scaleform { namespace Render {

enum DisplayPass {
    DisplayPass_None = 0
};

class HAL {
public:
    virtual DisplayPass GetDisplayPass() const;
private:
    unsigned char unk00[8];
    unsigned int HALState;
    DisplayPass CurrentPass;
};

// src: PC_PDB_2019 0x14214c890
DisplayPass HAL::GetDisplayPass() const { return CurrentPass; }

} }
}   // namespace f4m_14214c890

// @f4 0x14214c8a0
namespace f4m_14214c8a0 {
// Fixed result: always reports four.
int FUN_14214c8a0()
{
    return 4;
}
}   // namespace f4m_14214c8a0

// @f4 0x14214c8b0
namespace f4m_14214c8b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14214c8b0();
};

int BGSActionData::FUN_14214c8b0() {
    return 0;
}
}   // namespace f4m_14214c8b0

// @f4 0x14214c8c0
namespace f4m_14214c8c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace MatrixPoolImpl {

struct HMatrixConstants
{
    struct ElementsInfo
    {
        uint8_t unknown000[5];
    };
};

struct DataHeader
{
    uint8_t unknown000[0xf];
    uint8_t elementCount;
};

}
}
}

extern const Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementsInfo DAT_143872fd0[];

const Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementsInfo& FUN_14214c8c0(const Scaleform::Render::MatrixPoolImpl::DataHeader* object)
{
    return DAT_143872fd0[object->elementCount & 0xf];
}
}   // namespace f4m_14214c8c0

// @f4 0x14214c8e0
namespace f4m_14214c8e0 {
namespace Scaleform {
namespace Render {
    // src: PC_PDB_2019 0x14214c8e0
    // The destination identifies the event interface. The wrapper's name is uncertain.
    class RenderEvent;
    enum EventType : int;

    class HAL
    {
    public:
        virtual RenderEvent& GetEvent(EventType type);
    };
}
}

Scaleform::Render::RenderEvent& FUN_14214c8e0(Scaleform::Render::HAL* hal,
                                            Scaleform::Render::EventType type)
{
    return hal->HAL::GetEvent(type);
}
}   // namespace f4m_14214c8e0

// @f4 0x14214c8f0
namespace f4m_14214c8f0 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_14214c8f0();
};

// FUN_14214c8f0: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_14214c8f0()
{
    return this->unk20;
}
}   // namespace f4m_14214c8f0

// @f4 0x14214c900
namespace f4m_14214c900 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    void* m108; // +0x108
};


void* FUN_14214c900(Object* apArg1)
{
    return apArg1->m108;
}
}   // namespace f4m_14214c900

// @f4 0x14214c910
namespace f4m_14214c910 {
// src: PC_PDB_2019 0x14214c910

// The Scaleform primitive fill classes are not part of the shared headers, so the part of them
// this accessor needs is declared here.

namespace Scaleform
{
namespace Render
{

// How a primitive fill samples its texture, one byte per stage.
struct ImageFillMode
{
    ImageFillMode(unsigned char fill) : Fill(fill)
    {
    }

    ImageFillMode(const ImageFillMode& other) : Fill(other.Fill)
    {
    }

    unsigned char Fill;
};

// The description a primitive fill was created from: its flags, the number of stages and the
// per-stage fill modes.
struct PrimitiveFillData
{
    unsigned int m_flags;              // 0x00
    unsigned int m_stageCount;         // 0x04
    ImageFillMode m_fillModes[1];      // 0x08
};

class PrimitiveFillManager;

// The reference-counted part every render object carries.
class RefCountBase
{
public:
    virtual void Unk_00();

    unsigned __int64 m_refCount;       // 0x08
};

// A fill description: the data it was built from and the manager that owns it.
class PrimitiveFill : public RefCountBase
{
public:
    ImageFillMode GetFillMode(unsigned int index) const;

    const PrimitiveFillData Data;      // 0x10
    PrimitiveFillManager* pManager;    // 0x38
};

// The fill mode of one stage of the fill.
ImageFillMode PrimitiveFill::GetFillMode(unsigned int index) const
{
    return Data.m_fillModes[index];
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14214c910

// @f4 0x14214c920
namespace f4m_14214c920 {
// src: PC_PDB_2019 0x14214c920

namespace Scaleform
{
    namespace Render
    {
        // The mesh's fill record table: the block, the element count and the capacity.
        struct FillRecordArray
        {
            void* Data;
            size_t Size;
            size_t Capacity;
        };

        // The complex mesh; only the fill record count is read here.
        class ComplexMesh
        {
        public:
            unsigned int GetFillRecordCount() const;

        private:
            uint8_t m_reserved[0xf0];
            FillRecordArray FillRecords;
        };

        // src: PC_PDB_2019 0x14214c920
        unsigned int ComplexMesh::GetFillRecordCount() const
        {
            return static_cast<unsigned int>(FillRecords.Size);
        }
    }
}
}   // namespace f4m_14214c920

// @f4 0x14214c930
namespace f4m_14214c930 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
};


void* FUN_14214c930(Object* apArg1)
{
    return apArg1->mf0;
}
}   // namespace f4m_14214c930

// @f4 0x14214c940
namespace f4m_14214c940 {
// src: PC_PDB_2019 0x14214c940
namespace Scaleform {
namespace Render {

enum DrawModeType {
    DrawMode_Normal
};

enum PrimitiveFillType {
    PrimitiveFill_None
};

// src: PC_PDB_2019 0x14214c940
// Render modifier base: vptr at +0x00, fill flags at +0x08.
class ProfileModifier {
public:
    unsigned int FillFlags; // +0x08

    virtual PrimitiveFillType GetFillType(DrawModeType mode, PrimitiveFillType fill) const;
};

PrimitiveFillType ProfileModifier::GetFillType(DrawModeType, PrimitiveFillType fill) const
{
    return fill;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214c940

// @f4 0x14214c950
namespace f4m_14214c950 {
// src: RTTI — MonitorAPO lives in an anonymous namespace in the game's type info.
namespace {

class MonitorAPO {
public:
    virtual int FUN_14214c950(int value);
};

}

// Hands back the value it was given.
int MonitorAPO::FUN_14214c950(int value)
{
    return value;
}
}   // namespace f4m_14214c950

// @f4 0x14214c960
namespace f4m_14214c960 {
namespace Scaleform
{
// src: RTTI and the layout of the Filter base.
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    int RefCount;
};

class RefCountImpl : public RefCountImplCore
{};

template <class Impl, int Stat>
class RefCountBaseStatImpl : public Impl
{};

template <class Object, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{};

namespace Render
{

// src: reasoned names for the filter dispatch cases.
enum FilterType
{
    Filter_Blur = 0,
    Filter_Shadow = 1,
    Filter_Glow = 2,
    Filter_Bevel = 3,
    Filter_GradientGlow = 4,
    Filter_GradientBevel = 5,
    Filter_Blur_End = Filter_GradientBevel,
    Filter_ColorMatrix = 8,
    Filter_CacheAsBitmap = 9,
    Filter_DisplacementMap = 10
};

// src: PC_PDB_2019 0x14214c960
class Filter : public RefCountBase<Filter, 2>
{
public:
    FilterType GetFilterType() const { return Type; }
    FilterType Type;
    bool Frozen;
};

// src: PC_PDB_2019 0x14214cf50 for the type, reasoned names for the fields.
struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_FilterMask = 0x07,
        Mode_Knockout   = 0x10,
        Mode_Inner      = 0x20,
        Mode_HideObject = 0x40,
        Mode_Highlight  = 0x80
    };

    unsigned int Mode;
    unsigned int Passes;
    float BlurX;
    float BlurY;
};

// src: PC_PDB_2019 0x14214cf50
class BlurFilterImpl : public Filter
{
public:
    const BlurFilterParams& GetParams() const { return Params; }
    BlurFilterParams Params;
};

// src: PC_PDB_2019 0x142327ac0 for the type, reasoned names for the fields.
class DisplacementMapFilter : public Filter
{
public:
    enum DisplacementMode
    {
        DisplacementMode_Wrap   = 0,
        DisplacementMode_Clamp  = 1,
        DisplacementMode_Ignore = 2,
        DisplacementMode_Color  = 3
    };

    void* DisplacementMap;
    float MapPointX;
    float MapPointY;
    unsigned int ComponentX;
    unsigned int ComponentY;
    DisplacementMode Mode;
};

// src: PC_PDB_2019 0x14214c960
namespace D3D1x
{
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class ShaderInterface;
class Texture;
}

template <class FragmentDesc, class VertexDesc, class Uniform, class ShaderInterface, class Texture>
class StaticShaderManager
{
public:
    unsigned int GetFilterPasses(const Filter* filter, unsigned int fillFlags, unsigned int* passes) const;
};

// src: reasoned names for the shader IDs and their option bits.
enum FilterShader
{
    FilterShader_Multiply = 1,
    FilterShader_Knockout = 0x200,
    FilterShader_Box2D = 0x4000,
    FilterShader_ColorMatrix = 0x60000,
    FilterShader_Box = 0x80000,
    FilterShader_BoxFull = FilterShader_Box + FilterShader_Box2D,
    FilterShader_Shadow = 0xa0000,
    FilterShader_ShadowOverlay = 0xa4000,
    FilterShader_BevelKnockout = 0xa8400,
    FilterShader_BevelHighlight = 0xa8800,
    FilterShader_BevelInner = 0xa9000,
    FilterShader_Bevel = 0xaa000,
    FilterShader_ShadowInner = 0xb0000,
    FilterShader_Displacement = 0xc0000,
    FilterShader_DisplacementColor = 0xc0100,
    FilterShader_DisplacementIgnore = 0xc8000
};

// src: reasoned name for the blur area at which separate axis passes are used.
static const float SeparableBlurArea = 12800.0f;

// src: PC_PDB_2019 0x14214c960
template <>
unsigned int StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform,
                                 D3D1x::ShaderInterface, D3D1x::Texture>::GetFilterPasses(
    const Filter* filter, unsigned int fillFlags, unsigned int* passes) const
{
    unsigned int passCount;
    FilterType type = filter->GetFilterType();
    if (type <= Filter_Blur_End)
    {
        const BlurFilterImpl* blurFilter = static_cast<const BlurFilterImpl*>(filter);
        const BlurFilterParams& params = blurFilter->GetParams();
        bool twoPass = false;
        if (params.BlurY * params.BlurX >= SeparableBlurArea)
        {
            passCount = params.Passes * 2;
            twoPass = true;
        }
        else
        {
            passCount = params.Passes;
        }
        unsigned int pass = 0;
        for (; pass < passCount - 1; ++pass)
            passes[pass] = twoPass ? FilterShader_Box : FilterShader_BoxFull;
        switch (static_cast<FilterType>(params.Mode & BlurFilterParams::Mode_FilterMask))
        {
        case Filter_Shadow:
        case Filter_Glow:
        {
            if (params.Mode & BlurFilterParams::Mode_Inner)
            {
                if (params.Mode & (BlurFilterParams::Mode_HideObject | BlurFilterParams::Mode_Knockout))
                    passes[pass] = FilterShader_ShadowInner + FilterShader_Knockout;
                else
                    passes[pass] = FilterShader_ShadowInner;
            }
            else if ((params.Mode & (BlurFilterParams::Mode_HideObject | BlurFilterParams::Mode_Knockout)) == BlurFilterParams::Mode_HideObject)
            {
                passes[pass] = FilterShader_ShadowOverlay;
            }
            else
            {
                passes[pass] = FilterShader_Shadow;
                if (params.Mode & BlurFilterParams::Mode_Knockout)
                    passes[pass] += FilterShader_Knockout;
            }
            if (fillFlags & FilterShader_Multiply)
                passes[pass]++;
            break;
        }
        case Filter_Bevel:
        {
            bool applyKnockout = true;
            if (params.Mode & BlurFilterParams::Mode_Inner)
                passes[pass] = FilterShader_BevelInner;
            else if (params.Mode & BlurFilterParams::Mode_Highlight)
            {
                if (params.Mode & BlurFilterParams::Mode_Knockout)
                {
                    passes[pass] = FilterShader_BevelKnockout;
                    applyKnockout = false;
                }
                else
                    passes[pass] = FilterShader_BevelHighlight;
            }
            else
                passes[pass] = FilterShader_Bevel;
            if (applyKnockout && (params.Mode & BlurFilterParams::Mode_Knockout))
                passes[pass] += FilterShader_Knockout;
            if (fillFlags & FilterShader_Multiply)
                passes[pass]++;
            break;
        }
        default:
        {
            passes[pass] = (twoPass ? 0u : FilterShader_Box2D) + FilterShader_Box;
            if (fillFlags & FilterShader_Multiply)
                passes[pass]++;
            break;
        }
        }
    }
    else if (type == Filter_ColorMatrix)
    {
        passCount = 1;
        passes[0] = FilterShader_ColorMatrix;
        if (fillFlags & FilterShader_Multiply)
            passes[0]++;
    }
    else if (type == Filter_DisplacementMap)
    {
        const DisplacementMapFilter* dmFilter = static_cast<const DisplacementMapFilter*>(filter);
        passes[0] = FilterShader_Displacement;
        passCount = 1;
        switch (dmFilter->Mode)
        {
        case DisplacementMapFilter::DisplacementMode_Ignore:
            passes[0] = FilterShader_DisplacementIgnore;
            break;
        case DisplacementMapFilter::DisplacementMode_Color:
            passes[0] = FilterShader_DisplacementColor;
            break;
        default:
            break;
        }
    }
    else
    {
        passCount = 0;
    }
    return passCount;
}

}
}
}   // namespace f4m_14214c960

// @f4 0x14214cd60
namespace f4m_14214cd60 {
extern bool DAT_14657d429;

namespace Scaleform
{
namespace Render
{
class HAL
{
public:
	virtual ~HAL();
	char pad08[0x328];
};

class PrimitiveFill
{
public:
	char pad00[0x10];
	unsigned int Type;
};

class VertexFormat
{
public:
	char pad00[0x0f];
	unsigned char Flags;
};

class Mesh
{
public:
	VertexFormat* pFormat;
};

class Primitive
{
public:
	struct MeshEntry
	{
		Mesh* pMesh;
	};

	char pad00[0x20];
	PrimitiveFill* pFill;
	char pad28[0x18];
	MeshEntry* MeshesData;
};

namespace D3D1x
{
class ShaderPair
{
public:
	char pad00[0x28];
};

class ShaderManager
{
public:
	virtual ~ShaderManager();
	virtual void Dummy1();
	virtual unsigned int GetMaxUniforms();
	char pad08[0x371c0];
};

class ShaderInterface
{
public:
	char pad00[0x1198];
};
}

template <typename ShaderManager, typename ShaderInterface>
class ShaderHAL : public HAL
{
public:
	const D3D1x::ShaderPair Shader;
	ShaderManager SManager;
	ShaderInterface ShaderData;

	virtual unsigned int GetMaximumBatchCount(Primitive* prim);
};
}
}

// src: PC_PDB_2019 0x14214cd60
template <>
unsigned int Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,
                                          Scaleform::Render::D3D1x::ShaderInterface>::GetMaximumBatchCount(
    Scaleform::Render::Primitive* prim)
{
	if (!prim)
	{
		if (!DAT_14657d429)
		{
			DAT_14657d429 = true;
		}
		return 1;
	}

	PrimitiveFill* fill = prim->pFill;
	unsigned int perBatch = 4;
	if (prim->MeshesData[0].pMesh->pFormat->Flags & 0x10)
	{
		perBatch = 6;
	}

	if (fill)
	{
		unsigned int fillType = fill->Type;
		unsigned char extra;
		if (fillType >= 5 && fillType <= 10)
		{
			extra = (fillType >= 9 && fillType <= 10) ? 2 : 1;
		}
		else
		{
			extra = 0;
		}
		perBatch += extra * 2;
	}

	unsigned int count = SManager.GetMaxUniforms() / perBatch;
	return count > 24 ? 24 : count;
}
}   // namespace f4m_14214cd60

// @f4 0x14214ce00
namespace f4m_14214ce00 {
struct Object;

struct Object
{
    uint8_t pad0[0x386a8];
    unsigned char m386a8; // +0x386a8
};


void* FUN_14214ce00(Object* apArg1)
{
    return &apArg1->m386a8;
}
}   // namespace f4m_14214ce00

// @f4 0x14214ce10
namespace f4m_14214ce10 {
// Object whose 32-bit value lives at offset 0x48.
struct FUN_14214ce10_Object {
    uint8_t reserved[0x48];
    uint32_t value;   // +0x48
};

// Returns the 32-bit value stored at offset 0x48 of the object.
uint32_t FUN_14214ce10(FUN_14214ce10_Object* object) {
    return object->value;
}
}   // namespace f4m_14214ce10

// @f4 0x14214ce20
namespace f4m_14214ce20 {
// src: PC_PDB_2019 0x14214ce20
namespace Scaleform {
namespace Render {
class PrimitiveBatch {
public:
    unsigned int GetMeshCount() const;
};
}
}

unsigned int Scaleform::Render::PrimitiveBatch::GetMeshCount() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace f4m_14214ce20

// @f4 0x14214ce30
namespace f4m_14214ce30 {
// src: PC_PDB_2019 0x14214ce30
namespace Scaleform {
namespace Render {
class PrimitiveBatch {
public:
    unsigned int GetMeshIndex() const;
};
}
}

unsigned int Scaleform::Render::PrimitiveBatch::GetMeshIndex() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x4c);
}
}   // namespace f4m_14214ce30

// @f4 0x14214ce40
namespace f4m_14214ce40 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14214ce40();
};

int BGSActionData::FUN_14214ce40() {
    return 0;
}
}   // namespace f4m_14214ce40

// @f4 0x14214ce50
namespace f4m_14214ce50 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14214ce50();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14214ce50()
{
    return form;
}
}   // namespace f4m_14214ce50

// @f4 0x14214ce60
namespace f4m_14214ce60 {
namespace Scaleform { namespace Render {
namespace D3D1x { class ShaderDesc; class VertexShaderDesc; class Uniform; class ShaderInterface; class Texture; }
template<class Desc,class Vertex,class Uniform,class Interface,class Texture> class StaticShaderManager { public: virtual unsigned int GetNumberOfUniforms() const; };
// src: PC_PDB_2019 0x14214ce60
template<> unsigned int StaticShaderManager<D3D1x::ShaderDesc,D3D1x::VertexShaderDesc,D3D1x::Uniform,D3D1x::ShaderInterface,D3D1x::Texture>::GetNumberOfUniforms() const { return 256; }
} }
}   // namespace f4m_14214ce60

// @f4 0x14214ce70
namespace f4m_14214ce70 {
struct Matrix4_14214ce70
{
    float m[4][4];
};

struct Source_14214ce70
{
    uint8_t unk00[0x28];
    uint8_t* base;                 
};

Matrix4_14214ce70* FUN_14214ce70(Source_14214ce70* source, Matrix4_14214ce70* out)
{
    Matrix4_14214ce70* matrix = (Matrix4_14214ce70*)(source->base + 0x160);
    for (int i = 0; i < 8; ++i)
        ((uint32_t*)out)[i] = ((uint32_t*)matrix)[i];
    return out;
}
}   // namespace f4m_14214ce70

// @f4 0x14214cec0
namespace f4m_14214cec0 {
// FUN_14214cec0: 141 bytes.
// Real name (PC_PDB_2019): Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderPair>::GetParameterStage
// Declaration: unsigned int Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderPair>::GetParameterStage(Scaleform::Render::D3D1x::ShaderPair const& sd, unsigned int var, int index) const
// Decorated: ?GetParameterStage@?$ShaderInterfaceBase@UUniform@D3D1x@Render@Scaleform@@UShaderPair@234@@Render@Scaleform@@QEBAIAEBUShaderPair@D3D1x@23@IH@Z
// Original source file: Scaleform/Render/D3D1x/D3D1x_HAL.cpp
// Tag it: // src: PC_PDB_2019 0x14214cec0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14214cec0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace Scaleform { namespace Render {

namespace D3D1x
{
    struct Uniform {};

    struct VertexShader;
    struct FragShader;

    struct BatchDesc
    {
        char pad0;
        signed char Location;       // +1
        unsigned char Size;         // +2
    };

    struct UniformDesc
    {
        short Location;             // +0
        short pad2;
        unsigned char ElementSize;  // +4
        char pad5;
        short Size;                 // +6
        char pad8[2];
    };

    struct ShaderDesc
    {
        char pad00[0x20];
        UniformDesc* pUniforms;     // 0x20
        BatchDesc* pBatch;          // 0x28
    };

    struct ShaderPair
    {
        const VertexShader* pVS;
        const ShaderDesc* pVDesc;
        const FragShader* pFS;
        const ShaderDesc* pFDesc;
        const void* pVFormat;
    };
}

template <class U, class S>
class ShaderInterfaceBase
{
public:
    unsigned int GetParameterStage(const S& sd, unsigned int var, int index) const;
};

// src: PC_PDB_2019 0x14214cec0
template <>
unsigned int ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::GetParameterStage(const D3D1x::ShaderPair& sd, unsigned int var, int index) const
{
    if (sd.pVDesc->pBatch[var].Location >= 0 && index < sd.pVDesc->pBatch[var].Size)
        return sd.pVDesc->pBatch[var].Size | 0x10000;
    if (sd.pVDesc->pUniforms[var].Location >= 0 && index < sd.pVDesc->pUniforms[var].Size)
        return (sd.pVDesc->pUniforms[var].Size / sd.pVDesc->pUniforms[var].ElementSize) | 0x10000;
    if (sd.pFDesc->pBatch[var].Location >= 0 && index < sd.pFDesc->pBatch[var].Size)
        return sd.pFDesc->pBatch[var].Size | 0x20000;
    if (sd.pFDesc->pUniforms[var].Location >= 0 && index < sd.pFDesc->pUniforms[var].Size)
        return (sd.pFDesc->pUniforms[var].Size / sd.pVDesc->pUniforms[var].ElementSize) | 0x20000;
    return 0;
}
} }
}   // namespace f4m_14214cec0

// @f4 0x14214cf50
namespace f4m_14214cf50 {
struct Obj_14214cf50
{
    char pad[24];
    char f;
    void* FUN_14214cf50();
};

void* Obj_14214cf50::FUN_14214cf50()
{
    return &f;
}
}   // namespace f4m_14214cf50

// @f4 0x14214cf60
namespace f4m_14214cf60 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14214cf60();
};

int BGSActionData::FUN_14214cf60() {
    return 0;
}
}   // namespace f4m_14214cf60

// @f4 0x14214cf70
namespace f4m_14214cf70 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14214cf70();
};

int BGSActionData::FUN_14214cf70() {
    return 0;
}
}   // namespace f4m_14214cf70

// @f4 0x14214cf80
namespace f4m_14214cf80 {
namespace Scaleform {
namespace Render {
namespace D3D1x {
class FenceWrapper;
}
}

// Owning pointer with a plain, non-atomic object field.
template <class T>
class Ptr {
public:
    T* pObject;

    T* GetPtr() const;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214cf80
Scaleform::Render::D3D1x::FenceWrapper*
Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::GetPtr() const
{
    return pObject;
}

// Force the member above to be emitted for the instantiated specialization.
template class Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>;
}   // namespace f4m_14214cf80

// @f4 0x14214cf90
namespace f4m_14214cf90 {
// src: PC_PDB_2019 0x14214cf90

namespace Scaleform {
namespace Render {

class BlendPrimitive {
public:
    // The accessor below only needs the complete pointer type, not the layout.
};

} // namespace Render

template <class T>
class Ptr {
public:
    T* pObject;

    T* GetPtr() const;
};

} // namespace Scaleform

// The stored object pointer is the sole member, so reading it is a single load.
template <class T>
T* Scaleform::Ptr<T>::GetPtr() const
{
    return pObject;
}

// Instantiate the specialization whose accessor this unit contained.
template class Scaleform::Ptr<Scaleform::Render::BlendPrimitive>;
}   // namespace f4m_14214cf90

// @f4 0x14214cfa0
namespace f4m_14214cfa0 {
// src: PC_PDB_2019 0x14214cfa0
// Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::GetPtr() const
struct TextureManager;

struct PtrTextureManager
{
    TextureManager* pObject; // +0x00
};

TextureManager* FUN_14214cfa0(const PtrTextureManager* pThis)
{
    return pThis->pObject;
}
}   // namespace f4m_14214cfa0

// @f4 0x14214cfb0
namespace f4m_14214cfb0 {
namespace Scaleform {
namespace Render {
class FilterPrimitive;
}

template<class T>
class Ptr {
    T* pObject;
public:
    T* GetPtr() const;
};

// src: PC_PDB_2019 0x14214cfb0
template<class T>
T* Ptr<T>::GetPtr() const {
    return pObject;
}
}

template class Scaleform::Ptr<Scaleform::Render::FilterPrimitive>;
}   // namespace f4m_14214cfb0

// @f4 0x14214cfc0
namespace f4m_14214cfc0 {
// src: PC_PDB_2019 0x14214cfc0
// Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::GetPtr() const
// The Ptr class is 8 bytes with a single field at offset 0:
//   Scaleform::Render::D3D1x::TextureManager* pObject;

namespace Scaleform {
namespace Render {
namespace D3D1x {
class TextureManager;
}
}

template <class T>
class Ptr {
public:
    T* pObject;
    T* GetPtr() const;
};

} // namespace Scaleform

Scaleform::Render::D3D1x::TextureManager*
Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::GetPtr() const
{
    return pObject;
}

// Required target symbol for this claim.
void* FUN_14214cfc0(const void* pThis)
{
    return *reinterpret_cast<void* const*>(pThis);
}
}   // namespace f4m_14214cfc0

// @f4 0x14214cfd0
namespace f4m_14214cfd0 {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* FUN_14214cfd0(Object* object)
{
    return &object->unk08;
}
}   // namespace f4m_14214cfd0

// @f4 0x14214cfe0
namespace f4m_14214cfe0 {
namespace Scaleform
{

typedef unsigned char UByte;
typedef unsigned int  UInt32;

namespace Alg
{
    template<typename T>
    inline T Min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template<typename T>
    inline T Max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template<typename T>
    inline T Clamp(T v, T minVal, T maxVal)
    {
        return Max(minVal, Min(v, maxVal));
    }
}

namespace Render
{

// 32-bit color, stored as blue, green, red, alpha bytes.
class Color
{
public:
    Color(const Color& c) { Raw = c.Raw; }

    Color(UByte r, UByte g, UByte b, UByte a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    UByte GetRed() const { return Channels.Red; }
    UByte GetGreen() const { return Channels.Green; }
    UByte GetBlue() const { return Channels.Blue; }
    UByte GetAlpha() const { return Channels.Alpha; }

    void GetRGBAFloat(float* r, float* g, float* b, float* a) const;

    struct ChannelBytes
    {
        UByte Blue;
        UByte Green;
        UByte Red;
        UByte Alpha;
    };

    union
    {
        UInt32       Raw;
        ChannelBytes Channels;
    };
};

// Writes the four channels as floats in 0..1.
// src: PC_PDB_2019 0x14214cfe0
void Color::GetRGBAFloat(float* r, float* g, float* b, float* a) const
{
    *r = (GetRed() == 0) ? 0.0f : (GetRed() / 255.0f);
    *g = (GetGreen() == 0) ? 0.0f : (GetGreen() / 255.0f);
    *b = (GetBlue() == 0) ? 0.0f : (GetBlue() / 255.0f);
    *a = (GetAlpha() == 0) ? 0.0f : (GetAlpha() / 255.0f);
}

}
}
}   // namespace f4m_14214cfe0
