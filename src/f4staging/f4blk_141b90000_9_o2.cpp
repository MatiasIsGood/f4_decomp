// src/f4staging/f4blk_141b90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <string.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <type_traits>
#include <new>

// @f4 0x141b99060
namespace f4m_141b99060 {
struct Visitor_141b99060 {
    virtual bool unk00();
    virtual bool unk08(void* arg);
};

struct Entry_141b99060 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148(Visitor_141b99060* visitor);
};

struct Table_141b99060 {
    uint8_t unk000[0x128];
    Entry_141b99060** entries;
    uint8_t unk130[0x2];
    uint16_t count;
};

void FUN_141b99060(Table_141b99060* table, Visitor_141b99060* visitor)
{
    if (!visitor->unk08(table))
        return;

    uint16_t count = table->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        Entry_141b99060* entry = table->entries[i];
        if (entry != 0)
            entry->unk148(visitor);
    }
}
}   // namespace f4m_141b99060

// @f4 0x141b990f0
namespace f4m_141b990f0 {
// One object searched by the fallback loop.  src: reasoned name
class Searchable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void* Find(void* arg);  // slot 0x170

    uint8_t m_pad08[0x168];
};

// The owner of the searchable array.  src: reasoned name
struct SearchOwner {
    uint8_t m_pad000[0x128];
    Searchable** m_pItems;  // +0x128
    uint8_t m_pad130[2];
    uint16_t m_uiCount;     // +0x132
};

// Tries the primary lookup path.  src: reasoned name
extern "C" void* FUN_141ba3da0(void* self, void* arg);

// Returns the first lookup hit, or NULL when nothing matches.
// src: reasoned name
void* FindFirst(SearchOwner* self, void* arg)
{
    void* found = FUN_141ba3da0(self, arg);
    if (found != NULL)
        return found;

    for (uint32_t i = 0; i < self->m_uiCount; ++i) {
        Searchable* item = self->m_pItems[i];
        if (item != NULL) {
            void* result = item->Find(arg);
            if (result != NULL)
                return result;
        }
    }

    return NULL;
}
}   // namespace f4m_141b990f0

// @f4 0x141b99170
namespace f4m_141b99170 {
struct Visitor_141b99170
{
    char pad00[0x10];
    uint8_t flags;                    // 0x10
};

struct ChildNode_141b99170
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void Accept(Visitor_141b99170* v);
    char pad08[0x38];
    ChildNode_141b99170* next;        // 0x40
};

struct Item_141b99170
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void Accept(Visitor_141b99170* v);
};

struct Node_141b99170
{
    char pad00[0x18];
    ChildNode_141b99170* children;    // 0x18
    char pad20[0x108];
    Item_141b99170** items;           // 0x128
    uint16_t itemCount;               // 0x130 (+0x132 in original layout)
};

struct Node2_141b99170
{
    char pad00[0x18];
    ChildNode_141b99170* children;    // 0x18
    char pad20[0x108];
    Item_141b99170** items;           // 0x128
    char pad130[2];
    uint16_t itemCount;               // 0x132
};

void FUN_141b99170(Node2_141b99170* self, Visitor_141b99170* visitor)
{
    if (visitor->flags & 1)
    {
        for (ChildNode_141b99170* child = self->children; child; child = child->next)
            child->Accept(visitor);
    }
    uint32_t count = self->itemCount;
    for (uint32_t i = 0; i < count; ++i)
    {
        Item_141b99170* item = self->items[i];
        if (item)
            item->Accept(visitor);
    }
}
}   // namespace f4m_141b99170

// @f4 0x141b99210
namespace f4m_141b99210 {
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    // Intervening virtual entries in the NiObject interface.
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(class NiCloningProcess&);
    virtual void LoadBinary(class NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual void UnknownVirtual110();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
};

class NiUpdateData
{
public:
    float fTime;
    class NiCamera* pCamera;
    unsigned int Flags;
};

class NiObjectNET;

class NiTimeController : public NiObject
{
public:
    virtual void Start(float);
    virtual void Stop();
    virtual void Update(NiUpdateData&);
    uint16_t m_usFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 m_pEntry[3]; }; // Rotation matrix rows.
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
    void SetCenterAndRadius(const NiPoint3& center, float radius) {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound*);
    bool HasRadius() const
    {
        unsigned int bits;
        memcpy(&bits, &m_fRadius, sizeof(bits));
        return bits != 0;
    }
};

