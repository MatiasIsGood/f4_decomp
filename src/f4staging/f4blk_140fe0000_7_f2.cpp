// src/f4staging/f4blk_140fe0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>

// @f4 0x140fe7450
namespace f4m_140fe7450 {
extern float DAT_142c48d68;

void FUN_141b10d00(BSTArrayBase* self) throw();
void FUN_141b10fc0(BSTArrayBase* self) throw();

class BSStringPool { public: struct Entry; };

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* ptr;
};

class BSAnimationGraphManager
{
public:
    virtual void* DeleteThis(unsigned int flags) throw();
    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
    volatile long refCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& out) const throw();
};

class Actor
{
public:
    uint8_t unk00[0x48];
    IAnimationGraphManagerHolder animationGraphHolder;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData() throw();
        uint8_t unk00[0x20];
    };
}

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() throw()
    {
        alloc.heap = 0;
        alloc.data = 0;
        alloc.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            alloc.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};

namespace AnimationSystemUtils
{
    bool GetClipInfo(const BSAnimationGraphManager& manager, int clipIndex, BSScrapArray<UtilsClipData>& clipData) throw();
    bool GetTimesForClipDataFromEvent(const BSScrapArray<UtilsClipData>& clipData, const BSFixedString& eventName,
                                      float& eventTime, float& currentTime, bool unk) throw();
}

namespace {

// src: PC_PDB_2019 0x140fe7450
bool GetTimesForClipFromEventOnActor(const NiPointer<Actor>& arActor, const BSFixedString& arEventName,
                                     float& arEventTimeSec, float& arCurrentClipTimeSec) throw()
{
    float feventTime = 3.402823466e+38f;
    float fcurrentTime = 3.402823466e+38f;
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    if (arActor.m_pObject->animationGraphHolder.GetAnimationGraphManager(spgraphManager))
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> rclipDataA;
        if (AnimationSystemUtils::GetClipInfo(*spgraphManager, -1, rclipDataA)
            && AnimationSystemUtils::GetTimesForClipDataFromEvent(rclipDataA, arEventName, feventTime, fcurrentTime, true))
        {
            arEventTimeSec = feventTime;
            arCurrentClipTimeSec = fcurrentTime;
        }
    }
    return feventTime != DAT_142c48d68;
}

}
}   // namespace f4m_140fe7450

// @f4 0x140fe75a0
namespace f4m_140fe75a0 {
struct vc0 {
    virtual void s0();
    virtual unsigned char s1();
};

extern float DAT_142c48d68;
extern unsigned char DAT_143726af8[];
extern unsigned char DAT_1458d50a8[];

unsigned char FUN_140fe7450(__int64, __int64, __int64, __int64);
__int64 FUN_141b41d40(__int64, __int64);
int FUN_141b41e60(__int64);

unsigned char FUN_140fe75a0(__int64 a0, __int64 a1, __int64 a2, unsigned char a3, unsigned char a4)
{
    unsigned char ret_p2;
    struct { __int64 q[1]; } lframe;
    float v1006;
    __int64 v1001;
    __int64 v1009;
    __int64 v1010;
    __int64 v_lh2;
    __int64 v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1027;
    __int64 v1043;
    int v1048;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1060;
    float v1073;
    __int64 v1074;
    __int64 v1075;

    {
      char v_lh3;
      __int64 t4;
      int t6;
      __int64 t14;
      unsigned int t16;
      v1006 = (float)(DAT_142c48d68);
      std::atomic_signal_fence(std::memory_order_seq_cst);
      ((float*)a2)[0] = 3.402823466e+38f;
      if ((unsigned char)(a3) != (bool)0) {
          v1001 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
          v1009 = (unsigned int)((unsigned int)0);
          v1010 = (__int64)(((unsigned char)(&*(unsigned char*)((char*)(v1001) + 26))[0] == (unsigned char)65) ? v1001 : v1009);
          v_lh2 = (__int64)(v1010);
          if (v1010 != (__int64)0) {
              t4 = (__int64)((__int64)&*(int*)((char*)(v1010) + 40));
              t6 = (int)_InterlockedIncrement((long*)(t4));
              v1011 = (__int64)((__int64)"KillActor");
              v1012 = (__int64)((__int64)&lframe);
              v1017 = (__int64)FUN_141b41d40((__int64)(v1012), (__int64)(v1011));
              v1026 = (__int64)((__int64)&v_lh3);
              v1027 = (__int64)((__int64)&v_lh2);
              FUN_140fe7450((__int64)(v1027), (__int64)(v1017), (__int64)(a2), (__int64)(v1026));
              v1043 = (__int64)((__int64)&lframe);
              v1048 = (int)FUN_141b41e60((__int64)(v1043));
              v1057 = (__int64)(v1010 + (__int64)32);
              v1058 = (unsigned int)((int)(-1));
              t14 = (__int64)((__int64)&*(int*)((char*)(v1057) + 8));
              v1001 = (unsigned int)_InterlockedDecrement((long*)(t14));
              t16 = (unsigned int)((unsigned int)(v1001) & (unsigned int)1023);
              if (t16 == (unsigned int)0) {
                  v1060 = (__int64)(*(__int64*)((char*)(v1057)));
                  v1001 = (unsigned char)((vc0*)(v1057))->s1();
              }
              if (v1006 != (float)((float*)a2)[0]) { ret_p2 = (unsigned char)1; {
                return ret_p2;
              } }
          }
      }
      if ((unsigned char)(a4) != (unsigned char)0) {
          v1073 = (float)(*(float*)DAT_143726af8);
          ((float*)a2)[0] = (float)(v1073);
      } else {
          v1074 = (__int64)((__int64)&v_lh3);
          v1075 = (__int64)((__int64)DAT_1458d50a8);
          v1001 = (unsigned char)FUN_140fe7450((__int64)(a0), (__int64)(v1075), (__int64)(a2), (__int64)(v1074));
      }
    }
    ret_p2 = (unsigned char)(v1006 != (float)((float*)a2)[0]);
    
    return ret_p2;
}
}   // namespace f4m_140fe75a0

