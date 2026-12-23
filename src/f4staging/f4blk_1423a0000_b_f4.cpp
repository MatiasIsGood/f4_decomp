// src/f4staging/f4blk_1423a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x1423abac0
namespace f4m_1423abac0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Text/AS3_Obj_Text_TextFormat.cpp:109-139 (TextFormat constructor) and the alignSet/fontSet/tabStopsSet/targetSet/urlSet and other setter bodies in the same file; RefCountBaseGC/SPtr/Value forms follow verified donor donors/1417626f0.cpp (GFx/AS3/AS3_GC.h, AS3_Value.h) and ASString/ASStringNode forms follow GFx/GFx_ASString.h

namespace Scaleform {

typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef unsigned __int64    UPInt;

namespace GFx {

struct ASStringNode;
class ASStringManager;

struct ASStringNode
{
	const char*         pData;   // 0x0
	ASStringManager*    pManager;   // 0x8
	union
	{
		ASStringNode*   pLower;
		ASStringNode*   pNextAlloc;
	};   // 0x10
	UInt32              RefCount;   // 0x18
	UInt32              HashFlags;   // 0x1c
	unsigned            Size;   // 0x20

	void AddRef()
	{
		RefCount++;
	}
	void Release()
	{
		if (--RefCount == 0)
			ReleaseNode();
	}
	void ReleaseNode();
};

struct ASStringNodeHolder
{
	ASStringNodeHolder(ASStringNode* pnode = NULL) : pNode(pnode) {}
	ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
	ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
	ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
	ASConstString(const ASConstString& src) : ASStringNodeHolder(src) {}
};

class ASString : public ASConstString
{
public:
	explicit ASString(ASStringNode* pnode)
		: ASConstString(pnode)
	{
		pNode->AddRef();
	}
	ASString(const ASString& src)
		: ASConstString(src)
	{
		pNode->AddRef();
	}
	~ASString()
	{
		pNode->Release();
	}
};

class ASStringManager
{
public:
	char pad00[0x68];
	ASStringNode NullStringNode;   // 0x68
	ASStringNode* GetNullStringNode() { return &NullStringNode; }
};

namespace AS3 {

class Object;
class Traits;
class VM;
class Class;
class MovieRoot;

template <typename T> class SPtr;
template <int Stat> class RefCountCollector;

// src: GFx/AS3/AS3_GC.h:65
template <int Stat = 1>
class RefCountBaseGC
{
	friend class RefCountCollector<Stat>;
	template <typename T> friend class SPtr;
public:
	typedef RefCountCollector<Stat> Collector;
	typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
	enum
	{
		Mask_State            = 0x7,
		Shift_State           = 28,
		Flag_DelayedRelease   = 0x0800000,
		Flag_ToBeFinalized    = 0x0400000,
		Mask_RefCount         = 0x03FFFFF
	};
	enum States
	{
		State_InUse     = 0,
		State_InCycle   = 1,
		State_Garbage   = 2,
		State_Root      = 3,
		State_Removed   = 4,
		State_TempInUse = 5
	};
private:
	union
	{
		Collector* _pRCC;
		UPInt      pRCCRaw;
	};
	union
	{
		const RefCountBaseGC* pNext;
		const RefCountBaseGC* pNextRoot;
	};
	union
	{
		const RefCountBaseGC* pPrev;
		const RefCountBaseGC* pPrevRoot;
	};
	mutable UInt32 RefCount;
	unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); } // src: GFx/AS3/AS3_GC.h:174
	bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; } // src: GFx/AS3/AS3_GC.h:270
	void SetState(States c) const
	{
		RefCount = (RefCount & ~(Mask_State << Shift_State)) |
		           (((UInt32)c & Mask_State) << Shift_State);
	} // src: GFx/AS3/AS3_GC.h:308
	void Increment() const { ++RefCount; } // src: GFx/AS3/AS3_GC.h:168
	void AddRef() const
	{
		Increment();
		SetState(State_InUse);
		RefCount &= ~Flag_ToBeFinalized;
	} // src: GFx/AS3/AS3_GC.h:387
	void Release() const
	{
		if (IsRefCntZero())
			return;
		Decrement();
		ReleaseInternal();
	} // src: GFx/AS3/AS3_GC.h:578
	void ReleaseInternal() const; // src: GFx/AS3/AS3_GC.h:625
	virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
	virtual ~RefCountBaseGC() { }
};

