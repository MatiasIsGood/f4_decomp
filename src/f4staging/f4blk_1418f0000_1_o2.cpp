// src/f4staging/f4blk_1418f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418f12d0
namespace f4m_1418f12d0 {
struct Handle_1418f0b70;

struct Object_1418f12d0;

struct Node_1418f12d0 {
    uint8_t unk00[0x18];                  
};

struct Manager_1418f12d0 {
    virtual void unk00();                 
    virtual void unk08();                 
    virtual void unk10(Object_1418f12d0* object, uint32_t size); 
};

struct Object_1418f12d0 {
    uint8_t unk00[0x38];                  
    Node_1418f12d0 nodes[20];             
};

struct ThreadState_1418f12d0 {
    uint8_t unk00[0x58];                  
    Manager_1418f12d0* manager;           
};

extern DWORD DAT_145b02960;
void FUN_1418f0b20(Handle_1418f0b70*);

Object_1418f12d0* FUN_1418f12d0(Object_1418f12d0* object, uint32_t flags)
{
    Node_1418f12d0* node = object->nodes + 20;
    for (int i = 19; i >= 0; --i)
        FUN_1418f0b20(reinterpret_cast<Handle_1418f0b70*>(--node));

    if ((flags & 1) && object) {
        ThreadState_1418f12d0* state = (ThreadState_1418f12d0*)TlsGetValue((*reinterpret_cast<uint32_t*>(&DAT_145b02960)));
        state->manager->unk10(object, 0x220);
    }

    return object;
}
}   // namespace f4m_1418f12d0

// @f4 0x1418f1360
namespace f4m_1418f1360 {
extern uint32_t DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkSemaphore {
public:
    void* m_semaphore;

    ~hkSemaphore();

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
            router->m_heap->blockFree(p, sizeof(hkSemaphore));
        }
    }
};

// src: PC_PDB_2019 0x1418f1360
void* FUN_1418f1360(hkSemaphore* self, unsigned int flags) {
    self->~hkSemaphore();
    if (flags & 1) {
        hkSemaphore::operator delete(self);
    }
    return self;
}
}   // namespace f4m_1418f1360

// @f4 0x1418f13b0
namespace f4m_1418f13b0 {
// src: PC_PDB_2019 0x1418f13b0

struct hkMemoryAllocator_1418f13b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1418f13b0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1418f13b0(hkArrayBase_1418f13b0* self, hkMemoryAllocator_1418f13b0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1418f13b0

// @f4 0x1418f1400
namespace f4m_1418f1400 {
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
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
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
class hkJobQueue { public: struct CustomJobTypeSetup { int a, b, c; }; };

// src: PC_PDB_2019 0x1418f1400
template <>
hkJobQueue::CustomJobTypeSetup& hkArrayBase<hkJobQueue::CustomJobTypeSetup>::_expandOne(hkMemoryAllocator& alloc) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkJobQueue::CustomJobTypeSetup));
    return m_data[m_size++];
}
}   // namespace f4m_1418f1400

// @f4 0x1418f1460
namespace f4m_1418f1460 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f1460)

struct hkMemoryAllocator_1418f1460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418f1460 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1418f1460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418f1460() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f1460*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f1460<Elem_1418f1460>;
}   // namespace f4m_1418f1460

// @f4 0x1418f14c0
namespace f4m_1418f14c0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }

    template<typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x1418f14c0
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArray& operator=(const hkArray& a)
    {
        if (this->getCapacity() < a.getSize())
        {
            if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
                Allocator::get(this).template _bufFree<T>(this->m_data, this->getCapacity());
            int n = a.getSize();
            this->m_data = Allocator::get(this).template _bufAlloc<T>(n);
            this->m_capacityAndFlags = n;
        }
        this->m_size = a.getSize();
        hkArrayBase<T>::copy(this->m_data, a.m_data, this->m_size);
        return *this;
    }
};

template void hkArrayBase<hkArray<int, hkContainerHeapAllocator> >::copy(hkArray<int, hkContainerHeapAllocator>* dst, const hkArray<int, hkContainerHeapAllocator>* src, int n);
}   // namespace f4m_1418f14c0

