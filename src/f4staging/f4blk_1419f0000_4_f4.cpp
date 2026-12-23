// src/f4staging/f4blk_1419f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419f4c00
namespace f4m_1419f4c00 {
// src: PC_PDB_2019 0x1419f4c00
// hkgpJobQueue::appendJob<hkgpCgoInternal::UpdateJob>
// (Havok/Common/Internal/GeometryProcessing/CollisionGeometryOptimizer/hkgpCgoInternals.cpp): wraps a copy of
// the job in a heap-allocated Box with its multiplicity and pushes it onto the queue.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) throw();
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkInplaceArray<T, N>: an hkArray using N elements of inline storage)
template <class T, int N>
class hkInplaceArray
{
public:
    hkInplaceArray() : m_data(m_storage), m_size(0), m_capacityAndFlags(N | 0x80000000) {}

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
    T m_storage[N];             // 10
};

class hkgpCgoInternal
{
public:
    struct EdgeInfo;

    // src: PC_PDB_2019 (hkgpCgoInternal::UpdateJob)
    struct UpdateJob
    {
        hkgpCgoInternal* m_instance;   // 00
        EdgeInfo** m_edges;            // 08
        int m_count;                   // 10
    };
};

// src: PC_PDB_2019 (hkgpJobQueue, reduced)
struct hkgpJobQueue
{
    // src: Havok (hkgpJobQueue::IJob)
    struct __declspec(novtable) IJob
    {
        static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

        IJob(int multiplicity) : m_id(-1), m_multiplicity(multiplicity) {}
        virtual ~IJob() {}
        virtual void run() = 0;

        int m_id;                              // 08
        int m_multiplicity;                    // 0C
        hkInplaceArray<int, 8> m_jobIds;       // 10
    };

    // src: RTTI (hkgpJobQueue::Box<JOB>)
    template <class JOB>
    struct Box : public IJob
    {
        Box(const JOB& job, int multiplicity) : IJob(multiplicity), m_job(job) {}
        virtual ~Box();
        virtual void run();

        JOB m_job;   // 40
    };

    template <class JOB>
    void appendJob(const JOB& job, int multiplicity)
    {
        push(new Box<JOB>(job, multiplicity));
    }

private:
    void push(IJob* job);
};

template void hkgpJobQueue::appendJob<hkgpCgoInternal::UpdateJob>(const hkgpCgoInternal::UpdateJob& job, int multiplicity);
}   // namespace f4m_1419f4c00
