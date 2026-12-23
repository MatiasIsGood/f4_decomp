// src/f4staging/f4blk_141a70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a77030
namespace f4m_141a77030 {
struct EntryArray_141a7d8b0;

struct Object_141a77030
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct EntryArray_141a77030
{
    Object_141a77030* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,EntryArray_141a7d8b0*,int32_t);

void FUN_141a77030(EntryArray_141a77030* array, void* lock, const Object_141a77030* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (EntryArray_141a7d8b0*)array, 0x30);

    Object_141a77030* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace f4m_141a77030

// @f4 0x141a770d0
namespace f4m_141a770d0 {
struct HashSlot_141a770d0
{
    uint32_t value;
};

struct HashTable_141a770d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141a770d0* slot, void* key, HashTable_141a770d0* table, int capacity, int mode);

HashSlot_141a770d0* FUN_141a770d0(HashTable_141a770d0* table, HashSlot_141a770d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a770d0

// @f4 0x141a77120
namespace f4m_141a77120 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a77120 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a77120
template <>
void hkArrayBase<Elem_141a77120>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a77120)));
    }
    m_size = n;
}
}   // namespace f4m_141a77120

// @f4 0x141a771f0
namespace f4m_141a771f0 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

struct hknpRagdollKeyFrameHierarchyUtility
{
    struct ControlData
    {
        float m_hierarchyGain;
        float m_velocityDamping;
        float m_accelerationGain;
        float m_velocityGain;
        float m_positionGain;
        float m_positionMaxLinearVelocity;
        float m_positionMaxAngularVelocity;
        float m_snapGain;
        float m_snapMaxLinearVelocity;
        float m_snapMaxAngularVelocity;
        float m_snapMaxLinearDistance;
        float m_snapMaxAngularDistance;
    };
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141a771f0
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::pushBack(const hknpRagdollKeyFrameHierarchyUtility::ControlData& e)
{
    typedef hknpRagdollKeyFrameHierarchyUtility::ControlData T;
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
    new (m_data + m_size) T(e);
    m_size++;
}
}   // namespace f4m_141a771f0

// @f4 0x141a77290
namespace f4m_141a77290 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem); };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hknpRagdollKeyFrameHierarchyUtility {
public:
    struct Output { float m_value; };
};

// src: PC_PDB_2019 0x141a77290
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::Output, hkContainerHeapAllocator>::setSize(int size) {
    const int cap = this->getCapacity();
    if (cap < size) {
        int cc = (size < 2 * cap) ? 2 * cap : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, cc, sizeof(hknpRagdollKeyFrameHierarchyUtility::Output));
    }
    this->m_size = size;
}
}   // namespace f4m_141a77290

// @f4 0x141a772f0
namespace f4m_141a772f0 {
void FUN_141a8d950();

void FUN_141a772f0(void)
{
    FUN_141a8d950();
    return;
}
}   // namespace f4m_141a772f0

// @f4 0x141a77300
namespace f4m_141a77300 {
void FUN_141a8d960();

void FUN_141a77300(void)
{
    FUN_141a8d960();
    return;
}
}   // namespace f4m_141a77300

