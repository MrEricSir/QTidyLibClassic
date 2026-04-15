// MIT License
//
// Copyright (c) 2026 Eric Gregory <mrericsir@gmail.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include "QTidyNode.h"

#include <tidy.h>
#include <buffio.h>

QTidyNode::QTidyNode() :
    doc(nullptr),
    node(nullptr)
{
}

QTidyNode::QTidyNode(TidyDocHandle doc, TidyNodeHandle node) :
    doc(doc),
    node(node)
{
}

QTidyNode QTidyNode::parent() const
{
    if (!node) {
        return QTidyNode(doc, nullptr);
    }
    return QTidyNode(doc, tidyGetParent(static_cast<TidyNode>(node)));
}

QTidyNode QTidyNode::firstChild() const
{
    if (!node) {
        return QTidyNode(doc, nullptr);
    }
    return QTidyNode(doc, tidyGetChild(static_cast<TidyNode>(node)));
}

QTidyNode QTidyNode::next() const
{
    if (!node) {
        return QTidyNode(doc, nullptr);
    }
    return QTidyNode(doc, tidyGetNext(static_cast<TidyNode>(node)));
}

QTidyNode QTidyNode::prev() const
{
    if (!node) {
        return QTidyNode(doc, nullptr);
    }
    return QTidyNode(doc, tidyGetPrev(static_cast<TidyNode>(node)));
}

QList<QTidyNode> QTidyNode::children() const
{
    QList<QTidyNode> result;
    for (QTidyNode child = firstChild(); child; child = child.next()) {
        result.append(child);
    }
    return result;
}

QTidyNode::NodeType QTidyNode::type() const
{
    if (!node) {
        return Root;
    }
    TidyNodeType t = tidyNodeGetType(static_cast<TidyNode>(node));
    switch (t) {
    case TidyNode_Root:     return Root;
    case TidyNode_DocType:  return DocType;
    case TidyNode_Comment:  return Comment;
    case TidyNode_ProcIns:  return ProcIns;
    case TidyNode_Text:     return Text;
    case TidyNode_Start:    return Start;
    case TidyNode_End:      return End;
    case TidyNode_StartEnd: return StartEnd;
    case TidyNode_CDATA:    return CDATA;
    case TidyNode_Section:  return Section;
    case TidyNode_Asp:      return Asp;
    case TidyNode_Jste:     return Jste;
    case TidyNode_Php:      return Php;
    case TidyNode_XmlDecl:  return XmlDecl;
    default:                return Root;
    }
}

QString QTidyNode::name() const
{
    if (!node) {
        return {};
    }
    const char* n = tidyNodeGetName(static_cast<TidyNode>(node));
    return n ? QString::fromUtf8(n) : QString();
}

int QTidyNode::tagId() const
{
    if (!node) {
        return 0;
    }
    return static_cast<int>(tidyNodeGetId(static_cast<TidyNode>(node)));
}

bool QTidyNode::isText() const
{
    return node && tidyNodeIsText(static_cast<TidyNode>(node));
}

bool QTidyNode::isHeader() const
{
    return node && tidyNodeIsHeader(static_cast<TidyNode>(node));
}

bool QTidyNode::isElement() const
{
    if (!node) {
        return false;
    }
    TidyNodeType t = tidyNodeGetType(static_cast<TidyNode>(node));
    return t == TidyNode_Start || t == TidyNode_StartEnd;
}

bool QTidyNode::hasText() const
{
    return node && doc && tidyNodeHasText(static_cast<TidyDoc>(doc), static_cast<TidyNode>(node));
}

QString QTidyNode::text() const
{
    if (!node || !doc) {
        return {};
    }
    TidyBuffer buf;
    tidyBufInit(&buf);
    if (tidyNodeGetText(static_cast<TidyDoc>(doc), static_cast<TidyNode>(node), &buf) && buf.bp) {
        QString result = QString::fromUtf8(reinterpret_cast<const char*>(buf.bp));
        tidyBufFree(&buf);
        return result;
    }
    tidyBufFree(&buf);
    return {};
}