// @f4 0x1418f1840
namespace f4m_1418f1840 {
struct hkJob
{
    __declspec(align(16)) uint16_t m_jobSubType;
    uint8_t m_jobType;
    uint8_t m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
    uint64_t m_cellRules;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        uint8_t m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void dequeue(T& data);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f1840
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::dequeue(hkJobQueue::JobQueueEntry& data)
{
    data = m_data[m_head];
    m_head++;
    if (m_head == m_capacity)
    {
        m_head = 0;
    }
    m_elementsInUse--;
}
}   // namespace f4m_1418f1840

// @f4 0x1418f1900
namespace f4m_1418f1900 {
struct hkJob
{
    uint64_t m_unk00;
    uint64_t m_unk08;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        unsigned char m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void setCapacity(int n);
    void enqueue(const T& element);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f1900
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::enqueue(const hkJobQueue::JobQueueEntry& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    if (m_tail == m_capacity)
    {
        m_tail = 0;
    }

    m_data[m_tail] = element;
    ++m_tail;
    ++m_elementsInUse;
}
}   // namespace f4m_1418f1900

// @f4 0x1418f19e0
namespace f4m_1418f19e0 {
struct hkJob
{
    __declspec(align(16)) uint16_t m_jobSubType;
    uint8_t m_jobType;
    uint8_t m_jobSpuType;
    uint16_t m_size;
    int16_t m_threadAffinity;
    uint64_t m_cellRules;
};

class hkJobQueue
{
public:
    struct JobQueueEntry : public hkJob
    {
        uint8_t m_data[240];
    };
};

template <class T>
class hkQueue
{
public:
    void enqueueInFront(const T& element);
    void setCapacity(int capacity);

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x1418f19e0
template <>
void hkQueue<hkJobQueue::JobQueueEntry>::enqueueInFront(const hkJobQueue::JobQueueEntry& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }
    if (m_head == 0)
    {
        m_head = m_capacity;
    }
    m_head--;
    m_data[m_head] = element;
    m_elementsInUse++;
}
}   // namespace f4m_1418f19e0

// @f4 0x1418f1ab0
namespace f4m_1418f1ab0 {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12_1414b88f0
{
    float v[3];
};

struct Array_1414b88f0
{
    Elem12_1414b88f0* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(uint8_t& alloc, void* array, int sizeElem);

Elem12_1414b88f0* FUN_1418f1ab0(Array_1414b88f0* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Elem12_1414b88f0));
    return &array->m_data[array->m_size++];
}
}   // namespace f4m_1418f1ab0

// @f4 0x1418f1f00
namespace f4m_1418f1f00 {
extern uint32_t DAT_145b07bd4;

struct JobQueue_1418f1f00;

struct JobQueueEntry_1418f1f00
{
    uint8_t unk00;      
    uint8_t unk01;      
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
};

struct JobQueueStorage_1418f1f00
{
    uint8_t* unk00;     
};

struct QueueSlot_1418f1f00
{
    JobQueueStorage_1418f1f00 unk00;  
    int32_t unk08;                    
    int32_t unk0c;                    
    uint32_t unk10;                   
    int32_t pendingCount;             
};

struct DynamicData_1418f1f00
{
    uint16_t unk00[0x1c];             
    QueueSlot_1418f1f00 unk38[0x16];  
};

struct QueueOrder_1418f1f00
{
    int8_t unk00[0x16];               
};

typedef int (*PopJobFunc_1418f1f00)(JobQueue_1418f1f00* queue, DynamicData_1418f1f00* data,
                                    JobQueueEntry_1418f1f00* job, void* jobOut);

struct JobQueue_1418f1f00
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    PopJobFunc_1418f1f00 unk30;       
    uint64_t unk38;                   
    int32_t unk40;                    
    int32_t unk44;                    
    int32_t unk48;                    
    int32_t unk4c;                    
    int32_t unk50;                    
    int32_t unk54;                    
    int32_t unk58;                    
    int32_t unk5c;                    
    int32_t unk60;                    
    int32_t unk64;                    
    int32_t unk68;                    
    int32_t unk6c;                    
    int32_t unk70;                    
    int32_t unk74;                    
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
    int32_t unkc8;                    
    QueueOrder_1418f1f00 unkcc[5];    
    int8_t unk13a[12];                
};

void FUN_1418f19e0(JobQueueStorage_1418f1f00* queue, const JobQueueEntry_1418f1f00& job);
void FUN_1418f0580(JobQueue_1418f1f00* queue, int32_t queueIndex, DynamicData_1418f1f00* data);

// src: PC_PDB_2019 0x1418f1f00
int FUN_1418f1f00(JobQueue_1418f1f00* queue, void* jobOut, DynamicData_1418f1f00* data)
{
    int32_t tlsThread = (int32_t)(uintptr_t)TlsGetValue(DAT_145b07bd4);
    int32_t threadIndex;
    if (tlsThread == 0)
        threadIndex = queue->unk70;
    else
    {
        int32_t tlsIndex = (int32_t)(uintptr_t)TlsGetValue(DAT_145b07bd4);
        threadIndex = queue->unk13a[tlsIndex];
    }

    const QueueOrder_1418f1f00* orders = queue->unkcc;
    const int8_t* cursor = orders[threadIndex].unk00;
    int32_t queueIndex = cursor[0];

    while (queueIndex >= 0)
    {
        ++cursor;

        QueueSlot_1418f1f00* slot = &data->unk38[queueIndex];
        if (slot->pendingCount != 0)
        {
            int32_t current = slot->unk0c;
            JobQueueEntry_1418f1f00 job;
            uint8_t* source = slot->unk00.unk00 + (static_cast<int64_t>(current) << 8);
            memcpy(&job, source, 0x100);

            int32_t next = current + 1;
            if (next == slot->unk08)
                next = 0;
            --slot->pendingCount;
            slot->unk0c = next;

            int32_t result = queue->unk30(queue, data, &job, jobOut);
            if (result == 1)
            {
                FUN_1418f19e0(&slot->unk00, job);
                FUN_1418f0580(queue, queueIndex, data);
            }

            uint32_t counter = job.unk01;
            ++data->unk00[counter];
            return queueIndex;
        }

        queueIndex = cursor[0];
    }

    return -1;
}
}   // namespace f4m_1418f1f00
