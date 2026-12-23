// src/f4staging/f4blk_142110000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1421180c0
namespace f4m_1421180c0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421180c0()
{
    return true;
}
}   // namespace f4m_1421180c0

// @f4 0x1421180d0
namespace f4m_1421180d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x880];
    unsigned char m880; // +0x880
};

void FUN_142115480(void*, void*);

void FUN_1421180d0(Object* apArg1)
{
    void* tmp;
    tmp = apArg1;
    FUN_142115480(&apArg1->m880, &tmp);
}
}   // namespace f4m_1421180d0

// @f4 0x1421180f0
namespace f4m_1421180f0 {
void FUN_142115480(void* target, void** source);

void FUN_1421180f0(char* base, bool twice)
{
    if (twice)
    {
        char* target = base + 0x100;
        void* source = target;
        for (int i = 0; i < 2; ++i)
            FUN_142115480(target + 0x880, &source);
    }
    else
    {
        base += 0x100;
        void* source = base;
        FUN_142115480(base + 0x880, &source);
    }
}
}   // namespace f4m_1421180f0

// @f4 0x142118170
namespace f4m_142118170 {
namespace BSResource
{
namespace ScaleformFile
{
struct DBTraits;
}

struct ReleaseRef
{
    void* pObject;                          // +0x00
};

void FUN_142115480(void* pObject, ReleaseRef* pRef);

template <class Traits>
class EntryDB
{
public:
    virtual void FlushReleases();

    unsigned char m_pad_0008[0xf8];         // +0x000
    void* m_releaseList;                    // +0x100
    unsigned char m_pad_0108[0x878];        // +0x108
    void* m_db;                             // +0x980
};

// src: PC_PDB_2019 0x142118170
template <class Traits>
void EntryDB<Traits>::FlushReleases()
{
    ReleaseRef ref;
    ref.pObject = &m_releaseList;
    FUN_142115480(static_cast<char*>(ref.pObject) + 0x880, &ref);
}

template class EntryDB<ScaleformFile::DBTraits>;
}
}   // namespace f4m_142118170

// @f4 0x1421181b0
namespace f4m_1421181b0 {
typedef uint64_t vfunc_t(...);

void FUN_141b715e0(uint8_t *);
uint8_t * FUN_141b71700(uint8_t *);
bool FUN_141b72000(uint8_t *, uint8_t *);
uint8_t * FUN_142114cc0(uint8_t *, uint8_t *, vfunc_t *);
uint64_t FUN_142115050(uint8_t *, uint8_t *, uint8_t * * *);
uint8_t * FUN_142117180(uint8_t *, uint8_t *);
void FUN_1421187d0(uint8_t *);

bool FUN_1421181b0(uint8_t *self,uint8_t *a1, uint8_t **a2,bool a3)
{
    bool v1;
    uint8_t *v2;
    uint8_t *home_18;
    uint8_t **s18 [2];

    if (a3) {
        v2 = FUN_142114cc0 ((uint8_t *)(self + 0x80),a1,(vfunc_t (__cdecl *))(FUN_1421187d0));
    }
    else {
        v2 = FUN_142117180((uint8_t *)(self + 0x80),a1);
        if (v2 == (uint8_t *)0x0) {
            FUN_141b71700((uint8_t *)&home_18);
            v1 = FUN_141b72000(home_18,a1);
            if (v1) {
                s18[0] = &home_18;
                v2 = (uint8_t *)FUN_142115050((uint8_t *)(self + 0x80),a1,s18);
            }
            FUN_141b715e0((uint8_t *)home_18);
        }
    }
    *a2 = v2;
    return v2 != (uint8_t *)0x0;
}
}   // namespace f4m_1421181b0

// @f4 0x142118260
namespace f4m_142118260 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142118260();
};

int BGSActionData::FUN_142118260() {
    return 0;
}
}   // namespace f4m_142118260

// @f4 0x142118270
namespace f4m_142118270 {
namespace Scaleform
{
class MemoryHeap;

// Header of the character data a string points at.
struct StringData
{
    int RefCount;   // 0x00
    int Size;       // 0x04
    int Length;     // 0x08
    char Data[1];   // 0x0c
};

// Reference-counted string: the two low bits of the pointer carry its flags.
class String
{
public:
    const char* ToCStr() const
    {
        return &((StringData*)(m_ptr & ~(size_t)3))->Data[0];
    }