typedef RefCountBaseGC<328> GASRefCountBaseType; // src: GFx/AS3/AS3_GC.h:1373, GFx/AS3/Abc/AS3_Abc_Type.h:78 (Mem_Stat = StatMV_VM = 320 + 8)

typedef GASRefCountBaseType GASRefCountBase;

// src: GFx/AS3/Abc/AS3_Abc_Type.h:133
template <typename T>
class SPtr
{
public:
	typedef T       ObjType;
	typedef SPtr<T> SelfType;
	SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
	SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
	~SPtr() { Release(); }
	SelfType& operator = (const SelfType& other) { return Set(other); }
	SelfType& operator = (ObjType* p) { return SetPtr(p); }
	SelfType& SetPtr(ObjType* p)
	{
		if (p != pObject)
		{
			if (p)
				p->AddRef();
			Release();
			pObject = p;
		}
		return *this;
	}
	SelfType& Set(const SelfType& other)
	{
		if (&other != this)
		{
			other.AddRef();
			Release();
			pObject = other.pObject;
		}
		return *this;
	}
	ObjType* operator->() const { return pObject; }
	ObjType& operator*() const { return *pObject; }
	ObjType* GetPtr() const { return pObject; }
	operator ObjType*() const { return pObject; }
private:
	void AddRef() const
	{
		if (pObject)
			pObject->AddRef();
	}
	void Release()
	{
		if (pObject)
		{
			if ((UPInt)pObject & 1)
				pObject = (ObjType*)((UPInt)pObject - 1);
			else
				pObject->Release();
		}
	}
	mutable ObjType* pObject;
};

class StringManager
{
public:
	char pad00[0x208];
	GFx::ASStringManager* pStringManager;   // 0x208
	GFx::ASStringNode* GetNullStringNode() const { return pStringManager->GetNullStringNode(); }
};

class VM
{
	char pad00[0x10];
public:
	StringManager* StringManagerRef;   // 0x10
	StringManager& GetStringManager() const { return *StringManagerRef; }
};

namespace InstanceTraits {

class Traits
{
	char pad00[0x80];
public:
	VM* pVM;   // 0x80
	VM& GetVM() const { return *pVM; }
};

} // namespace InstanceTraits

class Object : public GASRefCountBase
{
public:
	InstanceTraits::Traits* pTraits;   // 0x28
	char pad30[0x40 - 0x30];
protected:
	Object(InstanceTraits::Traits& t);
public:
	VM& GetVM() const { return pTraits->GetVM(); }
	StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
	virtual void ForEachChild_GC(GASRefCountBase::Collector* prcc, GASRefCountBase::GcOp op) const;
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
protected:
	Object(InstanceTraits::Traits& t);
};

class Array : public Object
{
};

}} // namespace Instances::fl

