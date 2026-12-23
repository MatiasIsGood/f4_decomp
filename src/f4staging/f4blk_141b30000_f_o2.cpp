// src/f4staging/f4blk_141b30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141b3f180
namespace f4m_141b3f180 {
extern void* DAT_142e0f118[];

void** FUN_141b3f180(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142e0f118;
	return apThis;
}
}   // namespace f4m_141b3f180

// @f4 0x141b3f1a0
namespace f4m_141b3f1a0 {
// src: RTTI
class NiBinaryStream
{
public:
    NiBinaryStream() {}
    virtual ~NiBinaryStream();

    void FUN_141b3f1a0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiBinaryStream::FUN_141b3f1a0()
{
    this->NiBinaryStream::NiBinaryStream();
}
}   // namespace f4m_141b3f1a0

// @f4 0x141b3f1c0
namespace f4m_141b3f1c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_141b3f1c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141b3f1c0

// @f4 0x141b3f1d0
namespace f4m_141b3f1d0 {
// src: REASONED clears the selected fields in the output object.
void ClearOutputFieldsAt0And8And10And18And20And28(const void*, uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
}
}   // namespace f4m_141b3f1d0

// @f4 0x141b3f1f0
namespace f4m_141b3f1f0 {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual size_t DoRead(void* pvBuffer, size_t uiBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t uiBytes);

    size_t Read(void* pvBuffer, size_t uiBytes)
    {
        size_t uiRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    size_t GetLine(char* pBuffer, size_t uiMaxBytes);

    size_t m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 0x141b3f1f0
size_t NiBinaryStream::GetLine(char* pBuffer, size_t uiMaxBytes)
{
    size_t uiBytesRead = 0;
    size_t i = 0;
    while (i + 1 < uiMaxBytes) {
        char c;
        size_t uiRead = Read(&c, 1);
        uiBytesRead += uiRead;
        if (uiRead != 1 || c == '\n')
            break;
        if (c != '\r')
            pBuffer[i++] = c;
    }
    pBuffer[i] = 0;
    return uiBytesRead;
}
}   // namespace f4m_141b3f1f0

// @f4 0x141b3f290
namespace f4m_141b3f290 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);

int64_t FUN_141b3f290(int64_t *argument1,char *argument2)



{

  char value1;

  int64_t value2;

  int64_t value3;

  

  value3 = 0;

  value1 = *argument2;

  while( true ) {

    if (value1 == '\0') {

      return value3;

    }

    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(1));

    argument2 = argument2 + 1;

    argument1[1] = argument1[1] + value2;

    if (value2 != 1) break;

    value3 = value3 + 1;

    value1 = *argument2;

  }

  return value3;

}
}   // namespace f4m_141b3f290

// @f4 0x141b3f2f0
namespace f4m_141b3f2f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiBinaryStream@@)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream() {}
};

