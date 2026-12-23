// src/f4staging/f4blk_140f30000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f32aa0
namespace f4m_140f32aa0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c6ca70[];
extern const void* DAT_142c496c8[];

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> >, its vtable set by hand.
struct Unknown140f32aa0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f32aa0StringArray {
public:
    Unknown140f32aa0StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140f32aa0StringArray()
    {
        if (allocator.bLocal || pData) {
            BSFixedString* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSFixedString* Data()
    {
        void* items;
        if (allocator.bLocal) {
            items = &pData;
        } else {
            items = pData;
        }
        return static_cast<BSFixedString*>(items);
    }

    void Add(const BSFixedString& item)
    {
        Unknown140f32aa0Functor functor;
        functor.vtable = DAT_142c6ca70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* pData;
        const char* localStorage[3];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(char acValue) = 0;
    virtual bool DoWrite(unsigned char aucValue) = 0;
    virtual bool DoWrite(short asValue) = 0;
    virtual bool DoWrite(unsigned short ausValue) = 0;
    virtual bool DoWrite(int aiValue) = 0;
    virtual bool DoWrite(unsigned int auiValue) = 0;
    virtual bool DoWrite(int64_t aiValue) = 0;
    virtual bool DoWrite(uint64_t auiValue) = 0;
    virtual bool DoWrite(float afValue) = 0;
    virtual bool DoWrite(const BSFixedString& arValue) = 0;
};

// Writes pathing data into a fixed buffer.  src: PC_PDB_2019 BSPathingStreamSimpleBufferWrite
class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiBufferSize) : pBuffer(apBuffer), pPointer(apBuffer), uiBufferSize(auiBufferSize) {}

    virtual bool DoWrite(signed char acValue);
    virtual bool DoWrite(char acValue);
    virtual bool DoWrite(unsigned char aucValue);
    virtual bool DoWrite(short asValue);
    virtual bool DoWrite(unsigned short ausValue);
    virtual bool DoWrite(int aiValue);
    virtual bool DoWrite(unsigned int auiValue);
    virtual bool DoWrite(int64_t aiValue);
    virtual bool DoWrite(uint64_t auiValue);
    virtual bool DoWrite(float afValue);
    virtual bool DoWrite(const BSFixedString& arValue);

    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
};

// Writes an array of strings: the count, then each string.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f32aa0StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one 32-bit value.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
inline bool WriteValue(BSPathingStreamWrite& arStream, uint32_t auiValue)
{
    return arStream.DoWrite(auiValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f32aa0DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f32aa0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f32aa0DescriptionArray {
public:
    Unknown140f32aa0DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    Unknown140f32aa0DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f32aa0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N]);

    Unknown140f32aa0DescriptionArray<8> Arbiters;
    Unknown140f32aa0DescriptionArray<32> Agents;
};

class ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription;

extern ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription* DAT_145ac6158;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentPlayerControls {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentPlayerControlsActionTrigger {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentGraphDrivenAnimationDriven {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementStateTweener {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementTweenerAgentTargetPosAndVel {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementPathManagerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPlannerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementHandlerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementTweenerArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};
class MovementPostUpdateArbiter {
public:
    static const BSFixedString& QClassArbiterType();
};

extern BSFixedString DAT_146594918;
extern const char DAT_142d479ac[4];

// The movement controller set of a graph-driven, animation-driven actor with player controls.
// src: PC_PDB_2019 ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription
class ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::BSTSingletonExplicit()
{
    DAT_145ac6158 = static_cast<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription*>(this);
}

// src: PC_PDB_2019 0x140f32aa0
ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription::ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription()
{
    Unknown140f32aa0StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 2u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), DAT_146594918, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementTweenerAgentTargetPosAndVel::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), MovementStateTweener::QClassAgentType(), PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), MovementStateTweener::QClassAgentType(), DAT_142d479ac);
    AddAgent(MovementStateTweener::QClassAgentType(), DAT_146594918, DAT_142d479ac);
}
}   // namespace f4m_140f32aa0

