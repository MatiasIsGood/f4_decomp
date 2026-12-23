// src/f4staging/f4blk_140ae0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140ae7560
namespace f4m_140ae7560 {
// mov byte ptr [rip -> DAT_145a66b40], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_145a66b40; }

void FUN_140ae7560(char v)
{
    DAT_145a66b40 = v;
}
}   // namespace f4m_140ae7560

// @f4 0x140ae7570
namespace f4m_140ae7570 {
// mov byte ptr [rip -> DAT_145a66b41], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_145a66b41; }

void FUN_140ae7570(char v)
{
    DAT_145a66b41 = v;
}
}   // namespace f4m_140ae7570

// @f4 0x140ae7580
namespace f4m_140ae7580 {
extern uint8_t DAT_145a66b40;

uint32_t FUN_140ae7580()
{
    return DAT_145a66b40;
}
}   // namespace f4m_140ae7580

// @f4 0x140ae7590
namespace f4m_140ae7590 {
extern uint8_t DAT_145a66b41;

uint32_t FUN_140ae7590()
{
    return DAT_145a66b41;
}
}   // namespace f4m_140ae7590

// @f4 0x140ae7b70
namespace f4m_140ae7b70 {
struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Renderer
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    uint8_t pad20[0x8];
    int m28;
    uint8_t pad2c[0x4c];
    Object2* spWorldAttachedElementRoot;
    Object2* spScreenAttachedElementRoot;
    Object2* spOffscreenElement;
    unsigned char spDisplayGeometryA;
    uint8_t pad91[0x10f];
    Object2* spAccum;
    Object2* spCamera_PipboyAspect;
    Object2* spCamera_NativeAspect;
    Object2* spCamera_NativeAspect_LongRange;
    uint8_t pad1c0[0x8];
    unsigned char m1c8;
    uint8_t pad1c9[0x17];
    unsigned char m1e0;
    uint8_t pad1e1[0x27];
    unsigned char m208;
    uint8_t pad209[0x7];
    unsigned char m210;
    uint8_t pad211[0x7];
    unsigned char m218;
    uint8_t pad219[0x7];
    unsigned char m220;
    uint8_t pad221[0x7];
    unsigned char m228;
    uint8_t pad229[0xf];
    Object2* m238;
    Object2* m240;
    void FUN_140ae7b70();
};

void* FUN_140ae7d20(void*);
void* FUN_140aeb7f0(void*);
void* FUN_140aeb8c0(void*);
void* FUN_141b10fc0(void*);
void* FUN_141b11720(void*);
void* FUN_141b11790(void*);
void* FUN_141b41e60(void*);

static inline void DecRef(Object2* p)
{
    if (p != 0)
    {
        long count = _InterlockedDecrement((long*)&p->m8);
        if (count == 0)
        {
            p->vf1();
        }
    }
}

void Renderer::FUN_140ae7b70()
{
    FUN_140ae7d20(this);
    DecRef(this->m240);
    DecRef(this->m238);
    FUN_141b41e60(&this->m228);
    FUN_141b41e60(&this->m220);
    FUN_141b41e60(&this->m218);
    FUN_141b41e60(&this->m210);
    FUN_141b41e60(&this->m208);
    FUN_140aeb7f0(&this->m1e0);
    FUN_140aeb7f0(&this->m1c8);
    DecRef(this->spCamera_NativeAspect_LongRange);
    DecRef(this->spCamera_NativeAspect);
    DecRef(this->spCamera_PipboyAspect);
    DecRef(this->spAccum);
    FUN_140aeb8c0(&this->spDisplayGeometryA);
    DecRef(this->spOffscreenElement);
    DecRef(this->spScreenAttachedElementRoot);
    DecRef(this->spWorldAttachedElementRoot);
    if (this->m18 != 0)
    {
        FUN_141b11720(&this->m18);
        this->m28 = 0;
    }
    FUN_141b10fc0(&this->m28);
    FUN_141b11790(&this->m18);
    if (this->m0 != 0)
    {
        FUN_141b11720(this);
        this->m10 = 0;
    }
    FUN_141b10fc0(&this->m10);
    FUN_141b11790(this);
}
}   // namespace f4m_140ae7b70

// @f4 0x140ae7d20
namespace f4m_140ae7d20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x4c];
    unsigned char m4c;
    unsigned char m4d;
    unsigned char m4e;
    unsigned char m4f;
    unsigned char m50;
    unsigned char m51;
    unsigned char m52;
    unsigned char m53;
    unsigned char m54;
    unsigned char m55;
    unsigned char m56;
    unsigned char m57;
    unsigned char m58;
    unsigned char m59;
    unsigned char m5a;
    uint8_t pad5b[0x1];
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    uint8_t pad74[0x4];
    Object2* m78;
    Object3* m80;
    Object4* m88;
    uint8_t pad90[0x18];
    void* ma8;
    void* mb0;
    unsigned char mb8;
    uint8_t padb9[0x107];
    __int64 m1c0;
    uint8_t pad1c8[0x30];
    int m1f8;
    int m1fc;
    int m200;
    int m204;
    uint8_t pad208[0x8];
    unsigned char m210;
    uint8_t pad211[0x7];
    unsigned char m218;
    uint8_t pad219[0x7];
    unsigned char m220;
    uint8_t pad221[0x7];
    unsigned char m228;
    uint8_t pad229[0x7];
    void* m230;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern Object5* DAT_145a66b48;