// src: RTTI (slot 0 of NiBinaryStream's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBinaryStream* object, unsigned int flags)
{
    object->NiBinaryStream::~NiBinaryStream();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b3f2f0

// @f4 0x141b3f3e0
namespace f4m_141b3f3e0 {
// Does nothing (an empty override or callback).
void FUN_141b3f3e0()
{
}
}   // namespace f4m_141b3f3e0

// @f4 0x141b3f3f0
namespace f4m_141b3f3f0 {
// src: PDB 1.10.155
class NiAllocator
{
public:
    virtual void Destructor();
    virtual void* Allocate(unsigned __int64* puiSize, unsigned __int64* puiAlignment,
                           int eEventType, bool bAssertOnFailure, const char* pcFile,
                           int iLine, const char* pcFunction);
    virtual void Deallocate(void* pvMemory, int eEventType, unsigned __int64 uiSize);
    virtual void* Reallocate(void* pvMemory, unsigned __int64* puiNewSize,
                             unsigned __int64* puiAlignment, int eEventType,
                             bool bAssertOnFailure, unsigned __int64 uiSize,
                             const char* pcFile, int iLine, const char* pcFunction);
    virtual void* AllocateExternal(unsigned __int64* puiSize, unsigned __int64* puiAlignment,
                                   int eEventType, bool bAssertOnFailure, const char* pcFile,
                                   int iLine, const char* pcFunction);
    virtual void DeallocateExternal(void* pvMemory, int eEventType, unsigned __int64 uiSize);
    virtual void* ReallocateExternal(void* pvMemory, unsigned __int64* puiNewSize,
                                     unsigned __int64* puiAlignment, int eEventType,
                                     bool bAssertOnFailure, unsigned __int64 uiSize,
                                     const char* pcFile, int iLine, const char* pcFunction);
    virtual void Initialize();
    virtual void Shutdown();
    virtual bool VerifyAddress(const void* pvMemory);  // vftable +0x48
};

// src: PDB 1.10.155
class NiMemManager
{
public:
    NiAllocator* m_pkAllocator;  // 0x00
};

extern NiMemManager* DAT_145b67290;  // NiMemManager::ms_pkMemManager

// src: PDB 1.10.155
bool FUN_141b3f3f0(const void* pvMemory)  // NiMemManager::VerifyAddress
{
    return DAT_145b67290->m_pkAllocator->VerifyAddress(pvMemory);
}
}   // namespace f4m_141b3f3f0

// @f4 0x141b3f410
namespace f4m_141b3f410 {
void *FUN_141b3f410(void *object) {
  *reinterpret_cast<uint64_t *>(object) = 0;
  return object;
}
}   // namespace f4m_141b3f410

// @f4 0x141b3f420
namespace f4m_141b3f420 {
extern void* DAT_145b673b8;

void* FUN_141b3f420()
{
    return DAT_145b673b8;
}
}   // namespace f4m_141b3f420

// @f4 0x141b3f430
namespace f4m_141b3f430 {
struct DispatchObject141b3f430 { const void* dispatch; };
extern const char DAT_142e0f1b8[];

DispatchObject141b3f430* FUN_141b3f430(DispatchObject141b3f430* self)
{
    self->dispatch = DAT_142e0f1b8;
    return self;
}
}   // namespace f4m_141b3f430

// @f4 0x141b3f450
namespace f4m_141b3f450 {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void FUN_141b3f450();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::FUN_141b3f450()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace f4m_141b3f450

// @f4 0x141b3f470
namespace f4m_141b3f470 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// The CRT memset linked into the game.
void FUN_142936d38(void* destination, int value, size_t size);

inline void EnsureHeap141b3f470()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
}

// Stand-in for BSNiAllocator.
struct NiAllocator141b3f470 {
    void* FUN_141b3f470(size_t& size, uint32_t& alignment, uint32_t eventType);
};

// src: RTTI - BSNiAllocator, virtual function slot 1 (Allocate): zeroed memory from the game heap, aligned for
// aligned-allocation events (7).
void* NiAllocator141b3f470::FUN_141b3f470(size_t& size, uint32_t& alignment, uint32_t eventType)
{
    void* memory;
    if (eventType == 7)
    {
        EnsureHeap141b3f470();
        memory = FUN_141b0efd0(DAT_1438cc980, size, alignment, true);
    }
    else
    {
        EnsureHeap141b3f470();
        memory = FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
    FUN_142936d38(memory, 0, size);
    return memory;
}
}   // namespace f4m_141b3f470

// @f4 0x141b3f500
namespace f4m_141b3f500 {
extern char DAT_1438cc980[];      // cbuffer
extern uint32_t DAT_1438cce00;    // uiinitFence

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

enum NiMemEventType { NI_UNKNOWN = 0, NI_ALIGNED_DEALLOC = 10 };

class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned __int64 stSizeInBytes, NiMemEventType eEventType);
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes);
};

class BSNiAllocator : public NiAllocator
{
public:
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes);
};

// src: PC_PDB_2019 0x141b3f500
void BSNiAllocator::Deallocate(void* pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes)
{
    if (eEventType == 10)
        MemoryManager::GetSingleton().Deallocate(pvMemory, true);
    else
        MemoryManager::GetSingleton().Deallocate(pvMemory, false);
}
}   // namespace f4m_141b3f500

