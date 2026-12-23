// src/f4staging/f4blk_1418c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418c6a30
namespace f4m_1418c6a30 {
// src: PC_PDB_2019 0x1418c6a30
// src: Havok Content Tools 2012.1.0 (ref-count and allocation patterns)

extern int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

union RefCountData {
    volatile long combined;
    struct {
        volatile int16_t refCount;
        uint16_t memSizeAndFlags;
    } part;
};

struct hkReferencedObject {
    void** vtable;
    RefCountData refCountData;
};

inline void addReference(hkReferencedObject* obj)
{
    if (obj->refCountData.part.memSizeAndFlags == 0)
        return;
    for (;;) {
        long old = obj->refCountData.combined;
        long value = old ^ (((old + 1) ^ old) & 0xFFFF);
        if (_InterlockedCompareExchange(&obj->refCountData.combined, value, old) == old)
            return;
    }
}

inline void removeReference(hkReferencedObject* obj)
{
    if (obj->refCountData.part.memSizeAndFlags == 0)
        return;
    for (;;) {
        long old = obj->refCountData.combined;
        long value = old ^ (((old - 1) ^ old) & 0xFFFF);
        if (_InterlockedCompareExchange(&obj->refCountData.combined, value, old) == old) {
            if ((uint16_t)value == 0)
                ((void (*)(hkReferencedObject*))obj->vtable[3])(obj);
            return;
        }
    }
}

struct hkbAttachmentTargets {
    uint8_t reserved[96];
    hkbAttachmentTargets();
    hkbAttachmentTargets& operator=(const hkbAttachmentTargets&);
};

struct hkbAttachmentSetup : hkReferencedObject {
    uint8_t reserved[0x30 - sizeof(hkReferencedObject)];
};

struct hkRefPtr {
    hkReferencedObject* ptr;
    hkRefPtr() : ptr(0) {}
    void clear() { hkReferencedObject* old = ptr; if (old) removeReference(old); ptr = 0; }
};

struct hkbAttachmentInstance {
    hkbAttachmentSetup* m_setup;
    hkbAttachmentTargets m_targets;
    float m_timeAttached;
    uint8_t reserved[4];
    hkRefPtr m_constraint;

    hkbAttachmentInstance();
    static void* operator new(size_t size) throw();
};

struct AllocatorVtable {
    void* reserved;
    void* (__fastcall* allocate)(void* self, size_t size);
};
struct Allocator {
    AllocatorVtable* vtable;
};

inline void* hkbAttachmentInstance::operator new(size_t size) throw()
{
    void* tls = TlsGetValue((unsigned long)DAT_145b02960);
    Allocator* allocator = *(Allocator**)((char*)tls + 0x58);
    return allocator->vtable->allocate(allocator, size);
}

inline hkbAttachmentInstance::hkbAttachmentInstance()
{
}

class hkbAttachmentManager {
public:
    hkbAttachmentInstance* attach(hkbAttachmentSetup* setup, const hkbAttachmentTargets& targets);
private:
    void insert(hkbAttachmentInstance* instance);
    void addConstraint(hkbAttachmentInstance* instance);
};

hkbAttachmentInstance* hkbAttachmentManager::attach(hkbAttachmentSetup* setup, const hkbAttachmentTargets& targets)
{
    hkbAttachmentInstance* instance = new hkbAttachmentInstance;
    instance->m_setup = setup;
    instance->m_targets = targets;
    instance->m_timeAttached = 0.0f;
    instance->m_constraint.clear();
    addReference(setup);
    insert(instance);
    addConstraint(instance);
    return instance;
}
}   // namespace f4m_1418c6a30

// @f4 0x1418c6c80
namespace f4m_1418c6c80 {
class hkbCharacter;
class hkbPhysicsInterface;

template <class T>
struct hkLocalArray : hkArray<T>
{
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity)
        {
            this->m_data = hkAllocateStack<T>(capacity);
        }
        else
        {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkbAttachmentInstance {
  char m_pad[0x28];
  hkbCharacter *m_characterA;
  char m_pad2[0x28];
  hkbCharacter *m_characterB;
};

class hkbAttachmentManager {
public:
  void detachCharacter(hkbCharacter *character);
  unsigned int detach(hkbAttachmentInstance *attachment, bool deleteAttachment) throw();
  hkArray<hkbAttachmentInstance *> m_attachments;
  hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
};

// src: PC_PDB_2019 0x1418c6c80
void hkbAttachmentManager::detachCharacter(hkbCharacter *character)
{
  const int count = m_attachments.getSize();
  hkLocalArray<hkbAttachmentInstance *> toDetach(count);
  for (int i = 0; i < count; i++) {
    hkbAttachmentInstance *attachment = m_attachments[i];
    if (attachment->m_characterA == character || attachment->m_characterB == character) {
      toDetach.pushBack(attachment);
    }
  }
  const int num = toDetach.getSize();
  for (int i = 0; i < num; i++) {
    detach(toDetach[i], false);
  }
}
}   // namespace f4m_1418c6c80

// @f4 0x1418c6ff0
namespace f4m_1418c6ff0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

struct hkbAttachmentSetup;

struct hkbAttachmentInstance
{
    char pad00[0x28];
    void* m_key28;                      // 0x28
    char pad30[0x28];
    void* m_key58;                      // 0x58
    char pad60[0x18];
};

struct hkCriticalSectionLock
{
    explicit hkCriticalSectionLock(void*& section) throw() : m_section(section) { EnterCriticalSection(m_section); }
    ~hkCriticalSectionLock() throw() { LeaveCriticalSection(m_section); }
    void*& m_section;
};

class hkbAttachmentManager
{
public:
    void insert(hkbAttachmentInstance* attachment);

    hkbAttachmentInstance** m_data;     // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    void* m_physicsInterface;           // 0x10
    void* m_criticalSection;            // 0x18
};

// src: PC_PDB_2019 0x1418c6ff0
void hkbAttachmentManager::insert(hkbAttachmentInstance* attachment)
{
    hkCriticalSectionLock lock(m_criticalSection);
    if (attachment->m_key58)
    {
        const int count = m_size;
        for (int i = 0; i < count; ++i)
        {
            hkbAttachmentInstance* existing = m_data[i];
            if (attachment->m_key58 == existing->m_key28)
            {
                m_data[i] = attachment;
                attachment = existing;
            }
        }
    }
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, 8);
    m_data[m_size++] = attachment;
}
}   // namespace f4m_1418c6ff0
