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

#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <QStringList>

struct Options {
    // Tidy instance
    QTidyLibClassic tidy;

    // Behavioral flags (not direct tidy options)
    bool errorsOnly = false;
    bool quiet = false;
    bool modifyInPlace = false;
    QString outputFile;
    QString errorFile;
    QStringList inputFiles;

    // Track what was explicitly set so we can report config
    bool forceOutputSet = false;
    bool xhtmlOutputSet = false;
};

static bool parseBoolValue(const QString& value)
{
    QString v = value.toLower();
    return (v == "yes" || v == "true" || v == "1" || v == "on");
}

static void printVersion()
{
    QTextStream out(stdout);
    out << "qtidy: QTidyLibClassic-based HTML Tidy" << Qt::endl;
    out << "TidyLib release date: " << QTidyLibClassic::releaseDate() << Qt::endl;
}

static void printHelp()
{
    QTextStream out(stdout);
    out << "qtidy [options...] [file...]\n"
        << "Utility to clean up and pretty-print HTML/XHTML/XML.\n"
        << "Drop-in replacement for tidy, powered by QTidyLibClassic.\n"
        << "\n"
        << "Processing directives:\n"
        << "  -indent, -i      Indent element content\n"
        << "  -wrap <col>      Wrap text at the specified <col> (0 = disable)\n"
        << "  -upper, -u       Force tags to upper case\n"
        << "  -clean, -c       Replace FONT, NOBR, and CENTER tags with CSS\n"
        << "  -bare, -b        Strip out smart quotes and em-dashes, etc.\n"
        << "  -numeric, -n     Output numeric rather than named entities\n"
        << "  -errors, -e      Show only errors and warnings\n"
        << "  -quiet, -q       Suppress nonessential output\n"
        << "  -omit            Omit optional end tags\n"
        << "  -xml             Specify the input is well-formed XML\n"
        << "  -asxml, -asxhtml Convert HTML to well-formed XHTML\n"
        << "  -ashtml          Force XHTML to well-formed HTML\n"
        << "  -access <level>  Perform accessibility check (0, 1, 2, 3)\n"
        << "\n"
        << "Encoding:\n"
        << "  -utf8            Use UTF-8 for both input and output\n"
        << "  -ascii           Use Latin1 for input, ASCII for output\n"
        << "  -latin1          Use Latin1 for both input and output\n"
        << "  -raw             Output values above 127 without conversion to entities\n"
        << "  -mac             Use MacRoman for input, ASCII for output\n"
        << "  -win1252         Use Windows-1252 for input, ASCII for output\n"
        << "\n"
        << "File manipulation:\n"
        << "  -output <file>, -o <file>  Write output to <file>\n"
        << "  -file <file>, -f <file>    Write errors to <file>\n"
        << "  -modify, -m      Modify the original input files\n"
        << "  -config <file>   Set options from a config file\n"
        << "\n"
        << "Informational:\n"
        << "  -version, -v     Show the version of qtidy\n"
        << "  -help, -h, -?    List the command line options\n"
        << "  -help-config     List all configuration options\n"
        << "  -show-config     List the current configuration settings\n"
        << "\n"
        << "Configuration options (use --option value):\n"
        << "  --indent yes|no|auto       Indent element content\n"
        << "  --indent-spaces <n>        Number of spaces for indentation\n"
        << "  --wrap <n>                 Wrap text at column <n>\n"
        << "  --tab-size <n>             Tab stop size\n"
        << "  --output-xhtml yes|no      Output well-formed XHTML\n"
        << "  --output-html yes|no       Output plain HTML\n"
        << "  --output-xml yes|no        Output well-formed XML\n"
        << "  --add-xml-decl yes|no      Add XML declaration\n"
        << "  --clean yes|no             Replace presentational tags with CSS\n"
        << "  --bare yes|no              Strip smart quotes etc.\n"
        << "  --hide-comments yes|no     Strip HTML comments\n"
        << "  --drop-empty-paras yes|no  Discard empty paragraphs\n"
        << "  --drop-proprietary-attributes yes|no\n"
        << "  --force-output yes|no      Output document even if errors found\n"
        << "  --show-warnings yes|no     Show warnings\n"
        << "  --show-body-only yes|no    Output BODY content only\n"
        << "  --logical-emphasis yes|no  Replace i and b with em and strong\n"
        << "  --word-2000 yes|no         Clean up Word 2000 cruft\n"
        << "  --break-before-br yes|no   Output newline before <br>\n"
        << "  --uppercase-tags yes|no    Output tags in upper case\n"
        << "  --uppercase-attributes yes|no\n"
        << "  --numeric-entities yes|no  Use numeric entities\n"
        << "  --quote-marks yes|no       Output \" as &quot;\n"
        << "  --quote-nbsp yes|no        Output non-breaking space as entity\n"
        << "  --quote-ampersand yes|no   Output naked & as &amp;\n"
        << "  --char-encoding <enc>      Character encoding for both I/O\n"
        << "  --input-encoding <enc>     Character encoding for input\n"
        << "  --output-encoding <enc>    Character encoding for output\n"
        << "  --new-inline-tags <tags>   Declare inline tags\n"
        << "  --new-blocklevel-tags <tags> Declare block-level tags\n"
        << "  --new-empty-tags <tags>    Declare empty tags\n"
        << "  --new-pre-tags <tags>      Declare pre-formatted tags\n"
        << "  --doctype <str>            Set doctype string\n"
        << "  --wrap-attributes yes|no   Wrap within attribute values\n"
        << "  --mark yes|no              Add meta element for tidy\n"
        << "  --show-errors <n>          Limit number of errors shown\n"
        << "  --accessibility-check <n>  Accessibility check level\n"
        << Qt::endl;
}