extern int DAT_1458d4178;
extern int DAT_145a66b44;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14384fd30[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_145a66b40;
extern unsigned char DAT_145a66b41;
extern unsigned char DAT_142b57d10[];

extern "C" void FUN_1401e82a0(unsigned char);
extern "C" void FUN_140ae6290(Object*);
extern "C" void FUN_140ae6960(Object*);
extern "C" void FUN_140ae9e10(Object*);
extern "C" void FUN_141b41d40(void*, void*);
extern "C" void FUN_141b41ed0(void*, void*);
extern "C" void FUN_141d31540(void*, int, int);
extern "C" int atexit(void (*)());

void FUN_140ae7d20(Object* apArg1)
{
    Object* thisPtr = apArg1;
    FUN_140ae9e10(thisPtr);
    if (thisPtr->m64 == 1)
        FUN_1401e82a0(1);
    else
    {
        switch ((uint32_t)thisPtr->m60)
        {
        case 4:
        case 5:
        case 6:
            FUN_1401e82a0(1);
            break;
        }
    }

    int guard1 = DAT_1458d4178;
    if ((guard1 & 1) == 0)
    {
        DAT_1458d4178 = guard1 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        atexit((void (*)())(void*)DAT_142b57d10);
    }
    FUN_141b41ed0(&thisPtr->m210, DAT_1458d4170);

    int guard2 = DAT_1458d4178;
    if ((guard2 & 1) == 0)
    {
        DAT_1458d4178 = guard2 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        atexit((void (*)())(void*)DAT_142b57d10);
    }
    FUN_141b41ed0(&thisPtr->m218, DAT_1458d4170);

    int guard3 = DAT_1458d4178;
    if ((guard3 & 1) == 0)
    {
        DAT_1458d4178 = guard3 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        atexit((void (*)())(void*)DAT_142b57d10);
    }
    FUN_141b41ed0(&thisPtr->m220, DAT_1458d4170);

    int guard4 = DAT_1458d4178;
    if ((guard4 & 1) == 0)
    {
        DAT_1458d4178 = guard4 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        atexit((void (*)())(void*)DAT_142b57d10);
    }
    FUN_141b41ed0(&thisPtr->m228, DAT_1458d4170);

    if (thisPtr->m78 != 0)
    {
        Object2* value15 = thisPtr->m78;
        (&thisPtr->m78)[0] = 0;
        long count15 = _InterlockedDecrement((long*)&value15->m8);
        if (count15 == 0)
        {
            value15->vf1();
        }
    }
    if (thisPtr->m80 != 0)
    {
        Object3* value17 = thisPtr->m80;
        (&thisPtr->m80)[0] = 0;
        long count17 = _InterlockedDecrement((long*)&value17->m8);
        if (count17 == 0)
        {
            value17->vf1();
        }
    }
    if (thisPtr->m88 != 0)
    {
        Object4* value19 = thisPtr->m88;
        (&thisPtr->m88)[0] = 0;
        long count19 = _InterlockedDecrement((long*)&value19->m8);
        if (count19 == 0)
        {
            value19->vf1();
        }
    }

    (&thisPtr->m4d)[0] = 1;
    (&thisPtr->ma8)[0] = 0;
    (&thisPtr->mb0)[0] = 0;

    if (DAT_145a66b48 != 0)
    {
        FUN_141d31540(DAT_14384fd30, DAT_145a66b44, 0);
        if (DAT_145a66b48 != 0)
        {
            Object5* value22 = DAT_145a66b48;
            (&DAT_145a66b48)[0] = 0;
            long count22 = _InterlockedDecrement((long*)&value22->m8);
            if (count22 == 0)
            {
                value22->vf1();
            }
        }
    }

    (&thisPtr->m68)[0] = 1;
    (&thisPtr->m6c)[0] = 0;
    (&thisPtr->m60)[0] = 0;
    (&thisPtr->m64)[0] = 0;
    (&thisPtr->m70)[0] = 0;
    FUN_140ae6290(thisPtr);
    FUN_140ae6960(thisPtr);

    (&thisPtr->m1f8)[0] = 0x3f800000;
    (&thisPtr->m1fc)[0] = 0x3f800000;
    (&thisPtr->m200)[0] = 0x3f800000;
    (&thisPtr->m204)[0] = 0x3f800000;
    (&thisPtr->mb8)[0] = 0;
    (&thisPtr->m4e)[0] = 0;
    (&thisPtr->m4f)[0] = 1;
    (&thisPtr->m50)[0] = 1;
    (&thisPtr->m51)[0] = 1;
    (&thisPtr->m52)[0] = 1;
    (&thisPtr->m53)[0] = 0;
    (&DAT_145a66b41)[0] = 1;
    (&DAT_145a66b40)[0] = 1;
    (&thisPtr->m54)[0] = 0;
    (&thisPtr->m56)[0] = 0;
    (&thisPtr->m57)[0] = 0;
    (&thisPtr->m58)[0] = 0;
    (&thisPtr->m59)[0] = 1;
    (&thisPtr->m1c0)[0] = -1;
    (&thisPtr->m230)[0] = 0;
    (&thisPtr->m5a)[0] = 1;
    FUN_140ae6960(thisPtr);
    FUN_140ae6290(thisPtr);
}
}   // namespace f4m_140ae7d20

