// src/f4staging/f4blk_141e20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e201f0
namespace f4m_141e201f0 {
class hclClothInstance;
class hclWorld;
class hclOperatorExecutionData;
class hclOperator : public hkReferencedObject {
public:

    virtual hkBool spuSupported(const hclClothInstance*) const = 0;
    virtual unsigned int GetExecutionFlags() const = 0;
    hkStringPtr m_name;
    unsigned int m_type;
};
class hclClothState : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<unsigned int> m_operators;
};
class hclClothData : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<void*> m_simClothDatas,m_bufferDefinitions,m_transformSetDefinitions;
    hkArray<const hclOperator*> m_operators;
    hkArray<const hclClothState*> m_clothStateDatas;
};
class hclClothInstance : public hkReferencedObject {
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
};
class hclOperatorExecutionData {
public:
    float m_timeStep;
    hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};
struct hclClothRunTimeSequence {
    struct Entry {
        Entry() : m_operator(0),m_operatorTypeAndFlags(0) {}
        Entry(const hclOperator* op,const hclClothInstance* instance) : m_operator(op) {
            if(op->spuSupported(instance)) {
                unsigned int type=op->m_type;
                m_operatorTypeAndFlags=(op->GetExecutionFlags()<<16)|type;
            } else m_operatorTypeAndFlags=op->m_type;
        }
        const hclOperator* m_operator;
        unsigned int m_operatorTypeAndFlags;
    };
    hclClothRunTimeSequence(const hclOperatorExecutionData& data);
    Entry m_entries[100];
    unsigned int m_numEntries;
};
// src: PC_PDB_2019 0x141e201f0
hclClothRunTimeSequence::hclClothRunTimeSequence(const hclOperatorExecutionData& data) {
    const hclClothData* clothData=data.m_clothInstance->m_clothData;
    const hclClothState* state=clothData->m_clothStateDatas[data.m_clothInstance->m_currentState];
    m_numEntries=state->m_operators.getSize();
    for(unsigned int i=0;i<m_numEntries;++i) {
        const hclOperator* op=clothData->m_operators[state->m_operators[i]];
        m_entries[i]=Entry(op,data.m_clothInstance);
    }
}
}   // namespace f4m_141e201f0

// @f4 0x141e202f0
namespace f4m_141e202f0 {
// src: PC_PDB_2019 0x141e202f0
struct hclOperatorExecutionData
{
    char data[0x28];
};

struct Head
{
    unsigned char f0;
    unsigned char f1;
    __forceinline Head() : f0(1), f1(8) {}
};

struct StateBase
{
    unsigned char state;
    __forceinline StateBase() : state(1) {}
};

struct Flags
{
    int a : 16;
    int b : 16;
};

struct hclOperatorSequenceJob : Head, StateBase
{
    char pad3;
    Flags flags;
    char pad8[8];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    char pad38[8];
    int f40;
    char pad44[0xc];
    void* m50;

    hclOperatorSequenceJob(const hclOperatorExecutionData& src);
};

hclOperatorSequenceJob::hclOperatorSequenceJob(const hclOperatorExecutionData& src)
{
    flags.a = 0x60;
    flags.b = -1;
    m10 = *(void**)((char*)&src + 0x00);
    m18 = *(void**)((char*)&src + 0x08);
    m20 = *(void**)((char*)&src + 0x10);
    m28 = *(void**)((char*)&src + 0x18);
    m30 = *(void**)((char*)&src + 0x20);
    f40 = -1;
    state = 2;
    void* p = *(void**)((char*)&src + 0x10);
    void* q = *(void**)((char*)p + 0x10);
    void* r = *(void**)((char*)q + 0x10);
    m50 = (void*)((unsigned __int64)r & ~1ui64);
}
}   // namespace f4m_141e202f0