// @f4 0x141b3f570
namespace f4m_141b3f570 {
// src: PC_PDB_2019 0x141b3f570 (function name, parameter names)
// src: PDB 1.10.155 (class, method, parameter and enumerator names, slots)

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Reallocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics. Reallocate is protected (its decorated name in the shared map
// says so), so the Gamebryo allocator that calls it is a friend.
class MemoryManager
{
    friend class BSNiAllocator;

public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    void* Reallocate(void* apOldMem, unsigned __int64 auiNewSize, unsigned int auiAlignment, bool abAlignmentRequired);
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the enumerators)
enum NiMemEventType
{
    NI_UNKNOWN = 0,
    NI_OPER_NEW = 1,
    NI_OPER_NEW_ARRAY = 2,
    NI_OPER_DELETE = 3,
    NI_OPER_DELETE_ARRAY = 4,
    NI_MALLOC = 5,
    NI_REALLOC = 6,
    NI_ALIGNEDMALLOC = 7,
    NI_ALIGNEDREALLOC = 8,
    NI_FREE = 9,
    NI_ALIGNEDFREE = 10,
    NI_EXTERNAL_MALLOC = 11,
    NI_EXTERNAL_REALLOC = 12,
    NI_EXTERNAL_ALIGNEDMALLOC = 13,
    NI_EXTERNAL_ALGINEDREALLOC = 14,
    NI_EXTERNAL_FREE = 15,
    NI_EXTERNAL_ALIGNEDFREE = 0x10
};

// src: PDB 1.10.155 (slots 0-3)
class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned __int64&, unsigned __int64&, NiMemEventType, bool, const char*, int,
                           const char*) = 0;
    virtual void Deallocate(void*, NiMemEventType, unsigned __int64) = 0;
    virtual void* Reallocate(void*, unsigned __int64&, unsigned __int64&, NiMemEventType, bool, unsigned __int64,
                             const char*, int, const char*) = 0;
};

class BSNiAllocator : public NiAllocator
{
public:
    virtual void* Reallocate(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment,
                             NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate,
                             unsigned __int64 stSizeCurrent, const char* pcFile, int iLine, const char* pcFunction);
};

// Reallocates through the game's memory manager: aligned when Gamebryo asks for an aligned reallocation, otherwise
// with the default alignment.
void* BSNiAllocator::Reallocate(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment,
                                NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate,
                                unsigned __int64 stSizeCurrent, const char* pcFile, int iLine, const char* pcFunction)
{
    if (eEventType == NI_ALIGNEDREALLOC)
        return MemoryManager::Instance().Reallocate(pvMemory, stSizeInBytes, static_cast<unsigned int>(stAlignment), true);
    return MemoryManager::Instance().Reallocate(pvMemory, stSizeInBytes, 0, false);
}
}   // namespace f4m_141b3f570

// @f4 0x141b3f610
namespace f4m_141b3f610 {
// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// Brings the memory manager up the first time it is used.  src: reasoned name
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// Allocates a block from the memory manager.  src: reasoned name
extern "C" void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name — allocates a zeroed block for the caller, aligned for the
// aligned-allocation request type.
void* FUN_141b3f610(void* unused, size_t* pSize, uint32_t* pAlignment, uint32_t type)
{
    void* memory;

    if (type == 0xd)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        memory = FUN_141b0efd0(DAT_1438cc980, *pSize, *pAlignment, true);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        memory = FUN_141b0efd0(DAT_1438cc980, *pSize, 0, false);
    }

    memset(memory, 0, *pSize);
    return memory;
}
}   // namespace f4m_141b3f610

