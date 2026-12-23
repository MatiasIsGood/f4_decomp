// src/f4staging/f4blk_1423a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1423ae590
namespace f4m_1423ae590 {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 (the global heap pointer at 0x146577eb0)
extern "C" MemoryHeap* DAT_146577eb0;

// src: reasoned (Scaleform::MemoryHeap; the v-table slot at +0x60 frees)
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* apMemory);   // v-table +0x60
};

// The CharRef array member (ArrayLH<CharRef,2>); its base dtor is out of line.
// src: traced callee 0x1422fe250
extern "C" void FUN_1422fe250(void* apThis);

class CharRefArray {
public:
    uint8_t m_pad000[24];

    ~CharRefArray() { FUN_1422fe250(this); }
};

// A refcounted string block: the count sits at +0x08.
// src: reasoned (Scaleform::StringData)
class StringData {
public:
    uint8_t m_pad000[8];
    long m_refCount;   // +0x08
};

// StringLH: the data pointer's low two bits are flags.
// src: reasoned (Scaleform::StringLH)
class StringLH {
public:
    uintptr_t m_pData;   // +0x00

    ~StringLH()
    {
        StringData* pData = (StringData*)(m_pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&pData->m_refCount) == 0)
            DAT_146577eb0->Free(pData);
    }
};

// src: PC_PDB_2019 (Scaleform::NewOverrideBase<325>)
template <int N>
class NewOverrideBase {
public:
    static void operator delete(void* apMemory)
    {
        DAT_146577eb0->Free(apMemory);
    }
};

namespace GFx {

// src: PC_PDB_2019 0x1423ae590 (Scaleform::GFx::StaticTextSnapshotData)
//
// The destructor is **non-virtual**: a virtual one makes MSVC store the v-table
// pointer at the top of the destructor, which the game's deleting destructor
// does not have.  `NewOverrideBase<325>`'s inline operator delete is what turns
// the trailing `if (flags & 1)` into the heap's virtual Free, not `??3`.
class StaticTextSnapshotData : public NewOverrideBase<325> {
public:
    ~StaticTextSnapshotData() {}

    CharRefArray StaticTextCharRefs;   // +0x00
    StringLH SnapshotString;           // +0x18
    uint32_t SelectColor;              // +0x20
};

}
}

// Emit the scalar deleting destructor through an inline delete expression.
// Taking the thunk's address keeps it a COMDAT, so the checker's size rule
// selects the one 86-byte deleting destructor.
inline void ForceSnapshotDelete(Scaleform::GFx::StaticTextSnapshotData* apObject)
{
    delete apObject;
}

typedef void (*SnapshotDeleteFn)(Scaleform::GFx::StaticTextSnapshotData*);
SnapshotDeleteFn g_pSnapshotDelete = &ForceSnapshotDelete;
}   // namespace f4m_1423ae590

// @f4 0x1423aeef0
namespace f4m_1423aeef0 {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order; MSVC places the two Alloc overloads in reverse order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

	extern MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			void Release()
			{
				if (_InterlockedDecrement(&RefCount) == 0)
					DAT_146577eb0->Free(this);
			}

			UPInt Size;
			volatile long RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		String();
		~String() { GetData()->Release(); }

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	template <class T, int SID> struct AllocatorLH
	{
	};

	struct ArrayDefaultPolicy
	{
		UPInt Capacity;
	};

	template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
	{
		ArrayDataBase();
		~ArrayDataBase();

		T* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	namespace GFx
	{
		class StaticTextSnapshotData
		{
		public:
			struct CharRef;

			ArrayDataBase<CharRef, AllocatorLH<CharRef, 2>, ArrayDefaultPolicy> SnapshotChars;
			String SnapshotString;
			void* pUnk20;
		};

		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					class Object;
				}
			}
		}
	}

	// Scaleform::GFx::AS3::Instances::fl::Object::~Object (no name in the index yet)
	void FUN_14206c290(GFx::AS3::Instances::fl::Object* apObject);

	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					class __declspec(novtable) Object
					{
					public:
						Object();
						virtual ~Object() { FUN_14206c290(this); }

						static void operator delete(void* p) { DAT_146577eb0->Free(p); }

						char pad08[0x40 - 0x8];
					};
				}

				namespace fl_text
				{
					// src: PC_PDB_2019 0x1423aeef0 (Scaleform 4 AS3_Obj_Text_All.cpp); the scalar deleting destructor
					class TextSnapshot : public fl::Object
					{
					public:
						StaticTextSnapshotData SnapshotData;
					};
				}
			}
		}
	}
}

inline void* FUN_keep_TextSnapshot(void* apMemory)
{
	return ::new (apMemory) Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot;
}
extern void* (*const keep_TextSnapshot)(void*) = &FUN_keep_TextSnapshot;
}   // namespace f4m_1423aeef0
