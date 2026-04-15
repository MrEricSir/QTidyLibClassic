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

#include "QTidyLibClassic.h"
#include "QTidyNode.h"
#include "QTidyLibClassicLogging.h"

#include <tidy.h>
#include <buffio.h>

namespace {

struct TidyDocDeleter {
    void operator()(TidyDoc doc) const {
        if (doc) {
            tidyRelease(doc);
        }
    }
};
using TidyDocPtr = std::unique_ptr<std::remove_pointer<TidyDoc>::type, TidyDocDeleter>;

} // anonymous namespace

// Private implementation
struct QTidyLibClassic::Impl {
    // Persisted TidyDoc for DOM access after process()
    TidyDocPtr tdoc;

    // Original options
    bool xhtmlOutput = true;
    bool forceOutput = true;
    bool indent = false;
    bool bodyOnly = false;
    bool dropEmptyParagraphs = true;
    bool makeClean = false;
    bool makeBare = false;
    int wrapLength = -1; // -1 = use TidyLib default
    bool hideComments = false;
    bool word2000 = false;

    // Expanded markup options (use -1/empty to indicate "not set")
    int htmlOutput = -1;
    int xmlOutput = -1;
    int xmlInput = -1;
    int xmlDeclaration = -1;
    int upperCaseTags = -1;
    int upperCaseAttributes = -1;
    int logicalEmphasis = -1;
    int dropProprietaryAttributes = -1;
    int dropFontTags = -1;
    int fixComments = -1;
    int fixUri = -1;
    int fixBackslash = -1;
    int lowerLiterals = -1;
    int hideEndTags = -1;
    int encloseBodyText = -1;
    int encloseBlockText = -1;
    int doctypeMode = -1;
    QString doctype;
    QString altText;
    int duplicateAttributes = -1;

    // Pretty-print options
    int indentSpaces = -1;
    int tabSize = -1;
    int breakBeforeBr = -1;
    int indentAttributes = -1;
    int indentCdata = -1;
    int verticalSpace = -1;
    int wrapAttributes = -1;
    int wrapScriptlets = -1;
    int mark = -1;
    int literalAttributes = -1;
    int showMarkup = -1;

    // Encoding options
    QString charEncoding;
    QString inputEncoding;
    QString outputEncoding;
    int numericEntities = -1;
    int quoteMarks = -1;
    int quoteNbsp = -1;
    int quoteAmpersand = -1;
    int asciiChars = -1;
    int replaceColor = -1;

    // Cleanup options
    int joinClasses = -1;
    int joinStyles = -1;
    int mergeDivs = -1;
    int escapeCdata = -1;
    QString cssPrefix;

    // Custom tags
    QString inlineTags;
    QString blockTags;
    QString emptyTags;
    QString preTags;

    // Diagnostics configuration
    int accessibilityCheckLevel = -1;
    int showWarnings = -1;
    int showErrors = -1;

    // Diagnostics from last process() call
    QString lastErrorOutput;
    int lastErrorCount = 0;
    int lastWarningCount = 0;

    // Helper to set a bool option, returns false on failure
    bool setBoolOpt(TidyDoc doc, TidyOptionId opt, int value) {
        if (value < 0) {
            return true; // not set, skip
        }
        return tidyOptSetBool(doc, opt, value ? yes : no);
    }

    // Helper to set an int option, returns false on failure
    bool setIntOpt(TidyDoc doc, TidyOptionId opt, int value) {
        if (value < 0) {
            return true; // not set, skip
        }
        return tidyOptSetInt(doc, opt, static_cast<ulong>(value));
    }

    // Helper to set a string option, returns false on failure
    bool setStrOpt(TidyDoc doc, TidyOptionId opt, const QString& value) {
        if (value.isNull()) {
            return true; // not set, skip
        }
        return tidyOptSetValue(doc, opt, value.toUtf8().constData());
    }
};

QTidyLibClassic::QTidyLibClassic() :
    d(std::make_unique<Impl>())
{
}

QTidyLibClassic::~QTidyLibClassic() = default;

QTidyLibClassic::QTidyLibClassic(QTidyLibClassic&& other) noexcept = default;
QTidyLibClassic& QTidyLibClassic::operator=(QTidyLibClassic&& other) noexcept = default;

