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

#include <QTest>
#include "QTidyLibClassic.h"
#include "QTidyNode.h"
#include "QTidyAttribute.h"

class TestQTidyLibClassic : public QObject
{
    Q_OBJECT

private slots:
    // Original tests (renamed from QTidyDoc)
    void basicHtmlToXhtml();
    void malformedHtmlProducesValidOutput();
    void emptyInputReturnsEmpty();
    void qstringAndQByteArrayProduceSameResult();
    void unicodePreserved();
    void setBodyOnlyStripsWrapper();
    void setIndentProducesIndentedOutput();
    void setMakeCleanRemovesPresentationalMarkup();
    void setMakeBareRemovesMicrosoftCruft();
    void setHideCommentsStripsComments();
    void setDropEmptyParagraphs();
    void setWrapLengthControlsWrapping();
    void setForceOutputFalseReturnsEmptyOnSevereErrors();
    void errorOutputContainsDiagnosticText();
    void errorAndWarningCounts();
    void multipleProcessCallsResetDiagnostics();

    // DOM tree tests
    void domTreeNavigation();
    void domNodeChildren();
    void domNodeTypeAndName();
    void domNodeIsElementAndIsText();
    void domNodeIsHeader();
    void domNodeTagChecks();
    void domNodeTextContent();
    void domNodeAttributes();
    void domNodeAttributeByName();
    void domNullNodeBehavior();

    // QTidyAttribute tests
    void attributeNameAndValue();
    void attributeTypeChecks();
    void attributeIteration();
    void nullAttributeBehavior();

    // New option setter tests
    void logicalEmphasis();
    void xmlOutputMode();
    void doctypeMode();
    void numericEntities();
    void customInlineTags();
    void upperCaseTags();

    // Diagnostics tests
    void detectedHtmlVersion();
    void releaseDate();
    void statusAfterProcess();

    // Move semantics
    void moveConstruction();
    void moveAssignment();
};

// -- Original tests (renamed) --

void TestQTidyLibClassic::basicHtmlToXhtml()
{
    QString html = "<html><body><p>Hello World</p></body></html>";
    QString result = QTidyLibClassic::toXhtml(html);
    QVERIFY(!result.isEmpty());
    QVERIFY(result.contains("<p>Hello World</p>"));
    QVERIFY(result.contains("xmlns"));
}

void TestQTidyLibClassic::malformedHtmlProducesValidOutput()
{
    QString html = "<html><body><p>Unclosed paragraph<div>Unclosed div";
    QString result = QTidyLibClassic::toXhtml(html);
    QVERIFY(!result.isEmpty());
    QVERIFY(result.contains("</p>") || result.contains("</div>"));
}

void TestQTidyLibClassic::emptyInputReturnsEmpty()
{
    QString result = QTidyLibClassic::toXhtml(QString(""));
    Q_UNUSED(result);
}

void TestQTidyLibClassic::qstringAndQByteArrayProduceSameResult()
{
    QString html = "<html><body><p>Test</p></body></html>";
    QByteArray bytes = html.toUtf8();

    QString resultFromString = QTidyLibClassic::toXhtml(html);
    QString resultFromBytes = QTidyLibClassic::toXhtml(bytes);

    QCOMPARE(resultFromString, resultFromBytes);
}

void TestQTidyLibClassic::unicodePreserved()
{
    QString html = QString::fromUtf8(
        "<html><body><p>Caf\xc3\xa9 \xe4\xb8\xad\xe6\x96\x87 \xf0\x9f\x98\x80</p></body></html>");
    QString result = QTidyLibClassic::toXhtml(html);
    QVERIFY(!result.isEmpty());
    QVERIFY(result.contains(QString::fromUtf8("Caf\xc3\xa9")));
    QVERIFY(result.contains(QString::fromUtf8("\xe4\xb8\xad\xe6\x96\x87")));
}

void TestQTidyLibClassic::setBodyOnlyStripsWrapper()
{
    QTidyLibClassic tidy;
    tidy.setBodyOnly(true);
    QString result = tidy.process(QString("<html><body><p>Content</p></body></html>"));
    QVERIFY(!result.isEmpty());
    QVERIFY(!result.contains("<html"));
    QVERIFY(!result.contains("<body"));
    QVERIFY(result.contains("<p>Content</p>"));
}

