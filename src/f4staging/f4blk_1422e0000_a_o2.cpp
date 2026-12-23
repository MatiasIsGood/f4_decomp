// src/f4staging/f4blk_1422e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422ea800
namespace f4m_1422ea800 {
// src: PC_PDB_2019 0x1422ea800

// The Scaleform draw-text manager and the pieces its constructor initialises are not part of the
// shared headers, so the shapes this constructor touches are declared here.

namespace Scaleform
{

class MemoryHeap;

template <typename T>
class Ptr
{
public:
    Ptr() : m_ptr(0) {}
    Ptr(T* p) : m_ptr(p) {}

    T* m_ptr;  // 0x00
};

namespace Render
{

class TreeRoot;

namespace Text
{
class Allocator;
}

namespace ContextImpl
{

// The render context the manager draws through; only its size and its heap-taking constructor
// matter here.
class Context
{
public:
    Context(MemoryHeap* p);

    void* m_data[34];  // 0x00: opaque render state
};

template <typename T>
class DisplayHandle
{
public:
    DisplayHandle(T* p = 0) : m_root(p) {}

    T* m_root;  // 0x00
};

}  // namespace ContextImpl
}  // namespace Render

namespace GFx
{

class StateBagImpl;
class MovieDef;
class FontManager;
class FontManagerStates;
class ResourceWeakLib;
class LoaderImpl;

class DrawTextManager
{
public:
    class TextParams
    {
    public:
        TextParams();

        unsigned char m_size[40];  // 0x00
    };
};

class DrawTextManagerImpl
{
public:
    DrawTextManagerImpl();

    Ptr<Render::TreeRoot> pRootNode;                        // 0x00
    Ptr<StateBagImpl> pStateBag;                            // 0x08
    Ptr<MovieDef> pMovieDef;                                // 0x10
    Ptr<Render::Text::Allocator> pTextAllocator;            // 0x18
    Ptr<FontManager> pFontManager;                          // 0x20
    Ptr<FontManagerStates> pFontStates;                     // 0x28
    Ptr<ResourceWeakLib> pWeakLib;                          // 0x30
    DrawTextManager::TextParams DefaultTextParams;          // 0x38
    Ptr<LoaderImpl> pLoaderImpl;                            // 0x60
    unsigned char RTFlags;                                  // 0x68
    Render::ContextImpl::Context RenderContext;             // 0x70
    Render::ContextImpl::DisplayHandle<Render::TreeRoot> DispHandle;  // 0x180
};

}  // namespace GFx
}  // namespace Scaleform

// The heap the render context allocates through.
extern Scaleform::MemoryHeap* DAT_146577eb0;

Scaleform::GFx::DrawTextManagerImpl::DrawTextManagerImpl()
    : pRootNode(0),
      pStateBag(0),
      pMovieDef(0),
      pTextAllocator(0),
      pFontManager(0),
      pFontStates(0),
      pWeakLib(0),
      DefaultTextParams(),
      pLoaderImpl(0),
      RTFlags(0),
      RenderContext(DAT_146577eb0),
      DispHandle(0)
{
}
}   // namespace f4m_1422ea800

// @f4 0x1422ea870
namespace f4m_1422ea870 {
namespace Scaleform {

class String {
public:
    void* pData;

    String();
    void operator=(const char* str);
};

namespace Render {

class Color {
public:
    union {
        uint32_t Raw;
        struct {
            uint8_t Blue;
            uint8_t Green;
            uint8_t Red;
            uint8_t Alpha;
        } Channels;
    };

    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }
};

} // namespace Render

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left = 0,
        Align_Right = 1,
        Align_Center = 2,
        Align_Justify = 3
    };
    enum VAlignment {
        VAlign_Top = 0,
        VAlign_Center = 1,
        VAlign_Bottom = 2
    };
    enum FontStyle {
        Normal = 0,
        Bold = 1,
        Italic = 2,
        BoldItalic = 3
    };
};

class DrawTextManager {
public:
    struct TextParams {
        Scaleform::Render::Color TextColor;
        Scaleform::GFx::DrawText::Alignment HAlignment;
        Scaleform::GFx::DrawText::VAlignment VAlignment;
        Scaleform::GFx::DrawText::FontStyle FontStyle;
        float FontSize;
        Scaleform::String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;

        TextParams();
    };
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ea870
Scaleform::GFx::DrawTextManager::TextParams::TextParams()
{
    TextColor = Scaleform::Render::Color(0, 0, 0, 255);
    HAlignment = Scaleform::GFx::DrawText::Align_Left;
    VAlignment = Scaleform::GFx::DrawText::VAlign_Top;
    FontStyle = Scaleform::GFx::DrawText::Normal;
    FontSize = 12.0f;
    FontName = "Times New Roman";
    Underline = false;
    Multiline = true;
    WordWrap = true;
}
}   // namespace f4m_1422ea870

