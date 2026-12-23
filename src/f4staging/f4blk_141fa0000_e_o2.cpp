// src/f4staging/f4blk_141fa0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fae0b0
namespace f4m_141fae0b0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// Base-class destructor.
void FUN_141e18b50(void* object);

class hclShadowBuffer
{
public:
    virtual ~hclShadowBuffer();

    char data[0x108];
    hkReferencedObject* m_buffer; // 110
};

// src: RTTI hclShadowBuffer
hclShadowBuffer::~hclShadowBuffer()
{
    m_buffer->removeReference();
    FUN_141e18b50(this);
}
}   // namespace f4m_141fae0b0

// @f4 0x141fae120
namespace f4m_141fae120 {
struct Layout {
    char pad00[0x20];
    int32_t count;
    char pad24[0x34];
    uint8_t c58; uint8_t c59; uint8_t c5a; uint8_t c5b;
};
struct Owner { char pad00[0x110]; Layout* layout; };
int32_t FUN_141fae120(Owner* self)
{
    Layout* layout = self->layout;
    uint8_t selected = (layout->c5b != 0) + (layout->c5a != 0) + (layout->c59 != 0) + (layout->c58 != 0);
    uint32_t block = ((layout->count << 4) + 0x7f) & 0xffffff80;
    return (int32_t)(selected * block);
}
}   // namespace f4m_141fae120

// @f4 0x141fae170
namespace f4m_141fae170 {
int64_t FUN_141fae170(int64_t argument1,int64_t argument2)



{

  int64_t value1;

  uint32_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x110);

  value2 = *(int *)(value1 + 0x20) * 0x10 + 0x7fU & 0xffffff80;

  if (*(char *)(value1 + 0x58) != '\0') {

    *(int64_t *)(argument1 + 0x10) = argument2;

    argument2 = argument2 + (int)value2;

  }

  if (*(char *)(value1 + 0x59) != '\0') {

    *(int64_t *)(argument1 + 0x38) = argument2;

    argument2 = argument2 + (int)value2;

  }

  if (*(char *)(value1 + 0x5a) != '\0') {

    *(int64_t *)(argument1 + 0x50) = argument2;

    argument2 = argument2 + (int)value2;

  }

  if (*(char *)(value1 + 0x5b) != '\0') {

    *(int64_t *)(argument1 + 0x68) = argument2;

    return (int)value2 + argument2;

  }

  return argument2;

}
}   // namespace f4m_141fae170

// @f4 0x141fae1d0
namespace f4m_141fae1d0 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141fae1d0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141fae1d0

// @f4 0x141fae220
namespace f4m_141fae220 {
void FUN_141fae0b0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclShadowBuffer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclShadowBuffer(void* object, uint32_t flags) {
    FUN_141fae0b0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 288 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141fae220

// @f4 0x141fae280
namespace f4m_141fae280 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned int u18;
	unsigned char u1c;
	char pad1d[0x3];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
	unsigned char u34;
	unsigned char u35;
	char pad36[0x2];
	unsigned __int64 u38;
	unsigned int u40;
	unsigned char u44;
	char pad45[0x3];
	unsigned int u48;
	char pad4c[0x4];
	unsigned __int64 u50;
	unsigned int u58;
	unsigned char u5c;
	char pad5d[0x3];
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
	unsigned int u70;
	unsigned char u74;
	char pad75[0x3];
	unsigned int u78;
};

struct Arg1
{
	char pad00[0x24];
	unsigned int u24;
	char pad28[0x20];
	unsigned __int64 u48;
	unsigned int u50;
	char pad54[0x4];
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
	unsigned int u70;
	char pad74[0x4];
	unsigned __int64 u78;
	unsigned int u80;
	char pad84[0x4];
	unsigned __int64 u88;
};

extern void* DAT_142eaa888[];
void FUN_141e18a80();

Object* FUN_141fae280(Object* apThis, Arg1* apArg1)
{
	FUN_141e18a80();
	apThis->pVtable = DAT_142eaa888;
	apThis->u18 = apArg1->u50;
	unsigned __int64 v0 = apArg1->u48;
	apThis->u1c = 0x10;
	apThis->u10 = v0;
	apThis->u20 = 1;
	apThis->u40 = apArg1->u60;
	unsigned __int64 v1 = apArg1->u58;
	apThis->u44 = 0x10;
	apThis->u38 = v1;
	apThis->u48 = 1;
	apThis->u58 = apArg1->u70;
	unsigned __int64 v2 = apArg1->u68;
	apThis->u5c = 0x10;
	apThis->u50 = v2;
	apThis->u60 = 1;
	apThis->u70 = apArg1->u80;
	unsigned __int64 v3 = apArg1->u78;
	apThis->u74 = 0x10;
	apThis->u68 = v3;
	apThis->u78 = 1;
	apThis->u28 = apArg1->u88;
	apThis->u34 = 6;
	apThis->u30 = apArg1->u24;
	apThis->u35 = 1;
	return apThis;
}
}   // namespace f4m_141fae280

