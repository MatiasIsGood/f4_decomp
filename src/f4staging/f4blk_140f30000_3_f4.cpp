// src/f4staging/f4blk_140f30000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f33090
namespace f4m_140f33090 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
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

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140f33090Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 1>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f33090StringArray {
public:
    Unknown140f33090StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140f33090StringArray()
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
        Unknown140f33090Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) BSFixedString(item);
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    void* pData;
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
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f33090StringArray& arArray)
{
    uint32_t count = arArray.base.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream.DoWrite(arArray.Data()[i]);
    }
    return true;
}
// The core of a movement description array: the capacity and a "local storage" flag.
struct Unknown140f33090DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f33090DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f33090DescriptionArray {
public:
    Unknown140f33090DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    Unknown140f33090DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f33090DescriptionStorage local[N];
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

    Unknown140f33090DescriptionArray<8> Arbiters;
    Unknown140f33090DescriptionArray<32> Agents;
};

class ActiveSetForDirectControlActorDescription;

extern ActiveSetForDirectControlActorDescription* DAT_145ac6168;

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

// The movement controller set of an actor under direct control.  src: PC_PDB_2019 ActiveSetForDirectControlActorDescription
class ActiveSetForDirectControlActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForDirectControlActorDescription> {
public:
    ActiveSetForDirectControlActorDescription();

    char HandlerInitBuffer[256];
};

template <>
inline BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6168 = static_cast<ActiveSetForDirectControlActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33090
ActiveSetForDirectControlActorDescription::ActiveSetForDirectControlActorDescription()
{
    Unknown140f33090StringArray handlers;
    handlers.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlers);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), DAT_146594918, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentDirectControl::QClassAgentType(), DAT_146594918, DAT_142d479ac);
}
}   // namespace f4m_140f33090

// @f4 0x140f33750
namespace f4m_140f33750 {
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
struct Unknown140f33750Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f33750StringArray {
public:
    Unknown140f33750StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140f33750StringArray()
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
        Unknown140f33750Functor functor;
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
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f33750StringArray& arArray)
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
struct Unknown140f33750DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f33750DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f33750DescriptionArray {
public:
    Unknown140f33750DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    Unknown140f33750DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f33750DescriptionStorage local[N];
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

    Unknown140f33750DescriptionArray<8> Arbiters;
    Unknown140f33750DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenControlsActorDescription;

extern ActiveSetForMotionDrivenControlsActorDescription* DAT_145ac6178;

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

// The movement controller set of an actor driven by motion and the player's controls.
// src: PC_PDB_2019 ActiveSetForMotionDrivenControlsActorDescription
class ActiveSetForMotionDrivenControlsActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription> {
public:
    ActiveSetForMotionDrivenControlsActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6178 = static_cast<ActiveSetForMotionDrivenControlsActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33750
ActiveSetForMotionDrivenControlsActorDescription::ActiveSetForMotionDrivenControlsActorDescription()
{
    Unknown140f33750StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 0u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), DAT_146594918, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), DAT_146594918, PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), DAT_146594918, DAT_142d479ac);
}
}   // namespace f4m_140f33750

// @f4 0x140f33a60
namespace f4m_140f33a60 {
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
struct Unknown140f33a60Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTSmallArray<BSFixedString, 2>.  src: PC_PDB_2019 (BSTSmallArray layout)
class Unknown140f33a60StringArray {
public:
    Unknown140f33a60StringArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        FUN_141b10d00(&base);
    }
    ~Unknown140f33a60StringArray()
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
        Unknown140f33a60Functor functor;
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
inline bool WriteHandlers(BSPathingStreamWrite& arStream, Unknown140f33a60StringArray& arArray)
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
struct Unknown140f33a60DescriptionAllocator {
    uint32_t capacityAndFlag;
};

// The raw storage of one Description inside a description array's local buffer.
struct Unknown140f33a60DescriptionStorage {
    const char* identifier;
    const char* movementState;
    const char* pInitBuffer;
    uint32_t uiInitBufferSize;
};

// A BSTSmallArray<MovementControllerActiveSetDescription::Description, N>.  src: PC_PDB_2019 (field type)
template <uint32_t N>
class Unknown140f33a60DescriptionArray {
public:
    Unknown140f33a60DescriptionArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        FUN_141b10d00(&base);
    }

    Unknown140f33a60DescriptionAllocator allocator;
    union {
        void* heap;
        Unknown140f33a60DescriptionStorage local[N];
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

    Unknown140f33a60DescriptionArray<8> Arbiters;
    Unknown140f33a60DescriptionArray<32> Agents;
};

class ActiveSetForMotionDrivenControlsWithTweenerActorDescription;

extern ActiveSetForMotionDrivenControlsWithTweenerActorDescription* DAT_145ac6180;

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
class MovementTweenerAgentFixedDelta {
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

// The movement controller set of an actor driven by motion and the player's controls, with a fixed-step tweener.
// src: PC_PDB_2019 ActiveSetForMotionDrivenControlsWithTweenerActorDescription
class ActiveSetForMotionDrivenControlsWithTweenerActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription> {
public:
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription();

    char HandlerInitBuffer[256];
    char PlayerControlsInitBuffer[8];
};

template <>
inline BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::BSTSingletonExplicit()
{
    DAT_145ac6180 = static_cast<ActiveSetForMotionDrivenControlsWithTweenerActorDescription*>(this);
}

// src: PC_PDB_2019 0x140f33a60
ActiveSetForMotionDrivenControlsWithTweenerActorDescription::ActiveSetForMotionDrivenControlsWithTweenerActorDescription()
{
    Unknown140f33a60StringArray handlerAgentOrder;
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    handlerAgentOrder.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    {
        BSPathingStreamSimpleBufferWrite stream(HandlerInitBuffer, sizeof(HandlerInitBuffer));
        WriteHandlers(stream, handlerAgentOrder);
    }
    {
        BSPathingStreamSimpleBufferWrite stream(PlayerControlsInitBuffer, sizeof(PlayerControlsInitBuffer));
        WriteValue(stream, 0u);
    }
    AddArbiter(MovementPathManagerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPlannerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementHandlerArbiter::QClassArbiterType(), DAT_146594918, HandlerInitBuffer);
    AddArbiter(MovementTweenerArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddArbiter(MovementPostUpdateArbiter::QClassArbiterType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementHandlerAgentPlayerControls::QClassAgentType(), DAT_146594918, PlayerControlsInitBuffer);
    AddAgent(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType(), DAT_146594918, DAT_142d479ac);
    AddAgent(MovementTweenerAgentFixedDelta::QClassAgentType(), DAT_146594918, DAT_142d479ac);
}
}   // namespace f4m_140f33a60
