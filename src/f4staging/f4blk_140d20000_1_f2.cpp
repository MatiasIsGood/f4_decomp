// src/f4staging/f4blk_140d20000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <cstring>
#include <math.h>

// @f4 0x140d21e00
namespace f4m_140d21e00 {
// src: PC_PDB_2019 0x140d21e00

// NiPoint3::Unitize's minimum length and 1.0f
extern "C" float DAT_142c4b190;
extern "C" float DAT_142c48d60;
// the fraction of an actor's height aimed at, and how far the line-of-sight origin moves toward the target
extern "C" float DAT_142c4b1a0;
extern "C" float DAT_142c66a64;

__forceinline float Unitize(NiPoint3& arPoint) {
    float fLength = sqrtf(arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z);
    if (fLength > DAT_142c4b190) {
        float fRecip = DAT_142c48d60 / fLength;
        arPoint.x *= fRecip;
        arPoint.y *= fRecip;
        arPoint.z *= fRecip;
    } else {
        arPoint.x = 0.0f;
        arPoint.y = 0.0f;
        arPoint.z = 0.0f;
    }
    return fLength;
}

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

// the null handle
extern "C" BSUntypedPointerHandle<21, 5> DAT_1438cce04;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class Actor {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void* Get3D() const;                // 0x460
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual void Unk_BA();
    virtual void Unk_BB();
    virtual void Unk_BC();
    virtual void Unk_BD();
    virtual void Unk_BE();
    virtual void Unk_BF();
    virtual bool IsDead(bool abNotEssential) const;   // 0x600

    bool GetGhost() const;
    bool CanAttackActor(Actor* apTarget);
    float GetHeight() const;
    bool IsCommandedActor() const { return ((unsigned char)(uiActorFlags >> 26) & 1) != 0; }

    char pad08[0x20];
    unsigned int uiRefCountAndHandleBits;       // 0x28 (BSHandleRefObject)
    char pad2C[0xa4];
    NiPoint3 Location;                          // 0xd0
    char padDC[0x1f4];
    unsigned int uiActorFlags;                  // 0x2d0
};

// the player
extern "C" Actor* DAT_1459d6fd0;

class MagicCaster {
public:
    static bool RunExplosionLOSPick(const NiPoint3& arOrigin, Actor* apTarget);
};

struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSPointerHandle<Actor> Handle;
    static const unsigned int NotFound = 0xFFFFFFFF;

    unsigned int find(const Handle& arHandle) const {
        unsigned int uiFoundIndex = NotFound;
        unsigned int uiIndex = 0;
        const unsigned int uiCount = size;
        if (uiCount != 0) {
            size_t byteOffset;
            std::memset(&byteOffset, 0, sizeof(byteOffset));
            do {
                if (uiFoundIndex != NotFound) {
                    break;
                }
                const unsigned char* pBytes = static_cast<const unsigned char*>(data);
                const Handle& rElement = *reinterpret_cast<const Handle*>(pBytes + byteOffset);
                if (rElement.uiHandle == arHandle.uiHandle) {
                    uiFoundIndex = uiIndex;
                }
                ++uiIndex;
                byteOffset += sizeof(Handle);
            } while (uiIndex < uiCount);
        }
        return uiFoundIndex;
    }
};

namespace {
    class ActorTargetCheck {
    public:
        virtual bool IsValid(Actor* apActor);

        const NiPoint3* pOrigin;                // 0x08
        Actor* pSource;                         // 0x10
        const ActorHandleArray* pExcluded;      // 0x18
    };

    bool ActorTargetCheck::IsValid(Actor* apActor) {
        NiPoint3 origin = *pOrigin;
        if (apActor) {
            NiPoint3 direction = apActor->Location;
            direction.z += apActor->GetHeight() * DAT_142c4b1a0;
            direction.x -= origin.x;
            direction.y -= origin.y;
            direction.z -= origin.z;
            Unitize(direction);
            float fDistance = DAT_142c66a64;
            direction.x *= fDistance;
            direction.y *= fDistance;
            direction.z *= fDistance;
            origin.x += direction.x;
            origin.y += direction.y;
            origin.z += direction.z;
        }
        BSPointerHandle<Actor> hactor;
        if (apActor && !(apActor->uiRefCountAndHandleBits & 0x3FF)) {
            hactor.uiHandle = DAT_1438cce04.uiHandle;
        } else {
            BSPointerHandle<Actor> hnew = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
            hactor = hnew;
        }
        bool bSourceIsPlayer = pSource && pSource == DAT_1459d6fd0;
        if (!apActor || !apActor->Get3D() || apActor->GetGhost() || apActor->IsDead(false) || apActor == pSource) return false;
        if (bSourceIsPlayer) {
            if (apActor->IsCommandedActor()) return false;
        } else if (!pSource || !pSource->CanAttackActor(apActor)) {
            return false;
        }
        if (pExcluded->find(hactor) != ActorHandleArray::NotFound || !MagicCaster::RunExplosionLOSPick(origin, apActor)) return false;
        return true;
    }
}
}   // namespace f4m_140d21e00