// @f4 0x141a77310
namespace f4m_141a77310 {
extern void FUN_141a77340(uint64_t, uint64_t);
extern uint64_t FUN_141a8d960(void);

void FUN_141a77310(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141a8d960();
  FUN_141a77340((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a77310

// @f4 0x141a77340
namespace f4m_141a77340 {
float FUN_141a77340(int64_t argument1,int64_t argument2)
{
  return (float)((double)argument1 / (double)argument2);
}
}   // namespace f4m_141a77340

// @f4 0x141a77360
namespace f4m_141a77360 {
extern void FUN_1418e9fd0(void);
extern void FUN_141a8db10(void);
extern void FUN_141a8ed70(void);
extern void FUN_141a8f450(void);
extern void FUN_141a8f900(void);

void FUN_141a77360(void)
{
  FUN_1418e9fd0();
  FUN_141a8f900();
  FUN_141a8db10();
  FUN_141a8f450();
  FUN_141a8ed70();
  return;
}
}   // namespace f4m_141a77360

// @f4 0x141a775e0
namespace f4m_141a775e0 {
class hkStreamReader
{
public:
    virtual ~hkStreamReader() throw() {}
};
class hkDisplayHandler
{
public:
    virtual ~hkDisplayHandler() throw() {}
};
class hkProcessContext;

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler() throw() {}
};

class hkProcess
{
public:
    virtual ~hkProcess() throw() {}
    int m_id;                         // 20
    bool m_selected;                  // 24
    hkStreamReader* m_inStream;       // 28
    hkStreamWriter* m_outStream;      // 30
    hkDisplayHandler* m_displayHandler;   // 38
    void* m_processHandler;           // 40
};

void FUN_1419ea400(hkMultiMap<hkUlong, hkUlong>* map);

class hkCommandRouter : public hkBaseObject
{
public:
    struct HandlerMap : public hkMultiMap<hkUlong, hkUlong>
    {
        ~HandlerMap() throw() { FUN_1419ea400(this); }
    };
    void* m_owner;   // 50
    HandlerMap m_handlers;   // 58
    void* m_reserved;   // 68
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual ~hkServerProcessHandler() throw();
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess*, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
};

// src: PC_PDB_2019 0x141a775e0
hkServerProcessHandler::~hkServerProcessHandler() throw()
{
    for (int i = m_processList.getSize() - 1; i >= 0; i--) {
        hkProcess* p = m_processList[i];
        m_processList.removeAt(i);
        delete p;
    }
    delete m_inStream;
    delete m_outStream;
    delete m_displayHandler;
}
}   // namespace f4m_141a775e0

// @f4 0x141a77750
namespace f4m_141a77750 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_14383f11c[];

void* FUN_141a77750(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = DAT_14383f11c;
    apArg3->m0 = 2;
    return DAT_14383f11c;
}
}   // namespace f4m_141a77750

// @f4 0x141a77770
namespace f4m_141a77770 {
class hkBool
{
public:
    char m_bool;
    operator bool() const { return m_bool != 0; }
};

struct hkResult
{
    int m_enum;
};

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elementSize, int count);
    hkBool isOk() const;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    char pad08[8];
};

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual hkResult selectProcess(int id);       // 0x38
    virtual hkResult deselectProcess(int id);     // 0x40
};

class hkProcess
{
public:
    virtual ~hkProcess();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void consumeCommand(unsigned char command);     // slot 4

    char pad08[8];
    hkIArchive* m_inStream;     // 0x10
    char pad18[0x18];
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    virtual void consumeCommand(unsigned char command);

    char pad48[0x48 - 0x30];
};

// src: PC_PDB_2019 0x141a77770
void hkServerProcessHandler::consumeCommand(unsigned char command)
{
    switch (command)
    {
    case 0xc2:
    {
        int id;
        m_inStream->readArrayGeneric(&id, 4, 1);
        if (m_inStream->isOk())
            selectProcess(id);
        break;
    }
    case 0xc3:
    {
        int id;
        m_inStream->readArrayGeneric(&id, 4, 1);
        if (m_inStream->isOk())
            deselectProcess(id);
        break;
    }
    }
}
}   // namespace f4m_141a77770

// @f4 0x141a77820
namespace f4m_141a77820 {
struct hkResult
{
    int m_enum;
};

namespace hkString
{
    int strLen(const char* s);
}

class hkOArchive
{
public:
    int writeRaw(const void* buf, int nbytes);
};
void FUN_1417c5950(hkOArchive* a, unsigned char v);
void FUN_1417c59b0(hkOArchive* a, unsigned short v);
void FUN_1417c59e0(hkOArchive* a, unsigned int v);

class hkServerProcessHandler
{
public:
    virtual void slot0();
    virtual hkResult registerProcess(const char* name, int id);

    char pad08[0x18];
    hkOArchive* m_outStream;    // 0x20
};

// src: PC_PDB_2019 0x141a77820
hkResult hkServerProcessHandler::registerProcess(const char* name, int id)
{
    int len = hkString::strLen(name);
    if (len > 0xffff)
        len = 0xffff;
    FUN_1417c59e0(m_outStream, len + 7);
    FUN_1417c5950(m_outStream, 0xc0);
    FUN_1417c59e0(m_outStream, id);
    FUN_1417c59b0(m_outStream, (unsigned short)len);
    m_outStream->writeRaw(name, len);
    hkResult r;
    r.m_enum = 0;
    return r;
}
}   // namespace f4m_141a77820

// @f4 0x141a778d0
namespace f4m_141a778d0 {
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint64_t);

uint32_t * FUN_141a778d0(int64_t argument1,uint32_t *argument2,uint32_t argument3)
{
  FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(5));
  FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint8_t)(0xc1));
  FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(argument3));
  *argument2 = 0;
  return argument2;
}
}   // namespace f4m_141a778d0

// @f4 0x141a77930
namespace f4m_141a77930 {
struct hkResult_141a77930 {
    int m_enum;
};

void FUN_1414d7200(void* allocator, void* array, uint32_t itemSize);
extern "C" uint8_t DAT_14382a4d0;
struct hkArrayPtr_141a77930 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(void* const& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(&DAT_14382a4d0, this, sizeof(void*));
        m_data[m_size++] = e;
    }
};