// @f4 0x141fae340
namespace f4m_141fae340 {
struct DispatchObject141fae340 { const void* dispatch; };
extern const char DAT_142eaa888[];
void FUN_141e18b50(DispatchObject141fae340* self);

void FUN_141fae340(DispatchObject141fae340* self)
{
    self->dispatch = DAT_142eaa888;
    FUN_141e18b50(self);
}
}   // namespace f4m_141fae340

// @f4 0x141fae350
namespace f4m_141fae350 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141fae350(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141fae350

// @f4 0x141fae3a0
namespace f4m_141fae3a0 {
void FUN_141fae340(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStaticShadowBuffer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStaticShadowBuffer(void* object, uint32_t flags) {
    FUN_141fae340(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 272 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141fae3a0

// @f4 0x141fae400
namespace f4m_141fae400 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" void FUN_14173c880(void* a, void* b, void* c, uint8_t d, float e, uint8_t f);
extern "C" int FUN_1418f0190(void* a, void* b, void* c, uint32_t d);

extern "C" uint32_t DAT_145b02f18;
extern "C" const char DAT_142dba830[];

struct TlsSlot_141fae400 {
    uint8_t unk00[8];
    uint8_t* cursor;
    uint8_t unk10[8];
    uint8_t* limit;
};

struct Job_141fae400 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t unk28[0x20];
    float unk48;
    uint8_t unk4c[6];
    uint8_t unk52;
};

extern "C" int FUN_141fae400(void* self, Job_141fae400* job)
{
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(job) + 0x10);

    TlsSlot_141fae400* tls = static_cast<TlsSlot_141fae400*>(TlsGetValue(DAT_145b02f18));
    uint8_t* r8 = tls->cursor;
    if (r8 < tls->limit) {
        *reinterpret_cast<const char**>(r8) = "LtprocessGenerateBehaviorGraphJob";
        *reinterpret_cast<const char**>(r8 + 0x10) = "Stgenerate";
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(r8 + 8) = static_cast<uint32_t>(tsc);
        tls->cursor = r8 + 0x18;
    }

    float f = *reinterpret_cast<float*>(rbx + 0x48);
    uint8_t b = *reinterpret_cast<uint8_t*>(rbx + 0x52);
    void* p20 = *reinterpret_cast<void**>(rbx + 0x20);
    void* p18 = *reinterpret_cast<void**>(rbx + 0x18);
    void* p10 = *reinterpret_cast<void**>(rbx + 0x10);
    FUN_14173c880(p10, p18, p20, b, f, 0);

    TlsSlot_141fae400* tls2 = static_cast<TlsSlot_141fae400*>(TlsGetValue(DAT_145b02f18));
    uint8_t* rcx = tls2->cursor;
    if (rcx < tls2->limit) {
        *reinterpret_cast<const char**>(rcx) = "StfinishJobAndGetNextJob";
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(rcx + 8) = static_cast<uint32_t>(tsc);
        tls2->cursor = rcx + 0x10;
    }

    int result = FUN_1418f0190(self, job, job, 0);

    TlsSlot_141fae400* tls3 = static_cast<TlsSlot_141fae400*>(TlsGetValue(DAT_145b02f18));
    uint8_t* rcx2 = tls3->cursor;
    if (rcx2 < tls3->limit) {
        *reinterpret_cast<const char**>(rcx2) = DAT_142dba830;
        uint64_t tsc = __rdtsc();
        *reinterpret_cast<uint32_t*>(rcx2 + 8) = static_cast<uint32_t>(tsc);
        tls3->cursor = rcx2 + 0x10;
    }

    return result;
}
}   // namespace f4m_141fae400

// @f4 0x141fae520
namespace f4m_141fae520 {
// Same code as 0x142302720 (matched). Original name unknown.
int FUN_141fae520(void* self) { return 1; }
}   // namespace f4m_141fae520

// @f4 0x141fae530
namespace f4m_141fae530 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// TLS slot of the thread's timer command stream.
extern unsigned long DAT_145b02f18;

struct TimerStream {
    char* start;
    char* current;
    char* unk10;
    char* end;
};

struct TimerCommand {
    const char* name;
    uint32_t time;
};

struct TimerListCommand {
    const char* name;
    uint32_t time;
    const char* firstSplit;
};

inline TimerStream* GetTimerStream() { return static_cast<TimerStream*>(TlsGetValue(DAT_145b02f18)); }

// Opens a named timer list with its first split.
inline void BeginTimerList(const char* name, const char* firstSplit) {
    TimerStream* stream = GetTimerStream();
    TimerListCommand* command = reinterpret_cast<TimerListCommand*>(stream->current);
    if (stream->current < stream->end) {
        command->name = name;
        command->firstSplit = firstSplit;
        command->time = static_cast<uint32_t>(__rdtsc());
        stream->current = reinterpret_cast<char*>(command + 1);
    }
}

// Writes a timer command (a split or the list end).
inline void WriteTimer(const char* name) {
    TimerStream* stream = GetTimerStream();
    TimerCommand* command = reinterpret_cast<TimerCommand*>(stream->current);
    if (stream->current < stream->end) {
        command->name = name;
        command->time = static_cast<uint32_t>(__rdtsc());
        stream->current = reinterpret_cast<char*>(command + 1);
    }
}

struct CharacterWorld {
    uint8_t header[0xa0];
    void* simulation;
};

struct CharacterJob {
    uint8_t header[0x20];
    CharacterWorld* world;
    void* character;
    float timestep;
};

struct CharacterJobQueue;

void FUN_1418c3560(float timestep, void* character, CharacterWorld* world, void* simulation);
int FUN_1418f0190(CharacterJobQueue* queue, const CharacterJob& job, CharacterJob& nextJob, int flags);

// Runs one character update job, then fetches the next job.
int FUN_141fae530(CharacterJobQueue* queue, CharacterJob& job) {
    BeginTimerList("LtprocessUpdateCharacterJob", "StupdateCharacter");
    FUN_1418c3560(job.timestep, job.character, job.world, job.world->simulation);
    WriteTimer("StfinishJobAndGetNextJob");
    int result = FUN_1418f0190(queue, job, job, 0);
    WriteTimer("lt");
    return result;
}
}   // namespace f4m_141fae530

// @f4 0x141fae630
#pragma push_macro("TIMER_INTERN")
#pragma push_macro("TIMER_LIST")
namespace f4m_141fae630 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[], DAT_142dba830[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *m_commandAndMonitor;
    unsigned m_time0, m_time1;
    __forceinline void setTime() throw() { m_time0 = static_cast<unsigned>(__rdtsc()); }
  };
  struct TimerBeginListCommand : public TimerCommand {
    const char *m_nameOfFirstSplit;
  };
  static __forceinline hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  __forceinline char *getEnd() throw() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() throw() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() throw() { return getEnd() < getCapacityMinus16(); }
  __forceinline void setEnd(char *ptr) throw() { m_end = ptr; }

private:
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }
#define TIMER_LIST(NAME1, NAME2) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME1; h->m_nameOfFirstSplit = NAME2; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

