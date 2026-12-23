// src/f4staging/f4blk_142350000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14235e790
namespace f4m_14235e790 {
namespace Scaleform {

class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {};

template <class C, int S> class RefCountBase : public RefCountImpl {};

class File : public RefCountBase<File, 2> {};

}

void FUN_14210ebf0(Scaleform::File* apObject);

extern void* DAT_142efff20[];

namespace Scaleform {

class DelegatedFile
{
public:
    DelegatedFile(File* pfile);

    RefCountImplCore kRefCount;
    File* pFile;
};

// src: PC_PDB_2019 0x14235e790
DelegatedFile::DelegatedFile(File* pfile)
{
    *reinterpret_cast<void***>(this) = DAT_142efff20;
    if (pfile)
        FUN_14210ebf0(pfile);
    pFile = pfile;
}

}
}   // namespace f4m_14235e790

// @f4 0x14235e830
namespace f4m_14235e830 {
// src: PC_PDB_2019 0x14235e830

namespace Scaleform
{
	class MemoryHeap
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
		virtual void* Alloc(size_t size, size_t align);
	};

	class RefCountImplCore
	{
	public:
		RefCountImplCore() : RefCount(1) {}
		virtual ~RefCountImplCore();

		volatile int RefCount;  // 08
	};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern const void* DAT_142efffc0[];  // SysFile vftable
extern const void* DAT_142f00060[];  // UnopenedFile vftable

// RefCountImpl::Release
void FUN_14210ec90(Scaleform::RefCountImplCore* object);

namespace Scaleform
{
	// A file object: the reference-counted core whose vftable is replaced by the concrete file class.
	struct FileObject
	{
		void SetVTable(const void* const* table) { *reinterpret_cast<const void* const**>(&core) = table; }

		RefCountImplCore core;  // 00
	};

	// Owning pointer: assigning a new object releases the old one without adding a reference.
	struct FilePtr
	{
		FilePtr& operator=(FileObject& src)
		{
			if (pObject)
				FUN_14210ec90(&pObject->core);
			pObject = &src;
			return *this;
		}

		FileObject* pObject;
	};

	struct SysFile : FileObject
	{
		SysFile();

		FilePtr pFile;  // 10
	};

	inline FileObject* ConstructUnopenedFile(void* memory)
	{
		FileObject* file = static_cast<FileObject*>(memory);
		new (&file->core) RefCountImplCore;
		file->SetVTable(DAT_142f00060);
		return file;
	}

	SysFile::SysFile()
	{
		pFile.pObject = 0;
		SetVTable(DAT_142efffc0);

		void* memory = DAT_146577eb0->Alloc(sizeof(FileObject), 0);
		pFile = *(memory ? ConstructUnopenedFile(memory) : 0);
	}
}
}   // namespace f4m_14235e830
