// src/f4staging/f4blk_140d50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140d56080
namespace f4m_140d56080 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d56080 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d56080 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d56080* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140d56080* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d56080(void* context, Entry140d56080** item)
{
    EntryManager140d56080* manager = DAT_1438ccfd0;
    Entry140d56080* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d56080

// @f4 0x140d560d0
namespace f4m_140d560d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d560d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d560d0

// @f4 0x140d56150
namespace f4m_140d56150 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d56150(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d56150

// @f4 0x140d56170
namespace f4m_140d56170 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d56170(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d56170

// @f4 0x140d561e0
namespace f4m_140d561e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3db88[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141cde650(Object*, int);

void* FUN_140d561e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3db88;
    FUN_141cde650(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140d561e0

// @f4 0x140d56240
namespace f4m_140d56240 {
struct NiRTTI;
extern const NiRTTI DAT_145ac6478;

class SceneGraph {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* SceneGraph::GetRTTI() const
{
    return &DAT_145ac6478;
}
}   // namespace f4m_140d56240

// @f4 0x140d56250
namespace f4m_140d56250 {
class NiAVObject;
class NiObjectNET;
class hknpBody { public: char unk00[0x40]; unsigned int uiFlags; };
struct hknpBodyId { unsigned int value; };
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
};
class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    char unk00[0x18];
    unsigned int uiFlags;
};
class NiNode
{
public:
    char unk00[0x128];
    NiAVObject** ppChildren;
    unsigned short usCapacity;
    unsigned short usChildCount;
};
class BSFadeNode : public NiNode
{
public:
    enum AppFrustrumResult { kNotActive = 0, kActive = 1 };
};
bhkNPCollisionObject* FUN_140d56460(NiAVObject* apObject);
namespace ScenegraphUtils {
// src: PC_PDB_2019 0x140d56250
BSFadeNode::AppFrustrumResult IsRigidBodyActive(BSFadeNode* apScene)
{
    BSFadeNode::AppFrustrumResult eResult = BSFadeNode::kNotActive;
    bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject((NiAVObject*)apScene);
    if (!pCollision)
    {
        BSXFlags* pFlags = BSXFlags::Find((NiObjectNET*)apScene);
        if (pFlags && (pFlags->uiFlags & 2))
        {
            NiAVObject* pChild;
            if (apScene->usChildCount <= 0)
                pChild = 0;
            else
                pChild = apScene->ppChildren[0];
            pCollision = FUN_140d56460(pChild);
        }
    }
    if (pCollision && pCollision->GetBodyId().value != 0x7fffffff)
    {
        const hknpBody* pBody = pCollision->GetBody();
        if (pBody && (pBody->uiFlags & 8))
            eResult = BSFadeNode::kActive;
    }
    return eResult;
}
}
}   // namespace f4m_140d56250

// @f4 0x140d562f0
namespace f4m_140d562f0 {
class BSFixedString;
class NiNode;

// src: reasoned
class NiAVObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* AsNode();
};

// src: reasoned
class NiNode : public NiAVObject {
public:
    virtual void x5();
    virtual void x6();
    virtual void x7();
    virtual void x8();
    virtual void x9();
    virtual void x10();
    virtual void x11();
    virtual void x12();
    virtual void x13();
    virtual void x14();
    virtual void x15();
    virtual void x16();
    virtual void x17();
    virtual void x18();
    virtual void x19();
    virtual void x20();
    virtual void x21();
    virtual void x22();
    virtual void x23();
    virtual void x24();
    virtual void x25();
    virtual void x26();
    virtual void x27();
    virtual void x28();
    virtual void x29();
    virtual void x30();
    virtual void x31();
    virtual void x32();
    virtual void x33();
    virtual void x34();
    virtual void x35();
    virtual void x36();
    virtual void x37();
    virtual void x38();
    virtual void x39();
    virtual void x40();
    virtual void x41();
    virtual void x42();
    virtual void x43();
    virtual void x44();
    virtual void x45();
    virtual void x46();
    virtual void x47();
    virtual void x48();
    virtual void x49();
    virtual void x50();
    virtual void x51();
    virtual void x52();
    virtual void x53();
    virtual void x54();
    virtual void x55();
    virtual void x56();
    virtual void x57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    unsigned char pad[0x128 - 8];
    NiAVObject** m_data;
    unsigned short m_usMax;
    unsigned short m_usSize;
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abStoreInCache, bool abCheckExact);
};

namespace ScenegraphUtils {
// src: PC_PDB_2019 0x140d562f0
bool ReparentChildrenByName(NiAVObject* apSceneRoot, const BSFixedString& arFrom, const BSFixedString& arTo, unsigned int auiChildIndex) {
    NiAVObject* pFromObj = BSUtilities::GetObjectByName(apSceneRoot, arFrom, true, true);
    NiAVObject* pToObj = BSUtilities::GetObjectByName(apSceneRoot, arTo, true, true);
    NiNode* pFrom = pFromObj ? pFromObj->AsNode() : 0;
    NiNode* pTo = pToObj ? pToObj->AsNode() : 0;
    bool bResult = false;
    if (pFrom && pTo) {
        if (auiChildIndex == (unsigned int)-1) {
            for (unsigned int i = 0; i < pFrom->m_usSize; ++i) {
                NiAVObject* pChild = pFrom->m_data[i];
                if (pChild) {
                    pTo->AttachChild(pChild, true);
                    bResult = true;
                }
            }
        } else if (auiChildIndex < pFrom->m_usSize) {
            NiAVObject* pChild = pFrom->m_data[auiChildIndex];
            if (pChild) {
                pTo->AttachChild(pChild, true);
                bResult = true;
            }
        }
    }
    return bResult;
}
}
}   // namespace f4m_140d562f0

// @f4 0x140d56410
namespace f4m_140d56410 {
void FUN_141b8fdd0(char*);
void FUN_140d56530(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d56410(char* arg0, char* arg1, char* arg2)
{
    FUN_141b8fdd0(arg2);
    if (arg0 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x6C));
        *reinterpret_cast<uint32_t*>((arg2 + 0x3C)) = value2;
    }
    FUN_140d56530(arg0, arg1, arg2);
}
}   // namespace f4m_140d56410

// @f4 0x140d56460
namespace f4m_140d56460 {
// src: PC_PDB_2019 0x140d56460

class NiNode_140d56460;
class NiAVObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_140d56460* IsNode();
};
class NiNode_140d56460 : public NiAVObject {
public:
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* obj);
};
extern "C" uint32_t __fastcall FUN_140d56620(NiAVObject* obj, bhkNPCollisionObject*& out);