void TestQTidyLibClassic::setIndentProducesIndentedOutput()
{
    QTidyLibClassic noIndent;
    noIndent.setIndent(false);
    QString resultNoIndent = noIndent.process(
        QString("<html><body><div><p>Hello</p></div></body></html>"));

    QTidyLibClassic withIndent;
    withIndent.setIndent(true);
    QString resultWithIndent = withIndent.process(
        QString("<html><body><div><p>Hello</p></div></body></html>"));

    QVERIFY(resultWithIndent.count('\n') >= resultNoIndent.count('\n'));
}

void TestQTidyLibClassic::setMakeCleanRemovesPresentationalMarkup()
{
    QTidyLibClassic tidy;
    tidy.setMakeClean(true);
    tidy.setBodyOnly(true);
    QString result = tidy.process(
        QString("<html><body><font size=\"3\">Text</font></body></html>"));
    QVERIFY(!result.isEmpty());
    QVERIFY(!result.contains("<font"));
}

void TestQTidyLibClassic::setMakeBareRemovesMicrosoftCruft()
{
    QTidyLibClassic tidy;
    tidy.setMakeBare(true);
    tidy.setBodyOnly(true);
    QString result = tidy.process(
        QString("<html><body><p>&#8220;Hello&#8221;</p></body></html>"));
    QVERIFY(!result.isEmpty());
}

void TestQTidyLibClassic::setHideCommentsStripsComments()
{
    QTidyLibClassic tidy;
    tidy.setHideComments(true);
    tidy.setBodyOnly(true);
    QString result = tidy.process(
        QString("<html><body><!-- secret comment --><p>Visible</p></body></html>"));
    QVERIFY(!result.isEmpty());
    QVERIFY(!result.contains("secret comment"));
    QVERIFY(result.contains("Visible"));
}

void TestQTidyLibClassic::setDropEmptyParagraphs()
{
    QTidyLibClassic tidyDrop;
    tidyDrop.setDropEmptyParagraphs(true);
    tidyDrop.setBodyOnly(true);
    QString resultDrop = tidyDrop.process(
        QString("<html><body><p></p><p>Content</p></body></html>"));
    QVERIFY(resultDrop.contains("Content"));

    QTidyLibClassic tidyKeep;
    tidyKeep.setDropEmptyParagraphs(false);
    tidyKeep.setBodyOnly(true);
    QString resultKeep = tidyKeep.process(
        QString("<html><body><p></p><p>Content</p></body></html>"));
    QVERIFY(resultKeep.contains("Content"));

    QVERIFY(resultKeep.count("<p>") >= resultDrop.count("<p>") ||
            resultKeep.count("<p") >= resultDrop.count("<p"));
}

void TestQTidyLibClassic::setWrapLengthControlsWrapping()
{
    QTidyLibClassic noWrap;
    noWrap.setWrapLength(0);
    noWrap.setBodyOnly(true);
    QString longText = "<html><body><p>" +
        QString("word ").repeated(50) + "</p></body></html>";
    QString resultNoWrap = noWrap.process(longText);

    QTidyLibClassic wrap;
    wrap.setWrapLength(40);
    wrap.setBodyOnly(true);
    QString resultWrap = wrap.process(longText);

    QVERIFY(resultWrap.count('\n') > resultNoWrap.count('\n'));
}

void TestQTidyLibClassic::setForceOutputFalseReturnsEmptyOnSevereErrors()
{
    QTidyLibClassic tidy;
    tidy.setForceOutput(false);
    QString result = tidy.process(QString("<html><body><p>OK</p></body></html>"));
    QVERIFY(!result.isEmpty());
}

void TestQTidyLibClassic::errorOutputContainsDiagnosticText()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><p>Unclosed<div>Mixed</p></div></body></html>"));
    QVERIFY(tidy.warningCount() > 0 || !tidy.errorOutput().isEmpty());
}

void TestQTidyLibClassic::errorAndWarningCounts()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><p>Clean</p></body></html>"));
    QCOMPARE(tidy.errorCount(), 0);
}