// @f4 0x141b3f6a0
namespace f4m_141b3f6a0 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}
enum NiMemEventType { NI_UNKNOWN, NI_OPER_NEW, NI_OPER_NEW_ARRAY, NI_OPER_DELETE, NI_OPER_DELETE_ARRAY, NI_MALLOC, NI_REALLOC, NI_FREE, NI_CALLOC, NI_ALIGNEDMALLOC, NI_ALIGNEDREALLOC, NI_ALIGNEDFREE, NI_EXTERNALALLOC, NI_EXTERNALFREE, NI_EXT14, NI_EXT15, NI_ALIGNEDEXTERNALFREE };
class BSNiAllocator {
public:
    virtual void DeallocateExternal(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
};

// src: PC_PDB_2019 0x141b3f6a0
void BSNiAllocator::DeallocateExternal(void* pvMemory, NiMemEventType eEventType, size_t) {
    if (eEventType == NI_ALIGNEDEXTERNALFREE)
        GetMemoryManager().Deallocate(pvMemory, true);
    else
        GetMemoryManager().Deallocate(pvMemory, false);
}
}   // namespace f4m_141b3f6a0

// @f4 0x141b3f710
namespace f4m_141b3f710 {
enum NiMemEventType
{
    NI_UNKNOWN = 0,
    NI_EXTERNAL_ALIGNEDREALLOC = 14
};

struct MemoryManager
{
    static void FUN_141b0f450(MemoryManager* manager, int32_t* initState);
    void* FUN_141b0f230(void* memory, uint64_t size, uint32_t alignment, bool alignmentRequired);
};

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSNiAllocator
{
public:
    virtual void* ReallocateExternal(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, char const* pcFile, int iLine, char const* pcFunction);
};

// src: PC_PDB_2019 0x141b3f710
void* BSNiAllocator::ReallocateExternal(void* pvMemory, unsigned __int64& stSizeInBytes, unsigned __int64& stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, char const* pcFile, int iLine, char const* pcFunction)
{
    if (eEventType == NI_EXTERNAL_ALIGNEDREALLOC)
        return GetMemoryManager().FUN_141b0f230(pvMemory, stSizeInBytes, (uint32_t)stAlignment, true);
    return GetMemoryManager().FUN_141b0f230(pvMemory, stSizeInBytes, 0, false);
}
}   // namespace f4m_141b3f710

// @f4 0x141b3f7b0
namespace f4m_141b3f7b0 {
class BSNiAllocator;

void FUN_141b3f7b0(BSNiAllocator*)
{
}
}   // namespace f4m_141b3f7b0

// @f4 0x141b3f7c0
namespace f4m_141b3f7c0 {
class BSNiAllocator;

void FUN_141b3f7c0(BSNiAllocator*)
{
}
}   // namespace f4m_141b3f7c0

// @f4 0x141b3f7d0
namespace f4m_141b3f7d0 {
class BSNiAllocator;

bool FUN_141b3f7d0(const BSNiAllocator*)
{
    return true;
}
}   // namespace f4m_141b3f7d0

// @f4 0x141b3f7e0
namespace f4m_141b3f7e0 {
struct DispatchObject141b3f7e0 { const void* dispatch; };
extern const char DAT_142e0f158[];

DispatchObject141b3f7e0* FUN_141b3f7e0(DispatchObject141b3f7e0* self)
{
    self->dispatch = DAT_142e0f158;
    return self;
}
}   // namespace f4m_141b3f7e0