// @f4 0x1422ea930
namespace f4m_1422ea930 {
extern uint8_t DAT_142ee86b0[];
extern uint8_t DAT_142ee8530[];

void FUN_14210eae0(void* obj);
void FUN_14210ecb0(void* obj);
void FUN_142141350(void* obj);
void FUN_1421ceb60(void* container, uint64_t depth, uint64_t flags);

namespace Scaleform {
namespace GFx {

class DrawTextImpl {
public:
    virtual ~DrawTextImpl();

    uint8_t pad08[0x8];
    void* pDrawTextCtxt;
    void* pTextNode;
    void* pHeap;
};

uint32_t FUN_1422eb860(const DrawTextImpl* obj);

// src: PC_PDB_2019 0x1422ea930
DrawTextImpl::~DrawTextImpl()
{
    *reinterpret_cast<void**>(this) = DAT_142ee86b0;
    uint32_t depth = FUN_1422eb860(this);
    if (depth != 0xFFFFFFFFu) {
        void* context = pDrawTextCtxt;
        void* container = *reinterpret_cast<void**>(static_cast<uint8_t*>(context) + 0x18);
        FUN_1421ceb60(*reinterpret_cast<void**>(container), depth, 1u);
    }
    void* node = pTextNode;
    if (node) {
        if (--*reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8) == 0) {
            FUN_142141350(node);
        }
    }
    void* context = pDrawTextCtxt;
    if (context) {
        FUN_14210ecb0(context);
    }
    *reinterpret_cast<void**>(this) = DAT_142ee8530;
    FUN_14210eae0(this);
}

}
}
}   // namespace f4m_1422ea930

// @f4 0x1422ea9a0
namespace f4m_1422ea9a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    Object3* m20; // +0x20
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
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142ee8680[];
extern unsigned char DAT_142ee8688[];
void FUN_14210eae0(Object*);
void FUN_1422eaa10(void*);

void FUN_1422ea9a0(Object* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142ee8680;
    apArg1->m10 = DAT_142ee8688;
    if (value != 0)
    {
        FUN_1422eaa10(value);
        DAT_146577eb0->vf12(value);
    }
    apArg1->m20->vf8();
    apArg1->m10 = DAT_142eae6e8;
    FUN_14210eae0(apArg1);
}
}   // namespace f4m_1422ea9a0

// @f4 0x1422eaa10
namespace f4m_1422eaa10 {
namespace Scaleform
{
	// Memory heap; only the free slot is used here.
	class MemoryHeap
	{
	public:
		virtual void Slot00() throw();
		virtual void Slot01() throw();
		virtual void Slot02() throw();
		virtual void Slot03() throw();
		virtual void Slot04() throw();
		virtual void Slot05() throw();
		virtual void Slot06() throw();
		virtual void Slot07() throw();
		virtual void Slot08() throw();
		virtual void Slot09() throw();
		virtual void Slot10() throw();
		virtual void Slot11() throw();
		virtual void Free(void* p) throw();
	};
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
	// Thread-safe reference count with a virtual destructor.
	class RefCountVImpl
	{
	public:
		// Scaleform::RefCountVImpl::Release
		void FUN_14210ec90() throw();

		void Release()
		{
			FUN_14210ec90();
		}
	};

	// Reference count for objects used from one thread.
	class RefCountNTSImpl
	{
	public:
		// Scaleform::RefCountNTSImpl::Release
		void FUN_14210ecb0() throw();

		void Release()
		{
			FUN_14210ecb0();
		}
	};

	template <class T>
	class Ptr
	{
	public:
		T* pObject;

		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}

		void Clear()
		{
			if (pObject)
				pObject->Release();
			pObject = 0;
		}
	};

	// Reference-counted string; the low two bits of the data pointer hold the heap type.
	class String
	{
	public:
		struct DataDesc
		{
			unsigned __int64 Size;	// 00
			long RefCount;			// 08
		};

		unsigned __int64 HeapTypeBits;

		DataDesc* GetData() const
		{
			return reinterpret_cast<DataDesc*>(HeapTypeBits & ~3ull);
		}

		~String()
		{
			DataDesc* data = GetData();
			if (_InterlockedDecrement(&data->RefCount) == 0)
				DAT_146577eb0->Free(data);
		}
	};

	namespace Render
	{
		namespace ContextImpl
		{
			// Node shared with the render thread.
			class Entry
			{
			public:
				void* pContext;				// 00
				unsigned __int64 RefCount;	// 08

				// Scaleform::Render::ContextImpl::Entry::destroyHelper
				void FUN_142141350() throw();

