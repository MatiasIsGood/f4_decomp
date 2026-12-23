// src/f4staging/f4blk_141ef0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141ef0030
namespace f4m_141ef0030 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbGenerator : public hkReferencedObject
{
};

class hkbModifierGenerator : public hkReferencedObject
{
public:
    void setGenerator(hkbGenerator* gen);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    hkRefPtr<hkbGenerator> m_generator;
};

// src: PC_PDB_2019 0x141ef0030
void hkbModifierGenerator::setGenerator(hkbGenerator* gen)
{
    m_generator = gen;
}
}   // namespace f4m_141ef0030

// @f4 0x141ef00c0
namespace f4m_141ef00c0 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

extern "C" void FUN_1418bb890(void* object);
extern "C" void FUN_141872490(void* object);
extern "C" void* DAT_142dc2218;   // hkbGenerator vtable
extern "C" void* DAT_142e9ff28;   // hkbModifierGenerator vtable

class hkbModifierGenerator {
public:
    hkbModifierGenerator(hkFinishLoadedObjectFlag flag);

    void* m_vtable;         // +0x00
    char m_pad1[0x30 - 8];  // +0x08 .. +0x2f
    unsigned __int64 m_flags; // +0x30
    char m_pad2[0x43 - 0x38]; // +0x38 .. +0x42
    unsigned char m_type;   // +0x43
    char m_pad3[0x50 - 0x44]; // +0x44 .. +0x4f
    char m_partitionInfo[8]; // +0x50
};

// src: PC_PDB_2019 0x141ef00c0
hkbModifierGenerator::hkbModifierGenerator(hkFinishLoadedObjectFlag flag)
{
    FUN_1418bb890(this);
    m_vtable = &DAT_142dc2218;
    FUN_141872490(m_partitionInfo);
    m_vtable = &DAT_142e9ff28;
    if (flag.m_finishing)
        m_type = 6;
    m_flags |= 1;
}
}   // namespace f4m_141ef00c0

// @f4 0x141ef01b0
namespace f4m_141ef01b0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ef01b0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef01b0

// @f4 0x141ef01e0
namespace f4m_141ef01e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141ef01e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef01e0