// @f4 0x141b3f7f0
namespace f4m_141b3f7f0 {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void FUN_141b3f7f0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::FUN_141b3f7f0()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace f4m_141b3f7f0

// @f4 0x141b3f800
namespace f4m_141b3f800 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (.?AVBSNiAllocator@@)
class BSNiAllocator : public NiAllocator {
public:
    virtual ~BSNiAllocator() {}
};

// src: RTTI (slot 0 of BSNiAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNiAllocator* object, unsigned int flags)
{
    object->BSNiAllocator::~BSNiAllocator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b3f800

// @f4 0x141b3f850
namespace f4m_141b3f850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (slot 0 of NiAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiAllocator* object, unsigned int flags)
{
    object->NiAllocator::~NiAllocator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b3f850

// @f4 0x141b3f8a0
namespace f4m_141b3f8a0 {
void FUN_141b0f230(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_141b3f8a0(void* first, void* second, void* third, void* fourth)
{
    FUN_141b0f230(first, second, third, fourth, 1);
}
}   // namespace f4m_141b3f8a0

// @f4 0x141b3f8c0
namespace f4m_141b3f8c0 {
// src: PC_PDB_2019 0x141b3f8c0
struct NiAllocator {
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned long long& rstSize);
    virtual void Deallocate(void* pvMem);
};

struct NiStandardAllocator : public NiAllocator {
    NiStandardAllocator() {}
    virtual ~NiStandardAllocator();
    virtual void* Allocate(unsigned long long& rstSize);
    virtual void Deallocate(void* pvMem);
};

struct MemoryManager {
protected:
    static void UpdateInitState(char* apName, unsigned int* apState);
    friend struct NiInitOptions;
public:
    void* Allocate(unsigned long long aSize, unsigned int aAlign, bool abAlignedAlloc);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct NiInitOptions {
    NiAllocator* m_pkAllocator;
    bool m_bAllocatedInternally;

    NiInitOptions();
};

NiInitOptions::NiInitOptions()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    }
    void* pMem = DAT_1438cc980.Allocate(8, 0, false);
    m_pkAllocator = new (pMem) NiStandardAllocator();
    m_bAllocatedInternally = true;
}
}   // namespace f4m_141b3f8c0

// @f4 0x141b3f930
namespace f4m_141b3f930 {
// src: reasoned; a pointer with an ownership flag
struct Owner_141b3f930 {
    void* object;  // 00
    bool owns;     // 08
};

// src: reasoned; holds the object without owning it and returns the holder. Name unknown.
Owner_141b3f930* FUN_141b3f930(Owner_141b3f930* holder, void* object)
{
    holder->object = object;
    holder->owns = false;
    return holder;
}
}   // namespace f4m_141b3f930

// @f4 0x141b3f950
namespace f4m_141b3f950 {
class Object_141b3f950 {
public:
    virtual void DeletingDestructor(unsigned int flags);
};

// src: reasoned; a pointer with an ownership flag
struct Owner_141b3f950 {
    Object_141b3f950* object;  // 00
    bool owns;                 // 08
};

// src: reasoned; deletes the held object when the holder owns it. Name unknown.
void FUN_141b3f950(const Owner_141b3f950* holder)
{
    if (holder->owns) {
        Object_141b3f950* object = holder->object;
        if (object) {
            object->DeletingDestructor(1);
        }
    }
}
}   // namespace f4m_141b3f950

// @f4 0x141b3f980
namespace f4m_141b3f980 {
__int64 FUN_141b3f980(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141b3f980

// @f4 0x141b3f990
namespace f4m_141b3f990 {
struct DispatchObject141b3f990 { const void* dispatch; };
extern const char DAT_142e0f218[];

DispatchObject141b3f990* FUN_141b3f990(DispatchObject141b3f990* self)
{
    self->dispatch = DAT_142e0f218;
    return self;
}
}   // namespace f4m_141b3f990

// @f4 0x141b3f9a0
namespace f4m_141b3f9a0 {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void FUN_141b3f9a0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::FUN_141b3f9a0()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace f4m_141b3f9a0

// @f4 0x141b3f9b0
namespace f4m_141b3f9b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (.?AVNiStandardAllocator@@)
class NiStandardAllocator : public NiAllocator {
public:
    virtual ~NiStandardAllocator() {}
};

// src: RTTI (slot 0 of NiStandardAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiStandardAllocator* object, unsigned int flags)
{
    object->NiStandardAllocator::~NiStandardAllocator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b3f9b0

// @f4 0x141b3fb20
namespace f4m_141b3fb20 {
extern "C" void FUN_141b411d0();
extern "C" void FUN_141b3f950(void* self);
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_145b673b0;
extern "C" void* DAT_145b672a8;
extern "C" uint8_t DAT_145b673b4;
extern "C" void* DAT_145b673b8;
extern "C" uint8_t DAT_145b673b5;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145b67330[];

extern "C" void FUN_141b3fb20()
{
    uint32_t i = 0;
    if (DAT_145b673b0 > 0) {
        do {
            reinterpret_cast<void(*)()>(DAT_145b67330[i])();
            ++i;
        } while (i < DAT_145b673b0);
    }
    void* fn = DAT_145b672a8;
    if (fn != nullptr) {
        reinterpret_cast<void(*)()>(fn)();
    }
    FUN_141b411d0();
    if (DAT_145b673b4 != 0) {
        void* ptr = DAT_145b673b8;
        if (ptr != nullptr) {
            FUN_141b3f950(ptr);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        }
    }
    DAT_145b673b5 = 0;
}
}   // namespace f4m_141b3fb20

// @f4 0x141b3fbd0
namespace f4m_141b3fbd0 {
extern void* DAT_145b672a0;
extern void* DAT_145b672a8;

void FUN_141b3fbd0(void* value, void* value2)
{
    DAT_145b672a0 = value;
    DAT_145b672a8 = value2;
}
}   // namespace f4m_141b3fbd0

// @f4 0x141b3fbf0
namespace f4m_141b3fbf0 {
typedef void (*Callback)();

extern Callback DAT_145b672b0[16];
extern void* DAT_145b67330[16];
extern uint32_t DAT_145b673b0;
extern char DAT_145b673b5;

void FUN_141b3fbf0(Callback callback, void* context)
{
    DAT_145b672b0[DAT_145b673b0] = callback;
    DAT_145b67330[DAT_145b673b0] = context;
    ++DAT_145b673b0;
    if (DAT_145b673b5)
        callback();
}
}   // namespace f4m_141b3fbf0

// @f4 0x141b3fc30
namespace f4m_141b3fc30 {
// src: PC_PDB_2019 (class name and RemoveLibrary)
class NiStaticDataManager {
public:
    typedef void (*InitFunction)();
    typedef void (*ShutdownFunction)();

    static void RemoveLibrary(InitFunction pfnInit, ShutdownFunction pfnShutdown);
};

// The registered libraries: init and shutdown functions in parallel, their count, and whether shutdown has started.
// Reasoned names.
extern NiStaticDataManager::InitFunction DAT_145b672b0[16];
extern NiStaticDataManager::ShutdownFunction DAT_145b67330[16];
extern unsigned int DAT_145b673b0;
extern bool DAT_145b673b5;

// src: PC_PDB_2019 0x141b3fc30
void NiStaticDataManager::RemoveLibrary(InitFunction pfnInit, ShutdownFunction pfnShutdown)
{
    unsigned int i;
    for (i = 0; i < DAT_145b673b0; i++) {
        if (DAT_145b672b0[i] == pfnInit && DAT_145b67330[i] == pfnShutdown) {
            break;
        }
    }

    if (DAT_145b673b5) {
        pfnShutdown();
    }

    for (; i < DAT_145b673b0 - 1; i++) {
        DAT_145b672b0[i] = DAT_145b672b0[i + 1];
        DAT_145b67330[i] = DAT_145b67330[i + 1];
    }
    DAT_145b673b0--;
}
}   // namespace f4m_141b3fc30

// @f4 0x141b3fd10
namespace f4m_141b3fd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b3f950(void*, int);

void* FUN_141b3fd10(void* apArg1, int apArg2)
{
    FUN_141b3f950(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b3fd10

// @f4 0x141b3fd70
namespace f4m_141b3fd70 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	volatile unsigned char uc;
	char pad0d[0x103];
	volatile unsigned char u110;
};
extern void* DAT_142e0f270[];

Object* FUN_141b3fd70(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142e0f270;
	apThis->uc = 0;
	apThis->u110 = 0;
	return apThis;
}
}   // namespace f4m_141b3fd70

// @f4 0x141b3fda0
namespace f4m_141b3fda0 {
// The destructor of NiSearchPath: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiSearchPath {
public:
    virtual ~NiSearchPath();
};

NiSearchPath::~NiSearchPath()
{
}
}   // namespace f4m_141b3fda0

// @f4 0x141b3fdc0
namespace f4m_141b3fdc0 {
uint64_t FUN_141b3e530(uint64_t);

void FUN_141b3fdc0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2);
        if (!(value1 == 0)) {
            static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(arg1 + 0xc), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x103) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x103)));
            FUN_141b3e530(arg1 + 0xc);
            return;
        }
        *reinterpret_cast<uint8_t*>(arg1 + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0xc) = 0;
    return;
}
}   // namespace f4m_141b3fdc0

