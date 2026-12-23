// src/f4staging/f4blk_1423b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423b63e0
namespace f4m_1423b63e0 {
// src: PC_PDB_2019 0x1423b63e0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (constructor, destructor; size)
            class TextFormat
            {
            public:
                TextFormat(MemoryHeap*);
                ~TextFormat();

                uint8_t unknown000[0x50];
            };

            class Allocator;

            // src: PDB 1.10.155 (members, constructor, destructor)
            class ParagraphFormat
            {
            public:
                ParagraphFormat()
                    : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0),
                      RightMargin(0), PresentMask(0)
                {
                }
                ~ParagraphFormat();

                Allocator* pAllocator;
                unsigned int RefCount;
                unsigned int* pTabStops;
                unsigned short BlockIndent;
                short Indent;
                short Leading;
                unsigned short LeftMargin;
                unsigned short RightMargin;
                unsigned short PresentMask;
            };

            // src: PDB 1.10.155 (GetTextAndParagraphFormat)
            class StyledText
            {
            public:
                void GetTextAndParagraphFormat(TextFormat* pdestTextFmt, ParagraphFormat* pdestParaFmt,
                                               unsigned __int64 startPos, unsigned __int64 endPos);
            };

            // src: PDB 1.10.155 (members, GetTextAndParagraphFormat)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                };

                void GetTextAndParagraphFormat(TextFormat* pdestTextFmt, ParagraphFormat* pdestParaFmt,
                                               unsigned __int64 startPos, unsigned __int64 endPos)
                {
                    pDocument->GetTextAndParagraphFormat(pdestTextFmt, pdestParaFmt, startPos, endPos);
                }

                uint8_t unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (slot 0, slot GetHeap)
        class MovieImpl
        {
        public:
            virtual ~MovieImpl();
            virtual void unknownSlot008();
            virtual void unknownSlot010();
            virtual void unknownSlot018();
            virtual void unknownSlot020();
            virtual void unknownSlot028();
            virtual void unknownSlot030();
            virtual void unknownSlot038();
            virtual void unknownSlot040();
            virtual void unknownSlot048();
            virtual void unknownSlot050();
            virtual void unknownSlot058();
            virtual void unknownSlot060();
            virtual void unknownSlot068();
            virtual void unknownSlot070();
            virtual void unknownSlot078();
            virtual void unknownSlot080();
            virtual void unknownSlot088();
            virtual void unknownSlot090();
            virtual void unknownSlot098();
            virtual void unknownSlot0a0();
            virtual void unknownSlot0a8();
            virtual void unknownSlot0b0();
            virtual void unknownSlot0b8();
            virtual void unknownSlot0c0();
            virtual void unknownSlot0c8();
            virtual void unknownSlot0d0();
            virtual void unknownSlot0d8();
            virtual void unknownSlot0e0();
            virtual void unknownSlot0e8();
            virtual void unknownSlot0f0();
            virtual void unknownSlot0f8();
            virtual void unknownSlot100();
            virtual void unknownSlot108();
            virtual void unknownSlot110();
            virtual void unknownSlot118();
            virtual void unknownSlot120();
            virtual void unknownSlot128();
            virtual void unknownSlot130();
            virtual void unknownSlot138();
            virtual void unknownSlot140();
            virtual void unknownSlot148();
            virtual void unknownSlot150();
            virtual void unknownSlot158();
            virtual void unknownSlot160();
            virtual void unknownSlot168();
            virtual void unknownSlot170();
            virtual void unknownSlot178();
            virtual MemoryHeap* GetHeap() const;
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        class DisplayObject
        {
        };

        // src: PDB 1.10.155 (base, member, GetTextAndParagraphFormat)
        class TextField : public DisplayObject
        {
        public:
            void GetTextAndParagraphFormat(Render::Text::TextFormat* pdestTextFmt,
                                           Render::Text::ParagraphFormat* pdestParaFmt, unsigned __int64 startPos,
                                           unsigned __int64 endPos)
            {
                pDocument->GetTextAndParagraphFormat(pdestTextFmt, pdestParaFmt, startPos, endPos);
            }

            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
        };

        namespace AS3
        {
            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator->, operator=, Set, AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }

                SPtr& operator=(const SPtr& other) { return Set(other); }

                SPtr& Set(const SPtr& other)
                {
                    if (&other != this)
                    {
                        other.AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }

                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            class Value;
            class Object;
            class Class;
            class MovieRoot;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, members, GetMovieImpl, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const;

                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
                uint8_t unknown2d8[0xc8];
                SPtr<Class> TextFormatClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, GetMovieImpl)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            };

            inline MovieImpl* ASVM::GetMovieImpl() const
            {
                return pMovieRoot->GetMovieImpl();
            }

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                Traits* pTraits;
            };

            // src: PDB 1.10.155 (base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, SetTextFormat)
                    class TextFormat : public AS3::Object
                    {
                    public:
                        void SetTextFormat(const Render::Text::ParagraphFormat& parafmt, const Render::Text::TextFormat& fmt);
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member)
                    class DisplayObject : public AS3::Object
                    {
                    public:
                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, GetTextField, getTextFormat)
                    class TextField : public fl_display::DisplayObject
                    {
                    public:
                        GFx::TextField* GetTextField() const
                        {
                            return static_cast<GFx::TextField*>(pDispObj.GetPtr());
                        }

                        void getTextFormat(SPtr<TextFormat>& result, long beginIndex, long endIndex);
                    };

                    // a new TextFormat object holding the text and paragraph format of the given character range
                    void TextField::getTextFormat(SPtr<TextFormat>& result, long beginIndex, long endIndex)
                    {
                        if (beginIndex == -1)
                        {
                            beginIndex = 0;
                        }
                        if (endIndex == -1)
                        {
                            endIndex = 0x7fffffff;
                        }
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        SPtr<TextFormat> tfmt;
                        vm.ConstructInstance(tfmt, vm.TextFormatClass.pObject, 0);

                        if (beginIndex <= endIndex)
                        {
                            Render::Text::TextFormat textFmt(vm.GetMovieImpl()->GetHeap());
                            Render::Text::ParagraphFormat paraFmt;
                            GetTextField()->GetTextAndParagraphFormat(&textFmt, &paraFmt, beginIndex, endIndex);

                            tfmt->SetTextFormat(paraFmt, textFmt);
                        }
                        result = tfmt;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423b63e0

// @f4 0x1423b6be0
namespace f4m_1423b6be0 {
extern "C" int isspace(int character);

namespace Scaleform
{
class MemoryHeap;

// src: PC_PDB_2019 0x142124140
class String
{
public:
    void AppendString(const char* text, intptr_t length = -1);
};

// src: PC_PDB_2019 0x142122f90
class StringBuffer
{
public:
    explicit StringBuffer(MemoryHeap* heap);
    ~StringBuffer();
    void AppendString(const char* text, intptr_t length = -1);
    void AppendChar(unsigned long character);

    // src: reasoned names for the string buffer storage and allocation state
    char* pData;
    size_t Size;
    size_t BufferSize;
    size_t GrowSize;
    MemoryHeap* pHeap;
    bool LengthIsSize;
};

namespace GFx
{
// src: PC_PDB_2019 0x1420813c0
struct ASStringNode
{
    const char* pData; // src: reasoned name for the node's character data
};

// src: PC_PDB_2019 0x1423b6be0
class ASConstString
{
public:
    ASStringNode* pNode; // src: reasoned name for the interned string node
};

class ASString : public ASConstString
{
};

namespace AS3
{
// src: PC_PDB_2019 0x142087eb0
class CheckResult
{
    bool Result; // src: reasoned name for the conversion status
};

class Value
{
public:
    CheckResult Convert2String(StringBuffer& result) const;
};

class CSSStringBuilder
{
protected:
    static void processSub(String& dest, const ASString& name, const Value& val);
};
}
}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern const char DAT_142c57af4[];
extern const char DAT_142c4bb83[];
extern const char DAT_142d26914[];

// src: PC_PDB_2019 0x1423b6be0
void Scaleform::GFx::AS3::CSSStringBuilder::processSub(String& dest, const ASString& name, const Value& val)
{
    StringBuffer buff(DAT_146577eb0);
    StringBuffer sval(DAT_146577eb0);

    const char* property = name.pNode->pData;
    if (strcmp(property, "fontFamily") == 0)
        buff.AppendString("font-family");
    else if (strcmp(property, "fontSize") == 0)
        buff.AppendString("font-size");
    else if (strcmp(property, "fontStyle") == 0)
        buff.AppendString("font-style");
    else if (strcmp(property, "fontWeight") == 0)
        buff.AppendString("font-weight");
    else if (strcmp(property, "letterSpacing") == 0)
        buff.AppendString("letter-spacing");
    else if (strcmp(property, "marginLeft") == 0)
        buff.AppendString("margin-left");
    else if (strcmp(property, "marginRight") == 0)
        buff.AppendString("margin-right");
    else if (strcmp(property, "textAlign") == 0)
        buff.AppendString("text-align");
    else if (strcmp(property, "textDecoration") == 0)
        buff.AppendString("text-decoration");
    else if (strcmp(property, "textIndent") == 0)
        buff.AppendString("text-indent");

    else
        buff.AppendString(property);
    buff.AppendString(DAT_142c57af4);
    val.Convert2String(sval);

    bool quote = false;
    for (size_t index = 0; index < sval.Size; ++index)
    {
        if (isspace(sval.pData[index]))
        {
            quote = true;
            break;
        }
    }

    if (!quote)
    {
        buff.AppendString(sval.pData ? sval.pData : DAT_142c4bb83);
    }
    else
    {
        buff.AppendChar('"');
        buff.AppendString(sval.pData ? sval.pData : DAT_142c4bb83, sval.Size);
        buff.AppendChar('"');
    }

    buff.AppendString(DAT_142d26914);
    dest.AppendString(buff.pData ? buff.pData : DAT_142c4bb83);
}
}   // namespace f4m_1423b6be0