static void printHelpConfig()
{
    QTextStream out(stdout);
    out << "Configuration options:\n"
        << "  Name                          Type    Current Value\n"
        << "  ----                          ----    -------------\n"
        << "  indent                        enum    no\n"
        << "  indent-spaces                 int     2\n"
        << "  wrap                          int     68\n"
        << "  tab-size                      int     8\n"
        << "  output-xhtml                  bool    yes\n"
        << "  output-html                   bool    no\n"
        << "  output-xml                    bool    no\n"
        << "  add-xml-decl                  bool    no\n"
        << "  clean                         bool    no\n"
        << "  bare                          bool    no\n"
        << "  hide-comments                 bool    no\n"
        << "  drop-empty-paras              bool    yes\n"
        << "  drop-proprietary-attributes   bool    no\n"
        << "  force-output                  bool    yes\n"
        << "  show-warnings                 bool    yes\n"
        << "  show-body-only                bool    no\n"
        << "  logical-emphasis              bool    no\n"
        << "  word-2000                     bool    no\n"
        << "  break-before-br               bool    no\n"
        << "  uppercase-tags                bool    no\n"
        << "  uppercase-attributes          bool    no\n"
        << "  numeric-entities              bool    no\n"
        << "  quote-marks                   bool    yes\n"
        << "  quote-nbsp                    bool    yes\n"
        << "  quote-ampersand               bool    yes\n"
        << "  char-encoding                 string  utf8\n"
        << "  input-encoding                string  utf8\n"
        << "  output-encoding               string  utf8\n"
        << "  new-inline-tags               string  -\n"
        << "  new-blocklevel-tags           string  -\n"
        << "  new-empty-tags                string  -\n"
        << "  new-pre-tags                  string  -\n"
        << "  doctype                       string  auto\n"
        << "  wrap-attributes               bool    no\n"
        << "  mark                          bool    yes\n"
        << "  show-errors                   int     6\n"
        << "  accessibility-check           int     0\n"
        << Qt::endl;
}

