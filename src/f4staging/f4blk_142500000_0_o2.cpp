// src/f4staging/f4blk_142500000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <atomic>
#include "MemoryManager.h"

// @f4 0x142500020
namespace f4m_142500020 {
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf12();
    virtual void vf11();
    
    virtual void vf13(void*);
    virtual void vf14(void*);
};

struct Object4
{
    int m0;
};

struct Object2
{
    uint8_t pad0[0x48];
    int m48;
    uint8_t pad4c[0x4];
    void* m50;
    void* m58;
    Object4* m60;
};

struct Object3
{
    volatile int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x1c];
    unsigned char m28;
    uint8_t pad29[0x7];
    volatile int m30;
    volatile int m34;
};

struct Object3q
{
    uint8_t pad0[0x30];
    volatile uint64_t m30;
};

extern int DAT_1438cce00;
extern int DAT_1458cd0c8;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458cd0a8[];
extern unsigned char DAT_142b51850[];
void* FUN_14000da30(void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141b10d00(void*);
bool FUN_14249ca00(void*);
void* FUN_1424a4830(void*);
extern "C" bool FUN_1424a4ab0(void*, void*, void*, bool);
void* FUN_142500ce0(void*, unsigned char);
extern "C" int __cdecl atexit(void (__cdecl*)(void));

void FUN_142500020(Object2* apArg1, Object* apArg2)
{
    int state;
    apArg2->vf4(&state);
    (&apArg1->m48)[0] = state;
    apArg2->vf13(&apArg1->m50);
    apArg2->vf14(&apArg1->m58);

    if (apArg1->m58 != 0)
    {
        if (FUN_14249ca00((&apArg1->m58)[0]) == 0)
        {
            FUN_142500ce0(apArg1, 1);
        }
    }

    if ((&apArg1->m48)[0] == 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }

        Object3* pNew = (Object3*)FUN_141b0efd0(DAT_1438cc980, 0 + 0x38, 0, 0);

        Object3* value10;
        if (pNew != 0)
        {
            (&pNew->m0)[0] = 0;
            (&pNew->m8)[0] = 0x80000000;
            FUN_141b10d00(&pNew->m28);
            (&pNew->m30)[0] = 0;
            (&pNew->m34)[0] = 0;
            (void)((Object3q*)pNew)->m30;
            value10 = pNew;
        }
        else
        {
            value10 = 0;
        }

        Object4* pOld = (&apArg1->m60)[0];
        if ((void*)value10 != (void*)pOld)
        {
            if (value10 != 0)
            {
                _InterlockedIncrement((long*)&value10->m0);
            }
            (&apArg1->m60)[0] = (Object4*)value10;
            if (pOld != 0)
            {
                if (_InterlockedDecrement((long*)&pOld->m0) == 0)
                {
                    FUN_14000da30(pOld, 1);
                }
            }
        }

        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 = DAT_1458cd0c8 | 1;
            FUN_1424a4830(DAT_1458cd0a8);
            atexit((void (__cdecl*)(void))(void*)DAT_142b51850);
        }

        if (FUN_1424a4ab0(DAT_1458cd0a8, &apArg1->m50, &apArg1->m60, 1) == 0)
        {
            FUN_142500ce0(apArg1, 1);
        }
    }
}
}   // namespace f4m_142500020

// @f4 0x142500190
namespace f4m_142500190 {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 9 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 0.
bool FUN_142500190(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 0;
}
}   // namespace f4m_142500190

// @f4 0x1425001e0
namespace f4m_1425001e0 {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 10 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 3.
bool FUN_1425001e0(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 3;
}
}   // namespace f4m_1425001e0