// @f4 0x141e206a0
namespace f4m_141e206a0 {
struct Cls_141e206a0 {
    void* unk00;
    uint32_t unk08;
};

struct Vtbl_141e206a0 {
    uint8_t unk00[0x20];
    void* (*fn20)(void* self, void* out);
    uint32_t (*fn28)(void* self);
};

struct Obj_141e206a0 {
    Vtbl_141e206a0* vtable;
    uint8_t unk08[0x10];
    uint32_t unk18;
};

extern "C" Cls_141e206a0* FUN_141e206a0(Cls_141e206a0* self, Obj_141e206a0* obj)
{
    self->unk00 = obj;
    void* out;
    void* result = obj->vtable->fn20(obj, &out);
    if (*static_cast<uint8_t*>(result) != 0) {
        uint32_t ebx = obj->unk18;
        uint32_t eax = obj->vtable->fn28(obj);
        self->unk08 = (eax << 0x10) | ebx;
    } else {
        self->unk08 = obj->unk18;
    }
    return self;
}
}   // namespace f4m_141e206a0

// @f4 0x141e20720
namespace f4m_141e20720 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_141e20720()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x648);
}
}   // namespace f4m_141e20720

// @f4 0x141e20750
namespace f4m_141e20750 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141e20750(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x648);
    }
}
}   // namespace f4m_141e20750

// @f4 0x141e207d0
namespace f4m_141e207d0 {
class hkMemoryAllocator {
public:
    virtual void v0();
};

class hkCriticalSection {
public:
    hkCriticalSection(int32_t spinCount = 0);
    uint64_t data[5];
};

struct hkSolverAllocatorElement {
    uint64_t unk00;
    uint64_t unk08;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    hkArrayBase(T* buf, int32_t capacity)
        : m_data(buf), m_size(0), m_capacityAndFlags(capacity | 0x80000000) {}
};

class hkSolverAllocator : public hkMemoryAllocator {
public:
    hkSolverAllocator();
    virtual void v0();

    char* m_bufferStart;
    char* m_bufferEnd;
    char* m_currentEnd;
    int32_t m_numAllocatedBlocks;
    uint32_t pad24;
    uint64_t m_peakUse;
    hkArrayBase<hkSolverAllocatorElement> m_freeElems;
    hkSolverAllocatorElement m_elemsBuf[64];
    hkCriticalSection m_criticalSection;
};

// src: PC_PDB_2019 0x141e207d0
hkSolverAllocator::hkSolverAllocator()
    : m_bufferStart(0)
    , m_bufferEnd(0)
    , m_currentEnd(0)
    , m_numAllocatedBlocks(0)
    , m_peakUse(0)
    , m_freeElems(m_elemsBuf, 64)
    , m_criticalSection(0) {
}
}   // namespace f4m_141e207d0

// @f4 0x141e20830
namespace f4m_141e20830 {
struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

class hkCriticalSection
{
public:
	void enter() { EnterCriticalSection(&m_section); }
	void leave() { LeaveCriticalSection(&m_section); }

	CRITICAL_SECTION m_section;
};

class hkCriticalSectionLock
{
public:
	hkCriticalSectionLock(hkCriticalSection* section) : m_section(section) { m_section->enter(); }
	~hkCriticalSectionLock() { m_section->leave(); }

	hkCriticalSection* m_section;
};

struct hkArrayBase
{
	enum
	{
		CAPACITY_MASK = 0x3fffffff,
		FLAG_MASK = 0xc0000000,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};
};

template <typename T, int N>
class hkInplaceArray
{
public:
	void* operator new(size_t, void* p) { return p; }
	void operator delete(void*, void*) {}
	hkInplaceArray() : m_data(m_storage), m_size(0), m_capacityAndFlags(N | hkArrayBase::DONT_DEALLOCATE_FLAG) {}
	void reset()
	{
		m_size = 0;
		m_capacityAndFlags = N | hkArrayBase::DONT_DEALLOCATE_FLAG;
		m_data = m_storage;
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	T m_storage[N];
};

class hkSolverAllocator
{
public:
	struct Element
	{
		char* m_start;
		char* m_end;
	};

	virtual ~hkSolverAllocator();
	void setBuffer(void* vbuffer, int bufferSize);