// @f4 0x141b3fe10
namespace f4m_141b3fe10 {
extern int (__cdecl *DAT_142c17fe0)(char* dst, uint64_t size, const char* src);

extern char DAT_142c4bb83;
void FUN_141b3eea0(void*);
void FUN_141b3ef10(void*, void*, int);
void FUN_141b3e530(void*);

struct Object {
    uint8_t pad0[0x110];
    char path[0x104];
};

void FUN_141b3fe10(Object* obj, const char* name)
{
    if (name != nullptr && *name != 0)
    {
        uint8_t buf[0x410];
        FUN_141b3eea0(buf);
        DAT_142c17fe0((char*)buf + 0x203, 0x100, &DAT_142c4bb83);
        DAT_142c17fe0((char*)buf + 0x103, 0x100, &DAT_142c4bb83);
        FUN_141b3ef10(buf, obj->path, 0x104);
        FUN_141b3e530(obj->path);
    }
    else
    {
        obj->path[0] = 0;
    }
}
}   // namespace f4m_141b3fe10

// @f4 0x141b3feb0
namespace f4m_141b3feb0 {
// FUN_141b3feb0: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141b3feb0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_141b3feb0();
};

void Object_141b3feb0::FUN_141b3feb0()
{
    value = 0;
}
}   // namespace f4m_141b3feb0