    size_t m_ptr;   // 0x00
};

// Base of every file object.
class File
{
public:
    virtual ~File();

    MemoryHeap* pHeap;   // 0x08
};

// File held entirely in memory.
class MemoryFile : public File
{
public:
    virtual const char* GetFilePath();

    String FilePath;                // 0x10
    const unsigned char* FileData;  // 0x18
    int FileSize;                   // 0x20
    int FileIndex;                  // 0x24
    bool Valid;                     // 0x28
};
}

// src: PC_PDB_2019 0x142118270
const char* Scaleform::MemoryFile::GetFilePath()
{
    return FilePath.ToCStr();
}
}   // namespace f4m_142118270

// @f4 0x142118280
namespace f4m_142118280 {
// src: PC_PDB_2019 0x142118280
namespace Scaleform {
class MemoryFile {
public:
    virtual int GetLength();
};
}

int Scaleform::MemoryFile::GetLength()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace f4m_142118280

// @f4 0x142118290
namespace f4m_142118290 {
void FUN_142115410();

void FUN_142118290(void)
{
    FUN_142115410();
    return;
}
}   // namespace f4m_142118290

// @f4 0x1421182a0
namespace f4m_1421182a0 {
extern unsigned char DAT_146577f80[];
extern void* DAT_146577f78;
void* FUN_142115db0(void*);

void FUN_1421182a0()
{
    if (DAT_146577f78 == 0)
    {
        DAT_146577f78 = FUN_142115db0(DAT_146577f80);
    }
}
}   // namespace f4m_1421182a0

// @f4 0x1421182d0
namespace f4m_1421182d0 {
extern unsigned char DAT_146577f80[];
extern void* DAT_146577f78;
void* FUN_142115db0(void*);

void FUN_1421182d0()
{
    if (DAT_146577f78 == 0)
    {
        DAT_146577f78 = FUN_142115db0(DAT_146577f80);
    }
}
}   // namespace f4m_1421182d0

// @f4 0x142118300
namespace f4m_142118300 {
namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            ScaleformFile::FileData*,
            BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,
        BSResource::EntryDB<ScaleformFile::DBTraits> >,
    2> Traits_142118300;

extern "C" const Traits_142118300::StreamRequest DAT_143867680;

template <>
inline Traits_142118300::StreamRequestKey Traits_142118300::RBTNodeAccess::GetKey(const Traits_142118300::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_143867680);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x142118300
template <>
void BSTIntrusiveRBTree<
    Traits_142118300::StreamRequest,
    Traits_142118300::StreamRequestKey,
    Traits_142118300::RBTNodeAccess>::Insert(
    Traits_142118300::StreamRequest*& arpTreeRoot,
    Traits_142118300::StreamRequest* apInsertNode,
    Traits_142118300::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_142118300::StreamRequest* pparent;
    Traits_142118300::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_142118300::StreamRequestKey& insertKey = Traits_142118300::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_142118300::StreamRequestKey& curKey = Traits_142118300::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_142118300::StreamRequest* cur = apInsertNode;
        Traits_142118300::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_142118300::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_142118300::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_142118300::StreamRequest* grandParent = Traits_142118300::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_142118300

// @f4 0x142118510
namespace f4m_142118510 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142118510()
{
    return true;
}
}   // namespace f4m_142118510

// @f4 0x142118520
namespace f4m_142118520 {
struct Obj_142118520
{
    char pad[40];
    unsigned char f;
    unsigned char FUN_142118520();
};

unsigned char Obj_142118520::FUN_142118520()
{
    return f;
}
}   // namespace f4m_142118520

// @f4 0x142118530
namespace f4m_142118530 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_142118530()
{
    return false;
}
}   // namespace f4m_142118530

// @f4 0x142118540
namespace f4m_142118540 {
struct Obj_142118540
{
    char pad[32];
    int f;
};

__int64 FUN_142118540(Obj_142118540* p)
{
    return p->f;
}
}   // namespace f4m_142118540

// @f4 0x142118550
namespace f4m_142118550 {
typedef uint64_t (*Callback0R)(void);

int64_t FUN_142118550(int64_t *argument1)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 0x70)))());
  return (int64_t)value1;
}
}   // namespace f4m_142118550