struct hkObjectBase_141a77930 {
    virtual void unk00_141a77930();
    uint64_t unk08;
};

struct hkHandlerBase_141a77930 {
    virtual void unk00_141a77930();
    virtual void unk08_141a77930();
    virtual void unk10_141a77930();
    virtual void unk18_141a77930();
    virtual void unk20_141a77930();
    virtual void unk28_141a77930();
    virtual void dispatch_141a77930(uint32_t* info, uint32_t tag);
    virtual hkResult_141a77930 createProcess(int id);
};

struct hkProcessBase_141a77930 {
    virtual void unk00_141a77930();
    void* unk08;
    void* value18;
    void* value20;
    void* value28;
    uint64_t unk28;
};

struct hkCommandRouter_141a77930 {
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

struct hkServerProcessHandler_141a77930 : public hkObjectBase_141a77930, public hkHandlerBase_141a77930, public hkProcessBase_141a77930 {
    virtual hkResult_141a77930 createProcess(int id);

    hkCommandRouter_141a77930 m_commandRouter;
    hkArrayPtr_141a77930 m_processList;
    uint64_t m_contexts;
};

struct NewObject_141a77930 {
    virtual void unk00_141a77930();
    virtual void unk08_141a77930();
    virtual void unk10_141a77930();
    virtual void unk18_141a77930();
    virtual void unk20_141a77930();
    virtual void unk28_141a77930();
    virtual void finalize_141a77930();