int QTidyNode::line() const
{
    if (!node) {
        return 0;
    }
    return static_cast<int>(tidyNodeLine(static_cast<TidyNode>(node)));
}

int QTidyNode::column() const
{
    if (!node) {
        return 0;
    }
    return static_cast<int>(tidyNodeColumn(static_cast<TidyNode>(node)));
}

// Element-specific tag checks
bool QTidyNode::isHtml() const   { return node && tidyNodeIsHTML(static_cast<TidyNode>(node)); }
bool QTidyNode::isHead() const   { return node && tidyNodeIsHEAD(static_cast<TidyNode>(node)); }
bool QTidyNode::isBody() const   { return node && tidyNodeIsBODY(static_cast<TidyNode>(node)); }
bool QTidyNode::isP() const      { return node && tidyNodeIsP(static_cast<TidyNode>(node)); }
bool QTidyNode::isDiv() const    { return node && tidyNodeIsDIV(static_cast<TidyNode>(node)); }
bool QTidyNode::isSpan() const   { return node && tidyNodeIsSPAN(static_cast<TidyNode>(node)); }
bool QTidyNode::isA() const      { return node && tidyNodeIsA(static_cast<TidyNode>(node)); }
bool QTidyNode::isImg() const    { return node && tidyNodeIsIMG(static_cast<TidyNode>(node)); }
bool QTidyNode::isTable() const  { return node && tidyNodeIsTABLE(static_cast<TidyNode>(node)); }
bool QTidyNode::isTr() const     { return node && tidyNodeIsTR(static_cast<TidyNode>(node)); }
bool QTidyNode::isTd() const     { return node && tidyNodeIsTD(static_cast<TidyNode>(node)); }
bool QTidyNode::isTh() const     { return node && tidyNodeIsTH(static_cast<TidyNode>(node)); }
bool QTidyNode::isBr() const     { return node && tidyNodeIsBR(static_cast<TidyNode>(node)); }
bool QTidyNode::isHr() const     { return node && tidyNodeIsHR(static_cast<TidyNode>(node)); }
bool QTidyNode::isUl() const     { return node && tidyNodeIsUL(static_cast<TidyNode>(node)); }
bool QTidyNode::isOl() const     { return node && tidyNodeIsOL(static_cast<TidyNode>(node)); }
bool QTidyNode::isLi() const     { return node && tidyNodeIsLI(static_cast<TidyNode>(node)); }
bool QTidyNode::isPre() const    { return node && tidyNodeIsPRE(static_cast<TidyNode>(node)); }
bool QTidyNode::isBlockquote() const { return node && tidyNodeIsBLOCKQUOTE(static_cast<TidyNode>(node)); }
bool QTidyNode::isForm() const   { return node && tidyNodeIsFORM(static_cast<TidyNode>(node)); }
bool QTidyNode::isScript() const { return node && tidyNodeIsSCRIPT(static_cast<TidyNode>(node)); }
bool QTidyNode::isStyle() const  { return node && tidyNodeIsSTYLE(static_cast<TidyNode>(node)); }

// Attributes
QTidyAttribute QTidyNode::firstAttribute() const
{
    if (!node) {
        return QTidyAttribute(nullptr);
    }
    return QTidyAttribute(tidyAttrFirst(static_cast<TidyNode>(node)));
}

QList<QTidyAttribute> QTidyNode::attributes() const
{
    QList<QTidyAttribute> result;
    for (QTidyAttribute a = firstAttribute(); a; a = a.next()) {
        result.append(a);
    }
    return result;
}

QString QTidyNode::attribute(const QString& attrName) const
{
    for (QTidyAttribute a = firstAttribute(); a; a = a.next()) {
        if (a.name() == attrName) {
            return a.value();
        }
    }
    return {};
}

bool QTidyNode::hasAttribute(const QString& attrName) const
{
    for (QTidyAttribute a = firstAttribute(); a; a = a.next()) {
        if (a.name() == attrName) {
            return true;
        }
    }
    return false;
}

bool QTidyNode::isNull() const
{
    return node == nullptr;
}

QTidyNode::operator bool() const
{
    return node != nullptr;
}
