// src/f4staging/f4blk_140280000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x140282210
namespace f4m_140282210 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class IMovementControllerRegisterInterface;
class MovementController;
struct MovementAgent {
    const void* vtable;
    unsigned refCount;
    MovementController* movementController;
};
struct IMovementHandlerAgent {
    const void* vtable;
};
struct MovementHandlerAgent : MovementAgent, IMovementHandlerAgent {};
extern void FUN_1424e8480(MovementHandlerAgent*);
extern const void* const DAT_142c68fa8[];
extern const void* const DAT_142c69020[];

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent {
    struct StateData {
        unsigned flags;
        float vectors[4][3];
        void FUN_140281cb0();
    };
    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned hRefr;
public:
    MovementHandlerAgentAnimationDriven()
    {
        FUN_1424e8480(this);
        MovementAgent::vtable = DAT_142c68fa8;
        IMovementHandlerAgent::vtable = DAT_142c69020;
        State.FUN_140281cb0();
        pRegisterInterface = 0;
        hRefr = 0;
    }
};

template<class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x140282210
MovementAgent* BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>::Create() const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(MovementHandlerAgentAnimationDriven), 0, false);
    return new (storage) MovementHandlerAgentAnimationDriven;
}
}   // namespace f4m_140282210

// @f4 0x140282d90
namespace f4m_140282d90 {
class NiRefObject {
public:
	virtual void Destructor();
	virtual void DeleteThis();
	volatile long m_uiRefCount;

	void DecRefCount() {
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

class TESObjectREFRBase {
public:
	virtual void V0();
	unsigned char raw[0x18];
};

class TESObjectREFR : public TESObjectREFRBase, public NiRefObject {};

template <class T>
class NiPointer {
public:
	T* m_pObject;

	NiPointer() : m_pObject(0) {}
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
	unsigned int bits;
};

template <class T, class Handle>
class BSPointerHandle {
public:
	Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& arHandle, NiPointer<T>& arPointer);
};

namespace AnimationSystemUtils {
	bool IsActiveGraphInTransition(const TESObjectREFR& arRefr);
}

struct MovementInterfaceId;
extern MovementInterfaceId DAT_1465946b8;

struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta {
	float angles[4];
	float translation[4];
	float speed;
};

struct MovementHandlerAgentUpdateDataSmallDelta {
	MovementHandlerUpdateDataSmallDelta& rUpdateData;
	MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class AnimationGraphControl {
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual bool IsControlled() const;
	virtual void V7();
	virtual void SetDriven(bool abDriven);
};

class IMovementControllerRegisterInterface {
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual AnimationGraphControl* QueryInterface(MovementInterfaceId& arId);
};

class MovementDriver {
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual float GetCurrentSpeed();
	virtual void V6();
	virtual void V7();
	virtual void ApplyTranslation(float* apTranslation);
	virtual void WriteOutput(MovementHandlerOutputDataSmallDelta& arOutput);
};

class MovementAgent {
public:
	virtual void V0();
	unsigned int unk08;
	MovementDriver* driver;
};

class IMovementHandlerAgent {
public:
	virtual void V0();
	virtual void V1();
	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

// src: PC_PDB_2019 0x140282d90
class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent {
public:
	struct StateData {
		int state;
	};

	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

	StateData State;
	IMovementControllerRegisterInterface* pRegisterInterface;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRefr;
};

void MovementHandlerAgentGraphDrivenAnimationDriven::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData) {
	AnimationGraphControl* control = pRegisterInterface ? pRegisterInterface->QueryInterface(DAT_1465946b8) : 0;
	if (State.state == 1) {
		NiPointer<TESObjectREFR> sprefr;
		BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRefr, sprefr);
		TESObjectREFR* refr = sprefr.m_pObject;
		struct ReferenceGuard {
			TESObjectREFR& object;
			~ReferenceGuard() { object.DecRefCount(); }
		};
		if (refr) {
			ReferenceGuard reference = { *refr };
			if (!AnimationSystemUtils::IsActiveGraphInTransition(*refr)) {
				if (control) {
					control->SetDriven(true);
					State.state = 2;
				} else {
					State.state = 0;
				}
			}
		}
	}
	driver->WriteOutput(arUpdateData.rOutputDataSoFar);
	arUpdateData.rOutputDataSoFar.speed = driver->GetCurrentSpeed();
	if (!control || !control->IsControlled())
		driver->ApplyTranslation(arUpdateData.rOutputDataSoFar.translation);
}
}   // namespace f4m_140282d90