template<class T, class Owner>
class NiTFlags
{
public:
    T m_uFlags;
    bool IsSet(unsigned int index) const { return ((m_uFlags >> index) & 1) != 0; }
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void SetAppCulled(bool);

    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T& operator[](unsigned int i) { return m_pBase[i]; }
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

class NiNode : public NiAVObject
{
public:
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

// src: PC_PDB_2019 0x141b99210
void NiNode::UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags)
{
    if (arData.Flags & 1)
    {
        for (NiTimeController* pkController = m_spControllers; pkController;
             pkController = pkController->m_spNext)
            pkController->Update(arData);
    }
    UpdateWorldData(&arData);
    if (m_uFlags.IsSet(0))
        uFlags |= 1;

    unsigned int uiCount = m_kChildren.m_usSize;
    unsigned int i = 0;
    NiAVObject* pkChild;
    if (!m_uFlags.IsSet(13))
    {
        m_kWorldBound.m_fRadius = 0.0f;
        for (; i < uiCount; ++i)
        {
            pkChild = m_kChildren[i];
            if (pkChild)
            {
                pkChild->UpdateDownwardPass(arData, uFlags);
                if (pkChild->m_kWorldBound.HasRadius())
                {
                    m_kWorldBound.SetCenterAndRadius(pkChild->m_kWorldBound.m_kCenter, pkChild->m_kWorldBound.m_fRadius);
                    ++i;
                    break;
                }
            }
        }
    }
    for (; i < uiCount; ++i)
    {
        pkChild = m_kChildren[i];
        if (pkChild)
        {
            pkChild->UpdateDownwardPass(arData, uFlags);
            if (!m_uFlags.IsSet(13) && pkChild->m_kWorldBound.HasRadius())
                m_kWorldBound.Merge(&pkChild->m_kWorldBound);
        }
    }
    if (!uiCount && !m_uFlags.IsSet(13))
        m_kWorldBound.m_kCenter = m_kWorld.m_Translate;
}
}   // namespace f4m_141b99210

// @f4 0x141b99400
namespace f4m_141b99400 {
// NiNode::UpdateSelectedDownwardPass  // src: PDB 1.10.155

struct NiUpdateData;
struct NiTimeController;
struct NiAVObject;

struct NiBound {
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

struct NiCamera;

struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

struct NiTimeController {
    virtual void unk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void unk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0A() = 0;
    virtual void unk0B() = 0;
    virtual void unk0C() = 0;
    virtual void unk0D() = 0;
    virtual void unk0E() = 0;
    virtual void unk0F() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void unk17() = 0;
    virtual void unk18() = 0;
    virtual void unk19() = 0;
    virtual void unk1A() = 0;
    virtual void unk1B() = 0;
    virtual void unk1C() = 0;
    virtual void unk1D() = 0;
    virtual void unk1E() = 0;
    virtual void unk1F() = 0;
    virtual void unk20() = 0;
    virtual void unk21() = 0;
    virtual void unk22() = 0;
    virtual void unk23() = 0;
    virtual void unk24() = 0;
    virtual void unk25() = 0;
    virtual void unk26() = 0;
    virtual void unk27() = 0;
    virtual void unk28() = 0;
    virtual void unk29() = 0;
    virtual void Update(NiUpdateData* arData) = 0;

    char pad_08[0x38];
    struct {
        NiTimeController* m_pObject;
    } m_spNext;
};

struct NiPointerAVObject {
    NiAVObject* m_pObject;
};

struct NiTObjectArrayAVObject {
    void* __vftable;
    NiPointerAVObject* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

struct NiAVObject {
    virtual void unk00() = 0;
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void unk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0A() = 0;
    virtual void unk0B() = 0;
    virtual void unk0C() = 0;
    virtual void unk0D() = 0;
    virtual void unk0E() = 0;
    virtual void unk0F() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void unk17() = 0;
    virtual void unk18() = 0;
    virtual void unk19() = 0;
    virtual void unk1A() = 0;
    virtual void unk1B() = 0;
    virtual void unk1C() = 0;
    virtual void unk1D() = 0;
    virtual void unk1E() = 0;
    virtual void unk1F() = 0;
    virtual void unk20() = 0;
    virtual void unk21() = 0;
    virtual void unk22() = 0;
    virtual void unk23() = 0;
    virtual void unk24() = 0;
    virtual void unk25() = 0;
    virtual void unk26() = 0;
    virtual void unk27() = 0;
    virtual void unk28() = 0;
    virtual void unk29() = 0;
    virtual void unk2A() = 0;
    virtual void unk2B() = 0;
    virtual void unk2C() = 0;
    virtual void unk2D() = 0;
    virtual void unk2E() = 0;
    virtual void unk2F() = 0;
    virtual void UpdateDownwardPass(NiUpdateData* arData, unsigned int uFlags) = 0;
    virtual void UpdateSelectedDownwardPass(NiUpdateData* arData, unsigned int uFlags) = 0;
    virtual void UpdateRigidDownwardPass(NiUpdateData* arData, unsigned int uFlags) = 0;
    virtual void UpdateWorldBound() = 0;
    virtual void UpdateWorldData(NiUpdateData* arData) = 0;

