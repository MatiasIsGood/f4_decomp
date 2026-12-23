// src/f4staging/f4blk_140f30000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f31840
namespace f4m_140f31840 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c62ea8[];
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

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown140f31840Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 4>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f31840StringArray {
public:
    Unknown140f31840StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140f31840StringArray()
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
        Unknown140f31840Functor functor;
        functor.vtable = DAT_142c62ea8;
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
        const char* localStorage[4];
    };
    BSTArrayBase base;
};

// Writes pathing data to a stream.  src: PC_PDB_2019 BSPathingStreamWrite, RTTI (vtable order)
class BSPathingStreamWrite {
public:
    virtual bool DoWrite(signed char acValue) = 0;
    virtual bool DoWrite(bool abValue) = 0;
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
    virtual bool DoWrite(bool abValue);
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
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f31840StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f31840DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f31840DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f31840DescriptionArray {
public:
    Unknown140f31840DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    Unknown140f31840DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f31840DescriptionStorage local[N];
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

    Unknown140f31840DescriptionArray<8> Arbiters;
    Unknown140f31840DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenFlightActorDescription;

extern ActiveSetForMotionDrivenFlightActorDescription* DAT_145ac6138;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentStorePlannerOutput {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementAgentPathFollowerFlight {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentAngleGain {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentDirectionPassThrough {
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

// The movement controller set of an actor in motion-driven flight.  src: PC_PDB_2019 ActiveSetForMotionDrivenFlightActorDescription
class ActiveSetForMotionDrivenFlightActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription> {
public:
    ActiveSetForMotionDrivenFlightActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6138 = static_cast<ActiveSetForMotionDrivenFlightActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f31840
ActiveSetForMotionDrivenFlightActorDescription::ActiveSetForMotionDrivenFlightActorDescription()
{
    Unknown140f31840StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentStorePlannerOutput::QClassAgentType());
    handlerAgentOrder.Add(MovementAgentPathFollowerFlight::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentAngleGain::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentDirectionPassThrough::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), DAT_146594918, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentAngleGain::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentDirectionPassThrough::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementAgentPathFollowerFlight::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentStorePlannerOutput::QClassAgentType(), DAT_146594918, DAT_142d479ac);
}
}   // namespace f4m_140f31840
