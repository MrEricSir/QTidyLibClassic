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

#ifndef QTIDYATTRIBUTE_H
#define QTIDYATTRIBUTE_H

#include <QString>
#include "QTidyLibClassic.h"

/*!
    \class QTidyAttribute
    \inmodule QTidyLibClassic
    \brief Lightweight non-owning handle wrapping a TidyLib attribute.

    Valid while the parent QTidyLibClassic instance is alive and has not been
    re-processed.
*/
class QTidyAttribute {
public:
    QTidyAttribute();

    QString name() const;
    QString value() const;
    int attrId() const;
    QTidyAttribute next() const;

    // Common attribute checks
    bool isHref() const;
    bool isSrc() const;
    bool isId() const;
    bool isClass() const;
    bool isStyle() const;
    bool isAlt() const;
    bool isTitle() const;
    bool isWidth() const;
    bool isHeight() const;
    bool isEvent() const;

    bool isNull() const;
    explicit operator bool() const;

private:
    friend class QTidyNode;
    explicit QTidyAttribute(TidyAttrHandle attr);
    TidyAttrHandle attr;
};

#endif // QTIDYATTRIBUTE_H