	char* m_bufferStart;
	char* m_bufferEnd;
	char* m_currentEnd;
	int m_numAllocatedBytes;
	int m_peakUse;
	int m_elementSize;
	hkInplaceArray<Element, 64> m_freeElems;
	hkCriticalSection m_criticalSection;
};

// src: PC_PDB_2019 0x141e20830
void hkSolverAllocator::setBuffer(void* vbuffer, int bufferSize)
{
	hkCriticalSectionLock lock(&m_criticalSection);
	m_freeElems.reset();
	char* buffer = static_cast<char*>(vbuffer);
	if (!buffer)
	{
		bufferSize = 0;
	}
	m_currentEnd = m_bufferStart = buffer;
	m_bufferEnd = buffer + bufferSize;
	m_numAllocatedBytes = 0;
}
}   // namespace f4m_141e20830

// @f4 0x141e208c0
namespace f4m_141e208c0 {
extern "C" void* DAT_142e9b5b8;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);
extern "C" void FUN_14174c980(void* self);

extern "C" void FUN_141e208c0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e9b5b8;
    DeleteCriticalSection(p + 0x440);
    FUN_14174c980(self);
}
}   // namespace f4m_141e208c0

// @f4 0x141e20900
namespace f4m_141e20900 {
int FUN_141e20c40(void* object, uint32_t* size, bool flag);

int FUN_141e20900(void* object, uint32_t size)
{
    if (size != 0)
    {
        uint32_t aligned = (size + 0x7f) & 0xffffff80;
        return FUN_141e20c40(object, &aligned, true);
    }
    return 0;
}
}   // namespace f4m_141e20900

// @f4 0x141e20940
namespace f4m_141e20940 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkSolverAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* address, int size);
};

void FUN_141e20940(hkSolverAllocator* allocator, void* address, int size)
{
    if (address != nullptr && size != 0)
        allocator->unknown020(address, (size + 0x7f) & 0xffffff80);
}
}   // namespace f4m_141e20940

// @f4 0x141e20970
namespace f4m_141e20970 {
void FUN_141e20c40(void*, void*, int);

void FUN_141e20970(void* apArg1, void* apArg2)
{
    FUN_141e20c40(apArg1, apArg2, 0);
}
}   // namespace f4m_141e20970

// @f4 0x141e20980
namespace f4m_141e20980 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(_RTL_CRITICAL_SECTION *);