template <class T> struct hkLocalArray : hkArray<T> {
  __forceinline hkLocalArray(int capacity) throw() : m_initialCapacity(capacity) {
    if (capacity) {
      this->m_data = hkAllocateStack<T>(capacity);
    } else {
      this->m_data = 0;
    }
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkbNode;
class hkbModifier {
public:
  char m_pad[0x43];
  unsigned char m_nodeType;
};
struct hkbModifierInfo {
  hkbModifier *m_modifier;
  int m_modifierType;
};
class hkbGenerator {
public:
  char m_pad[0x88];
  hkbNode *m_modifier;
};
struct hkbBehaviorGraphData {
  char m_pad[0x10];
  float *m_attributes;
};
class hkbBehaviorGraph {
public:
  class GenerateWorkingData {
  public:
    char m_nodeToOutputMap[16];
    hkbBehaviorGraph &m_behaviorGraph;
  };
  char m_pad[0xc8];
  hkbBehaviorGraphData *m_data;
  char m_pad2[0x168 - 0xd0];
  hkArray<void *> m_modifierInfoBuffers;
};
extern hkbNode *FUN_14173d880(const hkbBehaviorGraph *self, hkbNode *nodeTemplate) throw();
extern int FUN_14173ccc0(const hkbBehaviorGraph *self) throw();
extern void *FUN_1414ae9f0(hkMemoryAllocator &b, int nbytes) throw();
extern void FUN_1414d7200(hkMemoryAllocator &mem, void *array, int sizeElem) throw();
static inline void pushBackPtr(hkArray<void *> &array, void *element) throw() {
  if (array.getSize() == (array.getCapacityAndFlags() & 0x3fffffff))
    FUN_1414d7200(hkContainerHeapAllocator::s_alloc, &array, 8);
  array.begin()[array.getSize()] = element;
  array.setSizeUnchecked(array.getSize() + 1);
}

struct hkbGenerateNodesJobNodeSetup {
  hkbNode *m_node;
  void *m_data;
  void *m_tracks;
  int m_trackSizeBytes;
  int m_dataSizeBytes;
  int m_firstChildIndex;
  int m_numChildren;
  int m_nodeType;
};
class hkbGenerateNodesJob {
public:
  char m_pad[0x60];
  float *m_attributes;
  char m_pad2[0x76 - 0x68];
  unsigned short m_numAttributes;
};

static __forceinline void initAttributes(hkbGenerateNodesJob &job, hkbBehaviorGraph &graph) {
  int numAttributes = FUN_14173ccc0(&graph);
  if (numAttributes && job.m_attributes == 0) {
    job.m_numAttributes = static_cast<unsigned short>(numAttributes);
    job.m_attributes = graph.m_data->m_attributes;
  }
}

class hkbCpuUtils {
public:
  static void flattenModifiers(hkbModifier *rootModifierClone, hkbBehaviorGraph &rootBehavior,
                               hkArray<hkbModifier *> &modifiersLeafFirst) throw();
};
class hkbCpuBehaviorJob {
public:
  static void initNodeSetup(hkbGenerateNodesJobNodeSetup &nodeSetupInOut, hkbGenerateNodesJob &job,
                            hkbBehaviorGraph::GenerateWorkingData &data);
};

// src: PC_PDB_2019 0x141fae630
void hkbCpuBehaviorJob::initNodeSetup(hkbGenerateNodesJobNodeSetup &nodeSetupInOut, hkbGenerateNodesJob &job,
                                      hkbBehaviorGraph::GenerateWorkingData &data) {
  TIMER_INTERN("TtinitNodeSetup")
  hkbGenerator *node = static_cast<hkbGenerator *>(static_cast<void *>(nodeSetupInOut.m_node));
  nodeSetupInOut.m_data = 0;
  nodeSetupInOut.m_dataSizeBytes = 0;
  switch (nodeSetupInOut.m_nodeType) {
  case 4: {
    TIMER_INTERN("TthkbClipGenerator")
    initAttributes(job, data.m_behaviorGraph);
    TIMER_INTERN(DAT_142c630d0)
    break;
  }
  case 6: {
    TIMER_LIST("LthkbModifierGenerator", "StflattenModifiers")
    hkLocalArray<hkbModifier *> modifiersLeafFirst(16);
    hkbBehaviorGraph &graph = data.m_behaviorGraph;
    hkbCpuUtils::flattenModifiers(static_cast<hkbModifier *>(static_cast<void *>(FUN_14173d880(&graph, node->m_modifier))),
                                  graph, modifiersLeafFirst);
    TIMER_INTERN("StinitModifierInfos")
    const int numModifiers = modifiersLeafFirst.getSize();
    if (numModifiers > 0) {
      nodeSetupInOut.m_dataSizeBytes = numModifiers * sizeof(hkbModifierInfo);
      hkbModifierInfo *infos = static_cast<hkbModifierInfo *>(FUN_1414ae9f0(hkMemoryRouter::getInstance().temp(), nodeSetupInOut.m_dataSizeBytes));
      nodeSetupInOut.m_data = infos;
      pushBackPtr(data.m_behaviorGraph.m_modifierInfoBuffers, infos);
      for (int i = 0; i < numModifiers; i++) {
        hkbModifier *modifier = modifiersLeafFirst[i];
        infos[i].m_modifier = modifier;
        infos[i].m_modifierType = modifier->m_nodeType;
      }
    }
    TIMER_INTERN(DAT_142dba830)
    break;
  }
  case 7: {
    TIMER_INTERN("TthkbReferencePoseGenerator")
    initAttributes(job, data.m_behaviorGraph);
    TIMER_INTERN(DAT_142c630d0)
    break;
  }
  }
  TIMER_INTERN(DAT_142c630d0)
}
}   // namespace f4m_141fae630
#pragma pop_macro("TIMER_INTERN")
#pragma pop_macro("TIMER_LIST")