// src: GFx/AS3/AS3_Value.h:250
class Value
{
public:
	typedef double Number;
	enum KindType
	{
		kUndefined = 0,
		kBoolean,
		kInt,
		kUInt,
		kNumber,
		kThunk,
		kMethodInd,
		kVTableInd,
		kInstanceTraits,
		kClassTraits,
		kString,
		kNamespace,
		kObject,
		kClass,
		kFunction,
		kThunkFunction,
		kThunkClosure,
		kVTableIndClosure
	};
	Value() : Flags(kUndefined) { } // src: GFx/AS3/AS3_Value.h:322
	~Value() { Release(); } // src: GFx/AS3/AS3_Value.h:426
	void SetNull() // src: GFx/AS3/AS3_Value.h:730
	{
		Release();
		SetKind(kObject);
		value = (Object*)NULL;
	}
	void Assign(const Value& other); // src: GFx/AS3/AS3_Value.h:496
	void Assign(const GFx::ASString& v); // src: GFx/AS3/AS3_Value.h:604
	Value& operator =(const Value& other) { Assign(other); return *this; } // src: GFx/AS3/AS3_Value.h:641
	Value& operator =(const GFx::ASString& v) { Assign(v); return *this; } // src: GFx/AS3/AS3_Value.h:647
private:
	enum { kindMask = 0x1F, weakRefMask = 0x200 }; // src: GFx/AS3/AS3_Value.h:1155
	static bool IsRefCounted(KindType k) { return k > kClassTraits; } // src: GFx/AS3/AS3_Value.h:1419
	KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); } // src: GFx/AS3/AS3_Value.h:1158
	bool IsRefCounted() const { return IsRefCounted(GetKind()); }
	bool IsWeakRef() const { return (Flags & weakRefMask) != 0; } // src: GFx/AS3/AS3_Value.h:1144
	void Release()
	{
		if (IsRefCounted())
		{
			if (IsWeakRef())
				ReleaseWeakRef();
			else
				ReleaseInternal();
		}
	} // src: GFx/AS3/AS3_Value.h:1549
	void ReleaseInternal(); // src: GFx/AS3/AS3_Value.h:1533
	void ReleaseWeakRef(); // src: GFx/AS3/AS3_Value.h:1536
	void SetKind(KindType v)
	{
		Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
	} // src: GFx/AS3/AS3_Value.h:1576
	union Extra
	{
		Extra() : pWeakProxy(NULL) { } // src: GFx/AS3/AS3_Value.h:1589
		void* pWeakProxy;
	};
	union V1U
	{
		bool VBool;
		int VInt;
		UInt32 VUInt;
		GFx::ASStringNode* VStr;
		Object* VObj;
	};
	union V2U
	{
		Object* VObj;
		const Traits* pTraits;
	};
	struct VStruct
	{
		V1U _1;
		V2U _2;
	};
	union VU
	{
		VU() { } // src: GFx/AS3/AS3_Value.h:1640
		VU(Number v) { VNumber = v; } // src: GFx/AS3/AS3_Value.h:1652
		VU(Object* v) { VS._1.VObj = v; }
		double  VNumber;
		VStruct VS;
	};
	UInt32 Flags;
	Extra  Bonus;
	VU     value;
};

namespace Instances { namespace fl_text {

class TextFormat : public fl::Object
{
protected:
	TextFormat(InstanceTraits::Traits& t);

public:
	virtual void ForEachChild_GC(GASRefCountBase::Collector* prcc, GASRefCountBase::GcOp op) const;
	void AS3Constructor(unsigned argc, const Value* argv);

	void alignSet(const Value& result, const GFx::ASString& value);
	void blockIndentSet(const Value& result, const Value& value);
	void boldSet(const Value& result, const Value& value);
	void bulletSet(const Value& result, const Value& value);
	void colorSet(const Value& result, const Value& valueColour);
	void fontSet(const Value& result, const GFx::ASString& value);
	void indentSet(const Value& result, const Value& value);
	void italicSet(const Value& result, const Value& value);
	void kerningSet(const Value& result, const Value& value);
	void leadingSet(const Value& result, const Value& value);
	void leftMarginSet(const Value& result, const Value& value);
	void letterSpacingSet(const Value& result, const Value& value);
	void rightMarginSet(const Value& result, const Value& value);
	void sizeSet(const Value& result, const Value& value);
	void tabStopsSet(const Value& result, fl::Array* value);
	void targetSet(const Value& result, const GFx::ASString& value);
	void underlineSet(const Value& result, const Value& value);
	void urlSet(const Value& result, const GFx::ASString& value);

