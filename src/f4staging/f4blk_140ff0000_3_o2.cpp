// src/f4staging/f4blk_140ff0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140ff3180
namespace f4m_140ff3180 {
class MemoryManager;
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVCombatProjectileAimController@@, a CombatAimController); fields from this function
struct CombatProjectileAimControllerView {
    uint8_t unk00[0x10];
    void* owner;   // 10 (told about the new copy)
};

CombatProjectileAimControllerView* FUN_140ff7510(void* memory, CombatProjectileAimControllerView* other);  // the copy constructor; returns the object
void FUN_1408a00c0(void* owner, CombatProjectileAimControllerView* controller);                           // registers the copy with its owner

// src: RTTI (slot 15 of CombatProjectileAimController's vtable); the function's name is not known. Makes a copy of
// the controller on the engine heap (0xD0 bytes) and registers it with its owner at +0x10 when it has one.
CombatProjectileAimControllerView* FUN_140ff3180(CombatProjectileAimControllerView* controller)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xd0, 0, false);
    CombatProjectileAimControllerView* copy = memory ? FUN_140ff7510(memory, controller) : 0;
    if (copy->owner) {
        FUN_1408a00c0(copy->owner, copy);
    }
    return copy;
}
}   // namespace f4m_140ff3180

// @f4 0x140ff3200
namespace f4m_140ff3200 {
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *, unsigned);
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  void SaveData(const NiPoint3 *point, unsigned size) {
    if (size != sizeof(NiPoint3)) {
      SaveDataEndian(point, size, sizeof(NiPoint3), 0);
      return;
    }
    const float x = point->x, y = point->y, z = point->z;
    unsigned end = uiBufferPosition + size;
    if (end > uiBufferSize) ExpandBuffer(end);
    NiPoint3 *destination = reinterpret_cast<NiPoint3 *>(pBuffer + uiBufferPosition);
    destination->x = x;
    destination->y = y;
    destination->z = z;
    uiBufferPosition = end;
  }
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = uiBufferPosition + sizeof(T);
      if (end > uiBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = value;
      uiBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

class BGSProjectile : public TESForm {};
class CombatRange {
    float minimum, maximum;
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class AITimeStamp {
    float time;
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
struct NiPoint2 { float x, y; };
class NiAVObject;
class CombatAimController {
public:
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    char controllerData[0x38];
};
class CombatProjectileAimController : public CombatAimController {
public:
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    BGSProjectile *pProjectile;
    float fProjectileSpeed, fProjectileRadius, fProjectileDelay;
    NiPoint3 AnticipatedLocation, AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation, TargetLocation, TargetLocationOffset, AimOffset;
    float fImpactTime, fFireTime;
    CombatRange Range;
    float fAimVariance;
    NiAVObject *spFireNode;
    AITimeStamp fBlockedTimeStamp;
    BSFixedString FireNodeName;
};
extern const char *FUN_141b41fe0(const BSFixedString *);

// src: PC_PDB_2019 0x140ff3200
void CombatProjectileAimController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
{
    CombatAimController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pProjectile, 0);
    apSaveGameBuffer->SaveData(&fProjectileSpeed, sizeof(fProjectileSpeed));
    apSaveGameBuffer->SaveData(&fProjectileRadius, sizeof(fProjectileRadius));
    apSaveGameBuffer->SaveData(&fProjectileDelay, sizeof(fProjectileDelay));
    apSaveGameBuffer->SaveData(&AnticipatedLocation, sizeof(AnticipatedLocation));
    apSaveGameBuffer->SaveData(&AnticipatedRotation, sizeof(AnticipatedRotation));
    apSaveGameBuffer->SaveData(&AnticipatedAimAngles, sizeof(AnticipatedAimAngles));
    apSaveGameBuffer->SaveData(&AnticipatedFireLocation, sizeof(AnticipatedFireLocation));
    apSaveGameBuffer->SaveData(&TargetLocation, sizeof(TargetLocation));
    apSaveGameBuffer->SaveData(&TargetLocationOffset, sizeof(TargetLocationOffset));
    apSaveGameBuffer->SaveData(&AimOffset, sizeof(AimOffset));
    apSaveGameBuffer->SaveData(&fAimVariance, sizeof(fAimVariance));
    apSaveGameBuffer->SaveData(&fImpactTime, sizeof(fImpactTime));
    apSaveGameBuffer->SaveData(&fFireTime, sizeof(fFireTime));
    Range.SaveGame(apSaveGameBuffer);
    fBlockedTimeStamp.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveString(FUN_141b41fe0(&FireNodeName), 0);
}
}   // namespace f4m_140ff3200

// @f4 0x140ff3540
namespace f4m_140ff3540 {
// src: checked FO4 field-buffer reference; target RTTI identifies BGSProjectile and TESForm. Full field order and widths independently mapped.
struct Buffer{void FUN_140d06bc0(unsigned*);void FUN_140d06e20(void*,unsigned,unsigned);void FUN_140d06d40(void*);};class TESForm{public:virtual ~TESForm();};class BGSProjectile:public TESForm{};TESForm* FUN_140152c90(unsigned);
struct Point{float x,y,z;};struct Range{float first,last;void FUN_1408aaae0(Buffer*);};struct Scalar{unsigned value;unsigned field4;void FUN_140e8f200(Buffer*);};
struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;BGSProjectile* projectile;unsigned field48,field4c,field50;Point field54,field60;float field6c,field70;Point field74,field80,field8c,field98;unsigned fielda4,fielda8;Range fieldac;unsigned fieldb4;void* fieldb8;Scalar fieldc0;void* fieldc8;void FUN_140ff0d40(Buffer*);void FUN_140ff3540(Buffer*);};
void Owner::FUN_140ff3540(Buffer* b){FUN_140ff0d40(b);{unsigned id=0;b->FUN_140d06bc0(&id);projectile=dynamic_cast<BGSProjectile*>(FUN_140152c90(id));}
b->FUN_140d06e20(&field48,4,4);b->FUN_140d06e20(&field4c,4,4);b->FUN_140d06e20(&field50,4,4);b->FUN_140d06e20(&field54,12,4);b->FUN_140d06e20(&field60,12,4);b->FUN_140d06e20(&field6c,8,4);b->FUN_140d06e20(&field74,12,4);b->FUN_140d06e20(&field80,12,4);b->FUN_140d06e20(&field8c,12,4);b->FUN_140d06e20(&field98,12,4);b->FUN_140d06e20(&fieldb4,4,4);b->FUN_140d06e20(&fielda4,4,4);b->FUN_140d06e20(&fielda8,4,4);fieldac.FUN_1408aaae0(b);fieldc0.FUN_140e8f200(b);b->FUN_140d06d40(&fieldc8);}
}   // namespace f4m_140ff3540

