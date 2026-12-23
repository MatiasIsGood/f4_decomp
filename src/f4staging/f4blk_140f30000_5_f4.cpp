// src/f4staging/f4blk_140f30000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f35150
namespace f4m_140f35150 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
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

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140f35150Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f35150StringArray {
public:
    Unknown140f35150StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140f35150StringArray()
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
        Unknown140f35150Functor functor;
        functor.vtable = DAT_142c52e70;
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
        const char* localStorage[2];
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
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f35150StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f35150DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f35150DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f35150DescriptionArray {
public:
    Unknown140f35150DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    Unknown140f35150DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f35150DescriptionStorage local[N];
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

    Unknown140f35150DescriptionArray<8> Arbiters;
    Unknown140f35150DescriptionArray<32> Agents;
};

class ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription;

extern ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription* DAT_145ac61a8;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentDirectControl {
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

// The movement controller set of an animation-driven actor that allows direct control of its rotation.
// src: PC_PDB_2019 ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription
class ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription> {
public:
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac61a8 = static_cast<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f35150
ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription::ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription()
{
    Unknown140f35150StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), MovementStateTweener::QClassAgentType(), DAT_142d479ac);
    AddAgent(MovementStateTweener::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), DAT_146594918, DAT_142d479ac);
}
}   // namespace f4m_140f35150

// @f4 0x140f35460
namespace f4m_140f35460 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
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

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140f35460Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f35460StringArray {
public:
    Unknown140f35460StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140f35460StringArray()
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
        Unknown140f35460Functor functor;
        functor.vtable = DAT_142c52e70;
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
        const char* localStorage[2];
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
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f35460StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f35460DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f35460DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f35460DescriptionArray {
public:
    Unknown140f35460DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    Unknown140f35460DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f35460DescriptionStorage local[N];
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

    Unknown140f35460DescriptionArray<8> Arbiters;
    Unknown140f35460DescriptionArray<32> Agents;
};

class ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription;

extern ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription* DAT_145ac61b0;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementHandlerAgentDirectControl {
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

// The movement controller set of a graph-driven, animation-driven actor that allows direct control of its rotation.
// src: PC_PDB_2019 ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription
class ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac61b0 = static_cast<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f35460
ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription::ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription()
{
    Unknown140f35460StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), MovementStateTweener::QClassAgentType(), HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), MovementStateTweener::QClassAgentType(), DAT_142d479ac);
    AddAgent(MovementStateTweener::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType(), DAT_146594918, DAT_142d479ac);
}
}   // namespace f4m_140f35460

// @f4 0x140f358f0
namespace f4m_140f358f0 {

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
struct Unknown140f358f0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 3>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f358f0StringArray {
public:
    Unknown140f358f0StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140f358f0StringArray()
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
        Unknown140f358f0Functor functor;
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
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f358f0StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}

// Writes one value to a pathing stream.  src: PC_PDB_2019 BSPathingStream::Trait (inlined)
template <class T>
inline bool WriteValue(BSPathingStreamWrite& arStream, T aValue)
{
    return arStream.DoWrite(aValue);
}

// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f358f0DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f358f0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f358f0DescriptionArray {
public:
    Unknown140f358f0DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    Unknown140f358f0DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f358f0DescriptionStorage local[N];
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

    Unknown140f358f0DescriptionArray<8> Arbiters;
    Unknown140f358f0DescriptionArray<32> Agents;
};

class ActiveSetForStaticPathDescription;

extern ActiveSetForStaticPathDescription* DAT_145ac61c8;

// A singleton whose instance is set when it is built.  src: PC_PDB_2019 BSTSingletonExplicit
template <class T>
class BSTSingletonExplicit {
protected:
    BSTSingletonExplicit();
};

// The class types of the movement arbiters and agents.  src: f4decomp_symbols.json
class MovementAgentPathFollowerStandard {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentStairsHelper {
public:
    static const BSFixedString& QClassAgentType();
};
class MovementHandlerAgentStandard {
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

// The movement controller set of an actor following a static path.  src: PC_PDB_2019 ActiveSetForStaticPathDescription
class ActiveSetForStaticPathDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForStaticPathDescription> {
public:
    ActiveSetForStaticPathDescription();

    char HandlerInitBuffer[256];
    char PathFollowerInitBuffer[8];
    char MovementHandlerStandardBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForStaticPathDescription>::BSTSingletonExplicit()
{
    DAT_145ac61c8 = static_cast<ActiveSetForStaticPathDescription*>(this);
}

// src: PC_PDB_2019 0x140f358f0
ActiveSetForStaticPathDescription::ActiveSetForStaticPathDescription()
{
    Unknown140f358f0StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementAgentPathFollowerStandard::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentStairsHelper::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentStandard::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PathFollowerInitBuffer, sizeof(PathFollowerInitBuffer));
        WriteValue(stream, 0u);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(MovementHandlerStandardBuffer, sizeof(MovementHandlerStandardBuffer));
        WriteValue(stream, true);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), DAT_146594918, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementAgentPathFollowerStandard::QClassAgentType(), DAT_146594918, PathFollowerInitBuffer);
    AddAgent(MovementHandlerAgentStairsHelper::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentStandard::QClassAgentType(), DAT_146594918, MovementHandlerStandardBuffer);
}
}   // namespace f4m_140f358f0

