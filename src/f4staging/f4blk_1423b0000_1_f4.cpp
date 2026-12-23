// src/f4staging/f4blk_1423b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

// @f4 0x1423b1af0
namespace f4m_1423b1af0 {
// src: PC_PDB_2019 0x1423b1af0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, member, method and enumerator names, layouts, virtual slots)
// src: PC_PDB_2019 0x1423b6be0 (processSub, its parameter and local names)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    };

    // src: PDB 1.10.155 (AppendString, operator+=)
    class String
    {
    public:
        void AppendString(const char* text, __int64 length = -1);

        void operator+=(const char* text) { AppendString(text); }
    };

    // src: PDB 1.10.155 (members, constructor, destructor, ToCStr, GetSize, AppendChar, AppendString, the operator+=
    // forms, operator[])
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* heap = Memory::GetGlobalHeap());
        ~StringBuffer();

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetSize() const { return Size; }

        void AppendChar(unsigned long character);
        void AppendString(const char* text, __int64 length = -1);

        void operator+=(const StringBuffer& other) { AppendString(other.ToCStr(), other.GetSize()); }
        void operator+=(const char* text) { AppendString(text); }
        void operator+=(char character) { AppendChar(character); }

        const char& operator[](unsigned __int64 position) const { return pData[position]; }

    private:
        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member, AddRef, Release)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, constructor, destructor, ToCStr, the comparison with text)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }

            bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (member, the constructor from a number, Get)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long position) : Index(position) {}

                unsigned long Get() const { return Index; }

            private:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, members, the kinds and masks, constructor, destructor, IsString, AsString,
            // Convert2String, Release and the helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9,
                    kString = 10
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                ASString AsString() const { return ASString(value.VS._1.VStr); }

                CheckResult Convert2String(StringBuffer& result) const;

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (the destructor in slot 1); the other slots this function does not call are named by
            // their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base, virtual slots 15 to 17); the slots this function does not call are named by
            // their vtable offsets
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void unknown060();
                virtual void unknown068();
                virtual void unknown070();
                virtual void GetNextPropertyName(Value& result, GlobalSlotIndex position) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex position) const;
                virtual void GetNextPropertyValue(Value& result, GlobalSlotIndex position);
            };

            // A style sheet's helper that writes the properties of a style object out as CSS text.
            class CSSStringBuilder
            {
            public:
                static void Process(String& dest, Object* pobj);

            protected:
                // One property as a CSS declaration: the ActionScript name turned into its CSS name, a colon, the
                // value as text (in double quotes when it holds white space) and a semicolon.
                static void processSub(String& dest, const ASString& name, const Value& val)
                {
                    StringBuffer buff, sval;

                    if (name == "fontFamily")
                        buff += "font-family";
                    else if (name == "fontSize")
                        buff += "font-size";
                    else if (name == "fontStyle")
                        buff += "font-style";
                    else if (name == "fontWeight")
                        buff += "font-weight";
                    else if (name == "letterSpacing")
                        buff += "letter-spacing";
                    else if (name == "marginLeft")
                        buff += "margin-left";
                    else if (name == "marginRight")
                        buff += "margin-right";
                    else if (name == "textAlign")
                        buff += "text-align";
                    else if (name == "textDecoration")
                        buff += "text-decoration";
                    else if (name == "textIndent")
                        buff += "text-indent";
                    else
                        buff += name.ToCStr();
                    buff += ":";

                    val.Convert2String(sval).DoNotCheck();

                    bool quoted = false;
                    for (unsigned __int64 position = 0; position < sval.GetSize(); position++)
                    {
                        if (isspace(sval[position]))
                        {
                            quoted = true;
                            break;
                        }
                    }

                    if (quoted)
                    {
                        buff += '"';
                        buff += sval;
                        buff += '"';
                    }
                    else
                    {
                        buff += sval.ToCStr();
                    }

                    buff += ";";

                    dest += buff.ToCStr();
                }
            };

            // Every dynamic property of pobj whose name is a string, with its value, added to dest as a CSS
            // declaration.
            void CSSStringBuilder::Process(String& dest, Object* pobj)
            {
                GlobalSlotIndex slot(0);
                while ((slot = pobj->GetNextDynPropIndex(slot)).Get())
                {
                    Value name, value;
                    pobj->GetNextPropertyName(name, slot);
                    pobj->GetNextPropertyValue(value, slot);
                    if (name.IsString())
                    {
                        processSub(dest, name.AsString(), value);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423b1af0

// @f4 0x1423b1c30
namespace f4m_1423b1c30 {
// src: PC_PDB_2019 0x1423b1c30 (function name, parameter and local names)
// src: PC_PDB_2019 0x1423b6e70 (processSub, its parameter names and its locals buff and temp)
// src: PDB 1.10.155 (class, struct, union, member, method and enumerator names, layouts, virtual slots)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    };

    // src: PDB 1.10.155 (SFstrtod, SFstrtol, SFstrncmp)
    double SFstrtod(const char* text, char** end);

    inline long SFstrtol(const char* text, char** end, int base) { return strtol(text, end, base); }

    inline int SFstrncmp(const char* first, const char* second, unsigned __int64 count)
    {
        return strncmp(first, second, count);
    }

    // src: PDB 1.10.155 (members, constructor, destructor, ToCStr, GetSize)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* heap = Memory::GetGlobalHeap());
        ~StringBuffer();

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetSize() const { return Size; }

    private:
        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, constructor, destructor, the comparison with text)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (member, the constructor from a number, Get)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long position) : Index(position) {}

                unsigned long Get() const { return Index; }

            private:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, members, the kinds and masks, constructor, destructor, IsString, AsString,
            // Convert2String, Assign, operator=, SetUInt32, SetBool, SetNumber, SetKind, Release and the helpers it
            // calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kUInt = 3,
                    kNumber = 4,
                    kClassTraits = 9,
                    kString = 10
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VS._1.VBool = flag; }
                    VU(unsigned long number) { VS._1.VUInt = number; }
                    VU(double number) { VNumber = number; }

                    double VNumber;
                    VStruct VS;
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                Value& operator=(const Value& source)
                {
                    Assign(source);
                    return *this;
                }

                void Assign(const Value& source);

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                ASString AsString() const { return ASString(value.VS._1.VStr); }

                CheckResult Convert2String(StringBuffer& result) const;

                void SetUInt32(unsigned long number)
                {
                    Release();
                    SetKind(kUInt);
                    value = number;
                }

                void SetBool(bool flag)
                {
                    Release();
                    SetKind(kBoolean);
                    value = flag;
                }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (the destructor in slot 1); the other slots this function does not call are named by
            // their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base, virtual slots 15 to 17); the slots this function does not call are named by
            // their vtable offsets
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void unknown060();
                virtual void unknown068();
                virtual void unknown070();
                virtual void GetNextPropertyName(Value& result, GlobalSlotIndex position) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex position) const;
                virtual void GetNextPropertyValue(Value& result, GlobalSlotIndex position);
            };

            namespace Instances
            {
                namespace fl_text
                {
                    // src: PDB 1.10.155 (members); the base class's range is a gap here
                    class TextFormat
                    {
                    public:
                        uint8_t unknown000[0x40];
                        Value mAlign;
                        uint8_t unknown060[0x40];
                        Value mBold;
                        Value mColor;
                        Value mFont;
                        Value mItalic;
                        Value mIndent;
                        Value mKerning;
                        Value mLeading;
                        Value mLeftMargin;
                        Value mRightMargin;
                        Value mLetterSpacing;
                        Value mSize;
                        uint8_t unknown200[0x28];
                        Value mUnderline;
                    };
                }
            }

            // A style sheet's helper that sets the properties of a TextFormat from a style object.
            class CSSTextFormatLoader
            {
            public:
                static void Process(Instances::fl_text::TextFormat* tf, Object* pobj);

            protected:
                // One style property put into tf: the value, read as text, sets the TextFormat property of the same
                // meaning (display is not supported).
                static void processSub(Instances::fl_text::TextFormat* tf, const ASString& name, const Value& val)
                {
                    StringBuffer buff;
                    val.Convert2String(buff).DoNotCheck();
                    const char* text = buff.ToCStr();
                    char* temp = NULL;
                    unsigned __int64 length = buff.GetSize();

                    if (name == "color")
                    {
                        // "#rrggbb"
                        unsigned long colour = SFstrtol(text + 1, &temp, 16);
                        tf->mColor.SetUInt32(colour);
                    }
                    else if (name == "display")
                    {
                        // not supported
                    }
                    else if (name == "fontFamily")
                    {
                        tf->mFont = val;
                    }
                    else if (name == "fontSize")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mSize.SetNumber(number);
                    }
                    else if (name == "fontStyle")
                    {
                        if (!SFstrncmp("normal", text, (length < 4) ? length : 4))
                            tf->mItalic.SetBool(false);
                        else if (!SFstrncmp("italic", text, (length < 9) ? length : 9))
                            tf->mItalic.SetBool(true);
                    }
                    else if (name == "fontWeight")
                    {
                        if (!SFstrncmp("normal", text, (length < 6) ? length : 6))
                            tf->mBold.SetBool(false);
                        else if (!SFstrncmp("bold", text, (length < 4) ? length : 4))
                            tf->mBold.SetBool(true);
                    }
                    else if (name == "kerning")
                    {
                        if (!SFstrncmp("false", text, (length < 5) ? length : 5))
                            tf->mKerning.SetBool(false);
                        else if (!SFstrncmp("true", text, (length < 4) ? length : 4))
                            tf->mKerning.SetBool(true);
                    }
                    else if (name == "leading")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mLeading.SetNumber(number);
                    }
                    else if (name == "letterSpacing")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mLetterSpacing.SetNumber(number);
                    }
                    else if (name == "marginLeft")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mLeftMargin.SetNumber(number);
                    }
                    else if (name == "marginRight")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mRightMargin.SetNumber(number);
                    }
                    else if (name == "textAlign")
                    {
                        tf->mAlign = val;
                    }
                    else if (name == "textDecoration")
                    {
                        if (!SFstrncmp("none", text, (length < 4) ? length : 4))
                            tf->mUnderline.SetBool(false);
                        else if (!SFstrncmp("underline", text, (length < 9) ? length : 9))
                            tf->mUnderline.SetBool(true);
                    }
                    else if (name == "textIndent")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mIndent.SetNumber(number);
                    }
                }
            };

            // Every dynamic property of pobj whose name is a string, with its value, set on tf.
            void CSSTextFormatLoader::Process(Instances::fl_text::TextFormat* tf, Object* pobj)
            {
                GlobalSlotIndex slot(0);
                while ((slot = pobj->GetNextDynPropIndex(slot)).Get())
                {
                    Value name, value;
                    pobj->GetNextPropertyName(name, slot);
                    pobj->GetNextPropertyValue(value, slot);
                    if (name.IsString())
                    {
                        processSub(tf, name.AsString(), value);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423b1c30
