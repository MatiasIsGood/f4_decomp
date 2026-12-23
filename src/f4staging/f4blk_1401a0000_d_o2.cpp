// src/f4staging/f4blk_1401a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1401ad4a0
namespace f4m_1401ad4a0 {
extern uint32_t DAT_1438cce04;

class TESObjectREFR;
class BGSRefAlias;

template <uint32_t Bits, uint32_t Gen>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual void v0();
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void v0();

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    bool FindAndWriteStackData(
        StackDataCompareFunctor& arComparitor,
        StackDataWriteFunctor& arWriteControl,
        bool abUseOriginalStack,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);

    uint64_t unk00;
    uint64_t unk08;
};

class RefMatchFunctor : public BGSInventoryItem::StackDataCompareFunctor {
public:
    RefMatchFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
        : hRef(ahRef)
    {
    }

    virtual void v0();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

class RemoveQuestAliasFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    RemoveQuestAliasFunctor(const BGSRefAlias& arRefAlias)
        : rRefAlias(arRefAlias)
    {
    }

    virtual void v0();

    const BGSRefAlias& rRefAlias;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* ptr) : ptr(ptr) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

class BGSInventoryList {
public:
    // src: PC_PDB_2019 0x1401ad4a0
    void RemoveQuestAlias(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        const BGSRefAlias& arRefAlias);

    uint64_t unk00[11];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401ad4a0
void BGSInventoryList::RemoveQuestAlias(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
    const BGSRefAlias& arRefAlias)
{
    RefMatchFunctor comparitor(ahRef);
    RemoveQuestAliasFunctor writeControl(arRefAlias);

    BSAutoReadLock lock;
    lock.Enter(RWLock);

    for (BGSInventoryItem& item : DataA) {
        if (item.FindAndWriteStackData(
                comparitor,
                writeControl,
                false,
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >())) {
            break;
        }
    }

    lock.Leave();
}
}   // namespace f4m_1401ad4a0

