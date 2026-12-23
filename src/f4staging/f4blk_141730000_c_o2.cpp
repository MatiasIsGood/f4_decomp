// src/f4staging/f4blk_141730000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14173c7f0
namespace f4m_14173c7f0 {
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

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setRootGenerator(hkbGenerator* rootGenerator);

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    hkRefPtr<hkbGenerator> m_rootGenerator;
};

// src: PC_PDB_2019 0x14173c7f0
void hkbBehaviorGraph::setRootGenerator(hkbGenerator* rootGenerator)
{
    m_rootGenerator = rootGenerator;
}
}   // namespace f4m_14173c7f0

// @f4 0x14173ca50
namespace f4m_14173ca50 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};

class hkbNode;
class hkbEventPayload;
class hkbContext;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
  hkbEvent() {}
  hkbEvent(const hkbEvent &o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T>
class hkQueue {
public:
  __forceinline void dequeue(T &element) {
    element = m_data[m_head];
    if (++m_head == m_capacity) {
      m_head = 0;
    }
    m_elementsInUse--;
  }
  __forceinline int getSize() const { return m_elementsInUse; }

  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbEventQueue {
public:
  __forceinline const hkbEvent dequeue() {
    hkbEvent e;
    m_queue.dequeue(e);
    return e;
  }
  __forceinline int getSize() const { return m_queue.getSize(); }

private:
  hkQueue<hkbEvent> m_queue;
};

class hkbBehaviorGraph {
public:
  void handleEvents(const hkbContext &context, hkbEventQueue &eventQueue);

private:
  void handleEventInternal(const hkbContext &context, hkbEvent e);
};

// src: PC_PDB_2019 0x14173ca50
void hkbBehaviorGraph::handleEvents(const hkbContext &context, hkbEventQueue &eventQueue)
{
  hkMonitorStream::getInstance().timer("TtHandleEvents");
  const int numEvents = eventQueue.getSize();
  for (int i = 0; i < numEvents; ++i) {
    const hkbEvent e = eventQueue.dequeue();
    handleEventInternal(context, e);
  }
  hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_14173ca50

// @f4 0x14173cb70
namespace f4m_14173cb70 {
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

class hkbBehaviorGraphData : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setData(hkbBehaviorGraphData* data);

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    hkRefPtr<hkbBehaviorGraphData> m_data;
};

// src: PC_PDB_2019 0x14173cb70
void hkbBehaviorGraph::setData(hkbBehaviorGraphData* data)
{
    m_data = data;
}
}   // namespace f4m_14173cb70

// @f4 0x14173ccc0
namespace f4m_14173ccc0 {
struct SubObj {
    uint8_t pad00[0x18];
    uint32_t value;
};

struct MainObj {
    uint8_t pad00[0xc8];
    SubObj* sub;
};

uint32_t FUN_14173ccc0(MainObj* self) {
    SubObj* sub = self->sub;
    if (!sub) {
        return 0;
    }
    return sub->value;
}
}   // namespace f4m_14173ccc0

// @f4 0x14173cce0
namespace f4m_14173cce0 {
class Holder
{
public:
    uint8_t unknown000[0xc8];
    struct Entry* entry;
};

struct Entry
{
    uint8_t unknown000[0x28];
    uint32_t value;
};

uint32_t FUN_14173cce0(const Holder* object)
{
    if (object->entry == NULL)
        return 0;
    return object->entry->value;
}
}   // namespace f4m_14173cce0

// @f4 0x14173cd00
namespace f4m_14173cd00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbBehaviorGraph
{
public:
    int FUN_14173cd00() const;

    uint8_t unknown000[0xc8];
    void* characterPropertyData;
};

class hkbCharacterPropertyData
{
public:
    uint8_t unknown000[0x38];
    int numCharacterProperties;
};

int hkbBehaviorGraph::FUN_14173cd00() const
{
    if (characterPropertyData == NULL)
        return 0;
    return ((hkbCharacterPropertyData*)characterPropertyData)->numCharacterProperties;
}
}   // namespace f4m_14173cd00

// @f4 0x14173cd20
namespace f4m_14173cd20 {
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

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setEventIdMap(hkbSymbolIdMap* eventIdMap);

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

// src: PC_PDB_2019 0x14173cd20
void hkbBehaviorGraph::setEventIdMap(hkbSymbolIdMap* eventIdMap)
{
    m_eventIdMap = eventIdMap;
}
}   // namespace f4m_14173cd20

// @f4 0x14173cdb0
namespace f4m_14173cdb0 {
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

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setAttributeIdMap(hkbSymbolIdMap* attributeIdMap);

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
};

// src: PC_PDB_2019 0x14173cdb0
void hkbBehaviorGraph::setAttributeIdMap(hkbSymbolIdMap* attributeIdMap)
{
    m_attributeIdMap = attributeIdMap;
}
}   // namespace f4m_14173cdb0

// @f4 0x14173ce40
namespace f4m_14173ce40 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;   // 08: low 16 bits are the reference count
        struct {
            uint16_t m_referenceCount;          // 08
            uint16_t m_memSizeAndFlags;         // 0a
        };
    };
};

template <class T>
class hkRefPtr {
public:
    __forceinline void operator=(T* e) {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};

class hkbSymbolIdMap : public hkReferencedObject {
};

class hkbBehaviorGraph {
public:
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 100
};

// src: PC_PDB_2019 0x14173ce40
void hkbBehaviorGraph::setVariableIdMap(hkbSymbolIdMap* variableIdMap) {
    m_variableIdMap = variableIdMap;
}
}   // namespace f4m_14173ce40

// @f4 0x14173ced0
namespace f4m_14173ced0 {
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

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap);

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
};

// src: PC_PDB_2019 0x14173ced0
void hkbBehaviorGraph::setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap)
{
    m_characterPropertyIdMap = characterPropertyIdMap;
}
}   // namespace f4m_14173ced0

// @f4 0x14173cf60
namespace f4m_14173cf60 {
// hkbBehaviorGraph stand-in: only the three offsets used by this getter are
// named; everything before the mirrored-id array is opaque padding.
struct hkbBehaviorGraph {
    unsigned char pad00[0xa8];    // +0x00 .. +0xa7
    int* m_mirroredExternalIdMap; // +0xa8
    int m_mirroredExternalIdCount; // +0xb0
    unsigned char padB4[0x1c];    // +0xb4 .. +0xcf
    hkbBehaviorGraph* m_template; // +0xd0
};

// src: PC_PDB_2019 0x14173cf60
int FUN_14173cf60(const hkbBehaviorGraph* self, int externalEventId)
{
    const hkbBehaviorGraph* graph = self->m_template != 0 ? self->m_template : self;
    if (graph->m_mirroredExternalIdCount != 0) {
        return graph->m_mirroredExternalIdMap[externalEventId];
    }
    return externalEventId;
}
}   // namespace f4m_14173cf60