bhkNPCollisionObject* FUN_140d56460(NiAVObject* obj) {
    bhkNPCollisionObject* out = 0;
    if (obj) {
        bhkNPCollisionObject* col = bhkNPCollisionObject::GetbhkNPCollisionObject(obj);
        out = col;
        uint32_t res = (col != 0);
        if (res != 2) {
            NiNode_140d56460* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = FUN_140d56620(child, out);
                }
            }
        }
    }
    return out;
}
}   // namespace f4m_140d56460

// @f4 0x140d56530
namespace f4m_140d56530 {
struct Row_140d56530 {
    float v[4];
    void Set(float x, float y, float z, float w) {
        v[0] = x;
        v[1] = y;
        v[2] = z;
        v[3] = w;
    }
    Row_140d56530& operator=(const Row_140d56530& o) {
        Set(o.v[0], o.v[1], o.v[2], o.v[3]);
        return *this;
    }
};

struct RowB_140d56530 {
    float v[4];
    RowB_140d56530& operator=(const RowB_140d56530& o) {
        float a = o.v[0];
        float b = o.v[1];
        float c = o.v[2];
        float d = o.v[3];
        v[0] = a;
        v[1] = b;
        v[2] = c;
        v[3] = d;
        return *this;
    }
};

struct RowC_140d56530 {
    float v[4];
    RowC_140d56530& operator=(const RowC_140d56530& o) {
        v[0] = o.v[0];
        v[1] = o.v[1];
        v[2] = o.v[2];
        v[3] = o.v[3];
        return *this;
    }
};

struct Matrix_140d56530 {
    Row_140d56530 row0;
    RowB_140d56530 row1;
    Row_140d56530 row2;
    RowC_140d56530 row3;
    Matrix_140d56530& operator=(const Matrix_140d56530& o) {
        row0 = o.row0;
        row1 = o.row1;
        row2 = o.row2;
        row3 = o.row3;
        return *this;
    }
};

struct Node_140d56530 {
    char pad[0x28];
    Node_140d56530* parent;   // 0x28
    Matrix_140d56530 local;   // 0x30
};

Matrix_140d56530* FUN_1401a0d00(Matrix_140d56530* self, Matrix_140d56530* result, const Matrix_140d56530* other);

bool FUN_140d56530(Node_140d56530* end, Node_140d56530* node, Matrix_140d56530* out)
{
    while (node != end) {
        if (!node)
            break;
        Matrix_140d56530 temp;
        *out = *FUN_1401a0d00(out, &temp, &node->local);
        node = node->parent;
    }
    return node != 0;
}
}   // namespace f4m_140d56530