    char pad_08[0x10];
    struct {
        NiTimeController* m_pObject;
    } m_spControllers;
    char pad_20[0x90];
    NiBound m_kWorldBound;
    char pad_C0[0x48];
    struct {
        unsigned __int64 Flags;
    } m_uFlags;
};

struct NiNode : NiAVObject {
    char pad_110[0x10];
    NiTObjectArrayAVObject m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;

    void UpdateSelectedDownwardPass(NiUpdateData* arData, unsigned int uFlags);
};

void FUN_141bc67a0(NiBound* self, const NiBound* other);

void NiNode::UpdateSelectedDownwardPass(NiUpdateData* arData, unsigned int uFlags)
{
    char savedControllersFlag = (char)(arData->Flags & 1);
    if ((unsigned char)(m_uFlags.Flags >> 3) & 1)
        arData->Flags |= 1;
    else
        arData->Flags &= ~1;

    if ((arData->Flags & 1) != 0)
    {
        for (NiTimeController* controller = m_spControllers.m_pObject; controller != nullptr; controller = controller->m_spNext.m_pObject)
            controller->Update(arData);
    }

    if (savedControllersFlag != 0)
        arData->Flags |= 1;
    else
        arData->Flags &= ~1;

    bool updateTransforms = (arData->Flags & 2) == 0;
    if (updateTransforms && ((unsigned char)(m_uFlags.Flags >> 2) & 1))
        UpdateWorldData(arData);

    if ((unsigned char)m_uFlags.Flags & 1)
        uFlags |= 1;

    unsigned int numChildren = m_kChildren.m_usSize;
    unsigned int childIndex = 0;
    if (((unsigned char)(m_uFlags.Flags >> 13) & 1) == 0)
    {
        if (updateTransforms)
            m_kWorldBound.m_iRadiusAsInt = 0;
        for (; childIndex < numChildren; ++childIndex)
        {
            NiAVObject* child = m_kChildren.m_pBase[childIndex].m_pObject;
            if (child != nullptr)
            {
                unsigned __int64 childFlags = child->m_uFlags.Flags;
                if ((unsigned char)(childFlags >> 1) & 1)
                {
                    if ((unsigned char)(childFlags >> 4) & 1)
                        child->UpdateRigidDownwardPass(arData, uFlags);
                    else
                        child->UpdateSelectedDownwardPass(arData, uFlags);
                }
                if (child->m_kWorldBound.m_iRadiusAsInt != 0 && updateTransforms)
                {
                    float radius = child->m_kWorldBound.m_fRadius;
                    ++childIndex;
                    m_kWorldBound.m_kCenter.x = child->m_kWorldBound.m_kCenter.x;
                    m_kWorldBound.m_kCenter.y = child->m_kWorldBound.m_kCenter.y;
                    m_kWorldBound.m_kCenter.z = child->m_kWorldBound.m_kCenter.z;
                    m_kWorldBound.m_fRadius = radius;
                    break;
                }
            }
        }
    }

    for (; childIndex < numChildren; ++childIndex)
    {
        NiAVObject* child = m_kChildren.m_pBase[childIndex].m_pObject;
        if (child != nullptr)
        {
            unsigned __int64 childFlags = child->m_uFlags.Flags;
            if ((unsigned char)(childFlags >> 1) & 1)
            {
                if ((unsigned char)(childFlags >> 4) & 1)
                    child->UpdateRigidDownwardPass(arData, uFlags);
                else
                    child->UpdateSelectedDownwardPass(arData, uFlags);
            }
            if (((unsigned char)(m_uFlags.Flags >> 13) & 1) == 0 && child->m_kWorldBound.m_iRadiusAsInt != 0)
                FUN_141bc67a0(&m_kWorldBound, &child->m_kWorldBound);
        }
    }
}
}   // namespace f4m_141b99400

// @f4 0x141b99660
namespace f4m_141b99660 {
struct Vtbl_141b99660 {
    uint8_t unk00[0x198];
    void (*func198)(void* self, void* arg);
};

struct Obj_141b99660 {
    Vtbl_141b99660* vtable;
    uint8_t unk08[0x20];
    void* field28;
};

struct Vtbl2_141b99660 {
    uint8_t unk00[0x210];
    void (*func210)(void* self, void* arg);
};

extern "C" void FUN_141b99660(Obj_141b99660* self, void* arg)
{
    Vtbl_141b99660* vt = self->vtable;
    void* field28 = self->field28;
    vt->func198(self, arg);
    if (field28 != nullptr) {
        Vtbl2_141b99660* vt2 = *reinterpret_cast<Vtbl2_141b99660**>(field28);
        vt2->func210(field28, arg);
    }
}
}   // namespace f4m_141b99660

// @f4 0x141b996a0
namespace f4m_141b996a0 {
struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;