// @f4 0x142118570
namespace f4m_142118570 {
struct Obj_142118570
{
    char pad[36];
    int f;
    __int64 FUN_142118570();
};

__int64 Obj_142118570::FUN_142118570()
{
    return f;
}
}   // namespace f4m_142118570

// @f4 0x142118720
namespace f4m_142118720 {
// src: PC_PDB_2019 0x142118720 (BSTLocklessQueue::PtrMultiProdCons<StreamRequest,4,0>::Next, BSMenu/BSScaleformFileOpener.cpp):
// takes the next pointer off a fixed ring shared by several producers and consumers, then moves the release index past
// every slot consumers have already emptied.

namespace ScaleformFile
{
	struct FileData;
	struct DBTraits;
}

namespace BSResource
{
	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class T, class Args>
	class Entry;

	template <class E, class DB>
	class RHandleType;

	template <class Handle, int N>
	class StreamerTraits
	{
	public:
		struct StreamRequest;
	};
}

namespace BSTLocklessQueue
{
	// src: PC_PDB_2019 (BSTLocklessQueue::PtrMultiProdCons<T, SIZE, ...>): ring of SIZE pointers; each index has its own
	// cache line
	template <class T, int SIZE, int FLAGS>
	class PtrMultiProdCons
	{
	public:
		T* Next();

		T* Buffer[SIZE];                                       // 00
		__declspec(align(128)) volatile long iConsumeIndex;    // 80
		__declspec(align(128)) volatile long iReleaseIndex;    // 100
		__declspec(align(128)) volatile long iProduceIndex;    // 180
	};

	template <class T, int SIZE, int FLAGS>
	T* PtrMultiProdCons<T, SIZE, FLAGS>::Next()
	{
		long index = iConsumeIndex;
		while (index != iProduceIndex)
		{
			if (_InterlockedCompareExchange(&iConsumeIndex, index + 1, index) == index)
			{
				T* pItem = Buffer[index & (SIZE - 1)];
				Buffer[index & (SIZE - 1)] = 0;

				for (long release = iReleaseIndex; Buffer[iReleaseIndex & (SIZE - 1)] == 0; release = iReleaseIndex)
				{
					if (iReleaseIndex == iConsumeIndex)
						break;
					if (_InterlockedCompareExchange(&iReleaseIndex, release + 1, release) != release)
						break;
				}
				return pItem;
			}
			index = iConsumeIndex;
		}
		return 0;
	}
}

typedef BSResource::EntryDB<ScaleformFile::DBTraits> ScaleformFileDB;
typedef BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, ScaleformFileDB>::CArgs> ScaleformFileEntry;
typedef BSResource::StreamerTraits<BSResource::RHandleType<ScaleformFileEntry, ScaleformFileDB>, 2>::StreamRequest ScaleformFileStreamRequest;

template ScaleformFileStreamRequest* BSTLocklessQueue::PtrMultiProdCons<ScaleformFileStreamRequest, 4, 0>::Next();
}   // namespace f4m_142118720

// @f4 0x1421187d0
namespace f4m_1421187d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421187d0() {
}
}   // namespace f4m_1421187d0

// @f4 0x1421187e0
namespace f4m_1421187e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};


void* FUN_1421187e0(Object* apArg1)
{
    return &apArg1->m400;
}
}   // namespace f4m_1421187e0

// @f4 0x1421187f0
namespace f4m_1421187f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};


void* FUN_1421187f0(Object* apArg1)
{
    return &apArg1->m400;
}
}   // namespace f4m_1421187f0

// @f4 0x142118800
namespace f4m_142118800 {
// BSResource::EntryQueue<BSResource::Entry<ScaleformFile::FileData*, ...::CArgs> >::Pop
// src: PC_PDB_2019 0x142118800
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {

struct Entry_142118800
{
    char pad[0x18];
    Entry_142118800* pNext;
};

struct EntryQueue_142118800
{
    volatile long lLock;
    int pad04;
    Entry_142118800* pHead;
    Entry_142118800** ppTail;

    bool FUN_142118800(Entry_142118800*& apEntry);
};

bool EntryQueue_142118800::FUN_142118800(Entry_142118800*& apEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool bResult;
    Entry_142118800* pEntry = pHead;
    if (pEntry)
    {
        apEntry = pEntry;
        pHead = pEntry->pNext;
        pEntry->pNext = 0;
        bResult = true;
        if (!pHead)
            ppTail = &pHead;
    }
    else
    {
        bResult = false;
    }
    _mm_mfence();
    _InterlockedExchange(&lLock, 0);
    return bResult;
}

}
}   // namespace f4m_142118800

