// src/f4staging/f4blk_141b80000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141b80980
namespace f4m_141b80980 {
// src: PC_PDB_2019 0x141b80980
// BSResource::`anonymous namespace'::DevNull::~DevNull() (BSResource/BSResource.cpp): releases the two null streams,
// clears the singleton instance and unmounts the base location.

extern void* DAT_145c07ec8;   // DevNull's singleton instance pointer (src: PC_PDB_2019 data name)
extern const void* const DAT_142e13a58[];   // DevNull's vtable (anonymous-namespace name, not reproducible)

namespace BSResource
{
    struct Info;

    // src: PC_PDB_2019 (BSResource::StreamBase)
    class StreamBase
    {
    public:
        virtual ~StreamBase() throw();

        uint32_t DecRef()
        {
            uint32_t uiFlags = uiStreamFlags;
            uint32_t uiOld;
            uint32_t uiNew;
            do {
                uiOld = uiFlags;
                uiNew = uiOld - 0x1000;
                uiFlags = _InterlockedCompareExchange((long*)&uiStreamFlags, uiNew, uiOld);
            } while (uiFlags != uiOld);
            return uiNew & 0xFFFFF000;
        }

        uint32_t uiTotalSize;     // +08
        uint32_t uiStreamFlags;   // +0C
    };

    // src: PC_PDB_2019 (BSTSmartPointer<T>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        ~BSTSmartPointer()
        {
            T* pObj = pObject;
            if (pObj && pObj->DecRef() == 0) {
                delete pObj;
            }
        }

        T* pObject;
    };

    // src: PC_PDB_2019 (BSResource::Location)
    class Location
    {
    public:
        virtual ~Location()
        {
            if (bMounted)
                Unmount();
        }
        void Unmount() { DoUnmount(); }
        virtual int DoMount();
        virtual void DoUnmount() throw();

        bool bMounted;  // 08
    };

    namespace
    {
        // src: PC_PDB_2019 (BSTSingletonSDM traits and static buffer policies, empty)
        struct DevNullTraits
        {
        };

        struct DevNullBuffer
        {
        };

        // src: PC_PDB_2019 (BSTSingletonSDM<DevNull>, reduced to the instance it clears)
        struct DevNullSingleton : public DevNullTraits, public DevNullBuffer
        {
            ~DevNullSingleton() { DAT_145c07ec8 = 0; }
        };

        // src: PC_PDB_2019 (BSResource::`anonymous namespace'::DevNull)
        class __declspec(novtable) DevNull : public Location, public DevNullSingleton
        {
        public:
            virtual ~DevNull();

            BSTSmartPointer<StreamBase> spStream;        // 18
            BSTSmartPointer<StreamBase> spAsyncStream;   // 20
        };

        DevNull::~DevNull()
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142e13a58;
        }
    }
}
}   // namespace f4m_141b80980