// @f4 0x142500230
namespace f4m_142500230 {
// src: PC_PDB_2019 0x142500230
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

// src: reasoned
struct AutoReadLock {
    BSReadWriteLock* pLock;
    AutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~AutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

// src: PC_PDB_2019 0x142500230 (sub-object view starting at the arbiter's secondary base)
struct ArbiterView_142500230 {
    uint8_t pad00[0x28];          // src: reasoned
    uint32_t eState;              // src: PC_PDB_2019 0x142500230
    uint32_t pad2c;               // src: reasoned
    void* spRequest;              // src: PC_PDB_2019 0x142500230
    uint8_t pad38[0x10];          // src: reasoned
    BSReadWriteLock Lock;         // src: PC_PDB_2019 0x142500230
    bool FUN_142500230() const;
};

// src: PC_PDB_2019 0x142500230 (MovementPathManagerArbiter::IsPathing)
bool ArbiterView_142500230::FUN_142500230() const {
    AutoReadLock guard(const_cast<BSReadWriteLock*>(&Lock));
    bool result;
    if (spRequest && (eState - 1) <= 1) {
        result = true;
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_142500230

// @f4 0x142500290
namespace f4m_142500290 {
// Acquires the spin lock.  src: reasoned name
extern "C" void FUN_141b10930(BSSpinLock* lock);

// Releases one level of the spin lock.  src: reasoned name
extern "C" void FUN_141b10bf0(BSSpinLock* lock);

// The arbiter state the query reads.  src: RTTI (MovementPathManagerArbiter)
struct MovementPathManagerArbiter
{
    uint8_t pad000[0x28];   // 0x000
    uint32_t mode;          // 0x028
    uint8_t pad02c[0x04];   // 0x02c
    void* owner;            // 0x030
    uint8_t pad038[0x10];   // 0x038
    BSSpinLock lock;        // 0x048
};

// The lock scope, released at the end of the query.  src: reasoned name
struct Guard
{
    BSSpinLock* lock;   // 0x00
};

// Reports whether the arbiter has an owner in the ready mode.  src: RTTI
// (MovementPathManagerArbiter, virtual function slot 12)
bool FUN_142500290(MovementPathManagerArbiter* self)
{
    Guard guard;
    guard.lock = &self->lock;
    FUN_141b10930(guard.lock);

    bool result = self->owner != NULL && self->mode == 2;

    if (guard.lock != NULL)
        FUN_141b10bf0(guard.lock);
    return result;
}
}   // namespace f4m_142500290

// @f4 0x1425002e0
namespace f4m_1425002e0 {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 13 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 1.
bool FUN_1425002e0(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 1;
}
}   // namespace f4m_1425002e0

// @f4 0x142500400
namespace f4m_142500400 {
extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f2e0(void* buffer, void* ptr, int zero);
void FUN_141b0f450(void* buffer, void* fence);
void FUN_14249c4f0(void* solution);
void FUN_1424a4430(void* message);
bool FUN_1424a4760(void* queue, void* message);
void FUN_142500700(void* self, void* solution);
void FUN_142500ce0(void* self, char flag);
}

// BSPathingRequest  // src: PDB 1.10.155
struct BSPathingRequest
{
    virtual void dtr_BSPathingRequest(int flags) {} // +0x00 scalar deleting destructor
    volatile long refCount;                         // +0x08
    char pad[0xae];                                 // +0x0c
    unsigned char uiFlags;                          // +0xba
};

// BSPathingSolution  // src: PDB 1.10.155
struct BSPathingSolution
{
    volatile long refCount;        // +0x00
    char pad0[0x7c];               // +0x04
    unsigned int virtualNodeCount; // +0x80
    char pad1[0x28];               // +0x84
    unsigned char bIncompletePath; // +0xac
};

// BSActorPathingMessage  // src: PDB 1.10.155
struct BSActorPathingMessage
{
    int msgType;                       // +0x00
    char pad[4];                       // +0x04
    BSPathingRequest* spRequest;       // +0x08
    BSPathingSolution* spSolution;     // +0x10
};

// MovementPathManagerArbiter  // src: PDB 1.10.155
struct MovementPathManagerArbiter
{
    char pad0[0x50];
    BSPathingRequest* spRequest;       // +0x50
    void* spPath;                      // +0x58
    void* spMessageQueue;              // +0x60
};

// MovementPathManagerArbiter::UpdateBuildingPath  // src: PDB 1.10.155
extern "C" void FUN_142500400(MovementPathManagerArbiter* self, void* formal)
{
    BSActorPathingMessage message;
    FUN_1424a4430(&message);
    if (FUN_1424a4760(self->spMessageQueue, &message))
    {
        if (message.msgType == 0)
        {
            FUN_142500700(self, &message.spSolution);
        }
        else if ((self->spRequest->uiFlags & 1) != 0
                 && message.spSolution->bIncompletePath != 0
                 && message.spSolution->virtualNodeCount >= 2)
        {
            FUN_142500700(self, &message.spSolution);
        }
        else
        {
            FUN_142500ce0(self, 1);
        }
    }

    BSPathingSolution* solution = message.spSolution;
    if (solution != nullptr && _InterlockedDecrement(&solution->refCount) == 0)
    {
        FUN_14249c4f0(solution);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, solution, 0);
    }

    BSPathingRequest* request = message.spRequest;
    if (request != nullptr && _InterlockedDecrement(&request->refCount) == 0)
    {
        request->dtr_BSPathingRequest(1);
    }
}
}   // namespace f4m_142500400

// @f4 0x1425004f0
namespace f4m_1425004f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3(__int64, __int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1(__int64, __int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1(__int64, float, int);
};

extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_1459d75b8[];
void FUN_141b10d00(__int64);
__int64 FUN_141b10d50(__int64, __int64, int, int);
void FUN_141b10fc0(__int64);
void FUN_141b114b0(__int64);
__int64 FUN_142488da0(__int64);
void FUN_1424891c0(__int64);
__int64 FUN_1425008f0(__int64, int, __int64);

struct U_lframe_1425004f0 { __int64 q[6]; U_lframe_1425004f0() {} }; void FUN_1425004f0(__int64 a0, __int64 a1)
{
    U_lframe_1425004f0 lframe;
    unsigned int v1011; int v_pre108;
    __int64 v1012; int v_pre102;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1029;
    unsigned int v1030;
    unsigned __int64 v1031;
    unsigned int v1032;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1040;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    unsigned int v1066;
    unsigned int v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    int v_lh0;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1112;
    unsigned int v1113;
    __int64 v1114;
    unsigned int v1115;
    __int64 v1116;
    __int64 v1121;
    unsigned int v1130;
    __int64 v1131;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    float v1135;
    __int64 v1136;
    __int64 v1137;
    unsigned int v1138;
    __int64 v1152;
    unsigned int v1155;
    __int64 v1156;
    __int64 v1157;
    __int64 v1158;
    __int64 v1172;
    __int64 v1186;
    unsigned char t22;
    unsigned char t30;
    v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
    v1012 = (unsigned int)((unsigned int)0);
    v1013 = (__int64)((__int64)(a0));
    v1014 = (__int64)((__int64)&lframe + (__int64)40);
    v1015 = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1012);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1012);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1012));
    v_pre102 = *(int*)((char*)((__int64)(a0)) + 56); v_pre108 = *(int*)((char*)((__int64)(a0)) + 56); FUN_141b10d00((__int64)(v1014));
    v1029 = (__int64)((__int64)DAT_142c49db8);
    v1030 = (unsigned int)(((unsigned int)(v_pre102)));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
    v1031 = (__int64)((__int64)&lframe + (__int64)16);
    v1032 = (unsigned int)((unsigned int)(v1012) + (unsigned int)64);
    v1033 = (__int64)((__int64)&lframe);
    v1034 = (__int64)((__int64)&lframe + (__int64)40);
    v1035 = (unsigned int)((((unsigned int)(v_pre108)) > v1011) ? v1011 : v1030);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1012));
    v1040 = (__int64)FUN_141b10d50((__int64)(v1034), (__int64)(v1033), (int)((int)(v1035)), (int)((int)(v1032)));
    v1049 = (__int64)((__int64)DAT_142c496c8);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1049);
    if ((unsigned char)(v1040) != (unsigned char)0) {
        if (v1011 != (unsigned int)0) {
            v1050 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1051 = (unsigned int)(v1011);
            v1052 = (__int64)(v1050);
            do {
                v1040 = (__int64)((v1052 + (__int64)50) + (__int64)(-50));
                if (v1040 != (__int64)0) {
                    v1053 = (__int64)((v1052 + (__int64)50) + (__int64)(-42));
                    *(int*)((char*)(v1040)) = (int)((unsigned int)(v1012));
                    v1040 = (__int64)FUN_142488da0((__int64)(v1053));
                    *(int*)((char*)((v1052 + (__int64)50)) + 6) = (int)((unsigned int)(v1012));
                    std::atomic_signal_fence(std::memory_order_seq_cst); *(unsigned char*)((char*)((v1052 + (__int64)50))) |= (unsigned char)2;
                }
                v1052 = (__int64)(v1052 + (__int64)64);
                v1051 = (__int64)(v1051 - (__int64)1);
            } while (v1051 != (__int64)0);
            *(int*)((char*)((__int64)&lframe) + 40) = (int)(v1011);
        }
    }
    v1066 = (unsigned int)((unsigned int)(v1012));
    v1067 = (unsigned int)((unsigned int)(v1012));
    if ((unsigned int)*(int*)((char*)(v1013) + 56) > (unsigned int)(v1012)) {
        do {
            v1068 = (__int64)(*(__int64*)((char*)(v1013) + 40));
            v1069 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1070 = (unsigned int)(v1067);
            v1071 = (__int64)(*(__int64*)((char*)(v1068) + (v1070)*8));
            v1072 = (__int64)(v1070 << (unsigned char)6);
            v1073 = (__int64)(v1015);
            v1074 = (__int64)(*(__int64*)((char*)(v1071)));
            v1075 = (__int64)(v1069 + v1072);
            v1076 = (__int64)(v1071);
            ((vc0*)(v1076))->s3((__int64)(v1073), (__int64)(v1075));
            v1090 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1091 = (__int64)((__int64)&v_lh0);
            v1092 = (unsigned int)(*(int*)((char*)(v1072) + v1090));
            v1093 = (__int64)(v1071);
            v_lh0 = (int)(v1092);
            v1094 = (__int64)(*(__int64*)((char*)(v1013) + 120));
            v1095 = (__int64)(*(__int64*)((char*)(v1094)));
            ((vc1*)(v1094))->s1((__int64)(v1093), (__int64)(v1091));
            v1066 = (unsigned int)((v_lh0 > (int)(v1066)) ? (unsigned int)(v_lh0) : v1066);
            v1067 = (unsigned int)(v1067 + (unsigned int)1);
        } while (v1067 < (unsigned int)*(int*)((char*)(v1013) + 56));
    }
    v1109 = (__int64)(*(__int64*)((char*)(v1013) + 80));
    if (v1109 != (__int64)0) {
        v1112 = (unsigned int)(*(int*)((char*)(v1109) + 216));
        v1113 = (unsigned int)(v1112 >> (unsigned char)11);
        t22 = (unsigned char)((unsigned char)(v1113) & (unsigned char)1);
        if (t22 != (unsigned char)0) goto L142500699;
    }
    v1114 = (__int64)((__int64)&v_lh0);
    v1115 = (unsigned int)(v1066);
    v1116 = (__int64)(v1013);
    *(unsigned char*)&v_lh0 = (unsigned char)((unsigned char)(v1012));
    v1121 = (__int64)FUN_1425008f0((__int64)(v1116), (int)((int)(v1115)), (__int64)(v1114));
    if ((unsigned char)(v_lh0) != (unsigned char)(v1012)) {
        v1130 = (unsigned int)((unsigned int)(v1012));
        if ((unsigned int)*(int*)((char*)(v1013) + 56) > v1130) {
            do {
                v1131 = (unsigned int)(v1130);
                v1132 = (__int64)(v1131 << (unsigned char)6);
                v1133 = (__int64)(v1132 + (__int64)*(__int64*)((char*)((__int64)&lframe) + 24));
                if ((int)*(int*)((char*)(v1133)) == (int)4) {
                    t30 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1133) + 50) & (unsigned char)2);
                    if (t30 <= (unsigned char)0) {
                        v1134 = (__int64)((__int64)(*(__int64*)DAT_1459d75b8));
                        v1135 = (float)(*(float*)((char*)(v1133) + 56));
                        v1136 = (__int64)(v1133 + (__int64)8);
                        v1137 = (__int64)(*(__int64*)((char*)(v1134)));
                        v1138 = (unsigned int)((unsigned int)0);
                        ((vc2*)(v1134))->s1((__int64)(v1136), (float)(v1135), (int)((int)(v1138)));
                    }
                }
                v1130 = (unsigned int)(v1130 + (unsigned int)1);
            } while (v1130 < (unsigned int)*(int*)((char*)(v1013) + 56));
        }
    }
    L142500699:;
    v1152 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1152 != (__int64)0) {
        v1155 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
        if (v1155 != (unsigned int)0) {
            v1156 = (__int64)(v1152 + (__int64)8);
            v1157 = (unsigned int)(v1155);
            do {
                v1158 = (__int64)(v1156);
                FUN_1424891c0((__int64)(v1158));
                v1156 = (__int64)(v1156 + (__int64)64);
                v1157 = (__int64)(v1157 - (__int64)1);
            } while (v1157 != (__int64)0);
        }
        v1172 = (__int64)((__int64)&lframe + (__int64)16);
        FUN_141b114b0((__int64)(v1172));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1012));
    }
    v1186 = (__int64)((__int64)&lframe + (__int64)40);
    FUN_141b10fc0((__int64)(v1186));
    return;
}
}   // namespace f4m_1425004f0