    NiBound& operator=(const NiBound& arOther)
    {
        float fR = arOther.m_fRadius;
        m_kCenter = arOther.m_kCenter;
        m_fRadius = fR;
        return *this;
    }

    int32_t GetRadiusAsInt() const { return *reinterpret_cast<const int32_t*>(&m_fRadius); }
    void SetRadiusAsInt(int32_t aiRadius) { *reinterpret_cast<int32_t*>(&m_fRadius) = aiRadius; }
    void Merge(const NiBound* apkBound);
};

extern "C" void FUN_141bc67a0(NiBound* apThis, const NiBound* apkBound);

inline void NiBound::Merge(const NiBound* apkBound)
{
    FUN_141bc67a0(this, apkBound);
}

class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t pad08[0xA8];
    NiBound m_kWorldBound;
    uint8_t padC0[0x48];
    uint64_t m_uiFlags;

    bool GetFixedBound() const
    {
        return ((m_uiFlags >> 13) & 1) != 0;
    }
};

template <typename T>
class NiTArray
{
public:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;

    uint32_t GetSize() const { return m_usSize; }
    T GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    virtual void UpdateWorldBound();

    uint8_t pad110[0x18];
    NiTArray<NiAVObject*> m_kChildren;
};

// src: PC_PDB_2019 0x141b996a0
void NiNode::UpdateWorldBound()
{
    if (GetFixedBound())
    {
        return;
    }

    uint32_t uiCount = m_kChildren.GetSize();
    uint32_t uiIndex = 0;
    m_kWorldBound.m_fRadius = 0.0f;

    for (; uiIndex < uiCount; ++uiIndex)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(uiIndex);
        if (pkChild && pkChild->m_kWorldBound.GetRadiusAsInt() != 0)
        {
            m_kWorldBound = pkChild->m_kWorldBound;
            ++uiIndex;
            break;
        }
    }

    for (; uiIndex < uiCount; ++uiIndex)
    {
        NiAVObject* pkChild = m_kChildren.GetAt(uiIndex);
        if (pkChild && pkChild->m_kWorldBound.GetRadiusAsInt() != 0)
        {
            m_kWorldBound.Merge(&pkChild->m_kWorldBound);
        }
    }
}
}   // namespace f4m_141b996a0

// @f4 0x141b997a0
namespace f4m_141b997a0 {
class NiNode;
class NiAVObject;
class NiTimeController;
class NiObjectNET;
class NiStream;
class NiCloningProcess;
class BSFixedString;
struct NiRTTI;

class NiUpdateData
{
public:
    bool GetUpdateControllers() const { return m_flags & UPDATE_CONTROLLERS; }
    void SetUpdateControllers(bool update)
    {
        if (update)
            m_flags |= UPDATE_CONTROLLERS;
        else
            m_flags &= ~UPDATE_CONTROLLERS;
    }

private:
    enum { UPDATE_CONTROLLERS = 1 };
    unsigned char m_updateContext[0x10];
    unsigned int m_flags;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiObject* AsSwitchNode();
    virtual NiObject* AsFadeNode();
    virtual NiObject* AsMultiBoundNode();
    virtual NiObject* AsGeometry();
    virtual NiObject* AsTriStrips();
    virtual NiObject* AsTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

class NiTimeController : public NiObject
{
public:
    virtual void Start(float time);
    virtual void Stop();
    virtual void Update(NiUpdateData& data);

    NiTimeController* GetNext() const { return m_next; }

private:
    unsigned char m_timingState[0x30];
    NiTimeController* m_next;
};

class NiObjectNET : public NiObject
{
protected:
    const char* m_name;
    NiTimeController* m_controllers;
    void* m_extraData;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool transform, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);