// @f4 0x140fe7690
namespace f4m_140fe7690 {
// void `anonymous namespace'::IncreaseCriticalCharge(float afCritAdjust, bool abFillBar)
// src: PC_PDB_2019 0x140fe7690
class Actor;

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kModCriticalChargeOnSneakHit_140fe7690 = 0x89 };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom { float Float0To1(); }

class Actor
{
public:
    char pad00[0xd48];
};

class PlayerCharacter : public Actor
{
public:
    void SetVATSCriticalCharge(float afCharge);
    void SetVATSCriticalCount(unsigned int auiCount);
    float fVATSCriticalCharge;         // +0xd48
    unsigned int uiVATSCriticalCount;  // +0xd4c
    unsigned int uiMaxVATSCriticalCount; // +0xd50
};

extern PlayerCharacter* DAT_145aa4388; // PlayerCharacter::GetSingleton()
extern const float DAT_14372fae8;     // 1.0f

void FUN_140fe7690(float afCritAdjust, bool abFillBar)
{
    float fCharge = afCritAdjust + DAT_145aa4388->fVATSCriticalCharge;
    if (fCharge >= DAT_14372fae8)
    {
        unsigned int uiCount = DAT_145aa4388->uiVATSCriticalCount;
        unsigned int uiMax = DAT_145aa4388->uiMaxVATSCriticalCount;
        if (uiMax && uiCount < uiMax)
        {
            while (fCharge > DAT_14372fae8 && uiCount < uiMax)
            {
                ++uiCount;
                fCharge -= DAT_14372fae8;
                float fextraCritChance = 0.0f;
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModCriticalChargeOnSneakHit_140fe7690, DAT_145aa4388, &fextraCritChance);
                const float fChance = fextraCritChance;
                if (!(BSRandom::Float0To1() > fChance))
                    fCharge += DAT_14372fae8;
            }
            if (abFillBar && fCharge >= DAT_14372fae8)
                ++uiCount;
            DAT_145aa4388->SetVATSCriticalCount(uiMax < uiCount ? uiMax : uiCount);
        }
    }
    if (abFillBar)
        fCharge = DAT_14372fae8;
    DAT_145aa4388->SetVATSCriticalCharge(DAT_14372fae8 < fCharge ? DAT_14372fae8 : fCharge);
}
}   // namespace f4m_140fe7690

// @f4 0x140fe7990
namespace f4m_140fe7990 {
struct GameState_140fe7990
{
    uint8_t unk00[0xd48];             
    float unkD48;                     
    uint32_t unkD4C;                  
    uint32_t unkD50;                  
};

extern float DAT_14372fae8;
extern GameState_140fe7990* DAT_145aa4388;

void FUN_140eba310(GameState_140fe7990* state, float value);
void FUN_140eba340(GameState_140fe7990* state, uint32_t index);
void FUN_140560d00(uint32_t code, GameState_140fe7990* state, float* out);
float FUN_141b12ec0();

void FUN_140fe7990()
{
    GameState_140fe7990* state = DAT_145aa4388;
    if (state->unkD48 >= DAT_14372fae8)
        FUN_140eba310(DAT_145aa4388, 0.0f);
    else
    {
        uint32_t index = DAT_145aa4388->unkD4C;
        if (index != 0)
            FUN_140eba340(DAT_145aa4388, index - 1);
    }

    float valueSlot = 0.0f;
    FUN_140560d00(0x8a, DAT_145aa4388, &valueSlot);
    float value = valueSlot;
    if (FUN_141b12ec0() > value)
        return;

    float acc = DAT_14372fae8 + DAT_145aa4388->unkD48;
    if (acc >= DAT_14372fae8)
    {
        uint32_t index = DAT_145aa4388->unkD4C;
        uint32_t limit = DAT_145aa4388->unkD50;
        if (limit != 0 && index < limit)
        {
            while (acc > DAT_14372fae8)
            {
                if (limit <= index)
                    break;
                ++index;
                acc -= DAT_14372fae8;
                float sampleSlot = 0.0f;
                FUN_140560d00(0x89, DAT_145aa4388, &sampleSlot);
                float sample = sampleSlot;
                if (FUN_141b12ec0() > sample)
                {
                }
                else
                    acc += DAT_14372fae8;
            }
            if (limit < index)
                index = limit;
            FUN_140eba340(DAT_145aa4388, index);
        }
    }

    float result = DAT_14372fae8;
    if (result >= acc)
        result = acc;
    FUN_140eba310(DAT_145aa4388, result);
}
}   // namespace f4m_140fe7990
