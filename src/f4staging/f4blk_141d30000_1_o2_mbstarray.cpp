// src/f4staging/f4blk_141d30000_1_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141d310c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d310c0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern bool DAT_14384fd20;
extern const wchar_t DAT_142e37120[];

namespace BSGraphics
{
    struct DepthStencilTargetProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        unsigned int uiArraySize;
        unsigned int uiMultiSample;
        unsigned int uiFlags;
        unsigned int uiPad;
    };

    class Renderer
    {
    protected:
        unsigned int CreateDepthStencilTarget(int aiTarget, const wchar_t* apName, const DepthStencilTargetProperties& arProperties);
        friend class RenderTargetManager;
    };

    struct DepthStencilGroup
    {
        DepthStencilGroup() : pFirst(0) {}
        void* operator new(size_t aSize)
        {
            return MemoryManager::Instance().Allocate(aSize, 0, false);
        }

        DepthStencilTargetProperties kProperties;
        void* pFirst;
    };

    struct DepthStencilPersistencyEntry
    {
        signed char ePersistency;
        signed char cPad;
    };

    template <class T>
    class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        void Add(const T& arItem)
        {
            const unsigned int idx = AddUninitialized(
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                capacity,
                sizeof(T));
            if (idx != static_cast<unsigned int>(-1)) {
                T* pSlot = static_cast<T*>(data) + idx;
                if (pSlot) {
                    new (pSlot) T(arItem);
                }
            }
        }
    };

    struct FindGroupFunctor_141d310c0
    {
        const DepthStencilTargetProperties* pProperties;
        DepthStencilGroup** ppOutGroup;
    };
}

extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::DepthStencilPersistencyEntry DAT_146542aa8[13];
extern unsigned long long DAT_146542980[13];
extern BSGraphics::DepthStencilGroup* DAT_1465425f0[13];
extern BSGraphics::BSTArray<BSGraphics::DepthStencilGroup*> DAT_146542ae0;

extern "C" void FUN_141d33d90(
    BSGraphics::BSTArray<BSGraphics::DepthStencilGroup*>* apArray,
    const BSGraphics::FindGroupFunctor_141d310c0& arFunctor);

namespace BSGraphics
{
    class RenderTargetManager
    {
    public:
        enum TARGET_PERSISTENCY : signed char
        {
            TARGET_PERSISTENCY_DYNAMIC = 0,
            TARGET_PERSISTENCY_PERSISTENT = 1,
            TARGET_PERSISTENCY_NONE = 2
        };

        void CreateDepthStencilTarget(int aiTarget, const DepthStencilTargetProperties& arProperties, TARGET_PERSISTENCY aePersistency);

        unsigned char pad00[0xc80];
        DepthStencilTargetProperties kDepthStencilTargetProperties[30];
        unsigned char padF50[0x4];
        unsigned int uiDepthStencilTargetIDs[13];
    };
}

// src: PC_PDB_2019 0x141d310c0
void BSGraphics::RenderTargetManager::CreateDepthStencilTarget(
    int aiTarget,
    const DepthStencilTargetProperties& arProperties,
    TARGET_PERSISTENCY aePersistency)
{
    if (DAT_14384fd20) {
        aePersistency = TARGET_PERSISTENCY_PERSISTENT;
    }

    kDepthStencilTargetProperties[aiTarget] = arProperties;
    DAT_146542aa8[aiTarget].ePersistency = aePersistency;

    switch (aePersistency) {
    case TARGET_PERSISTENCY_DYNAMIC:
    {
        uiDepthStencilTargetIDs[aiTarget] = static_cast<unsigned int>(-1);
        DAT_146542980[aiTarget] = 0;

        DepthStencilGroup* pGroup = 0;
        {
            FindGroupFunctor_141d310c0 functor;
            functor.pProperties = &arProperties;
            functor.ppOutGroup = &pGroup;
            FUN_141d33d90(&DAT_146542ae0, functor);
        }

        if (!pGroup) {
            pGroup = new DepthStencilGroup();
            pGroup->kProperties = arProperties;
            DAT_146542ae0.Add(pGroup);
        }
        DAT_1465425f0[aiTarget] = pGroup;
        break;
    }
    case TARGET_PERSISTENCY_PERSISTENT:
        uiDepthStencilTargetIDs[aiTarget] = DAT_1461e0900.CreateDepthStencilTarget(
            aiTarget, DAT_142e37120, kDepthStencilTargetProperties[aiTarget]);
        DAT_146542980[aiTarget] = static_cast<unsigned long long>(-1);
        break;
    case TARGET_PERSISTENCY_NONE:
        DAT_146542980[aiTarget] = 0;
        DAT_1465425f0[aiTarget] = 0;
        break;
    }
}
}   // namespace f4m_141d310c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