// @f4 0x140ff3700
namespace f4m_140ff3700 {
struct vc0 {
    virtual void s0();
    virtual __int64 s1();
};

struct HandleManager {
    uint8_t pad0[0x68]; // +0x0
    uint32_t count; // +0x68
    uint8_t pad1[0x10c]; // +0x6c
    void* volatile table; // +0x178
};

extern unsigned char DAT_142b57d10[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cce04[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_1458d4178[];
extern unsigned char DAT_1458d4f88[];
extern "C" int atexit(void (*)());
__int64 FUN_140023870(__int64, __int64);
__int64 FUN_140042a70(__int64, __int64);
__int64 FUN_140e70ef0(__int64, __int64, __int64, int);
void FUN_141b41d40(__int64, __int64);
void* FUN_141c93980(void*, void*, bool, bool);

__int64 FUN_140ff3700(__int64 a0)
{
    struct { __int64 q[8]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1039;
    HandleManager* v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    __int64 v1044;
    int v_lh0;
    __int64 v1045;
    __int64 v1046;
    unsigned int v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1064;
    __int64 v1065;
    __int64 v1078;
    __int64 v1079;
    unsigned int v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1087;
    unsigned int v1096;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1104;
    __int64 v1115;
    __int64 v1116;
    unsigned char v1128;
    __int64 v1129;
    __int64 v1130;
    unsigned int v1131;
    __int64 v1136;
    __int64 v1145;
    __int64 v1146;
    __int64 v1160;
    unsigned int v1161;
    __int64 v1163;
    unsigned char t1;
    __int64 t31;
    unsigned int t33;
    v1007 = (unsigned int)((int)(*(int*)DAT_1458d4178));
    v1008 = (__int64)((__int64)(a0));
    t1 = (unsigned char)((unsigned char)(v1007) & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        v1009 = (unsigned int)(v1007 | (unsigned int)1);
        v1010 = (__int64)((__int64)DAT_142c4bb83);
        v1011 = (__int64)((__int64)DAT_1458d4170);
        *(int*)DAT_1458d4178 = (int)(v1009);
        FUN_141b41d40((__int64)(v1011), (__int64)(v1010));
        atexit((void(*)())(uintptr_t)DAT_142b57d10);
    }
    v1039 = (__int64)((__int64)(*(__int64*)DAT_1458d4170));
    if ((__int64)*(__int64*)((char*)(v1008) + 200) != v1039) {
        v1040 = *(HandleManager**)((char*)(v1008) + 16);
        v1041 = (unsigned int)((unsigned int)0);
        if (v1040 != (__int64)0) {
            v1042 = (unsigned int)v1040->count;
            v1043 = (__int64)v1040->table;
            v1044 = (__int64)((__int64)DAT_1438cce04);
            v_lh0 = (int)(v1042);
            v1045 = (__int64)((__int64)&v_lh0);
            v1046 = (__int64)((v1043 != (__int64)0) ? v1044 : v1045);
            *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1043);
            v1047 = (unsigned int)(*(int*)((char*)(v1046)));
            *(int*)((char*)((__int64)&lframe) + 24) = (int)(v1047);
            v1048 = (__int64)((__int64)&lframe + (__int64)16);
        } else {
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1041);
            *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1041));
            v1048 = (__int64)((__int64)&lframe + (__int64)32);
        }
        v1049 = (__int64)(*(__int64*)((char*)(v1048)));
        v1039 = (unsigned int)(*(int*)((char*)(v1048) + 8));
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1041);
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1049);
        *(int*)((char*)((__int64)&lframe) + 56) = (int)((unsigned int)(v1039));
        if ((unsigned int)(v1039) != (unsigned int)0) {
            v1050 = (__int64)((__int64)&lframe);
            v1051 = (__int64)((__int64)&lframe + (__int64)56);
            v1039 = (__int64)FUN_140023870((__int64)(v1051), (__int64)(v1050));
            v1041 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
            v1049 = (__int64)(v1041);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1041);
        } else {
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1049);
        }
        if (v1049 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1049) + 768) != (__int64)0) {
                v1064 = (__int64)(*(__int64*)((char*)(v1049)));
                v1065 = (__int64)(v1049);
                v1039 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1064) + 1120)))((__int64)(v1065));
                if (v1039 != (__int64)0) {
                    v1078 = (__int64)((__int64)(*(__int64*)DAT_1458d4f88));
                    if ((__int64)*(__int64*)((char*)(v1008) + 200) == v1078) {
                        v1079 = (__int64)(*(__int64*)((char*)(v1049)));
                        v1080 = (unsigned int)(*(unsigned char*)((char*)(v1008) + 48));
                        v1081 = (__int64)(v1049);
                        v1082 = (__int64)(*(__int64*)((char*)(v1049) + 768));
                        v1087 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1079) + 1296)))((__int64)(v1081));
                        v1096 = (unsigned int)(v1080);
                        v1097 = (__int64)(v1049);
                        v1098 = (__int64)(v1087);
                        v1099 = (__int64)(v1082);
                        v1104 = (__int64)FUN_140e70ef0((__int64)(v1099), (__int64)(v1097), (__int64)(v1098), (int)((int)(v1096)));
                        if (v1104 != (__int64)0) goto L140ff387e;
                    }
                    v1115 = (__int64)(*(__int64*)((char*)(v1049)));
                    v1116 = (__int64)(v1049);
                    v1104 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1115) + 1120)))((__int64)(v1116));
                    L140ff387e:;
                    v1128 = (unsigned char)((unsigned char)1);
                    v1129 = (__int64)(v1008 + (__int64)200);
                    v1130 = (__int64)(v1104);
                    v1131 = (unsigned int)(v1128);
                    v1136 = (__int64)FUN_141c93980((void*)(v1130), (void*)(v1129), true, true);
                    v1145 = (__int64)(v1008 + (__int64)184);
                    v1146 = (__int64)(v1136);
                    v1039 = (__int64)FUN_140042a70((__int64)(v1145), (__int64)(v1146));
                }
            }
        }
        if (v1041 != (__int64)0) {
            v1160 = (__int64)(v1041 + (__int64)32);
            v1161 = (unsigned int)((int)(-1));
            t31 = (__int64)((__int64)&*(int*)((char*)(v1160) + 8));
            v1039 = (__int64)(uint32_t)_InterlockedDecrement((long*)(t31));
            t33 = (unsigned int)((unsigned int)(v1039) & 1023);
            if (t33 == (unsigned int)0) {
                v1163 = (__int64)(*(__int64*)((char*)(v1160)));
                v1039 = (__int64)((vc0*)(v1160))->s1();
            }
        }
    }
    return (__int64)(v1039);
}
}   // namespace f4m_140ff3700

// @f4 0x140ff38f0
namespace f4m_140ff38f0 {
extern uint32_t DAT_145ad728c;
extern const char DAT_142d59440[];
extern uint32_t DAT_145ad7288;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff38f0()
{
    if ((DAT_145ad728c & 1) == 0) {
        DAT_145ad728c |= 1;
        DAT_145ad7288 = FUN_14108a550(DAT_142d59440);
    }
    return DAT_145ad7288;
}
}   // namespace f4m_140ff38f0
