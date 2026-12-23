// src/f4staging/f4blk_142410000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424152d0
namespace f4m_1424152d0 {
namespace Scaleform {
namespace GFx {
	class ASStringNode {
	public:
		char pad00[0x18];
		int RefCount;          // 0x18
		void ReleaseNode();
		void Release() { if (--RefCount == 0) ReleaseNode(); }
	};

	class ASString {
	public:
		ASString(const ASString&);
		~ASString() { pNode->Release(); }
		void operator=(const char* src);
		ASStringNode* pNode;
	};

namespace AS3 {
	class VM {
	public:
		enum ErrorID { eNullArgumentError = 1507 };

		class Error {
		public:
			Error(ErrorID id, VM& vm);
			int ID;
			ASString Message;
		};
	};

	struct Traits_1424152d0 {
		char pad00[0x80];
		VM* pVM;                    // 0x80
	};

	class Class {
	public:
		char pad00[0x28];
		Traits_1424152d0* pTraits;  // 0x28
		char pad30[0x20];

		VM& GetVM() const { return *pTraits->pVM; }
	};

	struct TextFormatInfo_1424152d0 { char pad[0x149]; unsigned char flags; };
	struct TextFieldInfo1_1424152d0 { char pad[0xe0]; TextFormatInfo_1424152d0* pInfo; };

namespace Instances {
namespace fl_text {
	class TextField {
	public:
		char pad00[0x60];
		TextFieldInfo1_1424152d0* pDispObj;  // 0x60
	};
}
}

namespace Classes {
namespace fl_gfx {
	class TextFieldEx : public Class {
	public:
		const char* VALIGN_NONE;
		const char* VALIGN_TOP;
		const char* VALIGN_CENTER;
		const char* VALIGN_BOTTOM;
		const char* TEXTAUTOSZ_NONE;
		const char* TEXTAUTOSZ_SHRINK;
		const char* TEXTAUTOSZ_FIT;
		const char* VAUTOSIZE_NONE;
		const char* VAUTOSIZE_TOP;
		const char* VAUTOSIZE_CENTER;
		const char* VAUTOSIZE_BOTTOM;

		void getTextAutoSize(ASString& result, Instances::fl_text::TextField* textField);
	};
}
}
}
}
}

void FUN_1420d83e0(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err); // VM::ThrowError

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_gfx {
	// src: PC_PDB_2019 0x1424152d0
	void TextFieldEx::getTextAutoSize(ASString& result, Instances::fl_text::TextField* textField)
	{
		if (!textField) {
			VM& vm = GetVM();
			FUN_1420d83e0(&vm, VM::Error(VM::eNullArgumentError, vm));
			return;
		}
		switch ((textField->pDispObj->pInfo->flags >> 4) & 3) {
		case 1:
			result = "shrink";
			break;
		case 2:
			result = "fit";
			break;
		default:
			result = "none";
			break;
		}
	}
}
}
}
}
}
}   // namespace f4m_1424152d0

// @f4 0x142415d50
namespace f4m_142415d50 {
namespace Scaleform {

class MemoryHeap {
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
    virtual void Free(void* block);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class RefCountNTSImpl {
public:
    void* vftable;
    mutable int32_t RefCount;

    void AddRef() const {
        ++RefCount;
    }

    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }

    operator T*() const { return pObject; }
};

struct WeakPtrProxy {
    int32_t RefCount;
    int32_t Pad04;
    RefCountNTSImpl* pObject;

    void Release() {
        if (--RefCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

template <class T>
class WeakPtr {
public:
    mutable WeakPtrProxy* pProxy;

    T* GetObjectAddRef() const {
        T* pobj = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                pobj = static_cast<T*>(pProxy->pObject);
                int32_t count = pobj->RefCount;
                if (count == 0) {
                    pobj = 0;
                } else {
                    pobj->RefCount = count + 1;
                }
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return pobj;
    }

    Ptr<T> GetPtr() const {
        T* pobj = GetObjectAddRef();
        Ptr<T> res(pobj);
        if (pobj) {
            pobj->Release();
        }
        return res;
    }
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
};

enum FocusMovedType {
    GFx_FocusMovedByAS = 3
};

struct FocusGroupDescr {
    WeakPtr<InteractiveObject> LastFocused;
    uint64_t f08, f10, f18, f20, f28, f30, f38, f40, f48, f50, f58;
};

class MovieImpl {
public:
    uint8_t headerData[0x2978];
    FocusGroupDescr FocusGroups[15];
    uint8_t postGroupData[0x3c];
    uint8_t FocusGroupsMap[256];

    Ptr<InteractiveObject> GetFocusedCharacter(unsigned int controllerIdx) {
        return FocusGroups[FocusGroupsMap[controllerIdx]].LastFocused.GetPtr();
    }

    void SetKeyboardFocusTo(InteractiveObject* pcharacter, unsigned int controllerIdx, FocusMovedType fmt);
};

namespace AS3 {

class Value;

class MovieRoot {
public:
    uint64_t f00;
    uint64_t f08;
    MovieImpl* pMovieImpl;
};

class ASVM {
public:
    uint8_t vmState[0x2d0];
    MovieRoot* pMovieRoot;

    MovieImpl* GetMovieImpl() const {
        return pMovieRoot->pMovieImpl;
    }
};

class Traits {
public:
    uint8_t traitsState[0x80];
    ASVM* pVM;
};

class Class {
public:
    uint64_t f00, f08, f10, f18, f20;
    Traits* pTraits;

    ASVM& GetVM() const {
        return *pTraits->pVM;
    }
};

namespace Instances {
namespace fl_display {

class InteractiveObject {
public:
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48, f50, f58;
    GFx::InteractiveObject* pDispObj;
};

} // namespace fl_display
} // namespace Instances

namespace Classes {
namespace fl_gfx {

class FocusManager : public Class {
public:
    void setFocus(const Value& result, Instances::fl_display::InteractiveObject* obj, unsigned long controllerIdx);
};

// src: PC_PDB_2019 0x142415d50
void FocusManager::setFocus(const Value&, Instances::fl_display::InteractiveObject* obj, unsigned long controllerIdx)
{
    ASVM& vm = GetVM();
    Ptr<GFx::InteractiveObject> pnewFocus;
    if (obj) {
        pnewFocus = obj->pDispObj;
    }
    Ptr<GFx::InteractiveObject> poldFocus = vm.GetMovieImpl()->GetFocusedCharacter(controllerIdx);
    if (poldFocus != pnewFocus) {
        vm.GetMovieImpl()->SetKeyboardFocusTo(pnewFocus, controllerIdx, GFx::GFx_FocusMovedByAS);
    }
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142415d50
