// src/f4staging/f4blk_141ae0000_f_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141aef1a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141aef1a0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141aef1a0 (declaration types; members are read and written at byte offsets)
// BSGameSound::~BSGameSound(void) (symbols file); callees SoundMessageList's destructor (0x141aee560, a jump to
// SoundMessageList::Clear), BSTSmallArrayHeapAllocatorCore::Deallocate, BSTArrayBase::~BSTArrayBase

// reference counted at +8, deleted through its virtual destructor
class RefCounted141aef1a0
{
public:
    virtual ~RefCounted141aef1a0() throw();

    volatile long refCount;  // 08
};

template <class T>
class SmartPointer141aef1a0
{
public:
    ~SmartPointer141aef1a0() throw()
    {
        T* ptr = m_ptr;
        if (ptr) {
            if (_InterlockedDecrement(&ptr->refCount) == 0) {
                delete ptr;
            }
        }
    }

    SmartPointer141aef1a0& operator=(T* a_ptr) throw()
    {
        T* old = m_ptr;
        if (old != a_ptr) {
            m_ptr = a_ptr;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }

    T* m_ptr;
};

// src: RTTI (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate() throw();

    uint32_t capacity : 31;   // 00
    uint32_t local : 1;
    union
    {
        void* heap;           // 08
        char buffer[0x18];
    };
};

// BSTSmallArray<T, N>: the small-buffer allocator, then the element count
template <class T>
class BSTSmallArray141aef1a0 : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase
{
public:
    ~BSTSmallArray141aef1a0() throw()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }

    void* QBuffer() { return local ? (void*)buffer : heap; }
};

// SoundMessageList: its destructor clears the list
class SoundMessageList141aef1a0
{
public:
    ~SoundMessageList141aef1a0() throw() { FUN_141aee560(); }

    void FUN_141aee560() throw();

    uint64_t unk00[2];
};

// src: RTTI
class BSGameSound
{
public:
    virtual ~BSGameSound();

    BSTSmallArray141aef1a0<void*> unk08;               // 08
    uint8_t unk30[0x28];                               // 30
    SoundMessageList141aef1a0 unk58;                   // 58
    SmartPointer141aef1a0<RefCounted141aef1a0> unk68;  // 68
};

BSGameSound::~BSGameSound()
{
    unk68 = 0;
}
}   // namespace f4m_141aef1a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