// @f4 0x1401ad950
namespace f4m_1401ad950 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1401ad950(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1401ad950

// @f4 0x1401ad980
namespace f4m_1401ad980 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1401ad980(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1401ad980

// @f4 0x1401ad9c0
namespace f4m_1401ad9c0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern "C" void FUN_1400517b0(__int64, __int64, int, int);
extern "C" __int64 FUN_140080750(__int64);
extern "C" void FUN_14008a260(__int64, __int64, unsigned char);
extern "C" __int64 FUN_140154b60(__int64, int);
extern "C" void FUN_1401ab460(__int64, __int64, int, __int64, unsigned short);
extern "C" void FUN_1401ae910(__int64, __int64, __int64, int);
extern "C" __int64 FUN_141b0efd0(__int64, int, int, int);
extern "C" void FUN_141b0f450(__int64, __int64);

int FUN_1401ad9c0(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1015;
    __int64 v1024;
    unsigned int v1025;
    unsigned int v1026;
    __int64 v1027;
    __int64 v1028;
    unsigned int v1042;
    __int64 v1043;
    unsigned int v1044;
    unsigned int v1045;
    __int64 v1050;
    __int64 v1059;
    __int64 v1064;
    __int64 v1073;
    __int64 v1074;
    unsigned int v1075;
    unsigned int v1076;
    __int64 v1077;
    __int64 v1091;
    unsigned char v1092;
    __int64 v1093;
    __int64 v1108;
    __int64 v1107;
    __int64 v1109;
    unsigned int v1110;
    unsigned int v1125;
    __int64 v1131;
    __int64 v1132;
    __int64 v1133;
    unsigned int v1147;
    __int64 v1148;
    unsigned int v1149;
    unsigned int v1150;
    __int64 v1155;
    __int64 v1164;
    __int64 v1169;
    __int64 v1178;
    unsigned int v1179;
    __int64 v1180;
    __int64 v1181;
    unsigned int v1182;
    __int64 v1183;
    unsigned int v1184;
    __int64 v1185;
    unsigned int v1200;
    unsigned int v1204;
    unsigned int v1209;
    v1007 = (__int64)((__int64)(a1));
    v1008 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1009 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        v1010 = (unsigned int)((int)1414152783);
        v1015 = (__int64)FUN_140154b60((__int64)(v1009), (int)((int)(v1010)));
        if (v1015 != (__int64)0) {
            if ((int)*(int*)((char*)(v1015) + 24) != (int)0) {
                v1024 = (unsigned int)((unsigned int)0);
                v1025 = (unsigned int)((unsigned int)(v1024));
                if ((int)*(int*)((char*)(v1007)) <= (int)((unsigned int)(v1024))) goto L1401adac6;
                v1026 = (unsigned int)((unsigned int)(v1024) + (unsigned int)1);
                do {
                    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                        v1027 = (__int64)((__int64)DAT_1438cce00);
                        v1028 = (__int64)((__int64)DAT_1438cc980);
                        FUN_141b0f450((__int64)(v1028), (__int64)(v1027));
                    }
                    v1042 = (unsigned int)((unsigned int)0);
                    v1043 = (__int64)((__int64)DAT_1438cc980);
                    v1044 = (unsigned int)((unsigned int)0);
                    v1045 = (unsigned int)(v1042 + (unsigned int)40);
                    v1050 = (__int64)FUN_141b0efd0((__int64)(v1043), (int)((int)(v1045)), (int)((int)(v1044)), (int)((int)(v1042)));
                    if (v1050 != (__int64)0) {
                        v1059 = (__int64)(v1050);
                        v1064 = (__int64)FUN_140080750((__int64)(v1059));
                        v1073 = (__int64)(v1064);
                    } else {
                        v1073 = (__int64)(v1024);
                    }
                    v1074 = (__int64)(*(__int64*)((char*)(v1007) + 8));
                    v1075 = (unsigned int)((unsigned int)0);
                    v1076 = (unsigned int)((unsigned int)0);
                    v1077 = (__int64)(v1073);
                    FUN_1400517b0((__int64)(v1074), (__int64)(v1077), (int)((int)(v1076)), (int)((int)(v1075)));
                    v1091 = (__int64)(*(__int64*)((char*)(v1007) + 8));
                    v1092 = (unsigned char)(v1026);
                    v1093 = (__int64)(v1073);
                    FUN_14008a260((__int64)(v1093), (__int64)(v1091), (unsigned char)(v1092));
                    v1107 = (__int64)(*(__int64*)((char*)(v1007) + 8));
                    v1108 = (__int64)(*(__int64*)((char*)(v1008)));
                    v1109 = (__int64)(v1073);
                    v1110 = (unsigned int)(v1026);
                    FUN_1401ab460((__int64)(v1108), (__int64)(v1107), (int)((int)(v1110)), (__int64)(v1109), (unsigned short)((unsigned short)(v1024)));
                    v1025 = (unsigned int)(v1025 + (unsigned int)1);
                } while ((int)(v1025) < (int)*(int*)((char*)(v1007)));
                v1125 = (unsigned int)(v1026);
                L1401adab3:;
                { ret_p2 = (int)((int)(v1125)); goto exit_p2; }
                L1401adac6:;
                v1125 = (unsigned int)((int)1);
                goto L1401adab3;
            }
        }
        v1131 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        if ((unsigned char)*(unsigned char*)((char*)(v1131) + 26) != (unsigned char)56) {
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1132 = (__int64)((__int64)DAT_1438cce00);
                v1133 = (__int64)((__int64)DAT_1438cc980);
                FUN_141b0f450((__int64)(v1133), (__int64)(v1132));
            }
            v1147 = (unsigned int)((unsigned int)0);
            v1148 = (__int64)((__int64)DAT_1438cc980);
            v1149 = (unsigned int)((unsigned int)0);
            v1150 = (int)(v1147 + (unsigned int)40);
            v1155 = (__int64)FUN_141b0efd0((__int64)(v1148), (int)((int)(v1150)), (int)((int)(v1149)), (int)((int)(v1147)));
            if (v1155 != (__int64)0) {
                v1164 = (__int64)(v1155);
                v1169 = (__int64)FUN_140080750((__int64)(v1164));
                v1178 = (__int64)(v1169);
            } else {
                v1178 = (unsigned int)((unsigned int)0);
            }
            v1179 = (unsigned int)(*(int*)((char*)(v1007)));
            v1180 = (__int64)(*(__int64*)((char*)(v1008)));
            v1181 = (__int64)(*(__int64*)((char*)(v1007) + 8));
            v1182 = (unsigned int)((int)1);
            v1183 = (__int64)(v1178);
            v1184 = (unsigned int)((v1179 < v1182) ? v1182 : v1179);
            v1185 = (__int64)(v1180 + (__int64)88);
            FUN_1401ae910((__int64)(v1185), (__int64)(v1181), (__int64)(v1183), (int)((int)(v1184)));
            v1200 = (unsigned int)(v1182);
            { ret_p2 = (int)((int)(v1200)); goto exit_p2; }
        }
        v1204 = (unsigned int)((int)1);
        { ret_p2 = (int)((int)(v1204)); goto exit_p2; }
    }
    v1209 = (unsigned int)((int)1);
    ret_p2 = (int)((int)(v1209));
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1401ad9c0