class hkCriticalSection {
  __declspec(align(8)) char m_section[40];

public:
  void enter() {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
  void leave() {
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
};
class hkCriticalSectionLock {
  hkCriticalSection *m_section;

public:
  hkCriticalSectionLock(hkCriticalSection *section) : m_section(section) {
    section->enter();
  }
  ~hkCriticalSectionLock() { m_section->leave(); }
};

class hkSolverAllocator : public hkMemoryAllocator {
public:
  struct Element {
    char *m_start;
    int m_size;
    char *getEnd() { return m_start + m_size; }
  };
  char *m_bufferStart, *m_bufferEnd, *m_currentEnd;
  int m_numAllocatedBlocks;
  hk_size_t m_peakUse;
  hkArrayBase<Element> m_freeElems;
  Element m_elemsBuf[64];
  hkCriticalSection m_criticalSection;
  virtual void bufFree(void *data, int size);
};

// src: PC_PDB_2019 0x141e20980
void hkSolverAllocator::bufFree(void *data, int size) {
  char *start = static_cast<char *>(data);
  hkCriticalSectionLock lock(&m_criticalSection);
  --m_numAllocatedBlocks;
  if (start + size == m_currentEnd) {
    m_currentEnd -= size;
    while (m_freeElems.getSize() && m_freeElems.back().getEnd() == start) {
      m_currentEnd = m_freeElems.back().m_start;
      m_freeElems.popBack();
    }
  } else if (!m_freeElems.getSize()) {
    Element &e = *m_freeElems.expandByUnchecked(1);
    e.m_start = start;
    e.m_size = size;
  } else {
    int i = m_freeElems.getSize() - 1;
    while (i >= 0 && m_freeElems[i].m_start >= start)
      --i;
    if (i >= 0) {
      Element &previous = m_freeElems[i];
      if (previous.getEnd() == start) {
        previous.m_size += size;
        if (i < m_freeElems.getSize() - 1 &&
            start + size == m_freeElems[i + 1].m_start) {
          previous.m_size += m_freeElems[i + 1].m_size;
          m_freeElems.removeAtAndCopy(i + 1);
        }
        return;
      }
    }
    if (i < m_freeElems.getSize() - 1) {
      Element &next = m_freeElems[i + 1];
      if (next.m_start == start + size) {
        next.m_start = start;
        next.m_size += size;
        return;
      }
    }
    {
      Element e = {start, size};
      m_freeElems.expandByUnchecked(1);
      for (int j = m_freeElems.getSize() - 1; j > i + 1; --j)
        m_freeElems[j] = m_freeElems[j - 1];
      m_freeElems[i + 1] = e;
    }
  }
}
}   // namespace f4m_141e20980

// @f4 0x141e20bc0
namespace f4m_141e20bc0 {
// Base of the Havok memory allocator hierarchy.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// Solver-side allocator: a fixed buffer carved into blocks.
class hkSolverAllocator : public hkMemoryAllocator
{
public:
    bool canAllocSingleBlock(int numBytes);

private:
    char* m_bufferStart;          // +8
    char* m_bufferEnd;            // +16
    char* m_currentEnd;           // +24
    int m_numAllocatedBlocks;     // +32
};

// src: PC_PDB_2019 0x141e20bc0
bool hkSolverAllocator::canAllocSingleBlock(int numBytes)
{
    return numBytes <= (int)(m_bufferEnd - m_bufferStart);
}
}   // namespace f4m_141e20bc0

// @f4 0x141e20be0
namespace f4m_141e20be0 {
void FUN_141e20be0(int64_t argument1,int64_t *argument2)
{
  *argument2 = *(int64_t *)(argument1 + 0x10) - *(int64_t *)(argument1 + 8);
  argument2[3] = *(int64_t *)(argument1 + 0x10) - *(int64_t *)(argument1 + 0x18);
  argument2[1] = *(int64_t *)(argument1 + 0x18) - *(int64_t *)(argument1 + 8);
  argument2[2] = *(int64_t *)(argument1 + 0x28);
  return;
}
}   // namespace f4m_141e20be0

// @f4 0x141e20c20
namespace f4m_141e20c20 {
struct BufferState_141e20c20
{
    uint64_t unk00;
    uint64_t begin;     
    uint64_t unk10;
    uint64_t end;       
    uint64_t unk20;
    uint64_t length;    
};

void FUN_141e20c20(BufferState_141e20c20* state)
{
    state->length = state->end - state->begin;
}
}   // namespace f4m_141e20c20

// @f4 0x141e20c40
namespace f4m_141e20c40 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// Havok 2014.1 hkSolverAllocator.h
class hkSolverAllocator : public hkMemoryAllocator
{
public:
    hkSolverAllocator();
    void setBuffer(void* buffer, int bufferSize);
    virtual ~hkSolverAllocator();

    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int num);

    bool canAllocSingleBlock(int numBytes);

    struct Element
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        char* getEnd() { return m_start + m_size; }
        char* m_start;
        int m_size;
    };

    int getBufferSize() const { return int(m_bufferEnd - m_bufferStart); }

    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const;
    virtual int getAllocatedSize(const void* obj, int nbytes) const { return nbytes; }

    virtual void resetPeakMemoryStatistics();

public:
    char* m_bufferStart;
    char* m_bufferEnd;
    char* m_currentEnd;
    int m_numAllocatedBlocks;
    hk_size_t m_peakUse;

    hkArrayBase<Element> m_freeElems;
    Element m_elemsBuf[64];
    mutable hkCriticalSection m_criticalSection;

private:
    void* allocate(int& numBytesIn, bool useExactSize);
};

