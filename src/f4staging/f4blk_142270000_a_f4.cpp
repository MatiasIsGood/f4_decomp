// src/f4staging/f4blk_142270000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14227a500
namespace f4m_14227a500 {
namespace Scaleform
{
	class MemoryHeap
	{
	public:
		virtual void v00();
		virtual void v01();
		virtual void v02();
		virtual void v03();
		virtual void v04();
		virtual void v05();
		virtual void v06();
		virtual void v07();
		virtual void v08();
		virtual void v09();
		virtual void v10();
		virtual void v11();
		virtual void Free(void* p);
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;  // Memory::pGlobalHeap

namespace Scaleform
{
	struct Memory
	{
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	struct NewOverrideBase
	{
		void operator delete(void* p) { Memory::Free(p); }
	};

	template <class C> class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		C* pObject;
	};

	struct ArrayDefaultPolicy;
	template <class T, int SID> struct AllocatorLH;
	template <class T> struct RangeData;

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		~ArrayDataBase();

		T*       Data;      // 00
		uint64_t Size;      // 08
		uint64_t Capacity;  // 10
	};

	namespace Render
	{
		namespace Text
		{
			class TextFormat;

			class ParagraphFormat : public NewOverrideBase
			{
			public:
				~ParagraphFormat();
				void Release()
				{
					if (--RefCount == 0)
						delete this;
				}

				uint64_t unk00;     // 00
				int32_t  RefCount;  // 08
			};

			class Paragraph : public NewOverrideBase
			{
			public:
				uint64_t                 unk00;       // 00
				uint64_t                 unk08;       // 08
				uint64_t                 unk10;       // 10
				Ptr<ParagraphFormat>     pFormat;     // 18
				ArrayDataBase<RangeData<Ptr<TextFormat> >, AllocatorLH<RangeData<Ptr<TextFormat> >, 2>, ArrayDefaultPolicy> FormatInfo;  // 20
			};

			class StyledText
			{
			public:
				class ParagraphPtrWrapper
				{
				public:
					~ParagraphPtrWrapper() { delete pPara; }

					Paragraph* pPara;  // 00
				};
			};
		}
	}

	template <class T>
	struct ConstructorMov
	{
		static void DestructArray(T* p, size_t count);
	};

	// src: PC_PDB_2019 0x14227a500
	template <>
	void ConstructorMov<Render::Text::StyledText::ParagraphPtrWrapper>::DestructArray(Render::Text::StyledText::ParagraphPtrWrapper* p, size_t count)
	{
		p += count - 1;
		for (size_t i = 0; i < count; ++i, --p)
			p->~ParagraphPtrWrapper();
	}
}
}   // namespace f4m_14227a500

// @f4 0x14227a8c0
namespace f4m_14227a8c0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000(); virtual void VUnk001(); virtual void VUnk002(); virtual void VUnk003(); virtual void VUnk004();
    virtual void VUnk005(); virtual void VUnk006(); virtual void VUnk007(); virtual void VUnk008(); virtual void VUnk009();
    virtual void* Alloc(size_t size, const void* info);   // 50
    virtual void VUnk011(); virtual void VUnk012(); virtual void VUnk013(); virtual void VUnk014();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);   // 78
};
class RefCountNTSImpl {
public:
    void Release() const;
    void* vtbl;
    int RefCount;
};
template <class C>
class Ptr {
public:
    Ptr& operator=(C& obj) {
        if (pObject)
            pObject->Release();
        pObject = &obj;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
namespace Render { namespace Text {
class Allocator : public RefCountNTSImpl {
public:
    static void* operator new(size_t sz, MemoryHeap* pheap) { return pheap->Alloc(sz, 0); }
    static void operator delete(void*, MemoryHeap*) {}
    Allocator(MemoryHeap* pheap, unsigned char flags = 0);
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};
class StyledText {
public:
    Allocator* GetAllocator() const;
    void* vtbl;          // 00
    int RefCount;        // 08
    mutable Ptr<Allocator> pTextAllocator;   // 10
};
}}
}

using namespace Scaleform;
using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14227a8c0
Allocator* StyledText::GetAllocator() const {
    if (!pTextAllocator.GetPtr()) {
        MemoryHeap* pheap = DAT_146577eb0->GetAllocHeap(this);
        pTextAllocator = *new (pheap) Allocator(pheap);
    }
    return pTextAllocator.GetPtr();
}
}   // namespace f4m_14227a8c0
