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

#ifndef QTIDYLIBCLASSIC_H
#define QTIDYLIBCLASSIC_H

#include <QString>
#include <QByteArray>
#include <memory>

// Opaque handles - avoids exposing tidy.h to consumers.
// TidyLib defines these as void* via opaque_type().
using TidyDocHandle = void*;
using TidyNodeHandle = void*;
using TidyAttrHandle = void*;

class QTidyNode;

// Enums
enum class DoctypeMode { Omit, Auto, Strict, Loose, User };
enum class DuplicateAttrMode { KeepFirst, KeepLast };

/*!
    \class QTidyLibClassic
    \inmodule QTidyLibClassic
    \brief Qt wrapper for classic TidyLib (2006) HTML processing.

    QTidyLibClassic provides a clean Qt API for converting HTML to well-formed
    XHTML via the classic TidyLib. It handles all buffer management, encoding
    conversion between QString (UTF-16) and TidyLib (UTF-8), and the multi-step
    parse/clean/save pipeline.

    After calling process(), the parsed DOM tree is accessible via root(),
    html(), head(), and body() accessors. The TidyDoc persists until the
    next process() call or until the QTidyLibClassic instance is destroyed.

    For the common case of converting HTML to XHTML with default options, use
    the static toXhtml() convenience methods:

    \code
    QString xhtml = QTidyLibClassic::toXhtml(htmlString);
    \endcode

    For more control, create a QTidyLibClassic instance, configure options, and
    call process():

    \code
    QTidyLibClassic tidy;
    tidy.setBodyOnly(true);
    tidy.setHideComments(true);
    QString result = tidy.process(htmlString);
    \endcode

    \sa toXhtml(), process()
*/
class QTidyLibClassic {
public:
    QTidyLibClassic();
    ~QTidyLibClassic();

    // Move-only (TidyDoc handle is not copyable)
    QTidyLibClassic(QTidyLibClassic&& other) noexcept;
    QTidyLibClassic& operator=(QTidyLibClassic&& other) noexcept;
    QTidyLibClassic(const QTidyLibClassic&) = delete;
    QTidyLibClassic& operator=(const QTidyLibClassic&) = delete;

    // Static convenience
    static QString toXhtml(const QString& html);
    static QString toXhtml(const QByteArray& html);

    // --- Configuration (set before calling process()) ---

    // Original options
    void setXhtmlOutput(bool enabled);         // default: true
    void setForceOutput(bool enabled);         // default: true
    void setIndent(bool enabled);              // default: false
    void setBodyOnly(bool enabled);            // default: false
    void setDropEmptyParagraphs(bool enabled); // default: true
    void setMakeClean(bool enabled);           // default: false
    void setMakeBare(bool enabled);            // default: false
    void setWrapLength(int length);            // default: 0 (no wrapping)
    void setHideComments(bool enabled);        // default: false
    void setWord2000(bool enabled);            // default: false

    // Markup options
    void setHtmlOutput(bool enabled);
    void setXmlOutput(bool enabled);
    void setXmlInput(bool enabled);
    void setXmlDeclaration(bool enabled);
    void setUpperCaseTags(bool enabled);
    void setUpperCaseAttributes(bool enabled);
    void setLogicalEmphasis(bool enabled);
    void setDropProprietaryAttributes(bool enabled);
    void setDropFontTags(bool enabled);
    void setFixComments(bool enabled);
    void setFixUri(bool enabled);
    void setFixBackslash(bool enabled);
    void setLowerLiterals(bool enabled);
    void setHideEndTags(bool enabled);
    void setEncloseBodyText(bool enabled);
    void setEncloseBlockText(bool enabled);
    void setDoctypeMode(DoctypeMode mode);
    void setDoctype(const QString& fpi);
    void setAltText(const QString& text);
    void setDuplicateAttributes(DuplicateAttrMode mode);

    // Pretty-print options
    void setIndentSpaces(int spaces);
    void setTabSize(int size);
    void setBreakBeforeBr(bool enabled);
    void setIndentAttributes(bool enabled);
    void setIndentCdata(bool enabled);
    void setVerticalSpace(bool enabled);
    void setWrapAttributes(bool enabled);
    void setWrapScriptlets(bool enabled);
    void setMark(bool enabled);
    void setLiteralAttributes(bool enabled);
    void setShowMarkup(bool enabled);

    // Encoding options
    void setCharEncoding(const QString& encoding);
    void setInputEncoding(const QString& encoding);
    void setOutputEncoding(const QString& encoding);
    void setNumericEntities(bool enabled);
    void setQuoteMarks(bool enabled);
    void setQuoteNbsp(bool enabled);
    void setQuoteAmpersand(bool enabled);
    void setAsciiChars(bool enabled);
    void setReplaceColor(bool enabled);

    // Cleanup options
    void setJoinClasses(bool enabled);
    void setJoinStyles(bool enabled);
    void setMergeDivs(bool enabled);
    void setEscapeCdata(bool enabled);
    void setCssPrefix(const QString& prefix);

    // Custom tags
    void setInlineTags(const QString& tags);
    void setBlockTags(const QString& tags);
    void setEmptyTags(const QString& tags);
    void setPreTags(const QString& tags);

    // Diagnostics configuration
    void setAccessibilityCheckLevel(int level);
    void setShowWarnings(bool enabled);
    void setShowErrors(int count);

    // --- Processing ---

    QString process(const QString& html);
    QString process(const QByteArray& html);

    // --- Diagnostics from the last process() call ---

    QString errorOutput() const;
    int errorCount() const;
    int warningCount() const;
    bool hasErrors() const;
    int accessWarningCount() const;
    int configErrorCount() const;
    int status() const;
    int detectedHtmlVersion() const;
    bool detectedXhtml() const;
    bool detectedGenericXml() const;
    static QString releaseDate();

    // --- DOM tree accessors (valid after process()) ---

    QTidyNode root() const;
    QTidyNode html() const;
    QTidyNode head() const;
    QTidyNode body() const;

private:
    struct Impl;
    std::unique_ptr<Impl> d;
};

#endif // QTIDYLIBCLASSIC_H