// @f4 0x140d56620
namespace f4m_140d56620 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual NiNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool Get(unsigned int bit) const { return static_cast<bool>((flags >> bit) & 1); }
    void Set(T mask) { flags |= mask; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i].m_pObject; }
    unsigned int GetArrayCount() const { return m_kChildren.m_usSize; }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1,
        kSkipChildren = 2
    };
}

namespace
{
    struct FindCollisionObjectFunctor
    {
        bhkNPCollisionObject* pCollisionObject;

        BSVisit::BSVisitControl operator()(NiAVObject* apObject)
        {
            pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
            return pCollisionObject ? BSVisit::kStop : BSVisit::kContinue;
        }
    };
}

namespace BSVisit
{
    // src: PC_PDB_2019 0x140d56620
    template <class T>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, T& visitor)
    {
        BSVisitControl eControl = kContinue;
        if (apAVObject)
        {
            eControl = visitor(apAVObject);
            if (eControl == kSkipChildren)
                eControl = kContinue;
            else
            {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode)
                {
                    const unsigned int uiCount = pNode->GetArrayCount();
                    for (unsigned int i = 0; i < uiCount && eControl != kStop; ++i)
                        eControl = TraverseScenegraphAVObjects(pNode->GetAt(i), visitor);
                }
            }
        }
        return eControl;
    }

    template BSVisitControl TraverseScenegraphAVObjects<FindCollisionObjectFunctor>(NiAVObject* apAVObject, FindCollisionObjectFunctor& visitor);
}
}   // namespace f4m_140d56620

// @f4 0x140d566e0
namespace f4m_140d566e0 {
char* FUN_141d7f370(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d566e0(char* arg0, char* arg1)
{
    char* result1 = FUN_141d7f370(arg1);
    *reinterpret_cast<char**>(arg0) = result1;
    bool value2 = result1 != 0;
    return value2;
}
}   // namespace f4m_140d566e0

// @f4 0x140d56710
namespace f4m_140d56710 {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace BSGraphics {
enum TextureFileFormat : int;
class RenderTargetManager {
public:
    void SaveRenderTargetToFile(int aiTarget, const char* apFilename, TextureFileFormat aeFormat, bool abMips);
};
}
void FUN_141d32990(BSGraphics::RenderTargetManager* apManager, unsigned int auiTarget);   // GenerateMipsForRenderTarget

extern BSGraphics::RenderTargetManager DAT_14384fd30;   // BSGraphics::RenderTargetManager singleton

extern bool DAT_143790530;          // INI: screenshots enabled
extern const char* DAT_143790500;   // INI: screenshot base name
extern int DAT_143790518;           // INI: screenshot index
extern bool DAT_143790548;          // INI: copy screenshot to clipboard

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

// SettingCollection::WriteSettingsToFile() (0x140d56b20), inlined here.
struct INIPrefWriter : INIPrefSettingCollection
{
    bool WriteToFile()
    {
        bool bResult = false;
        if (pSettingFile && Open(true)) {
            bResult = WriteSettings();
            Close();
        }
        return bResult;
    }
};

namespace ScreenShot {

// src: PC_PDB_2019 0x140d56710
void TakeScreenShot(const char* apFilename, unsigned int aeFormat, unsigned int auiRenderTarget)
{
    if (DAT_143790530 || apFilename) {
        char filename[260];
        if (apFilename)
            strcpy_s(filename, 260, apFilename);
        else if (aeFormat == 2)
            BSsprintf(filename, 260, "%s%d.tga", DAT_143790500, DAT_143790518);
        else
            BSsprintf(filename, 260, "%s%d.png", DAT_143790500, DAT_143790518);
        DAT_14384fd30.SaveRenderTargetToFile(auiRenderTarget, filename, (BSGraphics::TextureFileFormat)aeFormat, false);
        if (!apFilename) {
            char message2[260];
            BSsprintf(message2, 260, "ScreenShot: File '%s' created.", filename);
            SendHUDMessage::ShowHUDMessage(message2, 0, true, true);
            ++DAT_143790518;
            static_cast<INIPrefWriter*>(INIPrefAccess::Get())->WriteToFile();
        }
    }
    if (DAT_143790548 && !apFilename) {
        FUN_141d32990(&DAT_14384fd30, auiRenderTarget);
        SendHUDMessage::ShowHUDMessage("Screenshot copied to clipboard.", 0, true, true);
    }
}

}
}   // namespace f4m_140d56710

// @f4 0x140d56870
namespace f4m_140d56870 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0x2c];
    void* m38; // +0x38
};