static bool applyConfigOption(const QString& key, const QString& value, Options& opts)
{
    // Probably a better way to implement this, but it's not going to change so, meh.
    if (key == "indent") {
        if (value.toLower() == "auto" || value.toLower() == "yes") {
            opts.tidy.setIndent(true);
        } else {
            opts.tidy.setIndent(false);
        }
    } else if (key == "indent-spaces") {
        opts.tidy.setIndentSpaces(value.toInt());
    } else if (key == "wrap") {
        opts.tidy.setWrapLength(value.toInt());
    } else if (key == "tab-size") {
        opts.tidy.setTabSize(value.toInt());
    } else if (key == "output-xhtml") {
        opts.tidy.setXhtmlOutput(parseBoolValue(value));
        opts.xhtmlOutputSet = true;
    } else if (key == "output-html") {
        opts.tidy.setHtmlOutput(parseBoolValue(value));
    } else if (key == "output-xml") {
        opts.tidy.setXmlOutput(parseBoolValue(value));
    } else if (key == "add-xml-decl") {
        opts.tidy.setXmlDeclaration(parseBoolValue(value));
    } else if (key == "clean") {
        opts.tidy.setMakeClean(parseBoolValue(value));
    } else if (key == "bare") {
        opts.tidy.setMakeBare(parseBoolValue(value));
    } else if (key == "hide-comments") {
        opts.tidy.setHideComments(parseBoolValue(value));
    } else if (key == "drop-empty-paras") {
        opts.tidy.setDropEmptyParagraphs(parseBoolValue(value));
    } else if (key == "drop-proprietary-attributes") {
        opts.tidy.setDropProprietaryAttributes(parseBoolValue(value));
    } else if (key == "force-output") {
        opts.tidy.setForceOutput(parseBoolValue(value));
        opts.forceOutputSet = true;
    } else if (key == "show-warnings") {
        opts.tidy.setShowWarnings(parseBoolValue(value));
    } else if (key == "show-body-only") {
        opts.tidy.setBodyOnly(parseBoolValue(value));
    } else if (key == "logical-emphasis") {
        opts.tidy.setLogicalEmphasis(parseBoolValue(value));
    } else if (key == "word-2000") {
        opts.tidy.setWord2000(parseBoolValue(value));
    } else if (key == "break-before-br") {
        opts.tidy.setBreakBeforeBr(parseBoolValue(value));
    } else if (key == "uppercase-tags") {
        opts.tidy.setUpperCaseTags(parseBoolValue(value));
    } else if (key == "uppercase-attributes") {
        opts.tidy.setUpperCaseAttributes(parseBoolValue(value));
    } else if (key == "numeric-entities") {
        opts.tidy.setNumericEntities(parseBoolValue(value));
    } else if (key == "quote-marks") {
        opts.tidy.setQuoteMarks(parseBoolValue(value));
    } else if (key == "quote-nbsp") {
        opts.tidy.setQuoteNbsp(parseBoolValue(value));
    } else if (key == "quote-ampersand") {
        opts.tidy.setQuoteAmpersand(parseBoolValue(value));
    } else if (key == "char-encoding") {
        opts.tidy.setCharEncoding(value);
    } else if (key == "input-encoding") {
        opts.tidy.setInputEncoding(value);
    } else if (key == "output-encoding") {
        opts.tidy.setOutputEncoding(value);
    } else if (key == "new-inline-tags") {
        opts.tidy.setInlineTags(value);
    } else if (key == "new-blocklevel-tags") {
        opts.tidy.setBlockTags(value);
    } else if (key == "new-empty-tags") {
        opts.tidy.setEmptyTags(value);
    } else if (key == "new-pre-tags") {
        opts.tidy.setPreTags(value);
    } else if (key == "doctype") {
        QString v = value.toLower();
        if (v == "omit") {
            opts.tidy.setDoctypeMode(DoctypeMode::Omit);
        } else if (v == "auto") {
            opts.tidy.setDoctypeMode(DoctypeMode::Auto);
        } else if (v == "strict") {
            opts.tidy.setDoctypeMode(DoctypeMode::Strict);
        } else if (v == "loose" || v == "transitional") {
            opts.tidy.setDoctypeMode(DoctypeMode::Loose);
        } else {
            opts.tidy.setDoctypeMode(DoctypeMode::User);
            opts.tidy.setDoctype(value);
        }
    } else if (key == "wrap-attributes") {
        opts.tidy.setWrapAttributes(parseBoolValue(value));
    } else if (key == "mark" || key == "tidy-mark") {
        opts.tidy.setMark(parseBoolValue(value));
    } else if (key == "show-errors") {
        opts.tidy.setShowErrors(value.toInt());
    } else if (key == "accessibility-check") {
        opts.tidy.setAccessibilityCheckLevel(value.toInt());
    } else {
        QTextStream err(stderr);
        err << "qtidy: unknown config option: " << key << Qt::endl;
        return false;
    }
    return true;
}