// @f4 0x1425008f0
namespace f4m_1425008f0 {
extern char DAT_1465948d8;
extern char DAT_146594c48;

class Movie_1425008f0
{
public:
    virtual void v00();
    virtual int Advance(int mode);          // 0x08
    virtual void v02();
    virtual void v03();
    virtual void Release();                 // 0x20
};

class Registry_1425008f0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual Movie_1425008f0* Find(const void* key);    // 0x18
};

struct Target_1425008f0
{
    char pad000[0xd8];
    uint32_t flags;                         // 0xd8

    bool IsBlocked() const { return (flags >> 8) & 1; }
};

class Loader_1425008f0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual bool Load(Target_1425008f0** target);  // 0xc8
};

class Listener_1425008f0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void Notify(Target_1425008f0** target);  // 0x10
};

struct Handle_1425008f0
{
    void* ptr;
};

void FUN_140020560(Handle_1425008f0* handle, void* value);
void* FUN_14000e820();
bool FUN_1424a4ab0(void* manager, Target_1425008f0** target, Handle_1425008f0* out, bool flag);

class Menu_1425008f0
{
public:
    void FUN_1425008f0(int state, bool* handled);
    void FUN_142500ce0(bool flag);

    void* vtable;                           // 0x00
    char pad08[0x10 - 0x08];
    Loader_1425008f0* loader;               // 0x10
    Listener_1425008f0 listener;            // 0x18
    char pad20[0x40 - 0x20];
    Registry_1425008f0* registry;           // 0x40
    uint32_t status;                        // 0x48
    char pad4c[0x50 - 0x4c];
    Target_1425008f0* target;               // 0x50
    Handle_1425008f0 pending;               // 0x58
    Handle_1425008f0 result;                // 0x60
};


