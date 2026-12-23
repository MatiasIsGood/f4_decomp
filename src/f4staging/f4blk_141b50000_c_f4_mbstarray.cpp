// src/f4staging/f4blk_141b50000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141b5c440
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141b5c440 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class layout and virtual slots); members at their offsets
class NiFile
{
public:
	enum OpenMode
	{
	};

	virtual ~NiFile();
	virtual operator bool() const;
	virtual void unknown010();
	virtual unsigned __int64 GetPosition() const;
	virtual void GetBufferInfo(void* aBufferInfo);
	virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);
	virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);
	virtual void Seek(__int64 aPosition, int aOrigin);
	virtual unsigned __int64 GetFileSize() const;

	unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
	{
		unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
		m_uiAbsoluteCurrentPos += uiRead;
		return uiRead;
	}

	unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x8
	unsigned __int64 m_uiBufferAllocSize;      // 0x10
	unsigned __int64 m_uiBufferReadSize;       // 0x18
	unsigned __int64 m_uiPos;                  // 0x20
	unsigned __int64 m_uiCurrentFilePos;       // 0x28
	char* m_pBuffer;                           // 0x30
	unsigned char unknown00038[0x10];          // 0x38 to 0x48
	OpenMode m_eMode;                          // 0x48
	bool m_bGood;                              // 0x4c
};

// src: PDB 1.10.155 (virtual slots); the slots this function calls
class BSFile : public NiFile
{
public:
	virtual bool Open(bool abReadOnly, bool abCreate);
	virtual bool OpenByFilePointer(void* apSystemFile);
	virtual unsigned __int64 GetSize();
	virtual unsigned __int64 ReadString(void* apString, unsigned __int64 auiLength);
	virtual unsigned __int64 ReadString(const void* apString, unsigned __int64 auiLength);
	virtual unsigned __int64 GetLine(char* apBuffer, unsigned __int64 auiMaxLength, wchar_t aeDelimiter);
};

class FileFinder
{
public:
	static NiFile* GetFile(const char* apFileName, NiFile::OpenMode aeMode, unsigned int auiBufferSize);   // src: PC_PDB_2019 0x141b4ef00
};

// src: PDB 1.10.155 (member layout)
class BSHash
{
public:
	enum HASHPROCESS
	{
	};

	BSHash(const char* apString, HASHPROCESS aeProcess);

	unsigned char cLast;      // 0x0
	unsigned char cLast2;     // 0x1
	unsigned char cLength;    // 0x2
	unsigned char cFirst;     // 0x3
	unsigned int iCRC;        // 0x4
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	void push_back(const T& arItem)
	{
		unsigned int uiIndex;
		{
			BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
			uiIndex = AddUninitialized(functor, capacity, sizeof(T));
		}
		new (&static_cast<T*>(data)[uiIndex]) T(arItem);
	}
};

extern BSTArray<BSHash*>* DAT_145c051e0;                       // src: PDB 1.10.155 (ArchiveManager::pInvalidateFileNameHashes)
extern BSTArray<BSHash*>* DAT_145c051e8;                       // src: PDB 1.10.155 (ArchiveManager::pInvalidateDirectoryHashes)

class ArchiveManager
{
public:
	static void LoadInvalidationFile(const char* apFileName);
};

// Reads the invalidation list: lines with a backslash are directory names, the rest file names.
// src: PC_PDB_2019 0x141b5c440
void ArchiveManager::LoadInvalidationFile(const char* apFileName)
{
	if (!apFileName)
		return;
	BSFile* pFile = static_cast<BSFile*>(FileFinder::GetFile(apFileName, static_cast<NiFile::OpenMode>(0), 0x2800));
	if (!pFile)
		return;
	char pstring[260];
	if (pFile->Open(false, false))
	{
		while (pFile->GetLine(pstring, 260, '\r'))
		{
			char c;
			pFile->Read(&c, 1);
			if (strstr(pstring, "\\"))
			{
				if (!DAT_145c051e8)
					DAT_145c051e8 = new (MemoryManager::Instance().Allocate(sizeof(BSTArray<BSHash*>), 0, false)) BSTArray<BSHash*>;
				const char* pName = pstring;
				if (pstring[0] == '\\')
					pName = pstring + 1;
				DAT_145c051e8->push_back(new (MemoryManager::Instance().Allocate(sizeof(BSHash), 0, false)) BSHash(pName, static_cast<BSHash::HASHPROCESS>(1)));
			}
			else
			{
				if (!DAT_145c051e0)
					DAT_145c051e0 = new (MemoryManager::Instance().Allocate(sizeof(BSTArray<BSHash*>), 0, false)) BSTArray<BSHash*>;
				DAT_145c051e0->push_back(new (MemoryManager::Instance().Allocate(sizeof(BSHash), 0, false)) BSHash(pstring, static_cast<BSHash::HASHPROCESS>(0)));
			}
		}
		// Q14: the file is deleted in each branch; one delete after the if gives an rsi/rdi rotation and moves the
		// final mov rcx, pFile.
		delete pFile;
	}
	else
	{
		delete pFile;
	}
}
}   // namespace f4m_141b5c440
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
