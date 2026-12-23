// src/f4staging/f4blk_1411f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1411fbc00
namespace f4m_1411fbc00 {
class HandleManager;
class CombatPathingGoalPolicyFollow;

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

private:
    friend class CombatPathingGoalPolicyFollow;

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
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class BGSSaveLoadBuffer {
    friend class CombatPathingGoalPolicyFollow;

    uint8_t* data;
};

class BGSSaveGameBuffer {
    friend class CombatPathingGoalPolicyFollow;

public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);

protected:
    void ExpandBuffer(uint32_t size);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pointer;
};

class CombatPathingSolution {
public:
    BSTSmartPointer<BSPathingSolution> spPath;
    float fPathParameter;
};

class BSPathingStreamWrite {
public:
    virtual void ReservedSlot0();
    virtual bool DoWrite(float value);

private:
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();

public:
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution>& solution);

private:
    virtual void ReservedSlot14();

public:
    virtual ~BSPathingStreamWrite();
};

class PathingStreamSaveGame : public BSPathingStreamWrite {
public:
    explicit PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    ~PathingStreamSaveGame() override;

private:
    BGSSaveGameBuffer* pSaveGameBuffer;
};

class CombatPathingGoalPolicyFollow {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t goalPolicyData[0x28];
    BSPointerHandle<Actor> hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    uint8_t goalLocationData[0x20];
    CombatPathingSolution TargetPath;
};

static_assert(offsetof(CombatPathingSolution, fPathParameter) == 0x8, "Path parameter offset");
static_assert(sizeof(CombatPathingGoalPolicyFollow) == 0x68, "Follow policy layout");
static_assert(sizeof(BGSSaveGameBuffer) == 0x18, "Save buffer layout");
static_assert(sizeof(PathingStreamSaveGame) == 0x10, "Save stream layout");

// src: PC_PDB_2019 0x1411fbc00
void CombatPathingGoalPolicyFollow::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        __declspec(align(16)) NiPointer<Actor> target = { nullptr };
        BSPointerHandle<Actor> handle = hTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, target);
        Actor* actor = target.object;
        apSaveGameBuffer->SaveFormID(actor, 0);
        if (actor) {
            BSHandleRefObject* referencedObject = actor;
            if ((_InterlockedDecrement(&referencedObject->refCountAndHandle) & 0x3ff) == 0)
                referencedObject->DeleteThis();
        }
    }

    {
        const float value = fTargetAimHeading;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fTargetRadius;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fDistance;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    PathingStreamSaveGame saveStream(apSaveGameBuffer);
    BSPathingStreamWrite& stream = saveStream;
    stream.DoWritePathingSolution(TargetPath.spPath);
    stream.DoWrite(TargetPath.fPathParameter);
}
}   // namespace f4m_1411fbc00

// @f4 0x1411fbd40
namespace f4m_1411fbd40 {
// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool Unknown20();
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70(void* apSolution);
};

// A pathing stream over a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> > {
        static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arValue)
        {
            return arStream.Unknown70(&arValue);
        }
    };
}

class BSNavmesh;
class CombatNavmeshSearch;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
class BSFastNavmeshTriHandle {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshTriLocation
class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
public:
    NiPoint3 Location;
};

// A path an actor follows and how far along it is.  src: PC_PDB_2019 CombatPathingSolution
class CombatPathingSolution {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> >::Read(stream, spPath);
        BSPathingStream::Trait<float>::Read(stream, fPosition);
    }

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fPosition;
};

// A BSTTuple3<unsigned int, float, NiPoint3>.  src: PC_PDB_2019 BSTTuple3
struct Unknown1411fbd40GoalLocation {
    uint32_t first;
    float second;
    NiPoint3 third;
};

// A BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown1411fbd40GoalLocationArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// A goal policy that follows a target actor.  src: PC_PDB_2019 CombatPathingGoalPolicyFollow
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    Unknown1411fbd40GoalLocationArray GoalLocationArray;
    uint32_t uiDesiredGoalIndex;
    uint32_t uiCurrentGoalIndex;
    CombatPathingSolution TargetPath;
};

// Reads the target, its heading, radius and distance, then the target's path from a save game.  src: PC_PDB_2019 0x1411fbd40
void CombatPathingGoalPolicyFollow::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&fTargetAimHeading, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fTargetRadius, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
    TargetPath.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1411fbd40