extern unsigned char DAT_14384fd30[];
extern unsigned char DAT_1461e0900[];
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41e60(void*);
Object2* FUN_141ba5220(void*, int, int);
void* FUN_141d0b390(void*);
void* FUN_141d0b3b0(void*);
void* FUN_141d32910(void*, int, int, int, int);
void* FUN_141d329d0(void*, int, int, int);
void FUN_141d32a40(void*, int);
void* FUN_1427da930(int, int, unsigned char);

void FUN_140d56870(Object* apArg1, int apArg2, int apArg3, int apArg4)
{
    FUN_141d329d0(DAT_14384fd30, apArg3, apArg3, apArg4);
    FUN_141d0b390(DAT_1461e0900);
    FUN_1427da930(apArg2, apArg3, 1);
    {
        unsigned char tmp[16];
        void* result4 = FUN_141b41d40(tmp, "BufferedScreenshot");
        Object2* result5 = (Object2*)(FUN_141ba5220(result4, 0, 0));
        if ((void*)apArg1->m0 != (void*)result5)
        {
            Object3* value7 = apArg1->m0;
            if (result5 != 0)
            {
                void* value6 = apArg1->m0;
                _InterlockedIncrement((long*)&result5->m8);
                value7 = (Object3*)value6;
            }
            apArg1->m0 = (Object3*)result5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m8);
                if (count0 == 0)
                {
                    value7->vf1();
                }
            }
        }
        FUN_141b41e60(tmp);
    }
    Object3* value10 = apArg1->m0;
    void* result8 = FUN_141d32910(DAT_14384fd30, apArg3, 0, 0, apArg4);
    value10->m38 = result8;
    FUN_141d0b3b0(DAT_1461e0900);
    FUN_141d32a40(DAT_14384fd30, apArg3);
}
}   // namespace f4m_140d56870

// @f4 0x140d56960
namespace f4m_140d56960 {
void FUN_141d0b390(char*);
void FUN_141d0f2f0(char*, char*, uint32_t, void*);
void FUN_140cda410(char*, char*, uint32_t);
void FUN_141d0f350(char*, char*);
void FUN_141d0b3b0(char*);
extern char DAT_1461e0900[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d56960(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        uint32_t unused8;
        uint32_t fC;
    };
    Local20 out1;
    FUN_141d0b390(DAT_1461e0900);
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x38));
    FUN_141d0f2f0(DAT_1461e0900, value3, 1, &out1);
    uint32_t value5 = out1.fC;
    char* value6 = out1.f0;
    FUN_140cda410(arg0, value6, value5);
    char* value8 = *reinterpret_cast<char**>(arg1);
    char* value9 = *reinterpret_cast<char**>((value8 + 0x38));
    FUN_141d0f350(DAT_1461e0900, value9);
    FUN_141d0b3b0(DAT_1461e0900);
    char* value12 = *reinterpret_cast<char**>(arg1);
    if (value12 != 0) {
        long value13 = _InterlockedDecrement(reinterpret_cast<long*>((value12 + 0x8)));
        if (value13 == 0) {
            char* value14 = *reinterpret_cast<char**>(value12);
            (*reinterpret_cast<void (***)(char*)>(value12))[1](value12);
        }
    }
}
}   // namespace f4m_140d56960