	Value                   mAlign;   // 0x40
	Value                   mBlockIndent;   // 0x60
	Value                   mBullet;   // 0x80
	Value                   mBold;   // 0xa0
	Value                   mColor;   // 0xc0
	Value                   mFont;   // 0xe0
	Value                   mItalic;   // 0x100
	Value                   mIndent;   // 0x120
	Value                   mKerning;   // 0x140
	Value                   mLeading;   // 0x160
	Value                   mLeftMargin;   // 0x180
	Value                   mRightMargin;   // 0x1a0
	Value                   mLetterSpacing;   // 0x1c0
	Value                   mSize;   // 0x1e0
	SPtr<fl::Array>         mTabStops;   // 0x200
	Value                   mTarget;   // 0x208
	Value                   mUnderline;   // 0x228
	Value                   mUrl;   // 0x248
};

void TextFormat::alignSet(const Value& result, const GFx::ASString& value)
{
	(void)result;
	mAlign = value;
}
void TextFormat::blockIndentSet(const Value& result, const Value& value)
{
	(void)result;
	mBlockIndent = value;
}
void TextFormat::boldSet(const Value& result, const Value& value)
{
	(void)result;
	mBold = value;
}
void TextFormat::bulletSet(const Value& result, const Value& value)
{
	(void)result;
	mBullet = value;
}
void TextFormat::colorSet(const Value& result, const Value& valueColour)
{
	(void)result;
	mColor = valueColour;
}
void TextFormat::fontSet(const Value& result, const GFx::ASString& value)
{
	(void)result;
	mFont = value;
}
void TextFormat::indentSet(const Value& result, const Value& value)
{
	(void)result;
	mIndent = value;
}
void TextFormat::italicSet(const Value& result, const Value& value)
{
	(void)result;
	mItalic = value;
}
void TextFormat::kerningSet(const Value& result, const Value& value)
{
	(void)result;
	mKerning = value;
}
void TextFormat::leadingSet(const Value& result, const Value& value)
{
	(void)result;
	mLeading = value;
}
void TextFormat::leftMarginSet(const Value& result, const Value& value)
{
	(void)result;
	mLeftMargin = value;
}
void TextFormat::letterSpacingSet(const Value& result, const Value& value)
{
	(void)result;
	mLetterSpacing = value;
}
void TextFormat::rightMarginSet(const Value& result, const Value& value)
{
	(void)result;
	mRightMargin = value;
}
void TextFormat::sizeSet(const Value& result, const Value& value)
{
	(void)result;
	mSize = value;
}
void TextFormat::tabStopsSet(const Value& result, fl::Array* value)
{
	(void)result;
	mTabStops = value;
}
void TextFormat::targetSet(const Value& result, const GFx::ASString& value)
{
	(void)result;
	mTarget = value;
}
void TextFormat::underlineSet(const Value& result, const Value& value)
{
	(void)result;
	mUnderline = value;
}
void TextFormat::urlSet(const Value& result, const GFx::ASString& value)
{
	(void)result;
	mUrl = value;
}

// src: GFx/AS3/Obj/Text/AS3_Obj_Text_TextFormat.cpp:109-139
TextFormat::TextFormat(InstanceTraits::Traits& t)
	: fl::Object(t)
{
	StringManager& sm = GetStringManager();
	const GFx::ASString NullString(sm.GetNullStringNode());
	Value r, n;
	n.SetNull();

	alignSet(r, NullString);
	blockIndentSet(r, n);
	boldSet(r, n);
	bulletSet(r, n);
	colorSet(r, n);
	fontSet(r, NullString);
	indentSet(r, n);
	italicSet(r, n);
	kerningSet(r, n);
	leadingSet(r, n);
	leftMarginSet(r, n);
	letterSpacingSet(r, n);
	rightMarginSet(r, n);
	sizeSet(r, n);
	tabStopsSet(r, NULL);
	targetSet(r, NullString);
	underlineSet(r, n);
	urlSet(r, NullString);
}

}} // namespace Instances::fl_text

} // namespace AS3

}} // namespace Scaleform::GFx
}   // namespace f4m_1423abac0