// src: PC_PDB_2019 0x141e20c40
void* hkSolverAllocator::allocate(int& numBytesIn, bool useExactSize)
{
    hkCriticalSectionLock lock(&m_criticalSection);
    const int numBytes = numBytesIn;
    int bestSize = 0x7ffffff;
    int bestIndex = -1;
    if (m_numAllocatedBlocks + 1 >= 2 * m_freeElems.getCapacity() - m_freeElems.getSize())
    {
        return 0;
    }

    for (int i = m_freeElems.getSize() - 1; i >= 0; i--)
    {
        int size = m_freeElems[i].m_size;
        if (size >= numBytes && size < bestSize)
        {
            bestSize = size;
            bestIndex = i;
        }
    }

    char* result;
    if (bestIndex >= 0)
    {
        Element& e = m_freeElems[bestIndex];
        result = e.m_start;
        if ((useExactSize && bestSize != numBytes) || (2 * bestSize > 3 * numBytes && numBytes > 1024))
        {
            e.m_size -= numBytes;
            e.m_start = result + numBytes;
        }
        else
        {
            numBytesIn = m_freeElems[bestIndex].m_size;
            m_freeElems.removeAtAndCopy(bestIndex);
        }
    }
    else
    {
        if (int(m_bufferEnd - m_currentEnd) < numBytes)
        {
            return 0;
        }
        result = m_currentEnd;
        m_currentEnd = result + numBytes;
        numBytesIn = numBytes;
    }

    m_numAllocatedBlocks++;
    hk_size_t use = m_currentEnd - m_bufferStart;
    if (use > m_peakUse)
    {
        m_peakUse = use;
    }
    return result;
}
}   // namespace f4m_141e20c40

// @f4 0x141e20e30
namespace f4m_141e20e30 {
void FUN_141e208c0(void*);

void* FUN_141e20e30(void* apArg1)
{
    FUN_141e208c0(apArg1);
    return apArg1;
}
}   // namespace f4m_141e20e30

// @f4 0x141e20ea0
namespace f4m_141e20ea0 {
// Returns the third integer argument.
int FUN_141e20ea0(int a, int b, int c) {
    return c;
}
}   // namespace f4m_141e20ea0

