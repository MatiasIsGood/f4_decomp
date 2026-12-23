// src/f4staging/f4blk_1412e0000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1412ed270
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412ed270 {
// src: PC_PDB_2019 0x1412ed270
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSScript
{
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface() {}
    };

    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter() {}
    };

    struct IObjectHandlePolicy
    {
        virtual void vfunc00() = 0;
        virtual void vfunc08() = 0;
        virtual void vfunc10() = 0;
        virtual void vfunc18() = 0;
        virtual void vfunc20() = 0;
        virtual void vfunc28() = 0;
        virtual void* GetEmptyHandle() = 0;
    };

    class VirtualMachine
    {
    public:
        virtual void Release(int flags) = 0;
        long refCount;
        virtual void vfunc08() = 0;
        virtual void vfunc10() = 0;
        virtual void vfunc18() = 0;
        virtual void vfunc20() = 0;
        virtual void vfunc28() = 0;
        virtual void vfunc30() = 0;
        virtual void vfunc38() = 0;
        virtual void vfunc40() = 0;
        virtual void vfunc48() = 0;
        virtual void vfunc50() = 0;
        virtual void vfunc58() = 0;
        virtual void vfunc60() = 0;
        virtual void vfunc68() = 0;
        virtual void vfunc70() = 0;
        virtual void vfunc78() = 0;
        virtual void vfunc80() = 0;
        virtual void vfunc88() = 0;
        virtual void vfunc90() = 0;
        virtual void vfunc98() = 0;
        virtual void vfunca0() = 0;
        virtual void vfunca8() = 0;
        virtual void vfuncb0() = 0;
        virtual void vfuncb8() = 0;
        virtual void vfuncc0() = 0;
        virtual void vfuncc8() = 0;
        virtual void vfuncd0() = 0;
        virtual void vfuncd8() = 0;
        virtual void vfunce0() = 0;
        virtual void vfunce8() = 0;
        virtual void vfuncf0() = 0;
        virtual void vfuncf8() = 0;
        virtual void vfunc100() = 0;
        virtual void vfunc108() = 0;
        virtual void vfunc110() = 0;
        virtual void vfunc118() = 0;
        virtual void vfunc120() = 0;
        virtual void vfunc128() = 0;
        virtual void vfunc130() = 0;
        virtual void vfunc138() = 0;
        virtual void vfunc140() = 0;
        virtual void vfunc148() = 0;
        virtual void vfunc150() = 0;
        virtual void vfunc158() = 0;
        virtual void vfunc160() = 0;
        virtual void vfunc168() = 0;
        virtual void vfunc170() = 0;
        virtual void vfunc178() = 0;
        virtual void vfunc180() = 0;
        virtual void vfunc188() = 0;
        virtual void vfunc190() = 0;
        virtual IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
    };
}

class GameVM
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    BSScript::VirtualMachine* vm;
};

extern GameVM* DAT_1458d3308;

class BSStorage
{
public:
    virtual void vfunc00() = 0;
    virtual void vfunc08() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc18() = 0;
    virtual int Read(int size, uint32_t* out) const = 0;
};

template <class T>
class VMSmartPtr
{
public:
    T* pObject;

    VMSmartPtr(T* ptr) : pObject(0)
    {
        if (ptr)
        {
            pObject = ptr;
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~VMSmartPtr()
    {
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->refCount) == 0)
            {
                pObject->Release(1);
            }
        }
    }

    T* operator->() const { return pObject; }
};

namespace GameScript
{
    namespace
    {
        struct HitFilter
        {
            void* handlePolicy;
            uint64_t sourceHandle;
            uint64_t projectileHandle;
            uint64_t targetHandle;
            bool active;

            HitFilter()
                : sourceHandle(0)
                , projectileHandle(0)
                , targetHandle(0)
                , active(true)
            {
                VMSmartPtr<BSScript::VirtualMachine> vm(DAT_1458d3308->vm);
                handlePolicy = vm->GetObjectHandlePolicy()->GetEmptyHandle();
            }
        };

        struct FilterArray : BSTArrayHeapAllocator, BSTArrayBase
        {
            void Clear()
            {
                if (data)
                {
                    Deallocate();
                    size = 0;
                }
            }

            void PushBack(const HitFilter& element)
            {
                uint32_t position = AddUninitialized(
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                    capacity,
                    sizeof(HitFilter));
                if (position != 0xFFFFFFFF)
                {
                    HitFilter* dest = static_cast<HitFilter*>(data) + position;
                    if (dest)
                    {
                        *dest = element;
                    }
                }
            }
        };

        class HitFilterSet
        {
        public:
            uint64_t refCount;
            FilterArray filters;

            bool Load(const BSScript::IVMSaveLoadInterface& saveLoad,
                      const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                      const BSStorage& aStorage,
                      bool& newFilter);
        };
    }
}

bool FUN_1412ecc20(void* element, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage);

// src: PC_PDB_2019 0x1412ed270
bool GameScript::HitFilterSet::Load(
    const BSScript::IVMSaveLoadInterface&,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    const BSStorage& aStorage,
    bool&)
{
    uint32_t count = 0;
    uint32_t out;
    int status = aStorage.Read(4, &out);
    if (status == 0)
    {
        count = out;
    }
    bool ok = (status == 0);

    filters.Clear();

    uint32_t index = 0;
    while (ok && index < count)
    {
        HitFilter element;
        ok = FUN_1412ecc20(&element, aHandleReaderWriter, aStorage);
        if (ok)
        {
            filters.PushBack(element);
        }
        ++index;
    }
    return ok;
}
}   // namespace f4m_1412ed270
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