// @f4 0x142118d30
namespace f4m_142118d30 {
// src: PC_PDB_2019 0x142118d30

namespace ScaleformFile {
struct FileData {};
struct DBTraits {};
}

namespace BSResource {
template <class T> class EntryDB {};
template <class T, class U> class Entry {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class DB> class RHandleType {};

template <class Handle, int N>
struct StreamerTraits {
    struct HandleObj {
        uint8_t unk00[0xc];
        uint32_t flags;
    };
    struct StreamRequest {
        uint8_t unk00[0x10];
        StreamRequest* left;
        StreamRequest* right;
        uint8_t unk20[8];
        uint64_t parentAndColor;
        StreamRequest** prevPtr;
        HandleObj* handle;

        inline StreamRequest* parent() const {
            return (StreamRequest*)(parentAndColor & ~1ULL);
        }
    };
    struct StreamRequestKey {};
    struct RBTNodeAccess {};
};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    static void Remove(T* node);
};

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,
        BSResource::EntryDB<ScaleformFile::DBTraits> >,
    2> TraitsType;

typedef TraitsType::StreamRequest Req;
typedef BSTIntrusiveRBTree<Req, TraitsType::StreamRequestKey, TraitsType::RBTNodeAccess> TreeType;

struct StreamerObj {
    uint8_t unk00[0x710];
    Req* head;
    Req* freeList;
    uint32_t count;
};

Req* target_142118d30(StreamerObj* self, Req** outList) {
    Req* cur = self->head;
    while (cur) {
        TraitsType::HandleObj* h = cur->handle;
        if (h) {
            uint32_t st = h->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        Req* c = cur;
        Req* next = 0;
        if (cur->right) {
            next = cur->right;
            while (next->left) {
                next = next->left;
            }
        } else {
            Req* p = c->parent();
            while (p && !next) {
                if (p->left == c) {
                    next = p;
                } else {
                    c = p;
                    p = p->parent();
                }
            }
        }
        if (cur == self->head) {
            self->head = next;
        }
        TreeType::Remove(cur);
        *cur->prevPtr = self->freeList;
        cur->prevPtr = 0;
        --self->count;
        cur->right = *outList;
        *outList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_142118d30

// @f4 0x142118e80
namespace f4m_142118e80 {
// BSResource::EntryQueue<BSResource::Entry<ScaleformFile::FileData*, ...::CArgs> >::Push
// src: PC_PDB_2019 0x142118e80
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {

struct BSSpinLock_142118e80
{
    volatile long lLock;
};

struct Entry_142118e80
{
    char pad[0x18];
    Entry_142118e80* pNext;
};

struct EntryQueue_142118e80
{
    volatile long lLock;
    int pad04;
    Entry_142118e80* pHead;
    Entry_142118e80** ppTail;

    void FUN_142118e80(Entry_142118e80* apEntry);
};

void EntryQueue_142118e80::FUN_142118e80(Entry_142118e80* apEntry)
{
    if (apEntry)
    {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
        *ppTail = apEntry;
        ppTail = &apEntry->pNext;
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
}

}
}   // namespace f4m_142118e80

// @f4 0x142118f70
namespace f4m_142118f70 {
extern int DAT_1458d4178;
extern int DAT_146577f40;
extern int DAT_146577f50;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_146577f48[];
void FUN_141b41d40(void*, void*);
void FUN_141b41d70(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();
void FUN_142c01570();

void* FUN_142118f70()
{
    if ((DAT_146577f50 & 1) == 0)
    {
        DAT_146577f50 = DAT_146577f50 | 1;
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
        }
        DAT_146577f40 = 0;
        FUN_141b41d70(DAT_146577f48, DAT_1458d4170);
        FUN_142936bcc(FUN_142c01570);
    }
    return &DAT_146577f40;
}
}   // namespace f4m_142118f70