void Menu_1425008f0::FUN_1425008f0(int state, bool* handled)
{
    *handled = false;
    switch (state)
    {
    case 0:
        return;
    case 1:
    {
        Movie_1425008f0* movie = registry->Find(&DAT_1465948d8);
        if (movie)
            movie->Advance(1);
        break;
    }
    case 2:
    {
        Movie_1425008f0* movie = registry->Find(&DAT_146594c48);
        if (movie)
            movie->Release();
        break;
    }
    case 3:
    {
        int progress = 0;
        Movie_1425008f0* movie = registry->Find(&DAT_1465948d8);
        if (movie)
            progress = movie->Advance(1);
        if (target->IsBlocked() || progress == 1 || status == 1)
        {
            if (target->IsBlocked() && progress == 0)
                FUN_1425008f0(4, handled);
        }
        else
        {
        bool loaded = loader->Load(&target);
        listener.Notify(&target);
        FUN_140020560(&pending, 0);
        if (loaded && FUN_1424a4ab0(FUN_14000e820(), &target, &result, true))
            status = 1;
        else
            FUN_142500ce0(true);
        }
        break;
    }
    case 4:
    {
        Movie_1425008f0* movie = registry->Find(&DAT_1465948d8);
        if (movie && movie->Advance(0) == 2)
        {
            FUN_142500ce0(true);
            *handled = true;
        }
        break;
    }
    }
}
}   // namespace f4m_1425008f0