    bool GetSelectiveUpdate() const { return m_selectiveUpdate; }
    bool GetSelectiveUpdateTransforms() const { return m_selectiveUpdateTransforms; }

protected:
    unsigned char m_transformState[0xe0];
    uint64_t m_applicationCulled : 1;
    uint64_t m_selectiveUpdate : 1;
    uint64_t m_selectiveUpdateTransforms : 1;
    uint64_t m_selectiveUpdateControllers : 1;
    uint64_t m_otherFlags : 60;
    unsigned char m_visibilityState[0x10];
};

template <class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    unsigned short GetSize() const { return m_size; }
    T GetAt(unsigned int index) const { return m_data[index]; }

private:
    T* m_data;
    unsigned short m_capacity;
    unsigned short m_size;
    unsigned short m_nonEmptyCount;
    unsigned short m_growth;
};

class NiNode : public NiAVObject
{
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);

private:
    NiTObjectArray<NiAVObject*> m_children;
};

// src: PC_PDB_2019 0x141b997a0
void NiNode::UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags)
{
    const bool updateControllers = data.GetUpdateControllers();
    data.SetUpdateControllers(m_selectiveUpdateControllers);
    if (data.GetUpdateControllers()) {
        for (NiTimeController* controller = m_controllers; controller; controller = controller->GetNext())
            controller->Update(data);
    }
    data.SetUpdateControllers(updateControllers);

    if (GetSelectiveUpdateTransforms())
        UpdateWorldData(&data);
    if (m_applicationCulled)
        flags |= 1;

    const unsigned int childCount = m_children.GetSize();
    for (unsigned int index = 0; index < childCount; ++index) {
        NiAVObject* child = m_children.GetAt(index);
        if (child && child->GetSelectiveUpdate())
            child->UpdateRigidDownwardPass(data, flags);
    }
}
}   // namespace f4m_141b997a0

// @f4 0x141b998d0
namespace f4m_141b998d0 {
class NiUpdateData;
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  void FUN_141bc67a0(const NiBound *pBound);
};
class NiAVObject {
public:
  virtual void SceneMethod0();
  virtual void SceneMethod1();
  virtual void SceneMethod2();
  virtual void SceneMethod3();
  virtual void SceneMethod4();
  virtual void SceneMethod5();
  virtual void SceneMethod6();
  virtual void SceneMethod7();
  virtual void SceneMethod8();
  virtual void SceneMethod9();
  virtual void SceneMethod10();
  virtual void SceneMethod11();
  virtual void SceneMethod12();
  virtual void SceneMethod13();
  virtual void SceneMethod14();
  virtual void SceneMethod15();
  virtual void SceneMethod16();
  virtual void SceneMethod17();
  virtual void SceneMethod18();
  virtual void SceneMethod19();
  virtual void SceneMethod20();
  virtual void SceneMethod21();
  virtual void SceneMethod22();
  virtual void SceneMethod23();
  virtual void SceneMethod24();
  virtual void SceneMethod25();
  virtual void SceneMethod26();
  virtual void SceneMethod27();
  virtual void SceneMethod28();
  virtual void SceneMethod29();
  virtual void SceneMethod30();
  virtual void SceneMethod31();
  virtual void SceneMethod32();
  virtual void SceneMethod33();
  virtual void SceneMethod34();
  virtual void SceneMethod35();
  virtual void SceneMethod36();
  virtual void SceneMethod37();
  virtual void SceneMethod38();
  virtual void SceneMethod39();
  virtual void SceneMethod40();
  virtual void SceneMethod41();
  virtual void SceneMethod42();
  virtual void SceneMethod43();
  virtual void SceneMethod44();
  virtual void SceneMethod45();
  virtual void SceneMethod46();
  virtual void SceneMethod47();
  virtual void SceneMethod48();
  virtual void SceneMethod49();
  virtual void SceneMethod50();
  virtual void SceneMethod51();
  virtual void UpdateWorldData(NiUpdateData &);
  virtual void UpdateTransformAndBounds(NiUpdateData &);
  char transformState[0xa8];
  NiBound m_kWorldBound;
  char previousState[0x48];
  unsigned __int64 m_uFlags;
  char otherState[0x10];
  bool TransformFlag() const { return ((m_uFlags >> 2) & 1) != 0; }
  bool BoundFlag13() const { return ((m_uFlags >> 13) & 1) != 0; }
};
class NiNode : public NiAVObject {
  struct Children {
    void *methods;
    NiAVObject **m_pBase;
    unsigned short capacity, m_usSize;
    unsigned short effectiveSize, growBy;
  } m_kChildren;

public:
  void UpdateTransformAndBounds(NiUpdateData &arData);
};

