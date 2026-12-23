// src/f4staging/f4blk_141a90000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a92060
namespace f4m_141a92060 {
class hkDisplaySerializeOStream;
class hkDisplaySerializeIStream;

class hkCriticalSection {
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    __forceinline void __cdecl operator delete(void*, hk_size_t) {}

    hkCriticalSection(int spinCount = 0);

    char m_criticalSection[0x28];
};

class hkProcess {
public:
    __forceinline hkProcess() : m_selectable(0) {}
    virtual ~hkProcess() {}

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    char m_pad20[0x10];
};

class hkDebugDisplayHandler {
public:
    __forceinline hkDebugDisplayHandler() {}
    virtual ~hkDebugDisplayHandler() {}
};

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    struct UnbuiltGeometryInfo {};

    hkServerDebugDisplayHandler(hkDisplaySerializeOStream* outStream, hkDisplaySerializeIStream* inStream);

    hkCriticalSection* m_outstreamLock;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingRequests;
    hkArray<UnbuiltGeometryInfo, hkContainerHeapAllocator> m_geometriesAwaitingDeparture;
    hkReferencedObject* m_continueData;
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_hashCountMap;
    int m_simpleShapesPerPart;
    int m_simpleShapesPerFrame;
    hkBool m_sendHashes;
};

// src: PC_PDB_2019 0x141a92060
hkServerDebugDisplayHandler::hkServerDebugDisplayHandler(hkDisplaySerializeOStream* outStream, hkDisplaySerializeIStream* inStream)
    : m_continueData(0)
    , m_simpleShapesPerPart(0)
    , m_simpleShapesPerFrame(0)
    , m_sendHashes(0) {
    m_outStream = outStream;
    m_inStream = inStream;
    m_outstreamLock = new hkCriticalSection(1000);
}
}   // namespace f4m_141a92060

// @f4 0x141a92140
namespace f4m_141a92140 {
extern "C" {
    __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t DAT_145b02960;
    extern char DAT_14382a4d0[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkCriticalSection {
public:
    uint8_t m_section[0x28];

    __forceinline ~hkCriticalSection() {
        DeleteCriticalSection(m_section);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkCriticalSection)));
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

class hkProcess {
public:
    virtual ~hkProcess() {}
    uint8_t unk08[0x28];
};

class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler() {}
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    uint8_t unk00[0x10];
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }
};

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    struct UnbuiltGeometryInfo {
        uint64_t m_id;
        hkReferencedObject* m_geometry;
        hkReferencedObject* m_displayGeometry;
    };

    virtual ~hkServerDebugDisplayHandler();

    hkCriticalSection* m_outstreamLock;
    hkPodArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
    hkPodArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
    hkReferencedObject* m_continueData;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_hashCountMap;
    int m_simpleShapesPerPart;
    int m_simpleShapesPerFrame;
    uint8_t m_sendHashes;
};

// src: PC_PDB_2019 0x141a92140
hkServerDebugDisplayHandler::~hkServerDebugDisplayHandler() {
    delete m_outstreamLock;
    for (int i = 0, n = m_geometriesAwaitingRequests.m_size; i < n; ++i) {
        m_geometriesAwaitingRequests.m_data[i].m_displayGeometry->removeReference();
        m_geometriesAwaitingRequests.m_data[i].m_geometry->removeReference();
    }
    for (int i = 0, n = m_geometriesAwaitingDeparture.m_size; i < n; ++i) {
        m_geometriesAwaitingDeparture.m_data[i].m_displayGeometry->removeReference();
        m_geometriesAwaitingDeparture.m_data[i].m_geometry->removeReference();
    }
    if (m_continueData) {
        m_continueData->removeReference();
    }
}
}   // namespace f4m_141a92140