// @f4 0x140f35dd0
namespace f4m_140f35dd0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c58b88[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown140f35dd0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown140f35dd0Description {
    Unknown140f35dd0Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown140f35dd0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 32-entry (1024-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown140f35dd0Array {
public:
    Unknown140f35dd0Description* GetData()
    {
        Unknown140f35dd0Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f35dd0Description*>(local);
        } else {
            pData = static_cast<Unknown140f35dd0Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown140f35dd0Description& item)
    {
        Unknown140f35dd0Functor functor;
        functor.vtable = DAT_142c58b88;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f35dd0Description));
        functor.vtable = DAT_142c496c8;
        new (GetData() + index) Unknown140f35dd0Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown140f35dd0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an agent with a 4-byte init buffer.  src: PC_PDB_2019 0x140f35dd0 (AddAgent<4>)
    void FUN_140f35dd0(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown140f35dd0Array<8> Arbiters;
    Unknown140f35dd0Array<32> Agents;
};

void MovementControllerActiveSetDescription::FUN_140f35dd0(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Agents.Add(Unknown140f35dd0Description(arIdentifier, arMovementState, apInitBuffer, 4));
}
}   // namespace f4m_140f35dd0

// @f4 0x140f35ec0
namespace f4m_140f35ec0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c58b88[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> >, its vtable set by hand.
struct Unknown140f35ec0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown140f35ec0Description {
    Unknown140f35ec0Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown140f35ec0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 32-entry (1024-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown140f35ec0Array {
public:
    Unknown140f35ec0Description* GetData()
    {
        Unknown140f35ec0Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f35ec0Description*>(local);
        } else {
            pData = static_cast<Unknown140f35ec0Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown140f35ec0Description& item)
    {
        Unknown140f35ec0Functor functor;
        functor.vtable = DAT_142c58b88;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f35ec0Description));
        functor.vtable = DAT_142c496c8;
        new (GetData() + index) Unknown140f35ec0Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown140f35ec0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an agent with an 8-byte init buffer.  src: PC_PDB_2019 0x140f35ec0 (AddAgent<8>)
    void FUN_140f35ec0(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown140f35ec0Array<8> Arbiters;
    Unknown140f35ec0Array<32> Agents;
};

void MovementControllerActiveSetDescription::FUN_140f35ec0(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Agents.Add(Unknown140f35ec0Description(arIdentifier, arMovementState, apInitBuffer, 8));
}
}   // namespace f4m_140f35ec0

// @f4 0x140f35fb0
namespace f4m_140f35fb0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d47ad8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >, its vtable set by hand.
struct Unknown140f35fb0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller entry.  src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
struct Unknown140f35fb0Description {
    Unknown140f35fb0Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize)
        : Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
    {
    }

    BSFixedString Identifier;
    BSFixedString MovementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// The raw storage of one Description inside the array's local buffer.
struct Unknown140f35fb0DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<Description, N>.  src: PC_PDB_2019 MovementControllerActiveSetDescription (field type)
// Add uses the functor of the 8-entry (256-byte) allocator, the only one added to here.
template <uint32_t N>
class Unknown140f35fb0Array {
public:
    Unknown140f35fb0Description* GetData()
    {
        Unknown140f35fb0Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f35fb0Description*>(local);
        } else {
            pData = static_cast<Unknown140f35fb0Description*>(heap);
        }
        return pData;
    }

    void Add(const Unknown140f35fb0Description& item)
    {
        Unknown140f35fb0Functor functor;
        functor.vtable = DAT_142d47ad8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f35fb0Description));
        functor.vtable = DAT_142c496c8;
        new (GetData() + index) Unknown140f35fb0Description(item);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        Unknown140f35fb0DescriptionStorage local[N];
    };
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // Adds an arbiter with a 4-byte init buffer.  src: PC_PDB_2019 0x140f35fb0 (AddArbiter<4>)
    void FUN_140f35fb0(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer);

    Unknown140f35fb0Array<8> Arbiters;
    Unknown140f35fb0Array<32> Agents;
};

void MovementControllerActiveSetDescription::FUN_140f35fb0(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer)
{
    Arbiters.Add(Unknown140f35fb0Description(arIdentifier, arMovementState, apInitBuffer, 4));
}
}   // namespace f4m_140f35fb0