				void Release()
				{
					if (--RefCount == 0)
						FUN_142141350();
				}
			};

			class Context
			{
			public:
				unsigned __int64 State[0x110 / 8];

				// Scaleform::Render::ContextImpl::Context::Shutdown
				void FUN_142140f40(bool waitFlag) throw();
				// Scaleform::Render::ContextImpl::Context::~Context
				void FUN_14213e5a0() throw();
			};

			// Shared handle data of a render-thread object.
			class HandleData : public RefCountVImpl
			{
			};

			class RTHandle
			{
			public:
				HandleData* pData;

				void Clear()
				{
					if (pData)
						pData->Release();
					pData = 0;
				}

				// Scaleform::Render::ContextImpl::RTHandle::~RTHandle
				void FUN_14213e7f0() throw();
			};
		}

		class TreeRoot : public ContextImpl::Entry
		{
		};

		namespace Text
		{
			class Allocator : public RefCountNTSImpl
			{
			};
		}
	}

	namespace GFx
	{
		class StateBagImpl : public RefCountVImpl
		{
		};

		// Movie definition; released as a Resource.
		class MovieDef
		{
		public:
			// Scaleform::GFx::Resource::Release
			void FUN_142128e20() throw();

			void Release()
			{
				FUN_142128e20();
			}
		};

		class FontManager : public RefCountVImpl
		{
		};

		class FontManagerStates : public RefCountNTSImpl
		{
		};

		class ResourceWeakLib : public RefCountVImpl
		{
		};

		class LoaderImpl : public RefCountVImpl
		{
		};

		// Text formatting used when a call gives none.
		struct TextParams
		{
			unsigned TextColor;		// 00
			int HAlignment;			// 04
			int VAlignment;			// 08
			int FontStyle;			// 0C
			float FontSize;			// 10
			char pad14[0x04];
			String FontName;		// 18
			bool Underline;			// 20
			bool Multiline;			// 21
			bool WordWrap;			// 22
			int Leading;			// 24
		};

		class DrawTextManagerImpl
		{
		public:
			Ptr<Render::TreeRoot> pRootNode;				// 000
			Ptr<StateBagImpl> pStateBag;					// 008
			Ptr<MovieDef> pMovieDef;						// 010
			Ptr<Render::Text::Allocator> pTextAllocator;	// 018
			Ptr<FontManager> pFontManager;					// 020
			Ptr<FontManagerStates> pFontStates;				// 028
			Ptr<ResourceWeakLib> pWeakLib;					// 030
			TextParams DefaultTextParams;					// 038
			Ptr<LoaderImpl> pLoaderImpl;					// 060
			unsigned char RTFlags;							// 068
			Render::ContextImpl::Context RenderContext;		// 070
			Render::ContextImpl::RTHandle DispHandle;		// 180

			~DrawTextManagerImpl() throw();
		};
	}
}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1422eaa10
DrawTextManagerImpl::~DrawTextManagerImpl() throw()
{
	DispHandle.Clear();
	pRootNode.Clear();
	RenderContext.FUN_142140f40(true);
	DispHandle.FUN_14213e7f0();
	RenderContext.FUN_14213e5a0();
}
}   // namespace f4m_1422eaa10

// @f4 0x1422eabc0
namespace f4m_1422eabc0 {
// src: PC_PDB_2019 0x1422eabc0
namespace Scaleform
{
	namespace GFx
	{
		class ResourceWeakLib;
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ResourceWeakLib>;
}
}   // namespace f4m_1422eabc0

// @f4 0x1422eac00
namespace f4m_1422eac00 {
// Scaleform::Ptr<Scaleform::Render::TreeText> const& Scaleform::Ptr<Scaleform::Render::TreeText>::operator=(Scaleform::Render::TreeText& src)
// src: PC_PDB_2019 0x1422eac00
namespace Scaleform { namespace Render {

class ContextImpl
{
public:
    class Entry
    {
    public:
        void* pad;
        __int64 RefCount;
        void Release()
        {
            if (--RefCount == 0)
                destroyHelper();
        }
    protected:
        void destroyHelper();
    };
};

class TreeText : public ContextImpl::Entry
{
};

}

struct Ptr_1422eac00
{
    Render::TreeText* pObject;
    const Ptr_1422eac00& FUN_1422eac00(Render::TreeText& src);
};

const Ptr_1422eac00& Ptr_1422eac00::FUN_1422eac00(Render::TreeText& src)
{
    if (pObject)
        pObject->Release();
    pObject = &src;
    return *this;
}

}
}   // namespace f4m_1422eac00

// @f4 0x1422eac50
namespace f4m_1422eac50 {
namespace Scaleform {

class String {
public:
    void operator=(const String& src);