// @f4 0x140ae7fb0
namespace f4m_140ae7fb0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiWriterThread;  // name inferred
    uint32_t uiLockCount;     // name inferred
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSGraphics
{
    // Only the value this function passes is known; its name is a guess.
    enum SetRenderTargetMode
    {
        SRT_MODE_3 = 3
    };

    class RenderTargetManager
    {
    public:
        void SetCurrentRenderTarget(int aiIndex, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiSlice, bool abReadOnly);
        void SetCurrentViewportDefault();
    };

    class Renderer
    {
    public:
        void Flush();
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator
{
public:
    void* data;
    uint32_t capacity;
};

struct UIShaderFXInfo;

namespace Interface3D
{
    class Renderer
    {
    private:
        static void RenderAll(unsigned int auiDestTarget, bool abPostAA);

        static void PresortRenderers();
        void RenderPrepassesAndMenus();
        void RenderMain(unsigned int auiDestTarget);

        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA;       // +0x00
        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> BackgroundFXInfosA;  // +0x18
        BSReadWriteLock CachedQuadsLock;                                                           // +0x30
        float ClearColor[4];                                                                       // +0x38 (NiColorA)
        float OpacityAlpha;                                                                        // +0x48
        bool bEnabled;                                                                             // +0x4C
        bool _Offscreen3DEnabled;                                                                  // +0x4D
        bool bHideScreenWhenDisabled;                                                              // +0x4E
        bool bUsePremultAlpha;                                                                     // +0x4F
        bool bClearRenderTarget;                                                                   // +0x50
        bool bClearDepthStencilMainScreen;                                                         // +0x51
        bool bClearDepthStencilOffscreen;                                                          // +0x52
        bool bPostAA;                                                                              // +0x53
    };
}

extern bool DAT_145a66b40;                 // renderers ready (name unknown)
extern bool DAT_145a66b42;                 // rendering suppressed (name unknown)
extern BSReadWriteLock DAT_145a66b50;      // lock of the renderer list
extern BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator> DAT_145a66b58;  // renderer list
extern bool DAT_146721bc9;                 // last post-AA pass flag (name unknown)
extern uint32_t DAT_146721bd4;             // meaning unknown
extern BSGraphics::RenderTargetManager DAT_14384fd30;  // render target manager instance
extern BSGraphics::Renderer DAT_1461e0900;             // BSGraphics::Renderer instance

// src: PC_PDB_2019 0x140ae7fb0
void Interface3D::Renderer::RenderAll(unsigned int auiDestTarget, bool abPostAA)
{
    DAT_146721bc9 = abPostAA;
    if (!DAT_145a66b42 && DAT_145a66b40)
    {
        PresortRenderers();
        DAT_145a66b50.LockForRead();
        for (uint32_t i = 0; i < DAT_145a66b58.size; ++i)
        {
            Renderer* pRenderer = static_cast<Renderer**>(DAT_145a66b58.data)[i];
            if (pRenderer->bEnabled && pRenderer->bPostAA == abPostAA)
            {
                // Re-read the entry from the list, then render it.
                Renderer* pCurrent = static_cast<Renderer**>(DAT_145a66b58.data)[i];
                if (pCurrent->bEnabled)
                {
                    pCurrent->RenderPrepassesAndMenus();
                    pCurrent->RenderMain(auiDestTarget);
                }
                BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(pCurrent->CachedQuadsLock);
                pCurrent->ColorFXInfosA.clear();
                pCurrent->BackgroundFXInfosA.clear();
            }
        }
        DAT_145a66b50.UnlockRead();
        DAT_14384fd30.SetCurrentRenderTarget(0, auiDestTarget, BSGraphics::SRT_MODE_3);
        DAT_14384fd30.SetCurrentDepthStencilTarget(0, BSGraphics::SRT_MODE_3, 0, false);
        DAT_14384fd30.SetCurrentViewportDefault();
        DAT_1461e0900.Flush();
    }
    DAT_146721bd4 = 60;
}
}   // namespace f4m_140ae7fb0