QString QTidyLibClassic::toXhtml(const QString& html)
{
    QTidyLibClassic lib;
    return lib.process(html);
}

QString QTidyLibClassic::toXhtml(const QByteArray& html)
{
    QTidyLibClassic lib;
    return lib.process(html);
}

// Original setters
void QTidyLibClassic::setXhtmlOutput(bool enabled)          { d->xhtmlOutput = enabled; }
void QTidyLibClassic::setForceOutput(bool enabled)           { d->forceOutput = enabled; }
void QTidyLibClassic::setIndent(bool enabled)                { d->indent = enabled; }
void QTidyLibClassic::setBodyOnly(bool enabled)              { d->bodyOnly = enabled; }
void QTidyLibClassic::setDropEmptyParagraphs(bool enabled)   { d->dropEmptyParagraphs = enabled; }
void QTidyLibClassic::setMakeClean(bool enabled)             { d->makeClean = enabled; }
void QTidyLibClassic::setMakeBare(bool enabled)              { d->makeBare = enabled; }
void QTidyLibClassic::setWrapLength(int length)              { d->wrapLength = length; }
void QTidyLibClassic::setHideComments(bool enabled)          { d->hideComments = enabled; }
void QTidyLibClassic::setWord2000(bool enabled)              { d->word2000 = enabled; }

// Markup options
void QTidyLibClassic::setHtmlOutput(bool enabled)            { d->htmlOutput = enabled ? 1 : 0; }
void QTidyLibClassic::setXmlOutput(bool enabled)             { d->xmlOutput = enabled ? 1 : 0; }
void QTidyLibClassic::setXmlInput(bool enabled)              { d->xmlInput = enabled ? 1 : 0; }
void QTidyLibClassic::setXmlDeclaration(bool enabled)        { d->xmlDeclaration = enabled ? 1 : 0; }
void QTidyLibClassic::setUpperCaseTags(bool enabled)         { d->upperCaseTags = enabled ? 1 : 0; }
void QTidyLibClassic::setUpperCaseAttributes(bool enabled)   { d->upperCaseAttributes = enabled ? 1 : 0; }
void QTidyLibClassic::setLogicalEmphasis(bool enabled)       { d->logicalEmphasis = enabled ? 1 : 0; }
void QTidyLibClassic::setDropProprietaryAttributes(bool enabled) { d->dropProprietaryAttributes = enabled ? 1 : 0; }
void QTidyLibClassic::setDropFontTags(bool enabled)          { d->dropFontTags = enabled ? 1 : 0; }
void QTidyLibClassic::setFixComments(bool enabled)           { d->fixComments = enabled ? 1 : 0; }
void QTidyLibClassic::setFixUri(bool enabled)                { d->fixUri = enabled ? 1 : 0; }
void QTidyLibClassic::setFixBackslash(bool enabled)          { d->fixBackslash = enabled ? 1 : 0; }
void QTidyLibClassic::setLowerLiterals(bool enabled)         { d->lowerLiterals = enabled ? 1 : 0; }
void QTidyLibClassic::setHideEndTags(bool enabled)           { d->hideEndTags = enabled ? 1 : 0; }
void QTidyLibClassic::setEncloseBodyText(bool enabled)       { d->encloseBodyText = enabled ? 1 : 0; }
void QTidyLibClassic::setEncloseBlockText(bool enabled)      { d->encloseBlockText = enabled ? 1 : 0; }

void QTidyLibClassic::setDoctypeMode(DoctypeMode mode)
{
    switch (mode) {
    case DoctypeMode::Omit:   d->doctypeMode = TidyDoctypeOmit; break;
    case DoctypeMode::Auto:   d->doctypeMode = TidyDoctypeAuto; break;
    case DoctypeMode::Strict: d->doctypeMode = TidyDoctypeStrict; break;
    case DoctypeMode::Loose:  d->doctypeMode = TidyDoctypeLoose; break;
    case DoctypeMode::User:   d->doctypeMode = TidyDoctypeUser; break;
    }
}