    void* unk08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

extern "C" {
extern void* DAT_145b0a1a0;
int FUN_141a77d10(hkServerProcessHandler_141a77930* handler, uint32_t tag);
void* FUN_1419d1190(void* global, uint32_t tag, void* field);
void FUN_141a91760(void* state, void* object);
}

// src: PC_PDB_2019 0x141a77930
hkResult_141a77930 hkServerProcessHandler_141a77930::createProcess(int id)
{
    hkResult_141a77930 status;

    if (FUN_141a77d10(this, id) >= 0) {
        status.m_enum = 0;
        return status;
    }

    void* storage = FUN_1419d1190(DAT_145b0a1a0, id, &m_contexts);

    if (storage != 0) {
        NewObject_141a77930* created = (NewObject_141a77930*)storage;
        created->field10 = value18;
        created->field18 = value20;
        void* owner = 0;
        if (this) owner = static_cast<hkHandlerBase_141a77930*>(this);
        created->field28 = owner;
        created->field20 = value28;

        m_processList.pushBack(created);

        FUN_141a91760(&m_commandRouter, created);
        created->finalize_141a77930();

        uint32_t info;
        dispatch_141a77930(&info, id);

        status.m_enum = 0;
    } else {
        status.m_enum = 1;
    }
    return status;
}
}   // namespace f4m_141a77930

// @f4 0x141a77a40
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a77a40 {
// src: PC_PDB_2019 0x141a77a40

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

#define HK_FORCE_INLINE __forceinline

typedef unsigned long long hkUint64;

namespace hkMemUtil {
    // Copies one SIZE-byte element.
    template <unsigned int SIZE, unsigned int ALIGN>
    HK_FORCE_INLINE void memCpyOneAligned(void* dst, const void* src) {
        for (unsigned int i = 0; i < SIZE / sizeof(hkUint64); ++i) {
            static_cast<hkUint64*>(dst)[i] = static_cast<const hkUint64*>(src)[i];
        }
    }
}

struct hkContainerHeapAllocator {};

template <class T>
class hkArrayBase {
public:
    // Removes the element at index by moving the last element into its place (order not kept).
    HK_FORCE_INLINE void removeAt(int index) {
        m_size--;
        if (m_size != index) {
            hkMemUtil::memCpyOneAligned<sizeof(T), sizeof(T)>(m_data + index, m_data + m_size);
        }
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

class hkProcessContext;

class hkProcess {
public:
    virtual ~hkProcess();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
};

class hkProcessHandler {
public:
    virtual ~hkProcessHandler();
    virtual hkResult createProcess(int tag) = 0;
    virtual hkResult deleteProcess(int tag) = 0;
};

class hkCommandRouter {
public:
    void unregisterProcess(hkProcess* p);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess {
public:
    virtual hkResult createProcess(int tag);
    virtual hkResult deleteProcess(int id);

protected:
    int findProcessByTag(int tag);

public:
    hkCommandRouter m_commandRouter;
    hkArray<hkProcess*, hkContainerHeapAllocator> m_processList;
    hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
};

// Removes the process with the given tag from the process list and the command router, then deletes it.
hkResult hkServerProcessHandler::deleteProcess(int id) {
    int index = findProcessByTag(id);
    if (index >= 0) {
        hkProcess* p = m_processList[index];
        m_processList.removeAt(index);
        m_commandRouter.unregisterProcess(p);
        if (p) {
            delete p;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141a77a40
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a77af0
namespace f4m_141a77af0 {
typedef uint64_t (*Callback0R)(void);
extern uint64_t FUN_141a77d10(uint64_t, uint32_t);

uint64_t FUN_141a77af0(int64_t *argument1)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x10)))());
  if (value1 != -1) {
    value1 = (int)FUN_141a77d10((uint64_t)(argument1 + -2), (uint32_t)(value1));
    if (value1 != -1) {
      return *(uint64_t *)(argument1[0xc] + (int64_t)value1 * 8);
    }
  }
  return 0;
}
}   // namespace f4m_141a77af0

// @f4 0x141a77b40
namespace f4m_141a77b40 {
class hkProcess;
class hkProcessContext;

// Havok 2014.1 hkCommandRouter.h
class hkCommandRouter : public hkReferencedObject
{
	protected:
		hkPointerMultiMap< hkUint8, hkProcess* > m_commandMap;
		bool m_haveClientVersion;
};

// Havok 2014.1 hkProcessHandler.h
class hkProcessHandler
{
	public:
		virtual ~hkProcessHandler() {}
		virtual hkResult registerProcess(const char* name, int id) = 0;
		virtual int getProcessId(const char* name) = 0;
		virtual const char* getProcessName( int id ) = 0;
		virtual hkProcess* getProcessByName( const char* name ) = 0;
		virtual void getProcessesByType( int type, hkArray<hkProcess*>& processes ) = 0;
		virtual hkResult selectProcess(int id) = 0;
		virtual hkResult createProcess(int id) = 0;
		virtual hkResult deleteProcess(int id) = 0;
};

class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;

// Havok 2014.1 hkProcess.h
class hkProcess
{
	public:
		enum ProcessType
		{
			HK_PROCESS_TYPE_UNKNOWN = -1,
		};
		virtual ~hkProcess() {}
		virtual int getProcessTag() = 0;
		virtual ProcessType getType() const { return HK_PROCESS_TYPE_UNKNOWN; }

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkServerProcessHandler.h
class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
	public:
		virtual hkResult registerProcess(const char* name, int tag);
		virtual hkResult selectProcess(int tag);
		virtual hkResult createProcess(int tag);
		virtual hkResult deleteProcess(int tag);
		virtual int getProcessId(const char* name);
		virtual const char* getProcessName( int tag );
		virtual hkProcess* getProcessByName( const char* name );
		virtual void getProcessesByType( int type, hkArray<hkProcess*>& processes );
		virtual int getProcessTag();

	protected:
		hkCommandRouter m_commandRouter;
		hkArray<hkProcess*> m_processList;
		hkArray<hkProcessContext*> m_contexts;
};

// src: PC_PDB_2019 0x141a77b40
void hkServerProcessHandler::getProcessesByType( int type, hkArray<hkProcess*>& processes )
{
	processes.clear();
	for (int i = 0; i < m_processList.getSize(); ++i)
	{
		if ( m_processList[i]->getType() == type )
		{
			processes.pushBack( m_processList[i] );
		}
	}
}
}   // namespace f4m_141a77b40

// @f4 0x141a77bf0
namespace f4m_141a77bf0 {
class hkDisplaySerializeIStream;

class hkBool {
public:
    hkBool();
    hkBool(const hkBool& other);
    unsigned char m_value;
};

class hkCommandRouter {
public:
    hkBool consumeCommands(hkDisplaySerializeIStream* stream);
};

class hkProcessBase {
public:
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void f4() = 0;
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void step(float frameTimeInMs) = 0;
};

struct ProcessList {
    hkProcessBase** m_data;
    int m_size;
    int m_capacity;
};

class DelegateBase {
public:
    virtual void g0() {}
    virtual void g1() {}
    virtual void g2() {}
    virtual void g3() {}
    virtual void g4() {}
    virtual void g5() {}
    virtual void g6() {}
    virtual void step(float frameTimeInMs) {}
};

struct DelegateHolder {
    char m_pad[0x10];
    DelegateBase m_base;
    char m_rest[0x30];
};

struct Handler {
    char m_pad0[0x10];
    hkDisplaySerializeIStream* m_stream;
    char m_pad18[8];
    char* m_delegateField;
    char m_pad28[8];
    hkCommandRouter m_router;
    char m_pad31[0x27];
    ProcessList m_processes;
    char m_pad68[0x10];
};

void FUN_141a77bf0(Handler* self, float frameTimeInMs)
{
    int count = self->m_processes.m_size - 1;
    for (int i = count; i >= 0; --i)
        self->m_processes.m_data[i]->step(frameTimeInMs);

    if (self->m_stream)
        self->m_router.consumeCommands(self->m_stream);

    DelegateHolder* holder = self->m_delegateField
        ? reinterpret_cast<DelegateHolder*>(self->m_delegateField - 0x40)
        : 0;
    holder->m_base.step(frameTimeInMs);
}
}   // namespace f4m_141a77bf0

// @f4 0x141a77c80
namespace f4m_141a77c80 {
struct hkResult
{
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    char pad08[8];
};

class hkProcessHandler
{
public:
    virtual ~hkProcessHandler();
    virtual hkResult registerProcess(const char* name, int id);
};

class hkProcess
{
public:
    virtual ~hkProcess();
    char pad08[0x10];
};

struct hkProcessFactoryEntry
{
    const char* m_name;
    char pad[0x10];
};

struct hkProcessFactory
{
    char pad[0x18];
    hkProcessFactoryEntry* m_entries;
    int m_size;
};

extern hkProcessFactory* DAT_145b0a1a0;

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    char pad30[0x70 - 0x30];
    hkResult registerAllAvailableProcesss();
};

// src: PC_PDB_2019 0x141a77c80
hkResult hkServerProcessHandler::registerAllAvailableProcesss()
{
    hkProcessFactory* factory = DAT_145b0a1a0;
    for (int i = 0; i < factory->m_size; i++)
    {
        registerProcess((const char*)((uintptr_t)factory->m_entries[i].m_name & ~(uintptr_t)1), i);
    }
    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace f4m_141a77c80

// @f4 0x141a77d10
namespace f4m_141a77d10 {
struct Item_141a77d10 {
    virtual int unk00();
    virtual int unk08();
};

struct ItemList_141a77d10 {
    uint8_t unk00[0x70];
    Item_141a77d10** items;
    int32_t count;
};

int FUN_141a77d10(ItemList_141a77d10* list, int id)
{
    int64_t count = list->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        do {
            Item_141a77d10* item = list->items[i];
            if (item->unk08() == id)
                return index;
            ++i;
            ++index;
        } while (i < count);
    }
    return -1;
}
}   // namespace f4m_141a77d10

// @f4 0x141a77d80
namespace f4m_141a77d80 {
struct Allocator_141a77d80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_141a77d80(Allocator_141a77d80* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141a77d80

// @f4 0x141a77e00
namespace f4m_141a77e00 {
void FUN_1419ea2b0(void*);

void* FUN_141a77e00(void* apArg1)
{
    FUN_1419ea2b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141a77e00

// @f4 0x141a77e20
namespace f4m_141a77e20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e00358[];
void FUN_1419ea2b0(void*);

void* FUN_141a77e20(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e00358;
    FUN_1419ea2b0(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141a77e20

// @f4 0x141a77e70
namespace f4m_141a77e70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1419ea400(void*);

void* FUN_141a77e70(Object* apArg1)
{
    FUN_1419ea400(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a77e70

// @f4 0x141a77eb0
namespace f4m_141a77eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 1 allocates a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

// src: PC_PDB_2019 (class)
class hkDisplaySerializeOStream {
public:
    static void* operator new(size_t nbytes);
};

// The class allocator: blocks come from the heap of the calling thread's router.
// src: PC_PDB_2019 0x141a77eb0
void* hkDisplaySerializeOStream::operator new(size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141a77eb0

// @f4 0x141a77ee0
namespace f4m_141a77ee0 {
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

void FUN_141a77ee0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a77ee0

// @f4 0x141a77f10
namespace f4m_141a77f10 {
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

void FUN_141a77f10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a77f10

// @f4 0x141a77f40
namespace f4m_141a77f40 {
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

void FUN_141a77f40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a77f40

// @f4 0x141a77f90
namespace f4m_141a77f90 {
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

void FUN_141a77f90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a77f90

// @f4 0x141a77fe0
namespace f4m_141a77fe0 {
struct hkMemoryAllocator_141a77fe0 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141a77fe0 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141a77fe0& operator=(const hkArray_141a77fe0& a);
};

// src: PC_PDB_2019 0x141a77fe0
hkArray_141a77fe0& hkArray_141a77fe0::operator=(const hkArray_141a77fe0& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141a77fe0*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141a77fe0*)DAT_14382a4d0)->bufAlloc(req);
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
}   // namespace f4m_141a77fe0
