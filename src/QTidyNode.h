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

#ifndef QTIDYNODE_H
#define QTIDYNODE_H

#include <QString>
#include <QList>
#include "QTidyLibClassic.h"
#include "QTidyAttribute.h"

/*!
    \class QTidyNode
    \inmodule QTidyLibClassic
    \brief Lightweight non-owning handle wrapping a TidyLib DOM node.

    Valid while the parent QTidyLibClassic instance is alive and has not been
    re-processed.
*/
class QTidyNode {
public:
    QTidyNode();

    // Navigation
    QTidyNode parent() const;
    QTidyNode firstChild() const;
    QTidyNode next() const;
    QTidyNode prev() const;
    QList<QTidyNode> children() const;

    // Node info
    enum NodeType {
        Root, DocType, Comment, ProcIns, Text, Start, End,
        StartEnd, CDATA, Section, Asp, Jste, Php, XmlDecl
    };
    NodeType type() const;
    QString name() const;
    int tagId() const;
    bool isText() const;
    bool isHeader() const;
    bool isElement() const;
    bool hasText() const;
    QString text() const;
    int line() const;
    int column() const;

    // Element-specific tag checks
    bool isHtml() const;
    bool isHead() const;
    bool isBody() const;
    bool isP() const;
    bool isDiv() const;
    bool isSpan() const;
    bool isA() const;
    bool isImg() const;
    bool isTable() const;
    bool isTr() const;
    bool isTd() const;
    bool isTh() const;
    bool isBr() const;
    bool isHr() const;
    bool isUl() const;
    bool isOl() const;
    bool isLi() const;
    bool isPre() const;
    bool isBlockquote() const;
    bool isForm() const;
    bool isScript() const;
    bool isStyle() const;

    // Attributes
    QTidyAttribute firstAttribute() const;
    QList<QTidyAttribute> attributes() const;
    QString attribute(const QString& name) const;
    bool hasAttribute(const QString& name) const;

    // Null check
    bool isNull() const;
    explicit operator bool() const;

private:
    friend class QTidyLibClassic;
    QTidyNode(TidyDocHandle doc, TidyNodeHandle node);
    TidyDocHandle doc;
    TidyNodeHandle node;
};

#endif // QTIDYNODE_H