void QTidyLibClassic::setDoctype(const QString& fpi)                 { d->doctype = fpi; }
void QTidyLibClassic::setAltText(const QString& text)                { d->altText = text; }
void QTidyLibClassic::setDuplicateAttributes(DuplicateAttrMode mode) { d->duplicateAttributes = (mode == DuplicateAttrMode::KeepLast) ? TidyKeepLast : TidyKeepFirst; }

// Pretty-print options
void QTidyLibClassic::setIndentSpaces(int spaces)            { d->indentSpaces = spaces; }
void QTidyLibClassic::setTabSize(int size)                   { d->tabSize = size; }
void QTidyLibClassic::setBreakBeforeBr(bool enabled)         { d->breakBeforeBr = enabled ? 1 : 0; }
void QTidyLibClassic::setIndentAttributes(bool enabled)      { d->indentAttributes = enabled ? 1 : 0; }
void QTidyLibClassic::setIndentCdata(bool enabled)           { d->indentCdata = enabled ? 1 : 0; }
void QTidyLibClassic::setVerticalSpace(bool enabled)         { d->verticalSpace = enabled ? 1 : 0; }
void QTidyLibClassic::setWrapAttributes(bool enabled)        { d->wrapAttributes = enabled ? 1 : 0; }
void QTidyLibClassic::setWrapScriptlets(bool enabled)        { d->wrapScriptlets = enabled ? 1 : 0; }
void QTidyLibClassic::setMark(bool enabled)                  { d->mark = enabled ? 1 : 0; }
void QTidyLibClassic::setLiteralAttributes(bool enabled)     { d->literalAttributes = enabled ? 1 : 0; }
void QTidyLibClassic::setShowMarkup(bool enabled)            { d->showMarkup = enabled ? 1 : 0; }

// Encoding options
void QTidyLibClassic::setCharEncoding(const QString& encoding)   { d->charEncoding = encoding; }
void QTidyLibClassic::setInputEncoding(const QString& encoding)  { d->inputEncoding = encoding; }
void QTidyLibClassic::setOutputEncoding(const QString& encoding) { d->outputEncoding = encoding; }
void QTidyLibClassic::setNumericEntities(bool enabled)       { d->numericEntities = enabled ? 1 : 0; }
void QTidyLibClassic::setQuoteMarks(bool enabled)            { d->quoteMarks = enabled ? 1 : 0; }
void QTidyLibClassic::setQuoteNbsp(bool enabled)             { d->quoteNbsp = enabled ? 1 : 0; }
void QTidyLibClassic::setQuoteAmpersand(bool enabled)        { d->quoteAmpersand = enabled ? 1 : 0; }
void QTidyLibClassic::setAsciiChars(bool enabled)            { d->asciiChars = enabled ? 1 : 0; }
void QTidyLibClassic::setReplaceColor(bool enabled)          { d->replaceColor = enabled ? 1 : 0; }

// Cleanup options
void QTidyLibClassic::setJoinClasses(bool enabled)           { d->joinClasses = enabled ? 1 : 0; }
void QTidyLibClassic::setJoinStyles(bool enabled)            { d->joinStyles = enabled ? 1 : 0; }
void QTidyLibClassic::setMergeDivs(bool enabled)             { d->mergeDivs = enabled ? 1 : 0; }
void QTidyLibClassic::setEscapeCdata(bool enabled)           { d->escapeCdata = enabled ? 1 : 0; }
void QTidyLibClassic::setCssPrefix(const QString& prefix)    { d->cssPrefix = prefix; }

// Custom tags
void QTidyLibClassic::setInlineTags(const QString& tags)     { d->inlineTags = tags; }
void QTidyLibClassic::setBlockTags(const QString& tags)      { d->blockTags = tags; }
void QTidyLibClassic::setEmptyTags(const QString& tags)      { d->emptyTags = tags; }
void QTidyLibClassic::setPreTags(const QString& tags)        { d->preTags = tags; }

// Diagnostics configuration
void QTidyLibClassic::setAccessibilityCheckLevel(int level)  { d->accessibilityCheckLevel = level; }
void QTidyLibClassic::setShowWarnings(bool enabled)          { d->showWarnings = enabled ? 1 : 0; }
void QTidyLibClassic::setShowErrors(int count)               { d->showErrors = count; }

QString QTidyLibClassic::process(const QString& html)
{
    return process(html.toUtf8());
}

