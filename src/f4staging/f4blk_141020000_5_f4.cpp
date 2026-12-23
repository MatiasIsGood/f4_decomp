// src/f4staging/f4blk_141020000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141025150
namespace f4m_141025150 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The engine heap.
class MemoryManager
{
public:
    static MemoryManager& Instance();

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& arDest) const;
};

class Actor;

class CombatObject
{
public:
    virtual ~CombatObject();

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apBlock);

    unsigned int uiRefCount;
};

namespace CombatMathUtilities
{
    template <class SHAPE>
    class ShapeT
    {
    public:
        unsigned int uiShapeType;
    };

    class Box : public ShapeT<Box>
    {
    public:
        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;
    };
}

class CombatCluster : public CombatObject
{
public:
    CombatCluster();

    CombatCluster* Clone() const;

    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MemberArray;
    CombatMathUtilities::Box Box;
    float fHeading;
};

// src: PC_PDB_2019 0x141025150
CombatCluster* CombatCluster::Clone() const
{
    CombatCluster* pClone = new CombatCluster;
    MemberArray.CopyTo(pClone->MemberArray);
    pClone->Box = Box;
    pClone->fHeading = fHeading;
    return pClone;
}
}   // namespace f4m_141025150

// @f4 0x141025460
namespace f4m_141025460 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadBuffer {
public:
    uint8_t* GetData() { return data; }

private:
    uint8_t* data;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveVariableSizedValue(uint32_t value);
    void SaveFormID(const TESForm* form, uint32_t flags);

    void SaveData(float value)
    {
        const uint32_t endPosition = iBufferPosition + sizeof(value);
        if (endPosition > iBufferSize)
            ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(Buffer.GetData() + iBufferPosition) = value;
        iBufferPosition = endPosition;
    }

protected:
    void ExpandBuffer(uint32_t size);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

namespace CombatMathUtilities {
    class Shape {
        uint8_t shapeData[0x4];
    };

    class __declspec(align(16)) Box : public Shape {
        uint8_t boxData[0x5c];
    };

    void Save(BGSSaveGameBuffer* buffer, const Shape& shape);
}

class CombatObject;
class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

class CombatObject
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
    uint8_t objectData[8];
};

class CombatCluster : public CombatObject {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const override;

private:
    BSTArray<BSPointerHandle<Actor>> MemberArray;
    CombatMathUtilities::Box Box;
    float fHeading;
};

static_assert(sizeof(CombatCluster) == 0xa0, "CombatCluster layout");
static_assert(sizeof(BGSSaveGameBuffer) == 0x18, "BGSSaveGameBuffer layout");

// src: PC_PDB_2019 0x141025460
void CombatCluster::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObject::SaveGame(apSaveGameBuffer);

    const BSTArray<BSPointerHandle<Actor>>* members = &MemberArray;
    const uint32_t count = members ? MemberArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t index = 0; index < count; ++index) {
        __declspec(align(16)) NiPointer<Actor> member;
        BSPointerHandle<Actor> handle = (*members)[index];
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, member);
        apSaveGameBuffer->SaveFormID(member.get(), 0);
    }

    CombatMathUtilities::Save(apSaveGameBuffer, Box);
    apSaveGameBuffer->SaveData(fHeading);
}
}   // namespace f4m_141025460

// @f4 0x141025e60
namespace f4m_141025e60 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& memberHandle)
    {
        BSPointerHandle<T> handleCopy = memberHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    __declspec(align(16)) NiPointer<T> smartPointer;
    T* object;
};

class CombatTarget {
public:
    BSPointerHandle<Actor> hTarget;

    void Merge(const CombatTarget& arCombatTarget);
};

class CombatGroup {
public:
    bool CopyTarget(const CombatTarget& arCombatTarget);
    bool AddTarget(Actor* apActor);
    CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> aActorHandle);
};

// src: PC_PDB_2019 0x141025e60
bool CombatGroup::CopyTarget(const CombatTarget& arCombatTarget)
{
    bool bResult = false;
    CombatHandlePtr<Actor> sptarget(arCombatTarget.hTarget);

    if (Actor* pActor = sptarget.get()) {
        if (AddTarget(pActor)) {
            CombatTarget* pTarget = GetCombatTargetForActor(pActor->GetActorHandle());
            if (pTarget)
                pTarget->Merge(arCombatTarget);

            bResult = true;
        }
    }

    return bResult;
}
}   // namespace f4m_141025e60

// @f4 0x141025f90
namespace f4m_141025f90 {
struct Owner_141025f90 {
    uint8_t unk000[0x120];
    uint8_t lock[8];
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void* FUN_140d89690(void* object, uint32_t* key);
void* FUN_14102b780(void* owner, void* value);

struct ReadGuard_141025f90 {
    void* lock;
    explicit ReadGuard_141025f90(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_141025f90() { if (lock) FUN_141b10bf0(lock); }
};

bool FUN_141025f90(Owner_141025f90* owner, void* object)
{
    ReadGuard_141025f90 guard(owner->lock);
    void* result = 0;
    if (object != 0) {
        uint32_t key;
        void* value = FUN_140d89690(object, &key);
        result = FUN_14102b780(owner, value);
    } else {
        result = 0;
    }
    return result != 0;
}
}   // namespace f4m_141025f90