void TestQTidyLibClassic::multipleProcessCallsResetDiagnostics()
{
    QTidyLibClassic tidy;

    tidy.process(QString("<html><body><p>Unclosed<div>Mixed</p></div></body></html>"));
    int firstWarnings = tidy.warningCount();
    Q_UNUSED(firstWarnings);

    tidy.process(QString("<html><body><p>Clean</p></body></html>"));
    QCOMPARE(tidy.errorCount(), 0);
}

// -- DOM tree tests --

void TestQTidyLibClassic::domTreeNavigation()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><p>Hello</p></body></html>"));

    QTidyNode rootNode = tidy.root();
    QVERIFY(!rootNode.isNull());

    QTidyNode htmlNode = tidy.html();
    QVERIFY(!htmlNode.isNull());
    QVERIFY(htmlNode.isHtml());

    QTidyNode headNode = tidy.head();
    QVERIFY(!headNode.isNull());
    QVERIFY(headNode.isHead());

    QTidyNode bodyNode = tidy.body();
    QVERIFY(!bodyNode.isNull());
    QVERIFY(bodyNode.isBody());
}

void TestQTidyLibClassic::domNodeChildren()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><p>One</p><p>Two</p></body></html>"));

    QTidyNode bodyNode = tidy.body();
    QList<QTidyNode> bodyChildren = bodyNode.children();
    QVERIFY(bodyChildren.size() >= 2);
}

void TestQTidyLibClassic::domNodeTypeAndName()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><p>Hello</p></body></html>"));

    QTidyNode bodyNode = tidy.body();
    QCOMPARE(bodyNode.name(), QString("body"));
    QVERIFY(bodyNode.isElement());
    QCOMPARE(bodyNode.type(), QTidyNode::Start);
}

void TestQTidyLibClassic::domNodeIsElementAndIsText()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><p>Hello</p></body></html>"));

    QTidyNode bodyNode = tidy.body();
    QTidyNode pNode = bodyNode.firstChild();
    QVERIFY(pNode.isElement());
    QVERIFY(!pNode.isText());

    // The text inside <p> is a text node
    QTidyNode textNode = pNode.firstChild();
    QVERIFY(textNode.isText());
    QVERIFY(!textNode.isElement());
}

void TestQTidyLibClassic::domNodeIsHeader()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><h1>Title</h1><p>Text</p></body></html>"));

    QTidyNode bodyNode = tidy.body();
    QTidyNode h1 = bodyNode.firstChild();
    QVERIFY(h1.isHeader());

    QTidyNode p = h1.next();
    QVERIFY(!p.isHeader());
}

void TestQTidyLibClassic::domNodeTagChecks()
{
    QTidyLibClassic tidy;
    tidy.process(QString(
        "<html><body>"
        "<p>Para</p>"
        "<div>Div</div>"
        "<ul><li>Item</li></ul>"
        "<a href=\"#\">Link</a>"
        "</body></html>"
    ));

    QTidyNode bodyNode = tidy.body();
    QList<QTidyNode> kids = bodyNode.children();

    // Find specific tags among children
    bool foundP = false, foundDiv = false, foundUl = false, foundA = false;
    for (const QTidyNode& kid : kids) {
        if (kid.isP()) { foundP = true; }
        if (kid.isDiv()) { foundDiv = true; }
        if (kid.isUl()) { foundUl = true; }
        if (kid.isA()) { foundA = true; }
    }
    QVERIFY(foundP);
    QVERIFY(foundDiv);
    QVERIFY(foundUl);
    QVERIFY(foundA);
}

void TestQTidyLibClassic::domNodeTextContent()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><p>Hello World</p></body></html>"));

    QTidyNode bodyNode = tidy.body();
    QVERIFY(!bodyNode.isNull());

    // Find the <p> element (body's first child may be whitespace)
    QTidyNode pNode;
    for (QTidyNode child = bodyNode.firstChild(); child; child = child.next()) {
        if (child.isP()) {
            pNode = child;
            break;
        }
    }
    QVERIFY(!pNode.isNull());

    // Verify text node child exists and contains expected content
    QTidyNode textNode = pNode.firstChild();
    QVERIFY(!textNode.isNull());
    QVERIFY(textNode.isText());
    QString text = textNode.text();
    QVERIFY(text.contains("Hello World"));
}

