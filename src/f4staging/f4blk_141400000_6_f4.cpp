// src/f4staging/f4blk_141400000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141406840
namespace f4m_141406840 {
class BSFixedString;
void FUN_141b41ca0(BSFixedString* string);

class BSFixedString {
public:
    __forceinline BSFixedString() {
        FUN_141b41ca0(this);
    }
    ~BSFixedString();

    const char* data;
};

namespace BSScript {
    class ErrorMessage;
}
void FUN_14270a120(BSScript::ErrorMessage* message);
void FUN_14270a140(BSScript::ErrorMessage* message);

namespace BSScript {
    class __declspec(novtable) ErrorMessage {
    public:
        __forceinline ErrorMessage() {
            FUN_14270a120(this);
        }
        __forceinline virtual ~ErrorMessage() {
            FUN_14270a140(this);
        }
    };

    namespace Internal {
        template<class T> class CachedErrorMessageImpl : public ErrorMessage {
        public:
            __forceinline CachedErrorMessageImpl(T message) : message(message) {}

            T message;
            BSFixedString cache;
        };
    }

    class IVirtualMachine {
    public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
        virtual void TraceStack(const ErrorMessage& message, uint32_t stackID, uint32_t severity);
    };
}

class ActorValueInfo;

class ActorValueOwner {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual float GetBaseActorValue(ActorValueInfo* info);
};

struct ActorView {
    uint8_t unk00[0x58];
    ActorValueOwner values;
};

// Papyrus native: returns the base value of the actor value, or reports an error.
float FUN_141406840(BSScript::IVirtualMachine* vm, uint32_t stackID, ActorView* actor, ActorValueInfo* info) {
    if (info) {
        return actor->values.GetBaseActorValue(info);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message("Cannot GetBaseValue with None ActorValue");
        vm->TraceStack(message, stackID, 2);
        return 0.0f;
    }
}
}   // namespace f4m_141406840

// @f4 0x1414068f0
namespace f4m_1414068f0 {
// src: PC_PDB_2019 0x1414068f0

class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();

private:
	const char*	m_data;
};

class TESObjectREFR;

namespace BSScript
{
	class ICachedErrorMessage
	{
	public:
		ICachedErrorMessage();
		virtual ~ICachedErrorMessage();
	};

	namespace Internal
	{
		template <typename T>
		class CachedErrorMessageImpl : public ICachedErrorMessage
		{
		public:
			CachedErrorMessageImpl(T aMessage)
				: m_message(aMessage)
			{
			}

		private:
			T				m_message;	// 08
			BSFixedString	m_text;		// 10
		};
	}

	class IVirtualMachine;
}

// The virtual machine's table; only the error report at +0x1e0 is used.  src: reasoned name
struct IVirtualMachineVtbl
{
	char	pad000[0x1e0];
	void	(*ReportError)(void* aThis, BSScript::ICachedErrorMessage* apError, uint32_t auiStackID, int32_t aeSeverity);
};

namespace BSScript
{
	class IVirtualMachine
	{
	public:
		IVirtualMachineVtbl*	vtbl;	// 00
	};
}

class TESObjectREFR
{
public:
	float GetDistanceFromReference(const TESObjectREFR* apOther, bool abA, bool abB) const;
};

namespace GameScript
{
	namespace
	{
		float mem_ObjectReference_GetDistance(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, TESObjectREFR* apSelf, TESObjectREFR* arg1)
		{
			if (arg1) {
				return apSelf->GetDistanceFromReference(arg1, true, false);
			} else {
				BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot calculate distance between and object and None");
				apVM->vtbl->ReportError(apVM, &error, auiStackID, 2);
				return 3.402823466e+38f;
			}
		}
	}
}
}   // namespace f4m_1414068f0
