// src/f4staging/f4blk_141cd0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141cd4b70
namespace f4m_141cd4b70 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    bool DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count != 0;
    }

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }

    NiObject* Clone();
};

class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_ptr(nullptr) {}

    NiPointer& operator=(T* fresh)
    {
        T* old = m_ptr;
        if (old != fresh)
        {
            if (fresh)
                fresh->IncRefCount();
            m_ptr = fresh;
            if (old && !old->DecRefCount())
                old->DeleteThis();
        }
        return *this;
    }

    T* operator->() const
    {
        return m_ptr;
    }

private:
    T* m_ptr;
};

class BSGeometrySegmentData : public NiObject
{
};

class BSGeometry : public NiObject
{
public:
    __declspec(nothrow) BSGeometry();

protected:
    unsigned char m_padding[344 - 16];
    unsigned char ucType;

private:
    unsigned char m_tail[352 - 345];
};

class BSTriShape : public BSGeometry
{
public:
    __declspec(nothrow) BSTriShape();
    void CopyMembers(BSTriShape* clone, NiCloningProcess& kCloning);

private:
    unsigned char m_padding[368 - 352];
};

class BSSubIndexTriShape : public BSTriShape
{
public:
    BSSubIndexTriShape()
        : spSegmentData(), pCustomIndexBuffer(nullptr), uiNumCustomIndices(0)
    {
        ucType = 8;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiPointer<BSGeometrySegmentData> spSegmentData;
    void* pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
    unsigned char m_padding[12];
};

static_assert(sizeof(BSSubIndexTriShape) == 400, "layout");

// src: PC_PDB_2019 0x141cd4b70
NiObject* BSSubIndexTriShape::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSSubIndexTriShape* clone = new BSSubIndexTriShape;
    BSTriShape::CopyMembers(clone, kCloning);
    clone->spSegmentData = static_cast<BSGeometrySegmentData*>(spSegmentData->Clone());
    return clone;
}
}   // namespace f4m_141cd4b70

// @f4 0x141cd4f20
namespace f4m_141cd4f20 {
// src: PC_PDB_2019 0x141cd4f20
//
// Builds an indexed triangle shape: the base shape takes the vertex data, then the segment records
// are carved out of the engine heap and the custom-index members are cleared.

extern "C" char DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
protected:
	static void UpdateInitState(char* pBuffer, unsigned int* puiFence);

public:
	void* Allocate(unsigned __int64 size, unsigned int align, bool zeroed);

	// Carves a block for one engine object out of the shared heap.
	static void* AllocateBlock(unsigned __int64 size)
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
	}
};

class BSTriShape
{
public:
	BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc,
			   unsigned int auiVertexCount, unsigned int auiTriangleCount);

	virtual void BaseVirtual();

protected:
	unsigned char m_pad0[0x150];	// 0x000
	unsigned char m_ucField158;		// 0x158
	unsigned char m_pad1[0x17];		// 0x159
};

class BSGeometrySegmentData
{
public:
	BSGeometrySegmentData(unsigned int auiTriangleCount, unsigned int auiSegmentCount);

	static void* operator new(size_t size)
	{
		return MemoryManager::AllocateBlock(size);
	}

	static void operator delete(void* pMem)
	{
	}

	void AddRef()
	{
		_InterlockedIncrement(&m_refCount);
	}

private:
	unsigned char m_pad0[8];	// 0x00
	long m_refCount;				// 0x08
	unsigned char m_pad1[0x34];	// 0x0C
};

template <class T>
class NiPointer
{
public:
	NiPointer() { }

	NiPointer& operator=(T* pObject)
	{
		m_pObject = pObject;
		if (pObject != NULL)
			pObject->AddRef();
		return *this;
	}

private:
	T* m_pObject;	// 0x00
};

class BSSubIndexTriShape : public BSTriShape
{
public:
	BSSubIndexTriShape(void* apRendererData, unsigned __int64 auiVertexDesc,
					   unsigned int auiVertexCount, unsigned int auiTriangleCount,
					   unsigned int auiSegmentCount);

	virtual void ShapeVirtual();

private:
	NiPointer<BSGeometrySegmentData> spSegmentData;	// 0x170
	void* pCustomIndexBuffer;						// 0x178
	unsigned int uiNumCustomIndices;				// 0x180
	unsigned char m_pad[0x0C];						// 0x184
};

BSSubIndexTriShape::BSSubIndexTriShape(void* apRendererData, unsigned __int64 auiVertexDesc,
									   unsigned int auiVertexCount, unsigned int auiTriangleCount,
									   unsigned int auiSegmentCount)
	: BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount)
{
	spSegmentData = new BSGeometrySegmentData(auiSegmentCount, auiTriangleCount);
	pCustomIndexBuffer = NULL;
	uiNumCustomIndices = 0;
	m_ucField158 = 8;
}


}   // namespace f4m_141cd4f20
