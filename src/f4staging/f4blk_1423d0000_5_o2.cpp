// src/f4staging/f4blk_1423d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423d5760
namespace f4m_1423d5760 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void FUN_1421aca00(Node*);
void FUN_1420c6890(Number*);
void FUN_1420c6b30(Number*);
Node* FUN_1421abe60(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* FUN_1421ab780(Text* result, const Text& suffix) const;
    Text() {}
    void FUN_1421abb80(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = FUN_1421abe60(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) FUN_1421aca00(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) FUN_1420c6b30(this);
            else FUN_1420c6890(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* FUN_142080d50(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct Rectangle {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Dimensions { double height, width, x, y; };
    Dimensions& Size() {
        return *reinterpret_cast<Dimensions*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void FUN_1423d5760(Text& result);
};

void Rectangle::FUN_1423d5760(Text& result)
{
    Text close = Literal(")");
    Number heightValue(Size().height);
    Formatter* heightFormatter = Format();
    Text heightLabel = Literal("h=");
    Text heightSeparator = Literal(", ");
    Number widthValue(Size().width);
    Formatter* widthFormatter = Format();
    Text widthLabel = Literal("w=");
    Text widthSeparator = Literal(", ");
    Number yValue(Size().y);
    Formatter* yFormatter = Format();
    Text yLabel = Literal("y=");
    Text ySeparator = Literal(", ");
    Number xValue(Size().x);
    Formatter* xFormatter = Format();
    Text xLabel = Literal("(x=");
    Text heightText;
    Text* heightResult = heightFormatter->FUN_142080d50(&heightText, heightValue);
    Text widthText;
    Text* widthResult = widthFormatter->FUN_142080d50(&widthText, widthValue);
    Text yText;
    Text* yResult = yFormatter->FUN_142080d50(&yText, yValue);
    Text xText;
    Text* xResult = xFormatter->FUN_142080d50(&xText, xValue);
    Text xField;
    Text* joined = xLabel.FUN_1421ab780(&xField, *xResult);
    Text afterX;
    joined = joined->FUN_1421ab780(&afterX, ySeparator);
    Text yPrefix;
    joined = joined->FUN_1421ab780(&yPrefix, yLabel);
    Text yField;
    joined = joined->FUN_1421ab780(&yField, *yResult);
    Text afterY;
    joined = joined->FUN_1421ab780(&afterY, widthSeparator);
    Text widthPrefix;
    joined = joined->FUN_1421ab780(&widthPrefix, widthLabel);
    Text widthField;
    joined = joined->FUN_1421ab780(&widthField, *widthResult);
    Text afterWidth;
    joined = joined->FUN_1421ab780(&afterWidth, heightSeparator);
    Text heightPrefix;
    joined = joined->FUN_1421ab780(&heightPrefix, heightLabel);
    Text heightField;
    joined = joined->FUN_1421ab780(&heightField, *heightResult);
    Text complete;
    joined = joined->FUN_1421ab780(&complete, close);
    result.FUN_1421abb80(*joined);
    complete.Release();
    heightField.Release();
    heightPrefix.Release();
    afterWidth.Release();
    widthField.Release();
    widthPrefix.Release();
    afterY.Release();
    yField.Release();
    yPrefix.Release();
    afterX.Release();
    xField.Release();
    xLabel.Release();
    xText.Release();
    xValue.Release();
    ySeparator.Release();
    yLabel.Release();
    yText.Release();
    yValue.Release();
    widthSeparator.Release();
    widthLabel.Release();
    widthText.Release();
    widthValue.Release();
    heightSeparator.Release();
    heightLabel.Release();
    heightText.Release();
    heightValue.Release();
    close.Release();
}
}   // namespace f4m_1423d5760

// @f4 0x1423d5fc0
namespace f4m_1423d5fc0 {
struct Record_1423d5fc0
{
    unsigned char unknown[0x58];
    unsigned __int64 value;
};

void FUN_1423d5fc0(const Record_1423d5fc0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d5fc0

// @f4 0x1423d5fd0
namespace f4m_1423d5fd0 {
struct Self;
struct Result;
void FUN_1423d5ff0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423d5fd0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423d5ff0(self, out);
    return out;
}
}   // namespace f4m_1423d5fd0
