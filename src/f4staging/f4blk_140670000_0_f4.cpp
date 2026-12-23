// src/f4staging/f4blk_140670000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140670900
namespace f4m_140670900 {
class MemoryManager;extern MemoryManager DAT_1438cc980;extern unsigned int DAT_1438cce00;
class MemoryManager{protected:
 static void UpdateInitState(char*,unsigned int*);
public:void Deallocate(void*,bool);static MemoryManager& GetSingleton(){if(DAT_1438cce00!=2)UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);return DAT_1438cc980;}
};
struct FanFgResidualS;
namespace std{
struct _Container_base0{__declspec(dllimport)void _Orphan_all();};
template<class T>class allocator{public:void deallocate(T* p,size_t){MemoryManager::GetSingleton().Deallocate(p,false);}};
template<class T,class A=allocator<T> >class vector:public _Container_base0{
public:T* _Myfirst;T* _Mylast;T* _Myend;
protected:void _Tidy(){if(_Myfirst){_Orphan_all();A alloc;alloc.deallocate(_Myfirst,_Myend-_Myfirst);_Myfirst=0;_Mylast=0;_Myend=0;}}
public:~vector(){_Tidy();}
};
template<>class vector<FanFgResidualS,allocator<FanFgResidualS> >:public _Container_base0{
public:FanFgResidualS* _Myfirst;FanFgResidualS* _Mylast;FanFgResidualS* _Myend;
protected:void _Tidy();
public:~vector(){_Tidy();}
};
}
template<class T>class FR2MatrixVTC{public:std::vector<T> data;unsigned int nrows,ncols;};
struct FanFgFileDataS{unsigned int egmKey,egtKey;FR2MatrixVTC<float> coord[2][2];std::vector<FanFgResidualS> residualCtrls;std::vector<unsigned char> detailTexJpeg;~FanFgFileDataS();};
// src: PC_PDB_2019 0x140670900
FanFgFileDataS::~FanFgFileDataS(){}

}   // namespace f4m_140670900

// @f4 0x140670ad0
namespace f4m_140670ad0 {
// src: PC_PDB_2019 0x140670ad0
// FffTriFileDataS::~FffTriFileDataS() (Shared/FaceGen/BSFaceGenDB.cpp): clears the morph data, then frees the extra
// vertex list and the two morph lists.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (CSArray<T>: a heap BSTArray)
template <class T>
class CSArray : public BSTArray<T, BSTArrayHeapAllocator>
{
};

// src: PC_PDB_2019 (FffTriDiffMorphS / FffTriStatMorphS, reduced)
struct FffTriDiffMorphS
{
    char data[0x20];
};

struct FffTriStatMorphS
{
    char data[0x20];
};

// Defined out of line in the game.
template <>
BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::~BSTArray();
template <>
BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::~BSTArray();

// src: PC_PDB_2019 (FR2Vect3TC<T>)
template <class T>
struct FR2Vect3TC
{
    T x;
    T y;
    T z;
};

// src: PC_PDB_2019 (FffTriFileDataS)
struct FffTriFileDataS
{
    ~FffTriFileDataS();
    void clearAll();

    CSArray<FffTriDiffMorphS> diffMorphList;          // 00
    CSArray<FffTriStatMorphS> statMorphList;          // 18
    CSArray<FR2Vect3TC<float> > AdditionalVertA;      // 30
};

FffTriFileDataS::~FffTriFileDataS()
{
    clearAll();
}
}   // namespace f4m_140670ad0

// @f4 0x140670b90
namespace f4m_140670b90 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSFaceGenDB { namespace TRI { struct DBTraits {}; class TriData; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::TRI::DBTraits> > TargetHandle;
template <>
class EntryDB<BSFaceGenDB::TRI::DBTraits> {
public:
    uint8_t unk00[0x11700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d08a0;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x140670b90
template <>
BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry::~HandleEntry() {}
}   // namespace f4m_140670b90