static bool loadConfigFile(const QString& path, Options& opts)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream err(stderr);
        err << "qtidy: can't open config file \"" << path << "\"" << Qt::endl;
        return false;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith('#') || line.startsWith("//")) {
            continue;
        }

        int colonPos = line.indexOf(':');
        if (colonPos < 0) {
            continue;
        }

        QString key = line.left(colonPos).trimmed();
        QString value = line.mid(colonPos + 1).trimmed();
        applyConfigOption(key, value, opts);
    }
    return true;
}

static bool parseArgs(const QStringList& args, Options& opts)
{
    for (int i = 1; i < args.size(); ++i) {
        QString arg = args.at(i);

        // Double-dash config options: --key value
        if (arg.startsWith("--")) {
            QString key = arg.mid(2);
            if (i + 1 >= args.size()) {
                QTextStream err(stderr);
                err << "qtidy: missing value for --" << key << Qt::endl;
                return false;
            }
            QString value = args.at(++i);
            if (!applyConfigOption(key, value, opts)) {
                return false;
            }
            continue;
        }

        // Single-dash options
        if (arg.startsWith('-') && arg.length() > 1) {
            // Strip leading dash for comparison
            QString opt = arg.mid(1);

            if (opt == "v" || opt == "version") {
                printVersion();
                std::exit(0);
            } else if (opt == "h" || opt == "help" || opt == "?") {
                printHelp();
                std::exit(0);
            } else if (opt == "help-config") {
                printHelpConfig();
                std::exit(0);
            } else if (opt == "show-config") {
                printHelpConfig();
                std::exit(0);
            } else if (opt == "i" || opt == "indent") {
                opts.tidy.setIndent(true);
            } else if (opt == "w" || opt == "wrap") {
                if (i + 1 >= args.size()) {
                    QTextStream err(stderr);
                    err << "qtidy: missing value for -" << opt << Qt::endl;
                    return false;
                }
                opts.tidy.setWrapLength(args.at(++i).toInt());
            } else if (opt == "u" || opt == "upper") {
                opts.tidy.setUpperCaseTags(true);
            } else if (opt == "c" || opt == "clean") {
                opts.tidy.setMakeClean(true);
            } else if (opt == "b" || opt == "bare") {
                opts.tidy.setMakeBare(true);
            } else if (opt == "n" || opt == "numeric") {
                opts.tidy.setNumericEntities(true);
            } else if (opt == "e" || opt == "errors") {
                opts.errorsOnly = true;
            } else if (opt == "q" || opt == "quiet") {
                opts.quiet = true;
            } else if (opt == "omit") {
                opts.tidy.setHideEndTags(true);
            } else if (opt == "xml") {
                opts.tidy.setXmlInput(true);
            } else if (opt == "asxml" || opt == "asxhtml") {
                opts.tidy.setXhtmlOutput(true);
                opts.xhtmlOutputSet = true;
            } else if (opt == "ashtml") {
                opts.tidy.setHtmlOutput(true);
            } else if (opt == "access") {
                if (i + 1 >= args.size()) {
                    QTextStream err(stderr);
                    err << "qtidy: missing value for -access" << Qt::endl;
                    return false;
                }
                opts.tidy.setAccessibilityCheckLevel(args.at(++i).toInt());
            } else if (opt == "m" || opt == "modify") {
                opts.modifyInPlace = true;
            } else if (opt == "o" || opt == "output") {
                if (i + 1 >= args.size()) {
                    QTextStream err(stderr);
                    err << "qtidy: missing value for -" << opt << Qt::endl;
                    return false;
                }
                opts.outputFile = args.at(++i);
            } else if (opt == "f" || opt == "file") {
                if (i + 1 >= args.size()) {
                    QTextStream err(stderr);
                    err << "qtidy: missing value for -" << opt << Qt::endl;
                    return false;
                }
                opts.errorFile = args.at(++i);
            } else if (opt == "config") {
                if (i + 1 >= args.size()) {
                    QTextStream err(stderr);
                    err << "qtidy: missing value for -config" << Qt::endl;
                    return false;
                }
                if (!loadConfigFile(args.at(++i), opts)) {
                    return false;
                }
            } else if (opt == "utf8") {
                opts.tidy.setInputEncoding("utf8");
                opts.tidy.setOutputEncoding("utf8");
            } else if (opt == "ascii") {
                opts.tidy.setInputEncoding("latin1");
                opts.tidy.setOutputEncoding("ascii");
            } else if (opt == "latin1") {
                opts.tidy.setInputEncoding("latin1");
                opts.tidy.setOutputEncoding("latin1");
            } else if (opt == "raw") {
                opts.tidy.setInputEncoding("raw");
                opts.tidy.setOutputEncoding("raw");
            } else if (opt == "mac") {
                opts.tidy.setInputEncoding("mac");
                opts.tidy.setOutputEncoding("ascii");
            } else if (opt == "win1252") {
                opts.tidy.setInputEncoding("win1252");
                opts.tidy.setOutputEncoding("ascii");
            } else {
                QTextStream err(stderr);
                err << "qtidy: unknown option: " << arg << Qt::endl;
                return false;
            }
            continue;
        }

        // Not an option - treat as input file
        opts.inputFiles.append(arg);
    }

    return true;
}