// @f4 0x140d569f0
namespace f4m_140d569f0 {
typedef uint64_t code_t(...);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_1461e0900;
extern int (__stdcall *DAT_142c18048)(void*, uint64_t, const void*, uint64_t);

void FUN_140d56870(int64_t *a1, uint32_t a2, uint32_t a3, uint32_t a4);
void* FUN_141b0efd0(uint64_t, uint64_t, int, int);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141d0b390(uint64_t);
void FUN_141d0b3b0(uint64_t);
bool FUN_141d0f2f0(uint64_t a1, int64_t a2, uint32_t a3, int64_t a4);
void FUN_141d0f350(uint64_t a1, int64_t a2);

void * FUN_140d569f0(uint32_t auiSourceRenderTarget, uint32_t auiDestinationRenderTarget, uint32_t & arWidth, uint32_t & arHeight)
{
    int64_t *pl1;
    int64_t *ptextureScreenshot;
    uint64_t _DstSize;
    void * __restrict _Dst;
    struct { void * m0; uint32_t m8; unsigned int mc; } textureAccess;

    ptextureScreenshot = (int64_t *)0x0;
    FUN_140d56870((int64_t *)(&ptextureScreenshot), auiSourceRenderTarget, auiDestinationRenderTarget, 3);
    pl1 = ptextureScreenshot;
    if (ptextureScreenshot != (int64_t *)0x0) {
        FUN_141d0b390((uint64_t)(&DAT_1461e0900));
        FUN_141d0f2f0((uint64_t)(&DAT_1461e0900), pl1[7], 1, (int64_t)(&textureAccess));
        arWidth = (textureAccess.m8) >> 2;
        arHeight = (textureAccess.mc) / (textureAccess.m8);
        _DstSize = (uint64_t)(textureAccess.mc);
        if (2 != DAT_1438cce00) {
            FUN_141b0f450((uint64_t)(&DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
        }
        _Dst = (void *)FUN_141b0efd0((uint64_t)(&DAT_1438cc980), (uint64_t)(_DstSize), (int)(0), (int)(0));
        auto t1 = textureAccess.m0;
        DAT_142c18048(_Dst, _DstSize, t1, _DstSize);
        FUN_141d0f350((uint64_t)(&DAT_1461e0900), *(pl1 + 7));
        FUN_141d0b3b0((uint64_t)(&DAT_1461e0900));
        pl1 = pl1 + 0x1;
        long callRes1 = _InterlockedDecrement((long *)pl1);
        if (callRes1 == 0) {
            (**(code_t **)(*ptextureScreenshot + 8))(ptextureScreenshot);
        }
        return _Dst;
    }
    arWidth = 0;
    arHeight = 0;
    return (void *)0x0;
}
}   // namespace f4m_140d569f0

// @f4 0x140d56b70
namespace f4m_140d56b70 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* DAT_142d3dea0[];

Object* FUN_140d56b70(Object* apThis)
{
	apThis->pVtable = DAT_142d3dea0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_140d56b70

// @f4 0x140d56ba0
namespace f4m_140d56ba0 {
// The destructor of SeenData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class SeenData {
public:
    virtual ~SeenData();
};

SeenData::~SeenData()
{
}
}   // namespace f4m_140d56ba0

// @f4 0x140d56bc0
namespace f4m_140d56bc0 {
struct Bits
{
    uint8_t unknown000[8];
    uint32_t words[1];
};

bool FUN_140d56bc0(Bits* object, uint32_t index, uint32_t slot)
{
    uint32_t position = (slot << 4) + index;
    uint32_t word_index = position >> 5;
    uint32_t word = object->words[word_index];
    uint32_t bit = position - (word_index << 5);
    return (word & (1u << bit)) != 0;
}
}   // namespace f4m_140d56bc0

// @f4 0x140d56bf0
namespace f4m_140d56bf0 {
struct Bitset_140d56bf0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t words[1];
};

bool FUN_140d56bf0(Bitset_140d56bf0* bitset, int index)
{
    int wordIndex = (int)((uint32_t)index >> 5);
    int bitIndex = (int)(index - ((uint32_t)wordIndex << 5));

    return (bitset->words[wordIndex] & (1 << bitIndex)) != 0;
}
}   // namespace f4m_140d56bf0

// @f4 0x140d56c20
namespace f4m_140d56c20 {
class SeenData
{
public:
    virtual ~SeenData();
    bool SetSeenBit(unsigned int aiX, unsigned int aiY, bool abVal);