QString QTidyLibClassic::process(const QByteArray& html)
{
    // Reset diagnostics
    d->lastErrorOutput.clear();
    d->lastErrorCount = 0;
    d->lastWarningCount = 0;

    TidyBuffer output;
    TidyBuffer errbuf;
    tidyBufInit(&output);
    tidyBufInit(&errbuf);

    // Create a new TidyDoc that will persist for DOM access
    d->tdoc.reset(tidyCreate());
    if (!d->tdoc) {
        return {};
    }

    TidyDoc tdoc = d->tdoc.get();

    // Set encoding: Use custom if set, otherwise default to utf8
    if (!d->charEncoding.isNull()) {
        tidySetCharEncoding(tdoc, d->charEncoding.toUtf8().constData());
    } else {
        if (!d->inputEncoding.isNull()) {
            tidySetInCharEncoding(tdoc, d->inputEncoding.toUtf8().constData());
        } else {
            tidySetInCharEncoding(tdoc, "utf8");
        }
        if (!d->outputEncoding.isNull()) {
            tidySetOutCharEncoding(tdoc, d->outputEncoding.toUtf8().constData());
        } else {
            tidySetOutCharEncoding(tdoc, "utf8");
        }
    }

    // Apply original options
    if (!tidyOptSetBool(tdoc, TidyXhtmlOut, d->xhtmlOutput ? yes : no) ||
        !tidyOptSetInt(tdoc, TidyIndentContent, d->indent ? TidyYesState : TidyNoState) ||
        !tidyOptSetBool(tdoc, TidyBodyOnly, d->bodyOnly ? yes : no) ||
        !tidyOptSetBool(tdoc, TidyDropEmptyParas, d->dropEmptyParagraphs ? yes : no) ||
        !tidyOptSetBool(tdoc, TidyMakeClean, d->makeClean ? yes : no) ||
        !tidyOptSetBool(tdoc, TidyMakeBare, d->makeBare ? yes : no) ||
        !tidyOptSetBool(tdoc, TidyHideComments, d->hideComments ? yes : no) ||
        !tidyOptSetBool(tdoc, TidyWord2000, d->word2000 ? yes : no)) {
        tidyBufFree(&output);
        tidyBufFree(&errbuf);
        d->tdoc.reset();
        return {};
    }

    if (d->wrapLength >= 0) {
        if (!tidyOptSetInt(tdoc, TidyWrapLen, d->wrapLength)) {
            tidyBufFree(&output);
            tidyBufFree(&errbuf);
            d->tdoc.reset();
            return {};
        }
    }

    // Apply expanded markup options
    if (!d->setBoolOpt(tdoc, TidyHtmlOut, d->htmlOutput) ||
        !d->setBoolOpt(tdoc, TidyXmlOut, d->xmlOutput) ||
        !d->setBoolOpt(tdoc, TidyXmlTags, d->xmlInput) ||
        !d->setBoolOpt(tdoc, TidyXmlDecl, d->xmlDeclaration) ||
        !d->setBoolOpt(tdoc, TidyUpperCaseTags, d->upperCaseTags) ||
        !d->setBoolOpt(tdoc, TidyUpperCaseAttrs, d->upperCaseAttributes) ||
        !d->setBoolOpt(tdoc, TidyLogicalEmphasis, d->logicalEmphasis) ||
        !d->setBoolOpt(tdoc, TidyDropPropAttrs, d->dropProprietaryAttributes) ||
        !d->setBoolOpt(tdoc, TidyDropFontTags, d->dropFontTags) ||
        !d->setBoolOpt(tdoc, TidyFixComments, d->fixComments) ||
        !d->setBoolOpt(tdoc, TidyFixUri, d->fixUri) ||
        !d->setBoolOpt(tdoc, TidyFixBackslash, d->fixBackslash) ||
        !d->setBoolOpt(tdoc, TidyLowerLiterals, d->lowerLiterals) ||
        !d->setBoolOpt(tdoc, TidyHideEndTags, d->hideEndTags) ||
        !d->setBoolOpt(tdoc, TidyEncloseBodyText, d->encloseBodyText) ||
        !d->setBoolOpt(tdoc, TidyEncloseBlockText, d->encloseBlockText)) {
        tidyBufFree(&output);
        tidyBufFree(&errbuf);
        d->tdoc.reset();
        return {};
    }

    if (!d->setIntOpt(tdoc, TidyDoctypeMode, d->doctypeMode) ||
        !d->setStrOpt(tdoc, TidyDoctype, d->doctype) ||
        !d->setStrOpt(tdoc, TidyAltText, d->altText) ||
        !d->setIntOpt(tdoc, TidyDuplicateAttrs, d->duplicateAttributes)) {
        tidyBufFree(&output);
        tidyBufFree(&errbuf);
        d->tdoc.reset();
        return {};
    }

    // Apply pretty-print options
    if (!d->setIntOpt(tdoc, TidyIndentSpaces, d->indentSpaces) ||
        !d->setIntOpt(tdoc, TidyTabSize, d->tabSize) ||
        !d->setBoolOpt(tdoc, TidyBreakBeforeBR, d->breakBeforeBr) ||
        !d->setBoolOpt(tdoc, TidyIndentAttributes, d->indentAttributes) ||
        !d->setBoolOpt(tdoc, TidyIndentCdata, d->indentCdata) ||
        !d->setBoolOpt(tdoc, TidyVertSpace, d->verticalSpace) ||
        !d->setBoolOpt(tdoc, TidyWrapAttVals, d->wrapAttributes) ||
        !d->setBoolOpt(tdoc, TidyWrapScriptlets, d->wrapScriptlets) ||
        !d->setBoolOpt(tdoc, TidyMark, d->mark) ||
        !d->setBoolOpt(tdoc, TidyLiteralAttribs, d->literalAttributes) ||
        !d->setBoolOpt(tdoc, TidyShowMarkup, d->showMarkup)) {
        tidyBufFree(&output);
        tidyBufFree(&errbuf);
        d->tdoc.reset();
        return {};
    }

    // Apply encoding options
    if (!d->setBoolOpt(tdoc, TidyNumEntities, d->numericEntities) ||
        !d->setBoolOpt(tdoc, TidyQuoteMarks, d->quoteMarks) ||
        !d->setBoolOpt(tdoc, TidyQuoteNbsp, d->quoteNbsp) ||
        !d->setBoolOpt(tdoc, TidyQuoteAmpersand, d->quoteAmpersand) ||
        !d->setBoolOpt(tdoc, TidyAsciiChars, d->asciiChars) ||
        !d->setBoolOpt(tdoc, TidyReplaceColor, d->replaceColor)) {
        tidyBufFree(&output);
        tidyBufFree(&errbuf);
        d->tdoc.reset();
        return {};
    }

    // Apply cleanup options
    if (!d->setBoolOpt(tdoc, TidyJoinClasses, d->joinClasses) ||
        !d->setBoolOpt(tdoc, TidyJoinStyles, d->joinStyles) ||
        !d->setBoolOpt(tdoc, TidyMergeDivs, d->mergeDivs) ||
        !d->setBoolOpt(tdoc, TidyEscapeCdata, d->escapeCdata) ||
        !d->setStrOpt(tdoc, TidyCSSPrefix, d->cssPrefix)) {
        tidyBufFree(&output);
        tidyBufFree(&errbuf);
        d->tdoc.reset();
        return {};
    }

    // Apply custom tags
    if (!d->setStrOpt(tdoc, TidyInlineTags, d->inlineTags) ||
        !d->setStrOpt(tdoc, TidyBlockTags, d->blockTags) ||
        !d->setStrOpt(tdoc, TidyEmptyTags, d->emptyTags) ||
        !d->setStrOpt(tdoc, TidyPreTags, d->preTags)) {
        tidyBufFree(&output);
        tidyBufFree(&errbuf);
        d->tdoc.reset();
        return {};
    }

    // Apply diagnostics configuration
    if (!d->setIntOpt(tdoc, TidyAccessibilityCheckLevel, d->accessibilityCheckLevel) ||
        !d->setBoolOpt(tdoc, TidyShowWarnings, d->showWarnings) ||
        !d->setIntOpt(tdoc, TidyShowErrors, d->showErrors)) {
        tidyBufFree(&output);
        tidyBufFree(&errbuf);
        d->tdoc.reset();
        return {};
    }

    // Parse, clean, and diagnose
    int rc = tidySetErrorBuffer(tdoc, &errbuf);
    if (rc >= 0) {
        rc = tidyParseString(tdoc, html.constData());
    }
    if (rc >= 0) {
        rc = tidyCleanAndRepair(tdoc);
    }
    if (rc >= 0) {
        rc = tidyRunDiagnostics(tdoc);
    }
    if (rc > 1 && d->forceOutput) {
        rc = tidyOptSetBool(tdoc, TidyForceOutput, yes) ? rc : -1;
    }
    if (rc >= 0) {
        rc = tidySaveBuffer(tdoc, &output);
    }

    // Store diagnostics
    d->lastErrorCount = static_cast<int>(tidyErrorCount(tdoc));
    d->lastWarningCount = static_cast<int>(tidyWarningCount(tdoc));
    if (errbuf.bp) {
        d->lastErrorOutput = QString::fromUtf8(reinterpret_cast<const char*>(errbuf.bp));
    }

    qCDebug(logTidyLibClassic) << "TidyLib rc:" << rc << "output.bp:" << (output.bp != nullptr);

    QString result;
    if (rc >= 0 && output.bp) {
        result = QString::fromUtf8(reinterpret_cast<const char*>(output.bp));
    } else {
        qCDebug(logTidyLibClassic) << "TidyLib error during HTML conversion";
    }

    tidyBufFree(&output);
    tidyBufFree(&errbuf);
    return result;
}

