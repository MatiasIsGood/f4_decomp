// src/f4staging/f4blk_140ae0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140ae6520
namespace f4m_140ae6520 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct Unknown140ae6520Point {
    Unknown140ae6520Point() {}
    Unknown140ae6520Point(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}

    float x;
    float y;
    float z;
};

// A reference-counted object whose count sits at 0x08.
class Unknown140ae6520Object {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    int32_t refCount;
};

// The object queued here; 0x190 bytes, built by its constructor at 0x141ba87c0.
class Unknown141ba87c0 : public Unknown140ae6520Object {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Unknown140ae6520Point unk60;
    int32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    int32_t unk128;
    Unknown140ae6520Point unk12c;
    Unknown140ae6520Point unk138;
    float unk144;
};

Unknown141ba87c0* FUN_141ba87c0(void* memory);

// Holds a reference to an Unknown140ae6520Object.
class Unknown140ae6520Ref {
public:
    Unknown140ae6520Ref() : object(nullptr) {}
    Unknown140ae6520Ref& operator=(Unknown140ae6520Object* newObject)
    {
        if (object != newObject) {
            if (newObject) {
                _InterlockedIncrement(reinterpret_cast<long*>(&newObject->refCount));
            }
            if (object && !_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount))) {
                object->DeleteThis();
            }
            object = newObject;
        }
        return *this;
    }
    Unknown140ae6520Ref(Unknown140ae6520Object* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown140ae6520Ref()
    {
        if (object && !_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount))) {
            object->DeleteThis();
        }
    }

    Unknown140ae6520Object* object;
};

// The request handed to the queue at 0x1e0.
struct Unknown140ae6520Request {
    explicit Unknown140ae6520Request(int32_t newKind) { kind = newKind; }
    ~Unknown140ae6520Request()
    {
        if (unk20 && !_InterlockedDecrement(reinterpret_cast<long*>(&unk20->refCount))) {
            unk20->DeleteThis();
        }
    }

    void SetObject(Unknown140ae6520Object* object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
        unk20 = object;
    }

    int32_t kind;
    int32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    Unknown140ae6520Ref unk18;
    Unknown140ae6520Object* unk20;
};

class Unknown140aebc70 {
public:
    uint64_t unk00;
};

void FUN_140aebc70(Unknown140aebc70* queue, Unknown140ae6520Request* request) throw();

// The owner; the class is not identified yet.
class Unknown140ae6520 {
public:
    virtual void Unk00();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint16_t unk58;
    bool unk5a;
    char unk5b;
    int32_t unk5c;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;

    Unknown140aebc70 unk1e0;

    void FUN_140ae6520(const Unknown140ae6520Point& position, const Unknown140ae6520Point& unkB, const Unknown140ae6520Point& unkC, float unkD);
};

// Builds a new item from the arguments and queues it as a kind 2 request.
void Unknown140ae6520::FUN_140ae6520(const Unknown140ae6520Point& position, const Unknown140ae6520Point& unkB, const Unknown140ae6520Point& unkC, float unkD)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = DAT_1438cc980.Allocate(0x190, 0x10, true);
    Unknown141ba87c0* item = memory ? FUN_141ba87c0(memory) : nullptr;
    Unknown140ae6520Request request(2);
    item->unk60 = Unknown140ae6520Point(position.x, position.y, position.z);
    item->unk12c = unkB;
    item->unk138 = unkC;
    item->unk144 = unkD;
    request.SetObject(item);
    FUN_140aebc70(&unk1e0, &request);
    unk5a = true;
}
}   // namespace f4m_140ae6520

// @f4 0x140ae6d60
namespace f4m_140ae6d60 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiNode;

// src: PC_PDB_2019 (NiAVObject, reduced: the type queries this function uses)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual const void* IsSwitchNode() const;
    virtual void* IsFadeNode();
    virtual void* IsGeometry();
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, reduced)
struct NiAVObjectArray
{
    void* __vftable;            // 00
    NiAVObject** _data;         // 08
};

// src: PC_PDB_2019 (NiNode, reduced)
class NiNode : public NiAVObject
{
public:
    char unk08[0x120 - 0x08];
    NiAVObjectArray children;   // 120
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (VatsEffectTarget, reduced)
class VatsEffectTarget
{
public:
    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    long iRefCount;             // 00
    char unk04[0xa8 - 0x04];
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (VatsEffectControl)
class VatsEffectControl
{
public:
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

namespace Interface3D
{
    // src: PC_PDB_2019 (Interface3D::Renderer, reduced)
    class Renderer
    {
    public:
        void Debug_HighlightFirstObjectInOffscreen3D();

        char unk00[0x88];
        NiPointer<NiAVObject> spOffscreenElement;   // 88
    };
}

// src: PC_PDB_2019 0x140ae6d60 (Game/Interface/Interface3DRenderer.cpp)
// Walks down the first children of the offscreen element and highlights the first geometry found with a VATS effect.
void Interface3D::Renderer::Debug_HighlightFirstObjectInOffscreen3D()
{
    NiAVObject* pObject = spOffscreenElement;
    while (pObject) {
        if (!pObject->IsNode()) {
            if (pObject->IsGeometry()) {
                BSTSmartPointer<VatsEffectTarget> sptarget(new VatsEffectTarget(pObject));
                VatsEffectControl::AddTarget(sptarget);
            }
            return;
        }
        pObject = pObject->IsNode()->children._data[0];
    }
}
}   // namespace f4m_140ae6d60