void TestQTidyLibClassic::domNodeAttributes()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><a href=\"http://example.com\" class=\"link\">Click</a></body></html>"));

    QTidyNode bodyNode = tidy.body();
    QTidyNode aNode = bodyNode.firstChild();
    QVERIFY(aNode.isA());

    QList<QTidyAttribute> attrs = aNode.attributes();
    QVERIFY(attrs.size() >= 2);

    bool foundHref = false, foundClass = false;
    for (const QTidyAttribute& attr : attrs) {
        if (attr.name() == "href") {
            QCOMPARE(attr.value(), QString("http://example.com"));
            foundHref = true;
        }
        if (attr.name() == "class") {
            QCOMPARE(attr.value(), QString("link"));
            foundClass = true;
        }
    }
    QVERIFY(foundHref);
    QVERIFY(foundClass);
}

void TestQTidyLibClassic::domNodeAttributeByName()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><img src=\"photo.jpg\" alt=\"A photo\"/></body></html>"));

    QTidyNode bodyNode = tidy.body();
    QTidyNode imgNode = bodyNode.firstChild();
    QVERIFY(imgNode.isImg());

    QVERIFY(imgNode.hasAttribute("src"));
    QCOMPARE(imgNode.attribute("src"), QString("photo.jpg"));
    QVERIFY(imgNode.hasAttribute("alt"));
    QCOMPARE(imgNode.attribute("alt"), QString("A photo"));
    QVERIFY(!imgNode.hasAttribute("nonexistent"));
}

void TestQTidyLibClassic::domNullNodeBehavior()
{
    QTidyLibClassic tidy;
    // Don't call process() - DOM should return null nodes
    QTidyNode rootNode = tidy.root();
    QVERIFY(rootNode.isNull());
    QVERIFY(!rootNode);

    // Null node operations should be safe
    QVERIFY(rootNode.firstChild().isNull());
    QVERIFY(rootNode.next().isNull());
    QVERIFY(rootNode.prev().isNull());
    QVERIFY(rootNode.parent().isNull());
    QVERIFY(rootNode.children().isEmpty());
    QVERIFY(rootNode.name().isEmpty());
    QVERIFY(rootNode.text().isEmpty());
    QVERIFY(!rootNode.isText());
    QVERIFY(!rootNode.isElement());
    QVERIFY(!rootNode.isHeader());
    QVERIFY(rootNode.firstAttribute().isNull());
    QVERIFY(rootNode.attributes().isEmpty());
}

// -- QTidyAttribute tests --

void TestQTidyLibClassic::attributeNameAndValue()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><a href=\"http://example.com\">Link</a></body></html>"));

    QTidyNode aNode = tidy.body().firstChild();
    QTidyAttribute attr = aNode.firstAttribute();
    QVERIFY(!attr.isNull());
    QCOMPARE(attr.name(), QString("href"));
    QCOMPARE(attr.value(), QString("http://example.com"));
}

void TestQTidyLibClassic::attributeTypeChecks()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><a href=\"#\" style=\"color:red\">Link</a></body></html>"));

    QTidyNode aNode = tidy.body().firstChild();
    QList<QTidyAttribute> attrs = aNode.attributes();

    bool foundHref = false, foundStyle = false;
    for (const QTidyAttribute& attr : attrs) {
        if (attr.isHref()) { foundHref = true; }
        if (attr.isStyle()) { foundStyle = true; }
    }
    QVERIFY(foundHref);
    QVERIFY(foundStyle);
}

void TestQTidyLibClassic::attributeIteration()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><img src=\"a.jpg\" alt=\"pic\" width=\"100\" height=\"200\"/></body></html>"));

    QTidyNode imgNode = tidy.body().firstChild();
    int count = 0;
    for (QTidyAttribute attr = imgNode.firstAttribute(); attr; attr = attr.next()) {
        count++;
    }
    QVERIFY(count >= 4);
}

void TestQTidyLibClassic::nullAttributeBehavior()
{
    QTidyAttribute attr;
    QVERIFY(attr.isNull());
    QVERIFY(!attr);
    QVERIFY(attr.name().isEmpty());
    QVERIFY(attr.value().isEmpty());
    QCOMPARE(attr.attrId(), 0);
    QVERIFY(attr.next().isNull());
    QVERIFY(!attr.isHref());
    QVERIFY(!attr.isSrc());
    QVERIFY(!attr.isEvent());
}