// Diagnostics
QString QTidyLibClassic::errorOutput() const      { return d->lastErrorOutput; }
int QTidyLibClassic::errorCount() const           { return d->lastErrorCount; }
int QTidyLibClassic::warningCount() const         { return d->lastWarningCount; }
bool QTidyLibClassic::hasErrors() const           { return d->lastErrorCount > 0; }

int QTidyLibClassic::accessWarningCount() const
{
    if (!d->tdoc) {
        return 0;
    }
    return static_cast<int>(tidyAccessWarningCount(d->tdoc.get()));
}

int QTidyLibClassic::configErrorCount() const
{
    if (!d->tdoc) {
        return 0;
    }
    return static_cast<int>(tidyConfigErrorCount(d->tdoc.get()));
}

int QTidyLibClassic::status() const
{
    if (!d->tdoc) {
        return -1;
    }
    return tidyStatus(d->tdoc.get());
}

int QTidyLibClassic::detectedHtmlVersion() const
{
    if (!d->tdoc) {
        return 0;
    }
    return tidyDetectedHtmlVersion(d->tdoc.get());
}

bool QTidyLibClassic::detectedXhtml() const
{
    if (!d->tdoc) {
        return false;
    }
    return tidyDetectedXhtml(d->tdoc.get());
}

bool QTidyLibClassic::detectedGenericXml() const
{
    if (!d->tdoc) {
        return false;
    }
    return tidyDetectedGenericXml(d->tdoc.get());
}

QString QTidyLibClassic::releaseDate()
{
    const char* date = tidyReleaseDate();
    return date ? QString::fromUtf8(date) : QString();
}

// DOM tree accessors
QTidyNode QTidyLibClassic::root() const
{
    if (!d->tdoc) {
        return QTidyNode(nullptr, nullptr);
    }
    return QTidyNode(d->tdoc.get(), tidyGetRoot(d->tdoc.get()));
}

QTidyNode QTidyLibClassic::html() const
{
    if (!d->tdoc) {
        return QTidyNode(nullptr, nullptr);
    }
    return QTidyNode(d->tdoc.get(), tidyGetHtml(d->tdoc.get()));
}

QTidyNode QTidyLibClassic::head() const
{
    if (!d->tdoc) {
        return QTidyNode(nullptr, nullptr);
    }
    return QTidyNode(d->tdoc.get(), tidyGetHead(d->tdoc.get()));
}

QTidyNode QTidyLibClassic::body() const
{
    if (!d->tdoc) {
        return QTidyNode(nullptr, nullptr);
    }
    return QTidyNode(d->tdoc.get(), tidyGetBody(d->tdoc.get()));
}
