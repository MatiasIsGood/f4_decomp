// src/f4staging/f4blk_1425c0000_a_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1425ca490
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425ca490 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform {
    class BSCreation {
    public:
        ~BSCreation();

        uint8_t unk00[2];
        uint8_t ucFlag02;
        uint8_t unk03[0x105];
    };
}

struct BSCreationConstIter {
    const BSPlatform::BSCreation* p;
    BSCreationConstIter() {}
};

struct LocalIter {
    const BSPlatform::BSCreation* p;
    LocalIter(const BSCreationConstIter& it) : p(it.p) {}
    bool operator!=(const BSCreationConstIter* o) const { bool r = (p != o->p); return r; }
    LocalIter& operator++() { ++p; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class U>
    void ConstructItems(uint32_t firstIndex, uint32_t count, const U& source);

public:
    BSCreationConstIter FUN_140b5f040() const;
    BSCreationConstIter* FUN_140b5f370(BSCreationConstIter* out) const;

    BSCreationConstIter begin() const { return FUN_140b5f040(); }
    BSCreationConstIter* end(BSCreationConstIter* out) const { return FUN_140b5f370(out); }

    ~BSTArray()
    {
        T* items = static_cast<T*>(Allocator::data);
        if (items)
        {
            uint32_t count = BSTArrayBase::size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items[i].~T();
            }
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            ConstructItems<const T&>(idx, 1, item);
        }
    }
};

struct CallbackImpl {
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void DoCall(uint32_t&& aeResult, void*&& apData, const BSTArray<BSPlatform::BSCreation>& arCreations) = 0;
};

struct LambdaCapture {
    uint64_t storage00;
    uint64_t storage08;
    uint64_t storage10;
    CallbackImpl* pCallbackImpl;
    void* pUserData;

    void FUN_1425ca490(uint32_t aeResult, uint32_t auiRequestId, const BSTArray<BSPlatform::BSCreation>& arCreations) const;
};

void LambdaCapture::FUN_1425ca490(
    uint32_t aeResult,
    uint32_t,
    const BSTArray<BSPlatform::BSCreation>& arCreations) const
{
    BSTArray<BSPlatform::BSCreation> creations;

    if (aeResult == 0)
    {
        BSCreationConstIter startIt = arCreations.begin();
        BSCreationConstIter endBuf;
        if (LocalIter(startIt) != arCreations.end(&endBuf))
        {
            LocalIter it(startIt);
            do
            {
                if (it.p->ucFlag02 == 0)
                {
                    creations.PushBack(*it.p);
                }
                ++it;
            } while (it != arCreations.end(&endBuf));
        }
    }

    if (pCallbackImpl)
    {
        void* userData = pUserData;
        uint32_t res = aeResult;
        pCallbackImpl->DoCall(static_cast<uint32_t&&>(res), static_cast<void*&&>(userData), creations);
    }
}
}   // namespace f4m_1425ca490
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