// @f4 0x141b3fec0
namespace f4m_141b3fec0 {
extern const char DAT_142c4bb83[];
extern char DAT_145b673d0[];

// src: PDB 1.10.155
struct NiFilename
{
    char m_acDir[256];
    char m_acDrive[3];
    char m_acExt[256];
    char m_acFname[256];
    char m_acSubDir[256];
};

// src: PDB 1.10.155
struct NiSearchPath
{
    void* vftable;
    unsigned int m_uiNextPath;
    char m_acFilePath[260];
    char m_acReferencePath[260];
};

void FUN_141b3eea0(NiFilename*, const char*);
void FUN_141b3ef10(NiFilename*, char*, unsigned int);
void FUN_141b3e530(char*);

// NiSearchPath::GetNextSearchPath  // src: PDB 1.10.155
bool FUN_141b3fec0(NiSearchPath* pThis, char* pcPath, unsigned int uiStringLen)
{
    NiFilename kFullPath;
    NiFilename inputURL;

    FUN_141b3eea0(&kFullPath, pThis->m_acFilePath);

    unsigned int n = pThis->m_uiNextPath;
    switch (n)
    {
    case 0:
        break;
    case 1:
        strcpy_s(kFullPath.m_acDrive, 3, DAT_142c4bb83);
        strcpy_s(kFullPath.m_acDir, 0x100, DAT_142c4bb83);
        break;
    case 2:
        strcpy_s(kFullPath.m_acDrive, 3, DAT_142c4bb83);
        strcpy_s(kFullPath.m_acDir, 0x100, pThis->m_acReferencePath);
        FUN_141b3eea0(&inputURL, pThis->m_acFilePath);
        strcpy_s(kFullPath.m_acSubDir, 0x100, inputURL.m_acDir);
        break;
    case 3:
        strcpy_s(kFullPath.m_acDrive, 3, DAT_142c4bb83);
        strcpy_s(kFullPath.m_acDir, 0x100, pThis->m_acReferencePath);
        strcpy_s(kFullPath.m_acSubDir, 0x100, DAT_142c4bb83);
        break;
    case 4:
        if (DAT_145b673d0[0] != 0)
        {
            strcpy_s(kFullPath.m_acDrive, 3, DAT_142c4bb83);
            strcpy_s(kFullPath.m_acDir, 0x100, DAT_145b673d0);
            break;
        }
    default:
        return false;
    }

    FUN_141b3ef10(&kFullPath, pcPath, uiStringLen);
    FUN_141b3e530(pcPath);
    ++pThis->m_uiNextPath;
    return true;
}
}   // namespace f4m_141b3fec0