// @f4 0x1401adbc0
namespace f4m_1401adbc0 {
extern "C" bool FUN_1400989a0(void* self);

extern "C" int FUN_1401adbc0(int** self, uint8_t* obj)
{
    bool result = FUN_1400989a0(*reinterpret_cast<void**>(obj + 0x18));
    if (result) {
        int* target = *self;
        *target += *reinterpret_cast<int*>(obj + 0x20);
    }
    return 1;
}
}   // namespace f4m_1401adbc0

// @f4 0x1401add30
namespace f4m_1401add30 {
extern "C" void FUN_1401a6e90(void* self, uint8_t value);

struct FUN_1401add30_Struct {
    uint64_t* unk00;
    uint8_t* unk08;
};

extern "C" int FUN_1401add30(FUN_1401add30_Struct* self, uint64_t* key)
{
    uint64_t* ptr = self->unk00;
    uint64_t value = *ptr;
    if (*key == value) {
        uint8_t* flag = self->unk08;
        FUN_1401a6e90(key, *flag);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401add30

// @f4 0x1401add90
namespace f4m_1401add90 {
struct Object;
struct Type1_8;

struct Object
{
	unsigned __int64 u0;
	Type1_8* p8;
};

struct Type1_8
{
	unsigned __int64 u0;
};

void FUN_1401ab3b0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned int FUN_1401add90(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1401ab3b0(apThis->u0, apThis->p8->u0, auiArg1, 0, 0);
	return 1;
}
}   // namespace f4m_1401add90

// @f4 0x1401adde0
namespace f4m_1401adde0 {
struct Node
{
    Node* unknown000;
};

void FUN_1401a6990(void* object, void* target);

int FUN_1401adde0(Node* object, void* target)
{
    FUN_1401a6990(target, object->unknown000->unknown000);
    return 1;
}
}   // namespace f4m_1401adde0

// @f4 0x1401ade20
namespace f4m_1401ade20 {
struct Holder_1401ade20
{
    void** ptr;
};

void FUN_1401a6b00(void* target, void* value);

int FUN_1401ade20(void*** self, void* target)
{
    FUN_1401a6b00(target, **self);
    return 1;
}
}   // namespace f4m_1401ade20

// @f4 0x1401ade70
namespace f4m_1401ade70 {
extern uint32_t DAT_1438cce04;

bool FUN_1401a84b0(void* target, void* first, void* second, void* unused, uint32_t* value);

struct PairRef_1401ade70 {
    void* first;     
    void* second;    
};

int FUN_1401ade70(const PairRef_1401ade70* pair, void* target)
{
    uint32_t value = DAT_1438cce04;
    bool result = FUN_1401a84b0(target, pair->first, pair->second, 0, &value);
    return result ? 0 : 1;
}
}   // namespace f4m_1401ade70

// @f4 0x1401adec0
namespace f4m_1401adec0 {
struct Record_1401adec0
{
    unsigned char unknown[0x24];
    unsigned short value;
};

unsigned FUN_1401adec0(const Record_1401adec0* self)
{
    return (self->value >> 5) & 1;
}
}   // namespace f4m_1401adec0

// @f4 0x1401adee0
namespace f4m_1401adee0 {
// Same code as 0x141736de0 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
};

void FUN_14008b220(void*);

void FUN_1401adee0(Object* apArg1)
{
    FUN_14008b220(apArg1->m18);
}
}   // namespace f4m_1401adee0

// @f4 0x1401adfd0
namespace f4m_1401adfd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    float m0; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    uint8_t pada[0x6];
    float m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    ~StackObj30() throw() {}
};

extern volatile int DAT_1438cce04;
extern unsigned char DAT_142c5c928[];
extern unsigned char DAT_142c5cd18[];
unsigned char FUN_1401a6c20(Object*, int);
void FUN_1401a84b0(Object*, void*, void*, int, void*);

int FUN_1401adfd0(Object3* apArg1, Object* apArg2)
{
    StackObj30 tmp;
    StackObj40 tmp2;
    
    if (apArg2->m0 && apArg2->m0->m1a == 0x22)
    {
        int tmp3;
        if ((FUN_1401a6c20(apArg2, 0)) != 0)
        {
            (&tmp.m8)[0] = 0;
            tmp.m0 = DAT_142c5c928;
            tmp2.m10 = apArg1->m0->m0;
            tmp2.m0 = DAT_142c5cd18;
            tmp2.m8 = 0x1; tmp2.m8_hi = 0x0;
            tmp3 = DAT_1438cce04;
            FUN_1401a84b0(apArg2, &tmp, &tmp2, 0, &tmp3);
            return 0;
        }
    }
    return 1u;
}
}   // namespace f4m_1401adfd0