// @f4 0x140f32e70
namespace f4m_140f32e70 {
// src: PC_PDB_2019 0x140f32e70

void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray()
    {
        this->uiAllocSize = 0;
        this->uiUsingInternalBuffer = 1;
        FUN_141b10d00(this);
    }
    ~BSTSmallArray()
    {
        if (this->uiUsingInternalBuffer || this->Data.pHeap) {
            T* pItems = data();
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* data() const { return this->uiUsingInternalBuffer ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
    const T& operator[](uint32_t auiIndex) const { return data()[auiIndex]; }
};

template <uint32_t BufferSize>
struct MovementSmallArrayPart {
    MovementSmallArrayPart()
    {
        uiAllocSize = 0x80000000;
        FUN_141b10d00(&array);
    }

    uint32_t uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
    BSTArrayBase array;
};

class BSPathingStreamWrite {
public:
    virtual bool WriteString(const BSFixedString& arValue) = 0;
    virtual bool WriteFloat(float afValue) = 0;
    virtual bool WriteSlot2() = 0;
    virtual bool WriteSlot3() = 0;
    virtual bool WriteUInt32(uint32_t auiValue) = 0;

    template <class T>
    bool Write(const T& arValue);
};

namespace BSPathingStream {
template <class T>
struct Trait;

template <class T, uint32_t N>
struct Trait<BSTSmallArray<T, N> > {
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmallArray<T, N>& arArray)
    {
        uint32_t uiCount = arArray.size;
        arStream.WriteUInt32(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i)
            arStream.WriteString(arArray[i]);
        return true;
    }
};
}

template <class T>
bool BSPathingStreamWrite::Write(const T& arValue)
{
    return BSPathingStream::Trait<T>::Write(*this, arValue);
}

class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite {
public:
    BSPathingStreamSimpleBufferWrite(char* apBuffer, uint32_t auiSize) : pBuffer(apBuffer), pCurrent(apBuffer), uiSize(auiSize) {}

    virtual bool WriteString(const BSFixedString& arValue);
    virtual bool WriteFloat(float afValue);
    virtual bool WriteSlot2();
    virtual bool WriteSlot3();
    virtual bool WriteUInt32(uint32_t auiValue);

    char* pBuffer;
    char* pCurrent;
    uint32_t uiSize;
};

class MovementPathManagerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementPlannerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementHandlerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementPostUpdateArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementTweenerArbiter { public: static const BSFixedString& QClassArbiterType(); };
class MovementTweenerAgentNodeFollower { public: static const BSFixedString& QClassAgentType(); };

extern BSFixedString DAT_146594918;
extern const char DAT_142d479ac[4];

class MovementControllerActiveSetDescription {
public:
    template <uint32_t N>
    void AddArbiter(const BSFixedString& arType, const BSFixedString& arName, const char (&arInitData)[N]);
    template <uint32_t N>
    void AddAgent(const BSFixedString& arType, const BSFixedString& arName, const char (&arInitData)[N]);

    MovementSmallArrayPart<0x100> Arbiters;
    MovementSmallArrayPart<0x400> Agents;
};

class ActiveSetForNodeFollowingActorDescription;
extern ActiveSetForNodeFollowingActorDescription* DAT_145ac6160;

template <class T>
class BSTSingletonExplicit {
public:
    BSTSingletonExplicit() { DAT_145ac6160 = static_cast<T*>(this); }
};

class ActiveSetForNodeFollowingActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription> {
public:
    ActiveSetForNodeFollowingActorDescription();

    char HandlerInitBuffer[256];
};

ActiveSetForNodeFollowingActorDescription::ActiveSetForNodeFollowingActorDescription()
{
    BSTSmallArray<BSFixedString, 1> handlerAgentOrder;
    BSPathingStreamSimpleBufferWrite(HandlerInitBuffer, sizeof(HandlerInitBuffer)).Write(handlerAgentOrder);
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), DAT_146594918, HandlerInitBuffer);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementTweenerAgentNodeFollower::QClassAgentType(), DAT_146594918, DAT_142d479ac);
}
}   // namespace f4m_140f32e70