// @f4 0x141ef0230
namespace f4m_141ef0230 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141ef0230 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141ef0230
template <>
void hkRefPtr<Obj_141ef0230>::operator=(Obj_141ef0230* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141ef0230

// @f4 0x141ef02c0
namespace f4m_141ef02c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141eef870(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ef02c0(hkObj* self, uint32_t flags) {
    FUN_141eef870(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef02c0

// @f4 0x141ef0470
namespace f4m_141ef0470 {
extern const unsigned char DAT_142ea00b8[];
extern "C" void FUN_14171ccb0(void* self);

struct AllocatorVTable
{
    void (*unknown00)();
    void (*unknown08)();
    void (*unknown10)();
    void (*unknown18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator
{
    AllocatorVTable* vtable;
};

extern HeapAllocator DAT_14382a4d0;

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void DeleteThisReferencedObject();
    uint16_t m_refCount;
    uint16_t m_memSize;
};

struct ModifierArray
{
    hkReferencedObject** m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbModifierList
{
    virtual ~hkbModifierList();
    uint8_t pad08[0x50];
    ModifierArray m_modifiers;
};

// src: PC_PDB_2019 0x141ef0470
hkbModifierList::~hkbModifierList()
{
    int count = m_modifiers.m_size;
    *(const unsigned char**)this = DAT_142ea00b8;
    for (int index = 0; index < count; ++index)
    {
        hkReferencedObject* modifier = m_modifiers.m_data[index];
        if (modifier != nullptr && modifier->m_memSize != 0)
        {
            long* word = (long*)&modifier->m_refCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((uint16_t)newVal == 0)
            {
                modifier->DeleteThisReferencedObject();
            }
        }
    }

    int capacity = m_modifiers.m_capacityAndFlags;
    m_modifiers.m_size = 0;
    if (capacity >= 0)
    {
        uint32_t byteCount = (uint32_t)capacity & 0x3fffffff;
        DAT_14382a4d0.vtable->bufFree(&DAT_14382a4d0, m_modifiers.m_data, byteCount * 8);
    }
    m_modifiers.m_data = nullptr;
    m_modifiers.m_capacityAndFlags = 0x80000000;
    FUN_14171ccb0(this);
}
}   // namespace f4m_141ef0470

// @f4 0x141ef0550
namespace f4m_141ef0550 {
uint32_t FUN_141ef0550(int64_t argument1,uint8_t argument2)
{
  if (((argument2 & 4) == 0) && (*(char *)(argument1 + 0x50) != '\0')) {
    return *(uint32_t *)(argument1 + 0x60);
  }
  return 0;
}
}   // namespace f4m_141ef0550

// @f4 0x141ef0570
namespace f4m_141ef0570 {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  char m_nodePad[0x40];
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
};
class hkbModifierList : public hkbModifier {
public:
  hkArray<hkbModifier *> m_modifiers;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141ef0570
void hkbModifierList::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (flags & 4) {
    return;
  }
  if (!m_enable && (flags & 1)) {
    return;
  }
  int count = 0;
  for (int i = 0, n = m_modifiers.getSize(); i < n; ++i) {
    if (m_modifiers[i]) {
      childrenInfo.m_childInfos.setSize(count + 1);
      childrenInfo.m_childInfos[count++].m_node = m_modifiers[i];
    }
  }
}
}   // namespace f4m_141ef0570

// @f4 0x141ef06b0
namespace f4m_141ef06b0 {
struct ModifierList_141ef06b0 {
    uint8_t unk00[0x58];
    void** modifiers;
    int count;
};

void FUN_1414b01e0(void* log, const char* message);

bool FUN_141ef06b0(ModifierList_141ef06b0* list, void* unused, void* log)
{
    int64_t count = list->count;
    int64_t i = 0;
    if (count > 0) {
        void** modifier = list->modifiers;
        do {
            if (*modifier == 0) {
                FUN_1414b01e0(log, "There is a null modifier in a modifier list.");
                return false;
            }
            ++i;
            modifier = modifier + 1;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_141ef06b0

// @f4 0x141ef0700
namespace f4m_141ef0700 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef0320(uint64_t, uint64_t);

void FUN_141ef0700(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  FUN_141ef0320((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef0700

// @f4 0x141ef0750
namespace f4m_141ef0750 {
struct Item_141ef0750 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void** items;
    int itemCount;
};

void FUN_1418e0990(void* target, void* item, void* arg, float zero);

void FUN_141ef0750(Item_141ef0750* container, void* target, void* arg)
{
    int count = container->itemCount;
    for (int i = 0; i < count; ++i) {
        void* item = container->items[i];
        FUN_1418e0990(target, item, arg, 0.0f);
    }
}
}   // namespace f4m_141ef0750

// @f4 0x141ef07c0
namespace f4m_141ef07c0 {
struct Object_141ef07c0 {
    uint64_t unk00;
};

struct Container_141ef07c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object_141ef07c0** entries;
    int32_t count;
};
void FUN_1418e0990(void*,void*,void*,float);

void FUN_141ef07c0(Container_141ef07c0* container, void* target, void* arg, float value)
{
    int64_t count = container->count;
    for (int64_t i = 0; i < count; ++i) {
        FUN_1418e0990(target, (void*)(container->entries[i]), arg, value);
    }
}
}   // namespace f4m_141ef07c0

// @f4 0x141ef0850
namespace f4m_141ef0850 {
struct Local_141ef0850
{
    uint64_t unk00;                      
};

struct Context_141ef0850
{
    uint64_t unk000;                     
    uint64_t unk008;                     
    uint64_t unk010;                     
    uint64_t unk018;                     
    uint64_t unk020;                     
    uint64_t unk028;                     
    uint64_t unk030;                     
    uint64_t unk038;                     
    uint64_t unk040;                     
    uint64_t unk048;                     
    uint64_t unk050;                     
    uint64_t unk058;                     
    uint64_t unk060;                     
    uint64_t unk068;                     
    uint64_t unk070;                     
    uint64_t unk078;                     
    uint64_t unk080;                     
    uint64_t unk088;                     
    uint64_t unk090;                     
    uint64_t unk098;                     
    uint64_t unk0a0;                     
    uint64_t unk0a8;                     
    uint64_t unk0b0;                     
    uint64_t unk0b8;                     
    uint64_t unk0c0;                     
    uint64_t unk0c8;                     
    uint64_t unk0d0;                     
    uint64_t unk0d8;                     
    uint64_t unk0e0;                     
    uint64_t unk0e8;                     
    uint64_t unk0f0;                     
    uint64_t unk0f8;                     
    uint64_t unk100;                     
    uint64_t unk108;                     
    uint64_t unk110;                     
    uint64_t unk118;                     
    uint64_t unk120;                     
    uint64_t unk128;                     
    uint64_t unk130;                     
    uint64_t unk138;                     
    uint64_t unk140;                     
    uint64_t unk148;                     
    uint64_t unk150;                     
    uint64_t unk158;                     
    uint64_t unk160;                     
    uint64_t unk168;                     
    uint64_t unk170;                     
    uint64_t unk178;                     
    uint64_t unk180;                     
    uint64_t unk188;                     
    uint64_t unk190;                     
    uint64_t unk198;                     
    uint64_t unk1a0;                     
    uint16_t unk1a8;                     
    uint8_t unk1aa;                      
    uint8_t unk1ab;                      
    uint16_t unk1ac;                     
    uint8_t flag1ae;                     
};

struct Arg2Inner_141ef0850
{
    uint64_t unk00;                      
    uint64_t unk08;                      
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
    Context_141ef0850* context;          
};

struct Arg2_141ef0850
{
    Arg2Inner_141ef0850* inner;          
    Context_141ef0850* directContext;    
};

struct Arg1_141ef0850
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    void** entries;                      
    int count;                           
};

struct Object_141ef0850
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual bool unk68(Arg2Inner_141ef0850* inner, Local_141ef0850* local) = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8(Arg2_141ef0850* arg2, void* third) = 0;

    uint64_t field08;                    
    uint64_t field10;                    
    uint64_t field18;                    
    uint64_t field20;                    
    uint64_t field28;                    
    uint64_t field30;                    
    uint64_t field38;                    
    uint64_t field40;                    
    uint64_t field48;                    
    uint8_t flag50;                      
};

Object_141ef0850* FUN_14173d880(Context_141ef0850* context, void* element);
void FUN_1414b0100(void*);
void FUN_1414b01c0(void*);

void FUN_141ef0850(Arg1_141ef0850* arg1, Arg2_141ef0850* arg2, void* third)
{
    int count = arg1->count;
    for (int index = 0; index < count; ++index)
    {
        void** slot = &arg1->entries[index];

        Context_141ef0850* context = arg2->directContext;
        if (!context)
            context = arg2->inner->context;
        Object_141ef0850* object = FUN_14173d880(context, *slot);

        if (object->flag50 == 0)
            continue;

        Local_141ef0850 local;
        FUN_1414b0100((void*)&local);

        Context_141ef0850* checkContext = arg2->directContext ? arg2->directContext : arg2->inner->context;
        if (checkContext->flag1ae == 0 || object->unk68(arg2->inner, &local))
            object->unkc8(arg2, third);

        FUN_1414b01c0((void*)&local);
    }
}
}   // namespace f4m_141ef0850

// @f4 0x141ef0930
namespace f4m_141ef0930 {
class hkMemoryAllocator;
extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& val) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        }
        m_data[m_size++] = val;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}

    union {
        struct {
            mutable uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable uint32_t m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
    }
};

class hkbModifier : public hkReferencedObject {
public:
    char m_padModifier[88 - sizeof(hkReferencedObject)];
};

class hkbModifierList : public hkbModifier {
public:
    hkArray<hkbModifier*, hkContainerHeapAllocator> m_modifiers;

    void addModifier(hkbModifier* modifier);
};

// src: PC_PDB_2019 0x141ef0930
void hkbModifierList::addModifier(hkbModifier* modifier)
{
    m_modifiers.pushBack(modifier);
    modifier->addReference();
}
}   // namespace f4m_141ef0930

// @f4 0x141ef09b0
namespace f4m_141ef09b0 {
// src: PC_PDB_2019 0x141ef09b0

// Passed by value to constructors of Havok objects that are being read from a
// file, so that they can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_MODIFIER_LIST = 0x52
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

    void* m_data;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();

    unsigned int m_referenceCount;    // 0x08
    unsigned int m_memSizeAndFlags;   // 0x0c
};

class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;        // 0x10
    void* m_bindingData;               // 0x18
    int m_numBindings;                 // 0x20
    int m_bindingCapacityAndFlags;     // 0x24
    bool m_areBindingsFinalized;       // 0x28
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    unsigned __int64 m_userData;       // 0x30
    hkStringPtr m_name;                // 0x38
    unsigned short m_id;               // 0x40
    signed char m_cloneState;          // 0x42
    hkbNodeType m_type;                // 0x43
    void* m_nodeInfo;                  // 0x48
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbModifierList : public hkbModifier
{
public:
    hkbModifierList(hkFinishLoadedObjectFlag flag);

    void* m_modifiers;                 // 0x58
    int m_numModifiers;                // 0x60
    int m_modifiersCapacityAndFlags;   // 0x64
};

hkbModifierList::hkbModifierList(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_MODIFIER_LIST;
}
}   // namespace f4m_141ef09b0

// @f4 0x141ef09e0
namespace f4m_141ef09e0 {
struct Allocator_141ef09e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_141ef09e0(Allocator_141ef09e0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141ef09e0

// @f4 0x141ef0ad0
namespace f4m_141ef0ad0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ef0ad0)

struct hkMemoryAllocator_141ef0ad0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141ef0ad0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ef0ad0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ef0ad0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ef0ad0<Elem_141ef0ad0>;
}   // namespace f4m_141ef0ad0

// @f4 0x141ef0b40
namespace f4m_141ef0b40 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141ef0b40(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef0b40

// @f4 0x141ef0b70
namespace f4m_141ef0b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141ef0b70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef0b70

// @f4 0x141ef0bc0
namespace f4m_141ef0bc0 {
struct hkMemoryAllocator_141ef0bc0 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141ef0bc0 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141ef0bc0& operator=(const hkArray_141ef0bc0& a);
};

// src: PC_PDB_2019 0x141ef0bc0
hkArray_141ef0bc0& hkArray_141ef0bc0::operator=(const hkArray_141ef0bc0& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141ef0bc0*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141ef0bc0*)DAT_14382a4d0)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141ef0bc0

// @f4 0x141ef0c90
namespace f4m_141ef0c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef0470(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ef0c90(hkObj* self, uint32_t flags) {
    FUN_141ef0470(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef0c90

// @f4 0x141ef0cf0
namespace f4m_141ef0cf0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141ef0cf0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ef0cf0

// @f4 0x141ef0d50
namespace f4m_141ef0d50 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbModifier;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141ef0d50
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbModifier*>::_pushBack(hkMemoryAllocator& alloc, hkbModifier* const& t);
}   // namespace f4m_141ef0d50

// @f4 0x141ef0db0
namespace f4m_141ef0db0 {
// src: PC_PDB_2019 0x141ef0db0

extern char DAT_14382a4d0[];

class HeapAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class ModifierArray {
public:
    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141ef0db0(ModifierArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(DAT_14382a4d0);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141ef0db0

// @f4 0x141ef0e40
namespace f4m_141ef0e40 {
// src: PC_PDB_2019 0x141ef0e40

struct hkMemoryAllocator_141ef0e40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141ef0e40 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141ef0e40* target_141ef0e40(hkArrayBase_141ef0e40* self, hkMemoryAllocator_141ef0e40& alloc, const hkArrayBase_141ef0e40& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141ef0e40

// @f4 0x141ef0f20
namespace f4m_141ef0f20 {
// FUN_141ef0f20: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141ef0f20(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141ef0f20(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141ef0f20(const uint64_t& t);
}   // namespace f4m_141ef0f20

// @f4 0x141ef0f80
namespace f4m_141ef0f80 {
// src: PC_PDB_2019 0x141ef0f80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char DAT_142e591e8[];

void* FUN_1418bb520(void* self, hkbNodeType);

class hkbModifierWrapper
{
protected:
    hkbModifierWrapper(hkbNodeType);

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
    struct { uint64_t unk00; } m_modifier;   // 58 hkRefPtr<hkbModifier>
};

hkbModifierWrapper::hkbModifierWrapper(hkbNodeType nodeType)
{
    FUN_1418bb520(this, nodeType);
    unk50 = (uint8_t)0x1;
    ((void**)this)[0] = (void*)DAT_142e591e8;
    m_modifier.unk00 = 0;
}
}   // namespace f4m_141ef0f80

// @f4 0x141ef0fc0
namespace f4m_141ef0fc0 {
class hkBaseObject {
public:
    virtual void* DeleteThis(uint32_t flags);
};

class hkReferencedObject : public hkBaseObject {
public:
    // Low 16 bits: reference count; high 16 bits: memory size (0 = not reference counted).
    union RefWord {
        uint32_t raw;
        struct {
            uint32_t count : 16;
            uint32_t memSize : 16;
        } bits;
    };
    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        } m_parts;
    };

    void addReference() const {
        if (m_parts.m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                RefWord word;
                word.raw = m_memSizeAndRefCount;
                oldValue = static_cast<long>(word.raw);
                word.bits.count = word.bits.count + 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount)), newValue,
                                                 oldValue) != oldValue);
        }
    }
};

template <class T> class hkRefPtr {
public:
    hkRefPtr(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }

    T* m_pntr;
};

struct hkArrayHeader {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

class hkbBindable : public hkReferencedObject {
public:
    void* m_variableBindingSet;   // +0x10
    hkArrayHeader m_cachedBindables; // +0x18
    bool m_areBindablesCached;    // +0x28
    bool m_hasEnableChanged;      // +0x29
};

class hkbNode : public hkbBindable {
public:
    uint64_t m_userData; // +0x30
    const char* m_name;  // +0x38
    int16_t m_id;        // +0x40
    int8_t m_cloneState; // +0x42
    int8_t m_type;       // +0x43
    void* m_nodeInfo;    // +0x48

protected:
    hkbNode(const hkbNode& node);
};

class hkbModifier : public hkbNode {
public:
    bool m_enable;           // +0x50
    bool m_padModifier[3];   // +0x51

protected:
    hkbModifier(const hkbModifier& mod) : hkbNode(mod) { m_enable = mod.m_enable; }
};

class hkbModifierWrapper : public hkbModifier {
public:
    hkRefPtr<hkbModifier> m_modifier; // +0x58

protected:
    hkbModifierWrapper(const hkbModifierWrapper& mod);
};

// Copies the wrapper, taking a new reference on the wrapped modifier.
hkbModifierWrapper::hkbModifierWrapper(const hkbModifierWrapper& mod) // src: PC_PDB_2019 0x141ef0fc0
    : hkbModifier(mod), m_modifier(mod.m_modifier) {}
}   // namespace f4m_141ef0fc0