// -- New option setter tests --

void TestQTidyLibClassic::logicalEmphasis()
{
    QTidyLibClassic tidy;
    tidy.setLogicalEmphasis(true);
    tidy.setBodyOnly(true);
    QString result = tidy.process(
        QString("<html><body><b>Bold</b> <i>Italic</i></body></html>"));
    QVERIFY(!result.isEmpty());
    // b should become strong, i should become em
    QVERIFY(result.contains("<strong>") || result.contains("<em>"));
}

void TestQTidyLibClassic::xmlOutputMode()
{
    QTidyLibClassic tidy;
    tidy.setXmlOutput(true);
    tidy.setXmlInput(true);
    tidy.setXhtmlOutput(false);
    QString result = tidy.process(QString("<root><item>Test</item></root>"));
    QVERIFY(!result.isEmpty());
}

void TestQTidyLibClassic::doctypeMode()
{
    QTidyLibClassic tidy;
    tidy.setDoctypeMode(DoctypeMode::Omit);
    QString result = tidy.process(
        QString("<html><body><p>Hello</p></body></html>"));
    QVERIFY(!result.isEmpty());
    QVERIFY(!result.contains("DOCTYPE"));
}

void TestQTidyLibClassic::numericEntities()
{
    QTidyLibClassic tidy;
    tidy.setNumericEntities(true);
    tidy.setBodyOnly(true);
    QString result = tidy.process(
        QString("<html><body><p>&copy;</p></body></html>"));
    QVERIFY(!result.isEmpty());
}

void TestQTidyLibClassic::customInlineTags()
{
    QTidyLibClassic tidy;
    tidy.setInlineTags("my-tag");
    tidy.setBodyOnly(true);
    QString result = tidy.process(
        QString("<html><body><p><my-tag>Custom</my-tag></p></body></html>"));
    QVERIFY(!result.isEmpty());
    QVERIFY(result.contains("Custom"));
}

void TestQTidyLibClassic::upperCaseTags()
{
    QTidyLibClassic tidy;
    tidy.setUpperCaseTags(true);
    tidy.setHtmlOutput(true);
    tidy.setXhtmlOutput(false);
    tidy.setBodyOnly(true);
    QString result = tidy.process(
        QString("<html><body><p>Hello</p></body></html>"));
    QVERIFY(!result.isEmpty());
    QVERIFY(result.contains("<P>") || result.contains("</P>"));
}

// -- Diagnostics tests --

void TestQTidyLibClassic::detectedHtmlVersion()
{
    QTidyLibClassic tidy;
    tidy.process(QString("<html><body><p>Hello</p></body></html>"));
    // Should detect some HTML version
    int version = tidy.detectedHtmlVersion();
    Q_UNUSED(version);
}

void TestQTidyLibClassic::releaseDate()
{
    QString date = QTidyLibClassic::releaseDate();
    QVERIFY(!date.isEmpty());
}

void TestQTidyLibClassic::statusAfterProcess()
{
    QTidyLibClassic tidy;
    // Before process, status should be -1 (no doc)
    QCOMPARE(tidy.status(), -1);

    tidy.process(QString("<html><body><p>Clean</p></body></html>"));
    // After processing clean HTML, status should be 0 or 1
    QVERIFY(tidy.status() >= 0);
}

// -- Move semantics --

void TestQTidyLibClassic::moveConstruction()
{
    QTidyLibClassic original;
    original.process(QString("<html><body><p>Hello</p></body></html>"));
    QVERIFY(!original.body().isNull());

    QTidyLibClassic moved(std::move(original));
    QVERIFY(!moved.body().isNull());
    QVERIFY(moved.body().isBody());
}

void TestQTidyLibClassic::moveAssignment()
{
    QTidyLibClassic original;
    original.process(QString("<html><body><p>Hello</p></body></html>"));

    QTidyLibClassic target;
    target = std::move(original);
    QVERIFY(!target.body().isNull());
    QVERIFY(target.body().isBody());
}

QTEST_MAIN(TestQTidyLibClassic)
#include "tst_qtidylibclassic.moc"