// src: PC_PDB_2019 0x141b998d0
void NiNode::UpdateTransformAndBounds(NiUpdateData &arData) {
  if (TransformFlag())
    UpdateWorldData(arData);
  unsigned count = m_kChildren.m_usSize;
  unsigned i = 0;
  if (!BoundFlag13()) {
    m_kWorldBound.m_iRadiusAsInt = 0;
    for (; i < count; ++i) {
      NiAVObject *child = m_kChildren.m_pBase[i];
      if (child) {
        child->UpdateTransformAndBounds(arData);
        if (child->m_kWorldBound.m_iRadiusAsInt) {
          const NiBound &bound = child->m_kWorldBound;
          float radius = bound.m_fRadius;
          m_kWorldBound.m_kCenter.x = bound.m_kCenter.x;
          m_kWorldBound.m_kCenter.y = bound.m_kCenter.y;
          m_kWorldBound.m_kCenter.z = bound.m_kCenter.z;
          m_kWorldBound.m_fRadius = radius;
          ++i;
          break;
        }
      }
    }
  }
  for (; i < count; ++i) {
    NiAVObject *child = m_kChildren.m_pBase[i];
    if (child) {
      child->UpdateTransformAndBounds(arData);
      if (!BoundFlag13() && child->m_kWorldBound.m_iRadiusAsInt)
        m_kWorldBound.FUN_141bc67a0(&child->m_kWorldBound);
    }
  }
}
}   // namespace f4m_141b998d0

// @f4 0x141b99a20
namespace f4m_141b99a20 {
void FUN_141ba4630(void* self);

struct Item_141b99a20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0(void* arg);
};

struct Table_141b99a20 {
    uint8_t unk00[0x128];
    Item_141b99a20** items;
    uint8_t unk130[0x2];
    uint16_t count;
};

void FUN_141b99a20(Table_141b99a20* table, void* arg)
{
    FUN_141ba4630(table);

    uint32_t i = 0;
    while (i < table->count) {
        Item_141b99a20* item = table->items[i];
        if (item != 0)
            item->unk1b0(arg);
        i++;
    }
}
}   // namespace f4m_141b99a20

// @f4 0x141b99a90
namespace f4m_141b99a90 {
// Culls a node's children when it becomes visible: when its world bound has a radius or flag bit 11 is set, each
// child present is culled with the same process.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiCullingProcess;

// Layout after CommonLibF4 NiBound.h.
class NiBound
{
public:
    float center[3];
    union
    {
        float fRadius;
        int32_t iRadius;
    };
};

class NiAVObject
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    void FUN_141ba4740(NiCullingProcess& process);

    unsigned char unknown000[0xB0];
    NiBound worldBound;                  // src: CommonLibF4 NiAVObject.h
    unsigned char unknown0C0[0x48];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

// Gamebryo's sparse array (layout after F4SE NiTypes.h).
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_data;
    uint16_t m_arrayBufLen;
    uint16_t m_emptyRunStart;
    uint16_t m_size;
    uint16_t m_growSize;
};

// src: RTTI (NiNode); m_children after F4SE NiNodes.h.
class NiNode : public NiAVObject
{
public:
    void FUN_141b99a90(NiCullingProcess& process);

    unsigned char unknown110[0x10];
    NiTArray<NiAVObject*> m_children;
};

void NiNode::FUN_141b99a90(NiCullingProcess& process)
{
    if (worldBound.iRadius != 0 || TestFlag(11))
    {
        uint32_t count = m_children.m_emptyRunStart;
        for (uint32_t i = 0; i < count; ++i)
        {
            NiAVObject* child = m_children.m_data[i];
            if (child)
                child->FUN_141ba4740(process);
        }
    }
}
}   // namespace f4m_141b99a90

// @f4 0x141b99b10
namespace f4m_141b99b10 {
struct SceneNode;
struct SceneType;

struct SceneDispatch
{
    void* destroy;
    void* release;
    const SceneType* (*getType)(const SceneNode*);
    void* castToObject;
    const SceneNode* (*asNode)(const SceneNode*);
};

struct SceneNode
{
    const SceneDispatch* dispatch;
    unsigned char objectState[0x120];
    SceneNode** children;
    uint16_t childCapacity;
    uint16_t childCount;