static QByteArray readInput(const QString& filename)
{
    if (filename.isEmpty() || filename == "-") {
        QFile in;
        if (!in.open(stdin, QIODevice::ReadOnly)) {
            return {};
        }
        return in.readAll();
    }

    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        QTextStream err(stderr);
        err << "qtidy: can't open \"" << filename << "\"" << Qt::endl;
        return {};
    }
    return file.readAll();
}

static int processInput(const QByteArray& input, Options& opts,
                         QTextStream& out, QTextStream& errStream)
{
    QString result = opts.tidy.process(input);

    // Write errors/warnings to error stream
    QString errors = opts.tidy.errorOutput();
    if (!errors.isEmpty()) {
        if (!opts.quiet) {
            errStream << errors;
            errStream.flush();
        }
    }

    // Write markup output (unless errors-only mode)
    if (!opts.errorsOnly) {
        out << result;
        out.flush();
    }

    // Return exit code matching tidy conventions
    if (opts.tidy.errorCount() > 0) {
        return 2;
    }
    if (opts.tidy.warningCount() > 0) {
        return 1;
    }
    return 0;
}

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    Options opts;

    // QTidyLibClassic defaults to xhtml output and force-output enabled,
    // which matches tidy's default behavior well enough. We disable the
    // default xhtml output to match tidy's actual defaults (plain HTML output).
    opts.tidy.setXhtmlOutput(false);

    // Disable mark by default to match tidy behavior (don't add meta generator)
    opts.tidy.setMark(false);

    if (!parseArgs(app.arguments(), opts)) {
        return 2;
    }

    // Set up error output stream
    QFile errorFileHandle;
    QTextStream errStream(stderr);
    if (!opts.errorFile.isEmpty()) {
        errorFileHandle.setFileName(opts.errorFile);
        if (!errorFileHandle.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream err(stderr);
            err << "qtidy: can't open error file \"" << opts.errorFile << "\"" << Qt::endl;
            return 2;
        }
        errStream.setDevice(&errorFileHandle);
    }

    // If no input files, read from stdin
    if (opts.inputFiles.isEmpty()) {
        opts.inputFiles.append(QString());
    }

    int worstResult = 0;

    for (const QString& inputFile : std::as_const(opts.inputFiles)) {
        QByteArray input = readInput(inputFile);
        if (input.isNull() && !inputFile.isEmpty()) {
            worstResult = 2;
            continue;
        }

        // Determine output destination
        QFile outputFileHandle;
        QTextStream out(stdout);

        if (opts.modifyInPlace && !inputFile.isEmpty()) {
            outputFileHandle.setFileName(inputFile);
            if (!outputFileHandle.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream err(stderr);
                err << "qtidy: can't write to \"" << inputFile << "\"" << Qt::endl;
                worstResult = 2;
                continue;
            }
            out.setDevice(&outputFileHandle);
        } else if (!opts.outputFile.isEmpty()) {
            outputFileHandle.setFileName(opts.outputFile);
            if (!outputFileHandle.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream err(stderr);
                err << "qtidy: can't open output file \"" << opts.outputFile << "\"" << Qt::endl;
                return 2;
            }
            out.setDevice(&outputFileHandle);
        }

        int result = processInput(input, opts, out, errStream);
        if (result > worstResult) {
            worstResult = result;
        }
    }

    return worstResult;
}