    unsigned int pSeenBits[8];
};

// src: PC_PDB_2019 0x140d56c20
bool SeenData::SetSeenBit(unsigned int aiX, unsigned int aiY, bool abVal)
{
    unsigned int uiIndex = aiX + (aiY << 4);
    unsigned int uiWord = uiIndex / 32;
    unsigned int uiBit = uiIndex - uiWord * 32;
    unsigned int* pBits = &pSeenBits[uiWord];
    bool bWasSet = (*pBits & (1 << uiBit)) != 0;
    if (abVal)
        *pBits |= 1 << uiBit;
    else
        *pBits &= ~(1 << uiBit);
    return bWasSet;
}
}   // namespace f4m_140d56c20

// @f4 0x140d56c70
namespace f4m_140d56c70 {
struct Bitset_140d56c70
{
    char pad00[8];
    uint32_t words[1];      // 0x08

    bool FUN_140d56c70(uint32_t index, bool value);
};

bool Bitset_140d56c70::FUN_140d56c70(uint32_t index, bool value)
{
    uint32_t word = index >> 5;
    uint32_t bit = index - (word << 5);
    uint32_t* p = &words[word];
    bool old = (*p & (1 << bit)) != 0;
    if (value)
        *p |= 1 << bit;
    else
        *p &= ~(1 << bit);
    return old;
}
}   // namespace f4m_140d56c70

// @f4 0x140d56cc0
namespace f4m_140d56cc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140d56cc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d56cc0

// @f4 0x140d56f90
namespace f4m_140d56f90 {
// src: PC_PDB_2019 0x140d56f90

extern "C" float DAT_145ac6488;

class SeenData {
public:
    virtual ~SeenData();
    unsigned int* pSeenBits;

    static void GetPosForCoord(NiPoint3 const& aCoord, bool abInterior, int& aiOutX, int& aiOutY);
};

static __forceinline float FastFloor(float f) {
    float fi = (float)(int)f;
    if (f - fi >= 0.0f)
        return fi;
    return fi - 1.0f;
}
void SeenData::GetPosForCoord(NiPoint3 const& aCoord, bool abInterior, int& aiOutX, int& aiOutY) {
    if (abInterior) {
        int xGrid = ((int)aCoord.x - 2048) & 0xFFFFF000;
        int yGrid = ((int)aCoord.y - 2048) & 0xFFFFF000;
        aiOutX = (int)aCoord.x - xGrid - 2048;
        aiOutX /= (int)DAT_145ac6488;
        aiOutY = (int)aCoord.y - yGrid - 2048;
        aiOutY /= (int)DAT_145ac6488;
    } else {
        int xFloor = (int)FastFloor(aCoord.x);
        int yFloor = (int)FastFloor(aCoord.y);
        aiOutX = (int)FastFloor(aCoord.x) - (xFloor & 0xFFFFF000);
        aiOutX /= (int)DAT_145ac6488;
        aiOutY = (int)FastFloor(aCoord.y) - (yFloor & 0xFFFFF000);
        aiOutY /= (int)DAT_145ac6488;
    }
}
}   // namespace f4m_140d56f90