    bool FUN_141b99b10(const SceneNode* other) const;
};

bool SceneNode::FUN_141b99b10(const SceneNode* other) const
{
    if (this == other)
        return true;

    const SceneType* otherType = other->dispatch->getType(other);
    if (dispatch->getType(this) != otherType)
        return false;

    const SceneNode* node = dispatch->asNode(this);
    if (node)
    {
        const uint32_t count = node->childCount;
        if (count != other->childCount)
            return false;

        for (uint32_t index = 0; index < count; ++index)
        {
            const SceneNode* child = node->children[index];
            const SceneNode* otherChild = other->children[index];
            if (child)
            {
                if (!otherChild || !child->FUN_141b99b10(otherChild))
                    return false;
            }
            else if (otherChild)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_141b99b10

// @f4 0x141b99c00
namespace f4m_141b99c00 {
class NiTimeController;

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
template <class T, class OWNER>
class NiTFlags {
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal) {
            m_uFlags |= uMask;
        } else {
            m_uFlags &= ~uMask;
        }
    }

    T m_uFlags;
};

// src: PC_PDB_2019 (class name).  Reasoned: SetSelectiveUpdateFlags is virtual slot 47.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    enum {
        SELECTIVE_UPDATE_MASK = 0x02,
        SELECTIVE_XFORMS_MASK = 0x04,
        SELECTIVE_RIGID_MASK = 0x10,
        SELECTIVE_PROP_CONTROLLER_MASK = 0x80
    };

    bool GetSelectivePropertyController() const { return (m_uFlags.m_uFlags >> 7) & 1; }
    void SetSelectiveUpdate(bool bUpdate) { m_uFlags.SetBit(bUpdate, SELECTIVE_UPDATE_MASK); }
    void SetSelectiveUpdateTransforms(bool bUpdate) { m_uFlags.SetBit(bUpdate, SELECTIVE_XFORMS_MASK); }
    void SetSelectiveUpdateRigid(bool bRigid) { m_uFlags.SetBit(bRigid, SELECTIVE_RIGID_MASK); }

    uint8_t unk08[0x18 - 0x08];
    NiPointer<NiTimeController> m_spControllers;
    uint8_t unk20[0x108 - 0x20];
    NiTFlags<uint64_t, NiAVObject> m_uFlags;

protected:
    bool HasTransformController() const;
};

template <class T>
class NiTNewInterface;

// src: PC_PDB_2019 (class and member names)
template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class and member names)
class NiNode : public NiAVObject {
public:
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    uint8_t unk110[0x120 - 0x110];
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > m_kChildren;
};

// src: PC_PDB_2019 0x141b99c00
void NiNode::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    const bool bTransformController = HasTransformController();
    if (!bSelectiveUpdateTransforms && (bTransformController || GetSelectivePropertyController())) {
        bSelectiveUpdateTransforms = true;
    }
    bSelectiveUpdate = bSelectiveUpdateTransforms;

    bool bSelUpdate = bSelectiveUpdateTransforms;
    bool bRigidChildren = false;
    for (unsigned int i = 0; i < m_kChildren.GetSize(); i++) {
        NiAVObject* pkChild = m_kChildren.GetAt(i);
        if (pkChild) {
            bool bChildSelUpdate = false;
            bool bChildRigid = true;
            pkChild->SetSelectiveUpdateFlags(bChildSelUpdate, bSelectiveUpdateTransforms, bChildRigid);
            bSelUpdate |= bChildSelUpdate;
            bRigidChildren &= bChildRigid;
        }
    }

    const bool bUpdate = bSelUpdate || m_spControllers;
    SetSelectiveUpdate(bUpdate);
    SetSelectiveUpdateTransforms(bSelectiveUpdateTransforms);
    SetSelectiveUpdateRigid(bRigidChildren);
    if (bTransformController) {
        bRigidChildren = false;
    }
    bSelectiveUpdate = bUpdate;
    bRigid = bRigidChildren;
}
}   // namespace f4m_141b99c00

// @f4 0x141b99d30
namespace f4m_141b99d30 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket_141b99d30
{
    uint64_t key;       // 0x00
    uint64_t value;     // 0x08
    TableBucket_141b99d30* next;  // 0x10
};

struct HashTable_141b99d30
{
    uint8_t unk00[0xc];
    uint32_t mask;         // 0x0c
    uint8_t unk10[0x8];
    TableBucket_141b99d30* end;      // 0x18
    uint8_t unk20[0x8];
    TableBucket_141b99d30* buckets;  // 0x28
};

