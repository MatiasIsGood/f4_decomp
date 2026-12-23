// src/f4staging/f4blk_1419b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419b4280
namespace f4m_1419b4280 {
// src: PC_PDB_2019 0x1419b4280
// hkbFootIkDriverInfo's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return DAT_14382a4d0;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Element1419b4280
{
    uint8_t unk00[0x50];
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkbFootIkDriverInfo : public hkReferencedObject
{
public:
    virtual ~hkbFootIkDriverInfo() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbFootIkDriverInfo) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_1419b4280(unsigned int auiFlags);
    hkArray<Element1419b4280, hkContainerHeapAllocator> m_array;
    uint8_t unk20[0x48 - 0x20];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbFootIkDriverInfo::FUN_1419b4280(unsigned int auiFlags)
{
    this->hkbFootIkDriverInfo::~hkbFootIkDriverInfo();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1419b4280

// @f4 0x1419b45b0
namespace f4m_1419b45b0 {
// src: PC_PDB_2019 0x1419b45b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x1419b45b0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class ArrStr_1419b45b0
{
public:
	hkStringPtr* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrStr_1419b45b0() throw()
	{
		hkStringPtr* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~hkStringPtr();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(hkStringPtr));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_1419b45b0
{
	hkStringPtr m_name;
	ArrStr_1419b45b0 m_items;
};

template void hkArrayUtil::destruct<Elem_1419b45b0>(Elem_1419b45b0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_1419b45b0

// @f4 0x1419b46c0
namespace f4m_1419b46c0 {
// src: PC_PDB_2019 0x1419b46c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkbCharacterStringData {
class FileNameMeshNamePair
{
public:
    FileNameMeshNamePair(hkFinishLoadedObjectFlag);

    hkStringPtr m_fileName;   // 00
    hkStringPtr m_meshName;   // 08
};
}


hkbCharacterStringData::FileNameMeshNamePair::FileNameMeshNamePair(hkFinishLoadedObjectFlag flag)
    : m_fileName(flag), m_meshName(flag)
{
}
}   // namespace f4m_1419b46c0

// @f4 0x1419b46f0
namespace f4m_1419b46f0 {
// src: PC_PDB_2019 0x1419b46f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbCharacterStringData : public hkReferencedObject
{
public:
    hkbCharacterStringData(hkFinishLoadedObjectFlag);

    uint8_t m_skinNames[0x10];   // 10 hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>
    uint8_t m_boneAttachmentNames[0x10];   // 20 hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>
    uint8_t m_animationBundleNameData[0x10];   // 30 hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>
    uint8_t m_animationBundleFilenameData[0x10];   // 40 hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>
    uint8_t m_characterPropertyNames[0x10];   // 50 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_retargetingSkeletonMapperFilenames[0x10];   // 60 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_lodNames[0x10];   // 70 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_mirroredSyncPointSubstringsA[0x10];   // 80 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_mirroredSyncPointSubstringsB[0x10];   // 90 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkStringPtr m_name;   // A0
    hkStringPtr m_rigName;   // A8
    hkStringPtr m_ragdollName;   // B0
    hkStringPtr m_behaviorFilename;   // B8
    hkStringPtr m_luaScriptOnCharacterActivated;   // C0
    hkStringPtr m_luaScriptOnCharacterDeactivated;   // C8
    uint8_t m_luaFiles[0x10];   // D0 hkArray<hkStringPtr,hkContainerHeapAllocator>
};

hkbCharacterStringData::hkbCharacterStringData(hkFinishLoadedObjectFlag flag)
    : m_name(flag), m_rigName(flag), m_ragdollName(flag), m_behaviorFilename(flag), m_luaScriptOnCharacterActivated(flag), m_luaScriptOnCharacterDeactivated(flag)
{
}
}   // namespace f4m_1419b46f0

// @f4 0x1419b4770
namespace f4m_1419b4770 {
// src: PC_PDB_2019 0x1419b4770
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkbCharacterStringData
{
	struct FileNameMeshNamePair
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~FileNameMeshNamePair() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b4770
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b4770
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1419b4770

// @f4 0x1419b4800
namespace f4m_1419b4800 {
// src: PC_PDB_2019 0x1419b4800
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
	{
		T* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~T();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_1419b4800
{
	hkStringPtr m_str;
	hkArrayIn<hkStringPtr, hkContainerHeapAllocator> m_items;
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1419b4800
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<Elem_1419b4800, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace f4m_1419b4800

// @f4 0x1419b4940
namespace f4m_1419b4940 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint64_t unk08;
};

class hkbCharacterStringData : public hkReferencedObject {
public:
    struct FileNameMeshNamePair {
        hkStringPtr m_fileName;
        hkStringPtr m_meshName;
    };

    struct AssetBundle {
        hkStringPtr m_name;
        hkObjArray<hkStringPtr> m_assets;
        __forceinline ~AssetBundle() {}
    };

    hkObjArray<FileNameMeshNamePair> m_deformableSkinNames;
    hkObjArray<FileNameMeshNamePair> m_rigidSkinNames;
    hkObjArray<AssetBundle> m_animationBundleNames;
    hkObjArray<AssetBundle> m_animationBundleFilenames;
    hkObjArray<hkStringPtr> m_characterPropertyNames;
    hkObjArray<hkStringPtr> m_retargetingSkeletonMapperFilenames;
    hkObjArray<hkStringPtr> m_lodNames;
    hkObjArray<hkStringPtr> m_mirroredSyncPointSubstringsA;
    hkObjArray<hkStringPtr> m_mirroredSyncPointSubstringsB;
    hkStringPtr m_name;
    hkStringPtr m_rigName;
    hkStringPtr m_ragdollName;
    hkStringPtr m_ragdollInstanceName;
    hkStringPtr m_behaviorFilename;
    hkStringPtr m_luaScriptOnCharacterActivated;
    hkObjArray<hkStringPtr> m_luaFiles;

};

// src: PC_PDB_2019 0x1419b4940
template <class T>
void instantiateDestructor(T* p) { p->T::~T(); }
template void instantiateDestructor<hkbCharacterStringData>(hkbCharacterStringData*);
}   // namespace f4m_1419b4940