// @f4 0x141e20eb0
namespace f4m_141e20eb0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int FUN_141e20eb0(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141e20eb0

// @f4 0x141e20ec0
namespace f4m_141e20ec0 {
class hkSolverAllocator
{
public:
    struct Element
    {
        char* m_start;
        int m_size;

        char* getEnd();
    };
};

// One past the last byte of the element's block.
// src: PC_PDB_2019 0x141e20ec0
char* hkSolverAllocator::Element::getEnd()
{
    return m_start + m_size;
}
}   // namespace f4m_141e20ec0

// @f4 0x141e20ed0
namespace f4m_141e20ed0 {
namespace hkSolverAllocator {
struct Element {
    int unk00;
};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int popBack(int numToRemove);
};

template <typename T>
int hkArrayBase<T>::popBack(int numToRemove) {
    return m_size;
}

// src: PC_PDB_2019 0x141e20ed0
template int hkArrayBase<hkSolverAllocator::Element>::popBack(int numToRemove);
}   // namespace f4m_141e20ed0

// @f4 0x141e20ee0
namespace f4m_141e20ee0 {
namespace hkSolverAllocator
{
    struct Element
    {
        int value;
    };
}

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x141e20ee0
template <typename T>
void hkArrayBase<T>::popBack(int numToRemove)
{
    m_size -= numToRemove;
}

template class hkArrayBase<hkSolverAllocator::Element>;
}   // namespace f4m_141e20ee0

// @f4 0x141e20ef0
namespace f4m_141e20ef0 {
namespace hkMemUtil
{
    // Copies forward in 8-byte words; safe for overlapping ranges when dst is below src.
    inline void memCpy8(void* dst, const void* src, int nbytes)
    {
        int64_t* d = (int64_t*)dst;
        const int64_t* s = (const int64_t*)src;
        for (int i = 0, j = 0; i < nbytes; i += sizeof(int64_t), j++)
            d[j] = s[j];
    }
}

class hkSolverAllocator
{
public:
    struct Element
    {
        int64_t m_start;
        int64_t m_size;
    };
};

template <typename T>
class hkArrayBase
{
public:
    void removeAtAndCopy(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141e20ef0
template <>
void hkArrayBase<hkSolverAllocator::Element>::removeAtAndCopy(int index)
{
    m_size--;
    hkMemUtil::memCpy8(m_data + index, m_data + index + 1, (m_size - index) * sizeof(hkSolverAllocator::Element));
}
}   // namespace f4m_141e20ef0

// @f4 0x141e20f40
namespace f4m_141e20f40 {
struct HkSolverAllocatorElement
{
    char* m_start; // 0x00
    int m_size;    // 0x08
};

class HkArrayBaseElement
{
public:
    HkSolverAllocatorElement* m_data; // 0x00
    int m_size;                       // 0x08
    int m_capacityAndFlags;           // 0x0c
};

// src: PC_PDB_2019 0x141e20f40
void FUN_141e20f40(HkArrayBaseElement* apThis, HkSolverAllocatorElement* apPtr, int aiSize, int aiCapacity)
{
    apThis->m_data = apPtr;
    apThis->m_size = aiSize;
    apThis->m_capacityAndFlags = aiCapacity | static_cast<int>(0x80000000u);
}
}   // namespace f4m_141e20f40

// @f4 0x141e20f60
namespace f4m_141e20f60 {
class hkMemoryAllocator
{
public:
    virtual void* allocatorFn0();
    virtual void* blockAlloc(int nbytes);
};

struct hkThreadMemory : hkMemoryAllocator
{
    struct FreeList
    {
        void* m_blocks;
        int m_numBlocks;
    };

    hkMemoryAllocator* m_memory;
    int m_maxNumElemsOnFreeList;
    FreeList m_free_list[17];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];

    virtual void* blockAlloc(int nbytes);

protected:
    void* onRowEmpty(int row);
};

// src: PC_PDB_2019 0x141e20f60
void* hkThreadMemory::blockAlloc(int nbytes)
{
    if (nbytes <= 640)
    {
        __int64 rowIndex = (nbytes + 15) >> 4;
        int row = m_small_size_to_row_lut[rowIndex];
        FreeList& list = m_free_list[row];
        if (list.m_blocks)
        {
            void* block = list.m_blocks;
            --list.m_numBlocks;
            list.m_blocks = *(void**)block;
            return block;
        }
        return onRowEmpty(row);
    }
    return m_memory->blockAlloc(nbytes);
}
}   // namespace f4m_141e20f60

// @f4 0x141e20fc0
namespace f4m_141e20fc0 {
typedef uint64_t vfunc_t(...);

class hkThreadMemory;
class hkThreadMemory {
public:
    virtual void blockFree(void * p, int nbytes);
protected:
    void onRowFull(int, void *);
};

// src: PC_PDB_2019 0x141e20fc0
void hkThreadMemory::blockFree(void * p, int nbytes)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)p;
    int v1;

    if (a1 == (uint8_t *)0x0) {
        return;
    }
    if (nbytes <= 0x280) {
        v1 = (int64_t)(char)self[((int64_t)(nbytes + 0xf) >> 4) + 0x16c];
        if (*(int *)(self + (v1 + 2) * 0x10) >= *(int *)(self + 0x10)) {
            ((hkThreadMemory *)(self))->onRowFull((int)(char)self[((int64_t)(nbytes + 0xf) >> 4) + 0x16c], (void *)(a1));
            return;
        }
        *(int *)(self + v1 * 0x10 + 0x20) = *(int *)(self + v1 * 0x10 + 0x20) + 1;
        *(uint64_t *)a1 = *(uint64_t *)(self + v1 * 0x10 + 0x18);
        *(uint8_t **)(self + v1 * 0x10 + 0x18) = a1;
        return;
    }

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 8) + 0x10)))(*(int64_t **)(self + 8));
    return;
}
}   // namespace f4m_141e20fc0