class Child_141b99d30
{
public:
    virtual void unk00();
};

// A node that visits its children after a table lookup.
struct Parent_141b99d30
{
    uint8_t unk00[0x128];
    Child_141b99d30** children;   // 0x128
    uint8_t unk130[2];
    uint16_t childCount;          // 0x132
};

void FUN_141ba4780(Parent_141b99d30* parent, HashTable_141b99d30* table);
void FUN_141b10830(uint32_t*,const void*,uint32_t);

void FUN_141b99d30(Parent_141b99d30* parent, HashTable_141b99d30* table)
{
    FUN_141ba4780(parent, table);

    uint32_t hash;
    FUN_141b10830(&hash, (const void*)((uint64_t)parent), 0);

    TableBucket_141b99d30* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket_141b99d30* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == (uint64_t)parent)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    for (uint32_t i = 0; i < parent->childCount; i++)
    {
        Child_141b99d30* child = parent->children[i];
        if (child)
            ((void (*)(Child_141b99d30*, HashTable_141b99d30*))(*(void***)child)[0x100 / 8])(child, table);
    }
}
}   // namespace f4m_141b99d30

// @f4 0x141b99df0
namespace f4m_141b99df0 {
struct SceneObject;
struct SceneVisitContext;

struct SceneDispatch
{
    void (*otherOperations[42])();
    void (*visit)(SceneObject* object, SceneVisitContext* context);
};

struct SceneObject
{
    const SceneDispatch* dispatch;
};

struct BGSDecalNode
{
    std::aligned_storage<0x128, 8>::type nodeState;
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childSlots;
};

void FUN_141b99df0(BGSDecalNode* node, SceneVisitContext* context)
{
    const uint32_t childSlots = node->childSlots;
    if (childSlots)
    {
        size_t remaining = childSlots;
        size_t index = 0;
        do
        {
            SceneObject* child = node->children[index];
            if (child)
            {
                child->dispatch->visit(child, context);
            }
            ++index;
        } while (--remaining);
    }
}
}   // namespace f4m_141b99df0

// @f4 0x141b99e70
namespace f4m_141b99e70 {
class NiAVObject;
template <class T> class NiPointer;
template <class T> class NiTNewInterface;

NiPointer<NiAVObject>* FUN_1401c8490(unsigned int count);

template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned int capacity, unsigned int growth);
    virtual ~NiTArray();

private:
    T* data;
    unsigned short capacity;
    unsigned short size;
    unsigned short occupied;
    unsigned short growth;
};

// src: RTTI vtable and New Vegas array constructor.
template <class T, class Allocator>
NiTArray<T, Allocator>::NiTArray(unsigned int initialCapacity, unsigned int growBy)
{
    capacity = static_cast<unsigned short>(initialCapacity);
    growth = static_cast<unsigned short>(growBy);
    size = 0;
    occupied = 0;
    if (capacity)
        data = FUN_1401c8490(capacity);
    else
        data = 0;
}

template NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::NiTArray(unsigned int, unsigned int);
}   // namespace f4m_141b99e70

// @f4 0x141b99ec0
namespace f4m_141b99ec0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
extern void* DAT_142e147f0[];
extern void* DAT_142e14800[];
extern void** FUN_1401c8490(unsigned int);
struct ObjectArray {
 void* vtable; void** data; unsigned short capacity, size, count, growth;
 ObjectArray* FUN_141b99ec0(unsigned int maxSize, unsigned int growBy);
};
ObjectArray* ObjectArray::FUN_141b99ec0(unsigned int maxSize, unsigned int growBy) {
 vtable=DAT_142e147f0;
 capacity=(unsigned short)maxSize; growth=(unsigned short)growBy; size=0; count=0;
 if(capacity>0) data=FUN_1401c8490(capacity); else data=0;
 vtable=DAT_142e14800;
 return this;
}
}   // namespace f4m_141b99ec0

// @f4 0x141b99f60
namespace f4m_141b99f60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e147f0[];
void FUN_1401c8800(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b99f60(void** self, uint32_t flags) {
    self[0] = DAT_142e147f0;
    FUN_1401c8800(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b99f60

// @f4 0x141b99fd0
namespace f4m_141b99fd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e147f0[];
void FUN_1401c8800(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b99fd0(void** self, uint32_t flags) {
    self[0] = DAT_142e147f0;
    FUN_1401c8800(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b99fd0