// @f4 0x142500ac0
namespace f4m_142500ac0 {
struct Object;
class Type1_40;
class Result3;
struct Local8;
class Type4_0;
class Result0;

struct Object
{
	char pad00[0x40];
	Type1_40* p40;
};

class Type1_40
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual Result0* V3(void*);
};

class Result3
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Local8
{
	Type4_0* p0;
};

class Type4_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Result0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(void*);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_1465946a0[];
void FUN_141b0f450(void*, void*);
Result3* FUN_142538520(unsigned __int64, unsigned int);

void FUN_142500ac0(Object* apThis, unsigned char auiArg1)
{
	Local8 kLocal8;
	Type1_40* v0 = (Type1_40*)apThis->p40;
	if (v0)
	{
	Result0* r0 = v0->V3(DAT_1465946a0);
	if (r0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x18, 0, false);
	Result3* v1;
	if (r2)
	{
	Result3* r3 = FUN_142538520(r2, (unsigned char)((unsigned char)auiArg1));
	if (r3)
	{
	_InterlockedIncrement(&r3->u8);
	}
	v1 = (Result3*)r3;
	}
	else
	{
	v1 = 0;
	}
	kLocal8.p0 = (Type4_0*)v1;
	if (v1)
	{
	_InterlockedIncrement(&v1->u8);
	}
	r0->V2(&kLocal8);
	Type4_0* v2 = (Type4_0*)kLocal8.p0;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	}
	}
}
}   // namespace f4m_142500ac0