    void* pData;
};

namespace Render {

class Color {
public:
    union {
        uint32_t Raw;
        struct {
            uint8_t Blue;
            uint8_t Green;
            uint8_t Red;
            uint8_t Alpha;
        } Channels;
    };
};

}

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment {
        VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle {
        Normal,
        Bold,
        Italic,
        BoldItalic
    };
};

class DrawTextManager {
public:
    struct TextParams {
        TextParams& operator=(const TextParams& other);

        Render::Color TextColor;           // 00
        DrawText::Alignment HAlignment;    // 04
        DrawText::VAlignment VAlignment;   // 08
        DrawText::FontStyle FontStyle;     // 0C
        float FontSize;                    // 10
        String FontName;                   // 18
        bool Underline;                    // 20
        bool Multiline;                    // 21
        bool WordWrap;                     // 22
    };
};

// src: PC_PDB_2019 0x1422eac50
DrawTextManager::TextParams& DrawTextManager::TextParams::operator=(const TextParams& other)
{
    TextColor = other.TextColor;
    HAlignment = other.HAlignment;
    VAlignment = other.VAlignment;
    FontStyle = other.FontStyle;
    FontSize = other.FontSize;
    FontName = other.FontName;
    Underline = other.Underline;
    Multiline = other.Multiline;
    WordWrap = other.WordWrap;
    return *this;
}

}
}
}   // namespace f4m_1422eac50

// @f4 0x1422eacd0
namespace f4m_1422eacd0 {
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
void FUN_14210eae0(void*, int);

void* FUN_1422eacd0(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eacd0

// @f4 0x1422ead10
namespace f4m_1422ead10 {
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
void FUN_14210eae0(void*, int);

void* FUN_1422ead10(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422ead10

// @f4 0x1422ead50
namespace f4m_1422ead50 {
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
void FUN_14210eae0(void*, int);

void* FUN_1422ead50(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422ead50

// @f4 0x1422ead90
namespace f4m_1422ead90 {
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
extern unsigned char DAT_142ee8530[];
void FUN_14210eae0(Object*, int);

void* FUN_1422ead90(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee8530;
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422ead90

// @f4 0x1422eade0
namespace f4m_1422eade0 {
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
void FUN_1422ea930(void*, int);

void* FUN_1422eade0(void* apArg1, int apArg2)
{
    FUN_1422ea930(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eade0

// @f4 0x1422eae20
namespace f4m_1422eae20 {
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
void FUN_1422ea9a0(void*, int);

void* FUN_1422eae20(void* apArg1, int apArg2)
{
    FUN_1422ea9a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eae20

// @f4 0x1422eae60
namespace f4m_1422eae60 {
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
void FUN_1422eaa10(void*, int);

void* FUN_1422eae60(void* apArg1, int apArg2)
{
    FUN_1422eaa10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eae60

// @f4 0x1422eaea0
namespace f4m_1422eaea0 {
extern void FUN_14213f0f0(uint64_t);
extern uint64_t FUN_14213fb20(uint64_t);

void FUN_1422eaea0(int64_t argument1,char argument2)
{
  char value1;

  if (argument2 != '\0') {
    value1 = (char)FUN_14213fb20((uint64_t)(*(int64_t *)(argument1 + 0x18) + 0x70));
    if (value1 == '\0') {
      return;
    }
  }
  FUN_14213f0f0((uint64_t)(*(int64_t *)(argument1 + 0x18) + 0x70));
  return;
}
}   // namespace f4m_1422eaea0

// @f4 0x1422eafc0
namespace f4m_1422eafc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f1de0(void*);

void FUN_1422eafc0(Object* apArg1)
{
    FUN_1423f1de0(apArg1->m18);
}
}   // namespace f4m_1422eafc0

// @f4 0x1422eafd0
namespace f4m_1422eafd0 {
namespace Scaleform {
class MemoryHeap {
public:
    struct HeapDesc {
        HeapDesc(unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena)
            : Flags(flags), MinAlign(minAlign), Granularity(granularity), Reserve(reserve), Threshold(threshold), Limit(limit), HeapId(heapId), Arena(arena) {}
        unsigned Flags;
        size_t MinAlign, Granularity, Reserve, Threshold, Limit, HeapId, Arena;
    };
    virtual ~MemoryHeap();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    MemoryHeap* CreateHeap(const char* name, unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena);
};
}

// src: PC_PDB_2019 0x1422eafd0
Scaleform::MemoryHeap* Scaleform::MemoryHeap::CreateHeap(const char* name, unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena) {
    HeapDesc desc(flags, minAlign, granularity, reserve, threshold, limit, heapId, arena);
    return CreateHeap(name, desc);
}
}   // namespace f4m_1422eafd0
