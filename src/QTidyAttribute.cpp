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

#include "QTidyAttribute.h"

#include <tidy.h>
#include <buffio.h>

QTidyAttribute::QTidyAttribute() :
    attr(nullptr)
{
}

QTidyAttribute::QTidyAttribute(TidyAttrHandle attr) :
    attr(attr)
{
}

QString QTidyAttribute::name() const
{
    if (!attr) {
        return {};
    }
    const char* n = tidyAttrName(static_cast<TidyAttr>(attr));
    return n ? QString::fromUtf8(n) : QString();
}

QString QTidyAttribute::value() const
{
    if (!attr) {
        return {};
    }
    const char* v = tidyAttrValue(static_cast<TidyAttr>(attr));
    return v ? QString::fromUtf8(v) : QString();
}

int QTidyAttribute::attrId() const
{
    if (!attr) {
        return 0;
    }
    return static_cast<int>(tidyAttrGetId(static_cast<TidyAttr>(attr)));
}

QTidyAttribute QTidyAttribute::next() const
{
    if (!attr) {
        return QTidyAttribute(nullptr);
    }
    return QTidyAttribute(tidyAttrNext(static_cast<TidyAttr>(attr)));
}

bool QTidyAttribute::isHref() const
{
    return attr && tidyAttrIsHREF(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isSrc() const
{
    return attr && tidyAttrIsSRC(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isId() const
{
    return attr && tidyAttrIsID(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isClass() const
{
    return attr && (tidyAttrGetId(static_cast<TidyAttr>(attr)) == TidyAttr_CLASS);
}

bool QTidyAttribute::isStyle() const
{
    return attr && tidyAttrIsSTYLE(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isAlt() const
{
    return attr && tidyAttrIsALT(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isTitle() const
{
    return attr && tidyAttrIsTITLE(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isWidth() const
{
    return attr && tidyAttrIsWIDTH(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isHeight() const
{
    return attr && tidyAttrIsHEIGHT(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isEvent() const
{
    return attr && tidyAttrIsEvent(static_cast<TidyAttr>(attr));
}

bool QTidyAttribute::isNull() const
{
    return attr == nullptr;
}

QTidyAttribute::operator bool() const
{
    return attr != nullptr;
}
